/*
    This file is part of NooDS-Wii.

    NooDS-Wii is free software: you can redistribute it and/or modify it
    under the terms of the GNU General Public License as published by the
    Free Software Foundation, either version 3 of the License, or (at your
    option) any later version.

    NooDS-Wii is distributed in the hope that it will be useful, but
    WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General
    Public License for more details.

    You should have received a copy of the GNU General Public License along
    with NooDS-Wii. If not, see <https://www.gnu.org/licenses/>.
*/
#include "mic.h"

#include <algorithm>
#include <cstring>

#include "spi.h"

// libwiiinput's USB microphone driver. The header has no C++ guard of its own.
extern "C" {
#include <input_usbmic.h>
#include <ogc/cache.h>
}

// libwiiinput is written against libogc2, which exports DCFlushRange and
// DCInvalidateRange. libogc 3.x (used by this build) drops the first name and
// labels the second PPCDCacheInvalidate, so the library's objects would not
// link. These two forward to libogc 3.x under the names the library uses.
extern "C" {
void wiiinput_DCFlushRange(void *start, u32 len) __asm__("DCFlushRange");
void wiiinput_DCFlushRange(void *start, u32 len) {
    DCFlushRangeNoSync(start, len);
    __asm__ __volatile__("sync" ::: "memory");
}
void wiiinput_DCInvalidateRange(void *start, u32 len) __asm__("DCInvalidateRange");
void wiiinput_DCInvalidateRange(void *start, u32 len) {
    DCInvalidateRange(start, len);
}
}

namespace {

constexpr uint32_t MIC_MAX_CHUNK = 4096;   // samples per SPI hand-off (cap)
constexpr uint32_t MIC_FRAME_HZ  = 60;     // one hand-off per emulated frame

bool     s_open = false;
uint32_t s_rate = 0;
int16_t  s_buf[MIC_MAX_CHUNK];

} // namespace

bool Mic_Init() {
    if (s_open)
        return true;

    um_info info;
    std::memset(&info, 0, sizeof info);
    if (UM_Open(&info) != UM_OK)
        return false;
    if (info.rate == 0 || UM_Start() != UM_OK) {
        UM_Close();
        return false;
    }

    s_rate = info.rate;
    s_open = true;
    return true;
}

void Mic_Feed(Spi &spi) {
    if (!s_open)
        return;

    uint32_t count = UM_Read(s_buf, MIC_MAX_CHUNK);
    if (count == 0) {
        // Nothing arrived this frame: send one frame of silence so the DS
        // never keeps re-reading a stale buffer.
        count = std::min<uint32_t>(s_rate / MIC_FRAME_HZ, MIC_MAX_CHUNK);
        std::memset(s_buf, 0, count * sizeof(int16_t));
    }
    spi.sendMicData(s_buf, count, s_rate);
}

void Mic_Shutdown() {
    if (!s_open)
        return;
    UM_Stop();
    UM_Close();
    s_open = false;
}

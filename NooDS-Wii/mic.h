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
#pragma once

class Spi;

// Opens the first class-compliant USB microphone (libwiiinput, UAC 1.0).
// Returns false when none is attached; the DS then reads silence.
bool Mic_Init();

// Hands one emulated frame of microphone samples to the DS SPI mic channel.
// Does nothing when no microphone is open.
void Mic_Feed(Spi &spi);

// Stops streaming and releases the microphone. Safe to call when not open.
void Mic_Shutdown();

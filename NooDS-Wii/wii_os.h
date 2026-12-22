/*
    Copyright (C) 2019-2025 Hydr8gon
    Copyright (C) 2026 radicalten

    This file is part of NooDS-Wii.

    NooDS-Wii is free software: you can redistribute it and/or modify it
    under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    NooDS-Wii is distributed in the hope that it will be useful, but
    WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
    General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with NooDS-Wii. If not, see <https://www.gnu.org/licenses/>.
*/

#pragma once
// Threads, locks, interrupt masking and time come from libogc (tuxedo). The rest of the code uses
// the stack-size form of KThreadPrepare; tuxedo takes the top of the stack instead.
#include <gctypes.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>
#include <tuxedo/ppc/clock.h>
#include <tuxedo/ppc/intrinsics.h>
#include <tuxedo/sync.h>
#include <tuxedo/thread.h>
#include <tuxedo/tick.h>

// The JIT's assembler has functions of these names.
#undef mfspr
#undef mtspr

inline void KThreadPrepare(KThread *thread, KThreadFn entry, void *arg, void *stack, u32 stackSize, u16 priority)
{
    KThreadPrepare(thread, entry, arg, (u8 *)stack + stackSize, priority);
}

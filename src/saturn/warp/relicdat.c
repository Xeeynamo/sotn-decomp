// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sattypes.h"
#include "warp.h"

extern char g_WarpObtainedText[];

char* g_WarpRelicOrbTexts[] = {g_WarpObtainedText};

s16 g_WarpRelicOrbTextBg1EndY[8] = {
    16, 12, 8, 4, 0, -4, -8, -12,
};

s16 g_WarpRelicOrbTextBg1StartY[8] = {
    -32, -26, -20, -13, -7, -1, 5, 12,
};

s16 g_WarpRelicOrbTextBg2StartY[8] = {
    -16, -12, -8, -4, 0, 4, 8, 12,
};

s16 g_WarpRelicOrbTextBg2EndY[8] = {
    32, 26, 20, 13, 7, 1, -5, -12,
};

s16 g_WarpRelicOrbSparkleX[8] = {
    -8, 4, -2, 8, 0, 4, -4, 2,
};

s16 g_WarpRelicOrbSparkleY[8] = {
    -2, 2, 4, -3, 0, 2, -4, 3,
};

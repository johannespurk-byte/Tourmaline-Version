#include "global.h"
#include "event_data.h"
#include "fieldmap.h"
#include "random.h"
#include "tourmaline_island.h"

// Tourmaline: the mirrors and the signal lamps in the lighthouse of CORALIA ISLE. Everything else about it is in
// dev_scripts/tourmaline/island/lighthouse.py

#include "../data/tourmaline_lighthouse.h"

#define MIRROR_STATE VAR_TEMP_1 // one bit for every mirror; 1: it stands like /

static s32 FindMirror(s32 x, s32 y)
{
    for (u32 i = 0; i < ARRAY_COUNT(sMirrors); i++)
    {
        if (sMirrors[i][0] == x && sMirrors[i][1] == y)
            return i;
    }
    return -1;
}

static void SetCell(s32 x, s32 y, u32 metatile)
{
    MapGridSetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET, metatile);
}

// special: turns the mirror VAR_0x8004
void Tourmaline_TurnMirror(void)
{
    VarSet(MIRROR_STATE, VarGet(MIRROR_STATE) ^ (1 << gSpecialVar_0x8004));
}

// special: draws the mirrors and the way of the light. TRUE if it reaches the stairs to the lamp
bool16 Tourmaline_DrawBeam(void)
{
    s32 x = LIGHT_SOURCE_X, y = LIGHT_SOURCE_Y, dx = 1, dy = 0;
    u32 i, state = VarGet(MIRROR_STATE);

    for (i = 0; i < ARRAY_COUNT(sBeamCells); i++)
        SetCell(sBeamCells[i][0], sBeamCells[i][1], sBeamCells[i][2]);
    for (i = 0; i < ARRAY_COUNT(sMirrors); i++)
    {
        const u16 *mirror = &sMirrors[i][2 + 3 * ((state >> i) & 1)];

        SetCell(sMirrors[i][0], sMirrors[i][1], mirror[0] | MAPGRID_IMPASSABLE);
        SetCell(sMirrors[i][0], sMirrors[i][1] - 1, mirror[1]);
    }
    for (u32 steps = 0; steps < 100; steps++)
    {
        s32 mirror, above;

        x += dx;
        y += dy;
        if (x == LIGHT_GOAL_X && y == LIGHT_GOAL_Y)
            return TRUE;
        mirror = FindMirror(x, y);
        if (mirror >= 0)
        {
            s32 old = dx;

            dx = (state >> mirror) & 1 ? -dy : dy;
            dy = (state >> mirror) & 1 ? -old : old;
            continue;
        }
        above = FindMirror(x, y + 1); // its upper half stands in this cell
        if (above >= 0)
        {
            if (dy != 0)
                SetCell(x, y, sMirrors[above][4 + 3 * ((state >> above) & 1)]);
            continue;
        }
        for (i = 0; i < ARRAY_COUNT(sBeamCells); i++)
        {
            if (sBeamCells[i][0] == x && sBeamCells[i][1] == y)
                break;
        }
        if (i == ARRAY_COUNT(sBeamCells))
            break; // a wall or something that stands in the way
        SetCell(x, y, sBeamCells[i][dx != 0 ? 3 : 4]);
    }
    return FALSE;
}

#define SIGNAL VAR_TEMP_2 // two bits for every lamp, the first one below
#define SIGNAL_LENGTH 5

// special: makes up a signal; no lamp comes twice in a row
void Tourmaline_NewSignal(void)
{
    u32 lamp = Random() % 4, signal = lamp;

    for (u32 i = 1; i < SIGNAL_LENGTH; i++)
    {
        lamp = (lamp + 1 + Random() % 3) % 4;
        signal |= lamp << (2 * i);
    }
    VarSet(SIGNAL, signal);
}

// special: which lamp comes at place VAR_0x8004
u16 Tourmaline_GetSignal(void)
{
    return (VarGet(SIGNAL) >> (2 * gSpecialVar_0x8004)) & 3;
}

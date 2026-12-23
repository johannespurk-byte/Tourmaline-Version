# Tourmaline: dark healthboxes and raid phase marks on the boss's HP bar (run from repo root).
from PIL import Image

def sub(path, old, new, count=1):
    s = open(path, encoding='utf-8').read()
    n = s.count(old)
    if n != count:
        raise SystemExit('%s: expected %d match(es), found %d for:\n%s' % (path, count, n, old))
    open(path, 'w', encoding='utf-8').write(s.replace(old, new))

# 1. the healthbox palette: night-blue inside, crystal-teal frame, gold corners, light text
P = 'graphics/battle_interface/ball_status_bar.png'
new = {1: (250, 250, 255), 2: (20, 24, 42), 3: (58, 66, 110), 4: (214, 180, 92), 5: (120, 240, 230),
       6: (36, 110, 140), 7: (10, 14, 26), 8: (90, 200, 220), 9: (255, 214, 64)}
im = Image.open(P)
pal = im.getpalette()[:48]
for k, v in new.items():
    pal[k * 3:k * 3 + 3] = list(v)
im.putpalette(pal)
im.save(P)

# 2. raid phase marks
sub('src/battle_interface.c', '''        for (i = 0; i < 6; i++)
        {
            u8 healthbarSpriteId = gSprites[gBattleSpritesDataPtr->battleBars[battler].healthboxSpriteId].hMain_HealthBarSpriteId;
            if (i < 2)
                CpuCopy32(GetHealthboxElementGfxPtr(barElementId) + array[i] * 32,
                          (void *)(OBJ_VRAM0 + (gSprites[healthbarSpriteId].oam.tileNum + 2 + i) * TILE_SIZE_4BPP), 32);
            else
                CpuCopy32(GetHealthboxElementGfxPtr(barElementId) + array[i] * 32,
                          (void *)(OBJ_VRAM0 + 64 + (i + gSprites[healthbarSpriteId].oam.tileNum) * TILE_SIZE_4BPP), 32);
        }''', '''        for (i = 0; i < 6; i++)
        {
            u8 healthbarSpriteId = gSprites[gBattleSpritesDataPtr->battleBars[battler].healthboxSpriteId].hMain_HealthBarSpriteId;
            u32 tile[8]; // Tourmaline: drawn here first, so a raid boss can get its phase marks

            CpuCopy32(GetHealthboxElementGfxPtr(barElementId) + array[i] * 32, tile, 32);
            Tourmaline_RaidMarkHpBar(battler, i, (u8 *)tile);
            if (i < 2)
                CpuCopy32(tile, (void *)(OBJ_VRAM0 + (gSprites[healthbarSpriteId].oam.tileNum + 2 + i) * TILE_SIZE_4BPP), 32);
            else
                CpuCopy32(tile, (void *)(OBJ_VRAM0 + 64 + (i + gSprites[healthbarSpriteId].oam.tileNum) * TILE_SIZE_4BPP), 32);
        }''')
s = open('src/battle_interface.c', encoding='utf-8').read()
if '#include "tourmaline_raid.h"' not in s:
    s = s.replace('#include "global.h"\n', '#include "global.h"\n#include "tourmaline_raid.h"\n', 1)
    open('src/battle_interface.c', 'w', encoding='utf-8').write(s)

R = 'src/tourmaline_raid.c'
sub(R, '''// The boss can be caught once it is beaten in its last phase (if the raid allows it).''', '''// battle_interface.c: the HP bar of the boss shows where its next phases start. tile is one
// of the 6 tiles of the bar (48 pixels), 8x8 pixels at 4 bits each. The marks are yellow.
#define RAID_MARK_COLOR 12
void Tourmaline_RaidMarkHpBar(u32 battler, u32 tileId, u8 *tile)
{
    const struct RaidBoss *raid;
    u32 p, y;

    if (!sRaid.active || sRaid.catching || battler != GetRaidBoss())
        return;
    raid = GetRaid();
    for (p = sRaid.phase; p < raid->numPhases; p++)
    {
        u32 threshold = raid->phases[p].hpThreshold;
        u32 px, x;

        if (threshold == 0 || threshold >= 100)
            break; // the next phase starts a new bar
        px = threshold * 48 / 100;
        if (px / 8 != tileId)
            continue;
        x = px % 8;
        for (y = 1; y <= 6; y++)
        {
            u8 *b = &tile[y * 4 + x / 2];
            if (x & 1)
                *b = (*b & 0x0F) | (RAID_MARK_COLOR << 4);
            else
                *b = (*b & 0xF0) | RAID_MARK_COLOR;
        }
    }
}

// The boss can be caught once it is beaten in its last phase (if the raid allows it).''')
sub('include/tourmaline_raid.h', '#if TESTING\nvoid Tourmaline_TestStartRaid', 'void Tourmaline_RaidMarkHpBar(u32 battler, u32 tileId, u8 *tile);\n\n#if TESTING\nvoid Tourmaline_TestStartRaid')
print('healthbox patched')

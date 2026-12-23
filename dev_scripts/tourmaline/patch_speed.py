#!/usr/bin/env python3
"""Tourmaline: a faster game.

- The player walks, runs and surfs at four times the normal walking speed.
- Screen fades (the black screens between maps, menus and battles) take half as long.
- Battle animations play four times as fast.
Run from the repository root. Writes nothing if any patch does not apply.
"""
import sys

files = {}


def load(path):
    if path not in files:
        files[path] = open(path, encoding='utf-8').read()
    return files[path]


def sub(path, old, new):
    text = load(path)
    n = text.count(old)
    if n != 1:
        sys.exit(f'{path}: expected 1 match, found {n}:\n{old}')
    files[path] = text.replace(old, new)


if 'Tourmaline: four times' in load('src/field_player_avatar.c'):
    sys.exit('already patched')

# ---------------------------------------------------------------- overworld
f = 'src/field_player_avatar.c'
sub(f, '''        else
        {
            // speed 2 is fast, same speed as running
            PlayerWalkFast(direction);
        }''', '''        else
        {
            // Tourmaline: four times the normal walking speed
            PlayerWalkFaster(direction);
        }''')
sub(f, '''        if (ObjectMovingOnRockStairs(&gObjectEvents[gPlayerAvatar.objectEventId], direction))
            PlayerWalkSlowStairs(direction);
        else
            PlayerWalkNormal(direction);''', '''        if (ObjectMovingOnRockStairs(&gObjectEvents[gPlayerAvatar.objectEventId], direction))
            PlayerWalkSlowStairs(direction);
        else
            PlayerWalkFaster(direction); // Tourmaline: four times the normal walking speed''')
# running keeps its animation and moves as fast as walking now does
sub('src/event_object_movement.c', '''static void StartRunningAnim(struct ObjectEvent *objectEvent, struct Sprite *sprite, enum Direction direction)
{
    InitNpcForMovement(objectEvent, sprite, direction, MOVE_SPEED_FAST_1);''', '''static void StartRunningAnim(struct ObjectEvent *objectEvent, struct Sprite *sprite, enum Direction direction)
{
    InitNpcForMovement(objectEvent, sprite, direction, MOVE_SPEED_FASTER); // Tourmaline: four times the walking speed''')

# ---------------------------------------------------------------- fades
sub('src/palette.c', '''        gPaletteFade.deltaY = 2;

        if (delay < 0)
        {
            gPaletteFade.deltaY += (delay * -1);
            delay = 0;
        }
''', '''        gPaletteFade.deltaY = 4; // Tourmaline: fades take half as long

        if (delay < 0)
        {
            gPaletteFade.deltaY += (delay * -1);
            delay = 0;
        }
        delay /= 2;
''')

# ---------------------------------------------------------------- battle animations
b = 'src/battle_main.c'
sub(b, '''void BattleMainCB2(void)
{
    AnimateSprites();''', '''void BattleMainCB2(void)
{
    // Tourmaline: battle animations play four times as fast. The anim script and its
    // visual tasks and sprites get three extra steps per frame while an animation runs.
    u32 i;
    for (i = 0; i < 3 && gAnimScriptActive; i++)
    {
        gAnimScriptCallback();
        RunTasks();
        AnimateSprites();
    }

    AnimateSprites();''')
if '#include "battle_anim.h"' not in load(b):
    sys.exit('battle_main.c does not include battle_anim.h')

for path, text in files.items():
    open(path, 'w', encoding='utf-8').write(text)
print('patched', len(files), 'files')

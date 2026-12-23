# Tourmaline: followers keep up with the fast player, and map changes load faster.
# Run from the repository root.
# - follower Pokémon walk at the player's speed (walk, run, Mach Bike) and never fall more than
#   one tile behind, so they don't cut corners through NPCs any more
# - the old map's music fades out in about a quarter of a second (was 0.5 to 1 second)
# - outdoor (time of day) fades take half as long, like the other fades
# - rain, drought and fog fade in four times as fast
# - doors open and close twice as fast
import re


def edit(path, old, new, count=1):
    s = open(path, encoding='utf-8').read()
    assert s.count(old) == count, (path, old[:70], s.count(old))
    open(path, 'w', encoding='utf-8').write(s.replace(old, new))


# ---------------------------------------------------------------- followers
edit('src/event_object_movement.c', '''    else if (x == targetX && y == targetY)
    {
        // don't move if already in the player's last position
        return FALSE;
    }

    // Follow player
    direction = GetDirectionToFace(x, y, targetX, targetY);''', '''    else if (x == targetX && y == targetY)
    {
        // don't move if already in the player's last position
        return FALSE;
    }
    else if (abs(x - targetX) + abs(y - targetY) > 1 && !ArePlayerFieldControlsLocked())
    {
        // Tourmaline: fell behind (the player is fast), catch up instead of cutting a corner
        // through NPCs or walls
        MoveObjectEventToMapCoords(objectEvent, targetX, targetY);
        ObjectEventTurn(objectEvent, gObjectEvents[gPlayerAvatar.objectEventId].movementDirection);
        return FALSE;
    }

    // Follow player
    direction = GetDirectionToFace(x, y, targetX, targetY);''')
edit('src/event_object_movement.c', '''    else if (gSprites[gPlayerAvatar.spriteId].data[4] == MOVE_SPEED_FAST_1)
    {
        objectEvent->movementActionId = GetWalkFastMovementAction(direction);
    }''', '''    else if (gSprites[gPlayerAvatar.spriteId].data[4] >= MOVE_SPEED_FAST_2)
    {
        // Tourmaline: the player walks this fast, so the follower does too
        objectEvent->movementActionId = GetWalkFasterMovementAction(direction);
    }
    else if (gSprites[gPlayerAvatar.spriteId].data[4] == MOVE_SPEED_FAST_1)
    {
        objectEvent->movementActionId = GetWalkFastMovementAction(direction);
    }''')

# ---------------------------------------------------------------- music fade on warps
edit('src/overworld.c', '''    if (IsMapTypeIndoors(mapHeader->mapType) == TRUE)
        return 2;
    else
        return 4;''', '''    // Tourmaline: faster map changes
    (void)mapHeader;
    return 1;''')

# ---------------------------------------------------------------- time of day fades
edit('src/palette.c', '''    gPaletteFade.deltaY = 2;

    if (delay < 0)
    {
        gPaletteFade.deltaY += (delay * -1);
        delay = 0;
    }

    gPaletteFadeSelectedPalettes = selectedPalettes;''', '''    gPaletteFade.deltaY = 4; // Tourmaline: fades take half as long

    if (delay < 0)
    {
        gPaletteFade.deltaY += (delay * -1);
        delay = 0;
    }
    delay /= 2;

    gPaletteFadeSelectedPalettes = selectedPalettes;''')

# ---------------------------------------------------------------- weather fades
s = open('src/field_weather.c', encoding='utf-8').read()
n0 = s.count('    if (++gWeatherPtr->fadeScreenCounter >= 16)\n')
assert n0 == 2, n0
s = s.replace('    if (++gWeatherPtr->fadeScreenCounter >= 16)\n',
              '    gWeatherPtr->fadeScreenCounter += 3; // Tourmaline: four times as fast\n    if (++gWeatherPtr->fadeScreenCounter >= 16)\n')
old = '''    gWeatherPtr->fadeScreenCounter++;
    ApplyFogBlend(16 - gWeatherPtr->fadeScreenCounter, gWeatherPtr->fadeDestColor);'''
assert s.count(old) == 1
s = s.replace(old, '''    gWeatherPtr->fadeScreenCounter += 4; // Tourmaline: four times as fast
    if (gWeatherPtr->fadeScreenCounter > 16)
        gWeatherPtr->fadeScreenCounter = 16;
    ApplyFogBlend(16 - gWeatherPtr->fadeScreenCounter, gWeatherPtr->fadeDestColor);''')
open('src/field_weather.c', 'w', encoding='utf-8').write(s)

# ---------------------------------------------------------------- doors
s = open('src/field_door.c', encoding='utf-8').read()
a = s.index('static const struct DoorAnimFrame sDoorAnimFrames_Open1x1[]')
b = s.index('};', s.index('static const struct DoorAnimFrame sDoorAnimFrames_Close2x2[]'))
part, n = re.subn(r'\{4, ', '{2, ', s[a:b])
assert n >= 16, n
open('src/field_door.c', 'w', encoding='utf-8').write(s[:a] + part + s[b:])
print('overworld speed patched')

# Tourmaline: faster battles, part 2. Run from the repository root.
# - every battle sprite (trainer slide, ball throw, send-out, faint, healthbox) moves three
#   times as fast, move animations stay four times as fast
# - the pauses after battle messages are half as long
# - battle text prints twice as fast


def edit(path, old, new):
    s = open(path, encoding='utf-8').read()
    assert s.count(old) == 1, (path, old[:70], s.count(old))
    open(path, 'w', encoding='utf-8').write(s.replace(old, new))


edit('src/battle_main.c', '''    u32 i;
    for (i = 0; i < 3 && gAnimScriptActive; i++)
    {
        gAnimScriptCallback();
        RunTasks();
        AnimateSprites();
    }

    AnimateSprites();''', '''    u32 i;
    for (i = 0; i < 3 && gAnimScriptActive; i++)
    {
        gAnimScriptCallback();
        RunTasks();
        AnimateSprites();
    }
    // Tourmaline: all other battle sprites (trainer slides, Poké Ball throws, send-outs,
    // fainting, healthboxes) move three times as fast too; not while the player chooses,
    // so the bouncing Pokémon keeps its calm rhythm
    if (i == 0 && gBattleMainFunc != HandleTurnActionSelectionState)
    {
        AnimateSprites();
        AnimateSprites();
    }

    AnimateSprites();''')

edit('include/config/battle.h', '#define B_WAIT_TIME_MULTIPLIER              16 ',
     '#define B_WAIT_TIME_MULTIPLIER              8  ')

edit('src/text.c', '''u32 GetPlayerTextSpeedModifier(void)
{
    return sTextSpeedModifiers[GetPlayerTextSpeed()];
}

u32 GetPlayerTextScrollSpeed(void)
{
    return sTextScrollSpeeds[GetPlayerTextSpeed()];
}''', '''u32 GetPlayerTextSpeedModifier(void)
{
    // Tourmaline: battle text prints twice as fast
    if (gMain.inBattle)
        return min(sTextSpeedModifiers[GetPlayerTextSpeed()] * 2, 31);
    return sTextSpeedModifiers[GetPlayerTextSpeed()];
}

u32 GetPlayerTextScrollSpeed(void)
{
    if (gMain.inBattle)
        return sTextScrollSpeeds[GetPlayerTextSpeed()] + 2;
    return sTextScrollSpeeds[GetPlayerTextSpeed()];
}''')
print('battle speed 2 patched')

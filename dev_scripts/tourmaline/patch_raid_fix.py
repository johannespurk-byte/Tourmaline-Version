# Tourmaline: raid fixes (run from repo root).
# - The barrier took its share off the damage twice (once for the HP bar, once for the real HP),
#   so the bar and the real HP drifted apart.
# - The boss keeps the item the raid gives it (the wild held item roll no longer replaces it).
# - The raid guide only starts a raid if the player has a Pokémon that can fight.
def sub(path, old, new, count=1):
    s = open(path, encoding='utf-8').read()
    n = s.count(old)
    if n != count:
        raise SystemExit('%s: expected %d match(es), found %d for:\n%s' % (path, count, n, old))
    open(path, 'w', encoding='utf-8').write(s.replace(old, new))

R = 'src/tourmaline_raid.c'
sub(R, '''    u8 shield;          // % less damage the boss takes
''', '''    u8 shield;          // % less damage the boss takes
    bool8 shieldApplied; // the barrier already took its share off shieldDamage
    s32 shieldDamage;    // the damage after the barrier (the HP bar and the real HP get the same)
''')
sub(R, '''    if (sRaid.shield != 0)
    {
        damage = damage * (100 - sRaid.shield) / 100;
        if (damage < 1)
            damage = 1;
    }
''', '''    // The same hit comes here twice (for the HP bar, then for the real HP): the barrier
    // takes its share off only once.
    if (sRaid.shieldApplied && damage == sRaid.shieldDamage)
    {
        sRaid.shieldApplied = FALSE;
    }
    else if (sRaid.shield != 0)
    {
        damage = damage * (100 - sRaid.shield) / 100;
        if (damage < 1)
            damage = 1;
        sRaid.shieldApplied = TRUE;
        sRaid.shieldDamage = damage;
    }
''')
# no fight without a Pokémon that can battle
sub(R, '''    if (id >= RAID_COUNT)
        return;

    CreateRaidBoss(&sRaids[id]);''', '''    if (id >= RAID_COUNT)
        return;
    if (CountPartyAliveNonEggMons() == 0) // Tourmaline: nothing to fight with
    {
        ScriptContext_Enable();
        return;
    }

    CreateRaidBoss(&sRaids[id]);''')

# the raid boss keeps its item
sub('src/battle_main.c', '''        if (!HasAnyBattleFlags(BATTLE_TYPE_LEGENDARY | BATTLE_TYPE_PYRAMID | BATTLE_TYPE_PIKE))
            SetWildMonHeldItem();''', '''        if (!HasAnyBattleFlags(BATTLE_TYPE_LEGENDARY | BATTLE_TYPE_PYRAMID | BATTLE_TYPE_PIKE)
         && !Tourmaline_IsRaidActive()) // Tourmaline: the raid boss keeps the item the raid gives it
            SetWildMonHeldItem();''')
print('raid fixes applied')
s = open(R, encoding='utf-8').read()
if '#include "egg_hatch.h"' not in s:
    s = s.replace('#include "pokemon.h"\n', '#include "pokemon.h"\n#include "egg_hatch.h"\n#include "script.h"\n', 1)
    open(R, 'w', encoding='utf-8').write(s)
s = open('src/battle_main.c', encoding='utf-8').read()
if '#include "tourmaline_raid.h"' not in s:
    s = s.replace('#include "global.h"\n', '#include "global.h"\n#include "tourmaline_raid.h"\n', 1)
    open('src/battle_main.c', 'w', encoding='utf-8').write(s)

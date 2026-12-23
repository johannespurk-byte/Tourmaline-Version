# Tourmaline: test hooks so that every raid can be run in the battle test runner (run from repo root).
def sub(path, old, new, count=1):
    s = open(path, encoding='utf-8').read()
    n = s.count(old)
    if n != count:
        raise SystemExit('%s: expected %d match(es), found %d for:\n%s' % (path, count, n, old))
    open(path, 'w', encoding='utf-8').write(s.replace(old, new))

sub('src/tourmaline_raid.c', '''// battle_setup.c, when a scripted wild battle ends
void Tourmaline_OnRaidBattleEnd(void)''', '''#if TESTING
// test/battle/tourmaline_raids.c: fight a raid in the battle test runner
void Tourmaline_TestStartRaid(u32 id)
{
    memset(&sRaid, 0, sizeof(sRaid));
    sRaidMessage = NULL;
    sRaid.id = id;
    sRaid.active = TRUE;
    sRaid.openingPending = sRaids[id].hasOpening
                        || sRaids[id].raidType == RAID_TYPE_TERA
                        || sRaids[id].raidType == RAID_TYPE_DYNAMAX;
}

void Tourmaline_TestEndRaid(void)
{
    memset(&sRaid, 0, sizeof(sRaid));
    sRaidMessage = NULL;
}

u32 Tourmaline_TestGetRaidSpecies(u32 id)
{
    return sRaids[id].species;
}

u32 Tourmaline_TestGetRaidItem(u32 id)
{
    return sRaids[id].heldItem;
}

u32 Tourmaline_TestGetRaidPhases(u32 id)
{
    return sRaids[id].numPhases;
}
#endif

// battle_setup.c, when a scripted wild battle ends
void Tourmaline_OnRaidBattleEnd(void)''')

sub('include/tourmaline_raid.h', '#endif // GUARD_TOURMALINE_RAID_H', '''#if TESTING
void Tourmaline_TestStartRaid(u32 id);
void Tourmaline_TestEndRaid(void);
u32 Tourmaline_TestGetRaidSpecies(u32 id);
u32 Tourmaline_TestGetRaidItem(u32 id);
u32 Tourmaline_TestGetRaidPhases(u32 id);
#endif

#endif // GUARD_TOURMALINE_RAID_H''')

sub('test/test_runner_battle.c', '''#include "window.h"
''', '''#include "window.h"
#include "tourmaline_raid.h"
''')
sub('test/test_runner_battle.c', '''    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);

''', '''    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
    Tourmaline_TestEndRaid(); // Tourmaline

''')
print('raid test hooks added')

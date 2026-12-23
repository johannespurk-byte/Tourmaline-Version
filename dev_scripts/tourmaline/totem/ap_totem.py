p='src/tourmaline_autopilot.c'
s=open(p).read()
def rep(a,b,n=1):
    global s
    assert a in s, a[:60]
    s=s.replace(a,b,n)
if 'TOURMALINE_AUTOPILOT == 12' not in s:
    rep('#if TOURMALINE_AUTOPILOT == 8 || TOURMALINE_AUTOPILOT == 10 || TOURMALINE_AUTOPILOT == 11\n','#if TOURMALINE_AUTOPILOT == 8 || TOURMALINE_AUTOPILOT == 10 || TOURMALINE_AUTOPILOT == 11 || TOURMALINE_AUTOPILOT == 12\n',2)
    rep('''#elif TOURMALINE_AUTOPILOT == 11
            sState = AP_FUZZ;''','''#elif TOURMALINE_AUTOPILOT == 12
            // a totem battle (TOTEM_GENGAR); the lead gets a lot of HP so that the totem calls for help
            {
                u32 hp = 900;
                HealPlayerParty();
                SetMonData(&gPlayerParty[0], MON_DATA_MAX_HP, &hp);
                SetMonData(&gPlayerParty[0], MON_DATA_HP, &hp);
                hp = MOVE_SURF; // hits both sides of the totem
                SetMonData(&gPlayerParty[0], MON_DATA_MOVE1, &hp);
                hp = 30;
                SetMonData(&gPlayerParty[0], MON_DATA_PP1, &hp);
                hp = 260;
                SetMonData(&gPlayerParty[0], MON_DATA_SPATK, &hp);
                SetMonData(&gPlayerParty[0], MON_DATA_SPEED, &hp);
                gSpecialVar_0x8004 = TOTEM_GENGAR;
                Tourmaline_StartTotemBattle();
            }
            sState = AP_RAID;
#elif TOURMALINE_AUTOPILOT == 11
            sState = AP_FUZZ;''')
    rep('''        if (sFrame % 60 == 0)
            LogBattleState();''','''        if (sFrame % 60 == 0)
            LogBattleState();
#if TOURMALINE_AUTOPILOT == 12
        if (gMain.inBattle && sFrame % 60 == 30)
        {
            u32 w[8] = { gBattleTurnCounter, gBattleMons[1].species, gBattleMons[1].hp, gBattleMons[3].species,
                         gBattleMons[3].hp, gAbsentBattlerFlags, gBattleMons[0].hp, GetBattleBGM() };
            ApLog("totem", 8, w);
        }
#endif''')
    rep('#include "global.h"\n','#include "global.h"\n#include "tourmaline_totem.h"\n#include "constants/tourmaline_totems.h"\n')
open(p,'w').write(s); print('ap ok')

p='src/tourmaline_autopilot.c'
s=open(p).read()
a='''                u32 w[6] = { sFrame, (u32)gBattleMainFunc, (u32)gBattlerControllerFuncs[0], (u32)gBattlescriptCurrInstr, gBattleControllerExecFlags, gBattleCommunication[0] };
                ApLog("idle", 6, w);'''
assert a in s
s=s.replace(a,'''                u32 w[8] = { sFrame, (u32)gBattleMainFunc, (u32)gBattlerControllerFuncs[0], (u32)gBattlescriptCurrInstr, gBattleControllerExecFlags, gBattleCommunication[0],
                             Tourmaline_IsChoosingAction(), gSaveBlock2Ptr->optionsBattleText };
                ApLog("idle", 8, w);''')
a='''            CreateScriptedWildMon(SPECIES_POOCHYENA, 3, ITEM_NONE);
            BattleSetup_StartScriptedWildBattle();
            sState = AP_RAID;
#elif TOURMALINE_AUTOPILOT == 13'''
if a not in s:
    a='''            CreateScriptedWildMon(SPECIES_POOCHYENA, 3, ITEM_NONE);
            BattleSetup_StartScriptedWildBattle();
            sState = AP_RAID;'''
assert a in s
s=s.replace(a,'''#ifdef AP_BATTLE_TEXT
            gSaveBlock2Ptr->optionsBattleText = AP_BATTLE_TEXT; // the option BATTLE TEXT to test
#endif
'''+a,1)
open(p,'w').write(s); print('ok')

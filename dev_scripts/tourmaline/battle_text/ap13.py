p='src/tourmaline_autopilot.c'
s=open(p).read()
def rep(a,b,n=1):
    global s
    assert a in s, a[:60]
    s=s.replace(a,b,n)
if 'TOURMALINE_AUTOPILOT == 13' not in s:
    rep('enum { AP_BOOT, AP_WAIT_OW, AP_RAID, AP_WARP, AP_DOOR, AP_FUZZ, AP_DONE };','enum { AP_BOOT, AP_WAIT_OW, AP_RAID, AP_WARP, AP_DOOR, AP_FUZZ, AP_OPTIONS, AP_DONE };')
    rep('#if TOURMALINE_AUTOPILOT == 8 || TOURMALINE_AUTOPILOT == 10 || TOURMALINE_AUTOPILOT == 11 || TOURMALINE_AUTOPILOT == 12\n',
        '#if TOURMALINE_AUTOPILOT == 8 || TOURMALINE_AUTOPILOT == 10 || TOURMALINE_AUTOPILOT == 11 || TOURMALINE_AUTOPILOT == 12 || TOURMALINE_AUTOPILOT == 13\n',2)
    rep('''#elif TOURMALINE_AUTOPILOT == 12''','''#elif TOURMALINE_AUTOPILOT == 13
            // the option menu, then a wild battle without any button presses
            // (for the mGBA window: the keys and screenshots come from a Lua script)
            gMain.savedCallback = CB2_ReturnToField;
            gMain.state = 0;
            SetMainCallback2(CB2_InitOptionMenu);
            sState = AP_OPTIONS;
            sMark = sFrame;
#elif TOURMALINE_AUTOPILOT == 12''')
    rep('''    case AP_DOOR:''','''    case AP_OPTIONS:
        if (gMain.callback2 == CB2_Overworld && !ArePlayerFieldControlsLocked() && sFrame > sMark + 60)
        {
            v[0] = gSaveBlock2Ptr->optionsBattleText;
            ApLog("options", 1, v);
            CreateScriptedWildMon(SPECIES_POOCHYENA, 3, ITEM_NONE);
            BattleSetup_StartScriptedWildBattle();
            sState = AP_DONE;
        }
        break;
    case AP_DOOR:''')
    rep('#include "global.h"\n','#include "global.h"\n#include "option_menu.h"\n')
open(p,'w').write(s); print('ap13 ok')

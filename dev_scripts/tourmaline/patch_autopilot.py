# Tourmaline: hooks for the headless autopilot (compiled only with TOURMALINE_AUTOPILOT). Run from repo root.
def sub(path, old, new, count=1):
    s = open(path, encoding='utf-8').read()
    n = s.count(old)
    if n != count:
        raise SystemExit('%s: expected %d match(es), found %d for:\n%s' % (path, count, n, old))
    open(path, 'w', encoding='utf-8').write(s.replace(old, new))

sub('src/main.c', '''    for (;;)
    {
        ReadKeys();
''', '''    for (;;)
    {
        ReadKeys();
#ifdef TOURMALINE_AUTOPILOT
        Autopilot_Frame();
#endif
''')
sub('src/main.c', '#include "global.h"\n', '#include "global.h"\n#include "tourmaline_autopilot.h"\n')
sub('src/overworld.c', '''    NewGameInitData();
    ResetInitialPlayerAvatarState();
    PlayTimeCounter_Start();
    ScriptContext_Init();
    UnlockPlayerFieldControls();
    if (IS_FRLG)
        gFieldCallback = FieldCB_WarpExitFadeFromBlack;
    else
        gFieldCallback = ExecuteTruckSequence;
''', '''    NewGameInitData();
#ifdef TOURMALINE_AUTOPILOT
    Autopilot_NewGame();
#endif
    ResetInitialPlayerAvatarState();
    PlayTimeCounter_Start();
    ScriptContext_Init();
    UnlockPlayerFieldControls();
    if (IS_FRLG)
        gFieldCallback = FieldCB_WarpExitFadeFromBlack;
    else
        gFieldCallback = ExecuteTruckSequence;
#ifdef TOURMALINE_AUTOPILOT
    gFieldCallback = FieldCB_WarpExitFadeFromBlack;
#endif
''')
sub('src/overworld.c', '#include "global.h"\n', '#include "global.h"\n#include "tourmaline_autopilot.h"\n')
print('autopilot hooks added')

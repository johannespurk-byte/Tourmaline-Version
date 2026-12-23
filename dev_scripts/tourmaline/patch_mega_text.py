# Tourmaline: Mega Evolution no longer stops for a button press (run from repo root).
# Long battle messages are broken into lines automatically; past two lines the game waited for A
# in the middle of the Mega Evolution. The Mega texts are shorter now, and in battles text that
# still runs past the box scrolls on by itself (A or B still makes it go faster).


def sub(path, old, new, count=1):
    s = open(path, encoding='utf-8').read()
    n = s.count(old)
    if n != count:
        raise SystemExit('%s: expected %d match(es), found %d for:\n%s' % (path, count, n, old))
    open(path, 'w', encoding='utf-8').write(s.replace(old, new))


sub('src/tourmaline_battle_de.c',
    '[STRINGID_MEGAEVOEVOLVED] = COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} hat sich zu Mega-{B_BUFF1} entwickelt!"),',
    '[STRINGID_MEGAEVOEVOLVED] = COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} wurde zu Mega-{B_BUFF1}!"),')
sub('src/tourmaline_battle_de.c',
    '[STRINGID_MEGAEVOREACTING] = COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX}: {B_LAST_ITEM} reagiert auf den Mega-Ring von {B_ATK_TRAINER_NAME}!"),',
    '[STRINGID_MEGAEVOREACTING] = COMPOUND_STRING("{B_LAST_ITEM} reagiert auf den Mega-Ring!"),')
sub('src/battle_message.c',
    '''    [STRINGID_MEGAEVOREACTING]                      = COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX}'s {B_LAST_ITEM} is reacting to {B_ATK_TRAINER_NAME}'s Mega Ring!"),''',
    '''    [STRINGID_MEGAEVOREACTING]                      = COMPOUND_STRING("{B_LAST_ITEM} is reacting to the Mega Ring!"), // Tourmaline: short, fits the box''')
sub('src/battle_message.c',
    '''    [STRINGID_MEGAEVOEVOLVED]                       = COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} has Mega Evolved into Mega {B_BUFF1}!"),''',
    '''    [STRINGID_MEGAEVOEVOLVED]                       = COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX} became Mega {B_BUFF1}!"), // Tourmaline: short, fits the box''')

# battle text never waits for a button press to scroll
T = 'src/text.c'
for fn in ('bool32 TextPrinterWaitWithDownArrow(struct TextPrinter *textPrinter)\n{\n    bool32 result = FALSE;\n',
           'bool32 TextPrinterWait(struct TextPrinter *textPrinter)\n{\n    bool32 result = FALSE;\n'):
    sub(T, fn + '''    if (gTextFlags.autoScroll != 0 || AUTO_SCROLL_TEXT)
    {
        result = TextPrinterWaitAutoMode(textPrinter);

        if (AUTO_SCROLL_TEXT)
            SetResultWithButtonPress(&result);
    }''', fn + '''    // Tourmaline: in battles, text that runs past the box scrolls on by itself
    if (gTextFlags.autoScroll != 0 || AUTO_SCROLL_TEXT || gMain.inBattle)
    {
        result = TextPrinterWaitAutoMode(textPrinter);

        if (AUTO_SCROLL_TEXT || gMain.inBattle)
            SetResultWithButtonPress(&result);
    }''')
sub(T, '''bool32 TextPrinterWaitAutoMode(struct TextPrinter *textPrinter)
{
    if (textPrinter->autoScrollDelay == NUM_FRAMES_AUTO_SCROLL_DELAY)''',
'''bool32 TextPrinterWaitAutoMode(struct TextPrinter *textPrinter)
{
    // Tourmaline: battle text scrolls on a little sooner
    if (textPrinter->autoScrollDelay >= (gMain.inBattle ? 30 : NUM_FRAMES_AUTO_SCROLL_DELAY))''')
print('mega text patched')

# Tourmaline: German and English story texts (intro, Birch scene, character builder, naming screen).
# The language is picked at the start of a new game and kept in SaveBlock2 (optionsLanguage).
# Run from the repository root. Refuses to run twice.
import sys

def patch(path, pairs):
    s = open(path, encoding='utf-8').read()
    for old, new in pairs:
        if s.count(old) != 1:
            sys.exit('%s: expected one match for %r, found %d' % (path, old[:70], s.count(old)))
        s = s.replace(old, new)
    open(path, 'w', encoding='utf-8').write(s)

if 'optionsLanguage' in open('include/global.h', encoding='utf-8').read():
    sys.exit('already patched')

# ---------------------------------------------------------------- save field + helper
patch('include/global.h', [(
    '             //u16 padding1:4;\n',
    '             u16 optionsLanguage:1; // Tourmaline: TOURMALINE_LANG_DE or TOURMALINE_LANG_EN\n'
    '             //u16 padding1:3;\n')])

open('include/tourmaline_lang.h', 'w', encoding='utf-8').write('''#ifndef GUARD_TOURMALINE_LANG_H
#define GUARD_TOURMALINE_LANG_H

// Tourmaline: the story texts (intro, Birch scene, character builder, naming screen)
// come in German and English. The player picks the language at the start of a new game;
// it is kept in the save file. An empty save starts in German.
#define TOURMALINE_LANG_DE 0
#define TOURMALINE_LANG_EN 1

static inline bool32 Tourmaline_IsGerman(void)
{
    return gSaveBlock2Ptr->optionsLanguage == TOURMALINE_LANG_DE;
}

// Pick one of two file-scope strings by the chosen language.
#define TM_TEXT(en, de) (Tourmaline_IsGerman() ? (const u8 *)(de) : (const u8 *)(en))

#endif // GUARD_TOURMALINE_LANG_H
''')

# ---------------------------------------------------------------- intro
DE_INTRO = [
    ("Vor langer Zeit, in stiller Nacht,", "fiel ein Stern vom Himmel."),
    ("Sein Licht wurde zu einem Kristall", "in zwei Farben…"),
    ("…dem TURMALIN,", "dem Herzen unseres Landes."),
    ("Doch tief unter der Erde", "erwachte ein Schatten."),
    ("ENDYNALOS.", "Er gierte nach der Macht des Kristalls."),
    ("Der Himmel brannte rot.", "Der Dunkelste Tag begann."),
    ("Da erhoben sich zwei Helden", "gegen die Finsternis."),
    ("ZACIAN,", "der Held des Schwertes…"),
    ("…und ZAMAZENTA,", "der Held des Schildes!"),
    ("Doch die Finsternis war zu stark.", "Die Helden begannen zu wanken…"),
    ("…bis der TURMALIN", "ihrem Mut antwortete!"),
    ("ENDYNALOS fiel in einen", "tiefen, tiefen Schlaf."),
    ("Doch der TURMALIN zerbrach,", "seine Hälften gingen verloren."),
    ("Seither sind Zeitalter vergangen.", "Nun regt sich der Schatten erneut…"),
    ("…und eine neue Legende", "nimmt ihren Anfang."),
]
p = 'src/tourmaline_intro.c'
s = open(p, encoding='utf-8').read()
start = s.index('static const struct StoryText sStory[] =')
end = s.index('};', start)
lines = s[start:end].split('\n')
out, k = [], 0
for line in lines:
    if line.strip().startswith('{BEAT('):
        assert line.rstrip().endswith(')},'), line
        de1, de2 = DE_INTRO[k]; k += 1
        line = line.rstrip()[:-2] + ',\n     COMPOUND_STRING("%s"), COMPOUND_STRING("%s")},' % (de1, de2)
    out.append(line)
assert k == len(DE_INTRO), k
s = s[:start] + '\n'.join(out) + s[end:]
open(p, 'w', encoding='utf-8').write(s)
patch(p, [
    ('#include "global.h"\n', '#include "global.h"\n#include "tourmaline_lang.h"\n'),
    ('    const u8 *line1;\n    const u8 *line2;\n};',
     '    const u8 *line1;\n    const u8 *line2;\n    const u8 *line1De; // German\n    const u8 *line2De;\n};'),
    ('''    u32 width = sWindowTemplates[text->window].width * 8;
    u32 w;
''', '''    u32 width = sWindowTemplates[text->window].width * 8;
    const u8 *line1 = TM_TEXT(text->line1, text->line1De);
    const u8 *line2 = TM_TEXT(text->line2, text->line2De);
    u32 w;
'''),
    ('GetStringCenterAlignXOffset(FONT_NORMAL, text->line1, width), 1, sColors, TEXT_SKIP_DRAW, text->line1);',
     'GetStringCenterAlignXOffset(FONT_NORMAL, line1, width), 1, sColors, TEXT_SKIP_DRAW, line1);'),
    ('GetStringCenterAlignXOffset(FONT_NORMAL, text->line2, width), 16, sColors, TEXT_SKIP_DRAW, text->line2);',
     'GetStringCenterAlignXOffset(FONT_NORMAL, line2, width), 16, sColors, TEXT_SKIP_DRAW, line2);'),
])

# ---------------------------------------------------------------- Birch texts
open('data/text/birch_speech.inc', 'a', encoding='utf-8').write('''
@ Tourmaline: German versions (picked in main_menu.c by the chosen language)

gText_Birch_Welcome_DE::
	.string "Hallo! Entschuldige, dass du\\n"
	.string "warten musstest!\\p"
	.string "Willkommen in der Welt\\n"
	.string "der POKéMON!\\p"
	.string "Mein Name ist BIRK.\\p"
	.string "Aber alle nennen mich nur den\\n"
	.string "POKéMON-PROFESSOR.\\p"
	.string "Diese Terrasse gehört zu meinem\\n"
	.string "LABOR. Hier sehe ich gern dem\\l"
	.string "Sonnenuntergang zu.\\p"
	.string "$"

gText_Birch_MainSpeech_DE::
	.string "Dieses kleine DARTIRI ist mein\\n"
	.string "Partner. Es liebt den Abendwind.\\p"
	.string "Diese Welt ist die Heimat von\\n"
	.string "Wesen, die man POKéMON nennt.\\p"
	.string "Wir Menschen leben mit POKéMON\\n"
	.string "zusammen, mal als Spielgefährten,\\l"
	.string "mal als Arbeitskollegen.\\p"
	.string "Und manchmal tun wir uns mit\\n"
	.string "ihnen zusammen und kämpfen\\l"
	.string "gegen andere wie uns.\\p"
	.string "Doch obwohl wir uns so nahe sind,\\n"
	.string "wissen wir längst nicht alles\\l"
	.string "über POKéMON.\\p"
	.string "Siehst du den Kristall, der dort\\n"
	.string "drüben auf dem Hügel leuchtet?\\p"
	.string "Das ist der TURMALIN.\\n"
	.string "Der Legende nach fiel er vor\\l"
	.string "langer Zeit von den Sternen.\\p"
	.string "Als der Schatten ENDYNALOS\\n"
	.string "erwachte, lieh der TURMALIN den\\l"
	.string "Helden ZACIAN und ZAMAZENTA\\l"
	.string "seine Kraft.\\p"
	.string "Zusammen schickten sie ENDYNALOS\\n"
	.string "in einen tiefen, tiefen Schlaf.\\p"
	.string "Doch in letzter Zeit flackert der\\n"
	.string "Kristall nachts… als ob sich\\l"
	.string "unter der Erde etwas regt.\\p"
	.string "Um Rätsel wie dieses zu lösen,\\n"
	.string "erforsche ich die POKéMON.\\l"
	.string "Das ist meine Arbeit.\\p"
	.string "$"

gText_Birch_AndYouAre_DE::
	.string "Aber genug von mir.\\p"
	.string "Wer bist du denn?$"

gText_Birch_BoyOrGirl_DE::
	.string "Tritt ins Licht und zeig mir:\\n"
	.string "Wie siehst du aus?$"

gText_Birch_WhatsYourName_DE::
	.string "Großartig! Das steht dir gut.\\n"
	.string "Und wie heißt du?$"

gText_Birch_SoItsPlayer_DE::
	.string "Du heißt also {PLAYER}{KUN}?$"

gText_Birch_YourePlayer_DE::
	.string "Ah, alles klar!\\p"
	.string "Du bist {PLAYER}{KUN} und ziehst\\n"
	.string "in meine Heimatstadt WURZELHEIM.\\l"
	.string "Jetzt verstehe ich!\\p"
	.string "Weißt du, ich habe das Gefühl,\\n"
	.string "dass du und der TURMALIN euch\\l"
	.string "eines Tages begegnen werdet.\\p"
	.string "$"

gText_Birch_AreYouReady_DE::
	.string "Also gut, bist du bereit?\\p"
	.string "Dein ganz eigenes Abenteuer\\n"
	.string "beginnt jetzt.\\p"
	.string "Nur Mut! Stürz dich in die Welt\\n"
	.string "der POKéMON, voller Träume,\\l"
	.string "Abenteuer und Freundschaften!\\p"
	.string "Und behalte den Nachthimmel im\\n"
	.string "Auge. Wer weiß, was er bringt.\\p"
	.string "Nun, wir sehen uns später.\\n"
	.string "Besuch mich in meinem LABOR!\\p"
	.string "$"
''')

patch('include/strings.h', [(
    'extern const u8 gText_Birch_YourePlayer[];\n',
    'extern const u8 gText_Birch_YourePlayer[];\n'
    'extern const u8 gText_Birch_Welcome_DE[];\n'
    'extern const u8 gText_Birch_MainSpeech_DE[];\n'
    'extern const u8 gText_Birch_AndYouAre_DE[];\n'
    'extern const u8 gText_Birch_BoyOrGirl_DE[];\n'
    'extern const u8 gText_Birch_WhatsYourName_DE[];\n'
    'extern const u8 gText_Birch_SoItsPlayer_DE[];\n'
    'extern const u8 gText_Birch_YourePlayer_DE[];\n'
    'extern const u8 gText_Birch_AreYouReady_DE[];\n')])
if 'gText_Birch_AreYouReady[]' not in open('include/strings.h', encoding='utf-8').read():
    patch('include/strings.h', [('extern const u8 gText_Birch_AreYouReady_DE[];\n',
                                 'extern const u8 gText_Birch_AreYouReady_DE[];\nextern const u8 gText_Birch_AreYouReady[];\n')])

# ---------------------------------------------------------------- yes/no with own text
patch('src/menu.c', [(
    '''void CreateYesNoMenu(const struct WindowTemplate *window, u16 baseTileNum, u8 paletteNum, u8 initialCursorPos)
{
    struct TextPrinterTemplate printer;

    sYesNoWindowId = AddWindow(window);
    DrawStdFrameWithCustomTileAndPalette(sYesNoWindowId, TRUE, baseTileNum, paletteNum);

    printer.currentChar = gText_YesNo;''',
    '''void CreateYesNoMenu(const struct WindowTemplate *window, u16 baseTileNum, u8 paletteNum, u8 initialCursorPos)
{
    CreateYesNoMenuWithText(window, baseTileNum, paletteNum, initialCursorPos, gText_YesNo);
}

// Tourmaline: the same menu with other words for "YES\\nNO" (used for the German texts)
void CreateYesNoMenuWithText(const struct WindowTemplate *window, u16 baseTileNum, u8 paletteNum, u8 initialCursorPos, const u8 *text)
{
    struct TextPrinterTemplate printer;

    sYesNoWindowId = AddWindow(window);
    DrawStdFrameWithCustomTileAndPalette(sYesNoWindowId, TRUE, baseTileNum, paletteNum);

    printer.currentChar = text;''')])
patch('include/menu.h', [(
    'void CreateYesNoMenu(const struct WindowTemplate *window, u16 baseTileNum, u8 paletteNum, u8 initialCursorPos);\n',
    'void CreateYesNoMenu(const struct WindowTemplate *window, u16 baseTileNum, u8 paletteNum, u8 initialCursorPos);\n'
    'void CreateYesNoMenuWithText(const struct WindowTemplate *window, u16 baseTileNum, u8 paletteNum, u8 initialCursorPos, const u8 *text);\n')])

# ---------------------------------------------------------------- Birch scene: language menu + texts
mm = 'src/main_menu.c'
pairs = [
    ('#include "malloc.h"\n', '#include "malloc.h"\n#include "tourmaline_lang.h"\n'),
    ('static const u8 gText_ContinueMenuBadges[] = _("BADGES");\n',
     '''static const u8 gText_ContinueMenuBadges[] = _("BADGES");

// Tourmaline: language choice at the start of a new game, and the German texts of the scene
static const u8 sText_ChooseLanguage[] = _("Bitte wähle eine Sprache.\\nPlease choose a language.");
static const u8 sText_LanguageItems[] = _("DEUTSCH\\nENGLISH");
static const u8 sText_ThisIsAPokemon_DE[] = _("Das nennen wir ein “POKéMON”.{PAUSE 96}\\p");
static const u8 sText_YesNo_DE[] = _("JA\\nNEIN");
'''),
    ('''    gTasks[taskId].func = Task_NewGameBirchSpeech_WaitToShowBirch;
    gTasks[taskId].tPlayerSpriteId = SPRITE_NONE;''',
     '''    gTasks[taskId].func = Task_Tourmaline_WaitToShowLanguageMenu;
    gTasks[taskId].tPlayerSpriteId = SPRITE_NONE;'''),
    ('static void Task_NewGameBirchSpeech_Init(u8 taskId)\n{',
     '''// ---------------------------------------------------------------- Tourmaline: language menu

static EWRAM_DATA u8 sLanguageWindowId = 0;

static const struct WindowTemplate sLanguageWindowTemplate =
{
    .bg = 0,
    .tilemapLeft = 11,
    .tilemapTop = 6,
    .width = 8,
    .height = 4,
    .paletteNum = 15,
    .baseBlock = 0x120, // the builder window uses the same tiles later
};

static void Task_Tourmaline_LanguageMenu(u8 taskId);
static void Task_Tourmaline_LanguageMenuDone(u8 taskId);

static void Task_Tourmaline_WaitToShowLanguageMenu(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    InitWindows(sNewGameBirchSpeechTextWindows);
    LoadMainMenuWindowFrameTiles(0, 0xF3);
    LoadMessageBoxGfx(0, BIRCH_DLG_BASE_TILE_NUM, BG_PLTT_ID(15));
    DrawDialogFrameWithCustomTile(0, TRUE, BIRCH_DLG_BASE_TILE_NUM);
    PutWindowTilemap(0);
    NewGameBirchSpeech_ClearWindow(0);
    AddTextPrinterParameterized(0, FONT_NORMAL, sText_ChooseLanguage, 0, 1, 0, NULL);
    CopyWindowToVram(0, COPYWIN_FULL);

    sLanguageWindowId = AddWindow(&sLanguageWindowTemplate);
    DrawMainMenuWindowBorder(&sLanguageWindowTemplate, 0xF3);
    FillWindowPixelBuffer(sLanguageWindowId, PIXEL_FILL(1));
    PutWindowTilemap(sLanguageWindowId);
    AddTextPrinterParameterized(sLanguageWindowId, FONT_NORMAL, sText_LanguageItems, 8, 1, 0, NULL);
    InitMenuInUpperLeftCornerNormal(sLanguageWindowId, 2, gSaveBlock2Ptr->optionsLanguage);
    CopyWindowToVram(sLanguageWindowId, COPYWIN_FULL);
    gTasks[taskId].func = Task_Tourmaline_LanguageMenu;
}

static void Task_Tourmaline_LanguageMenu(u8 taskId)
{
    s8 choice = Menu_ProcessInputNoWrap();

    if (choice != 0 && choice != 1)
        return;

    gSaveBlock2Ptr->optionsLanguage = (choice == 0) ? TOURMALINE_LANG_DE : TOURMALINE_LANG_EN;
    NewGameBirchSpeech_ClearGenderWindow(sLanguageWindowId, TRUE);
    RemoveWindow(sLanguageWindowId);
    FillBgTilemapBufferRect_Palette0(0, 0, 0, 0, 32, 32);
    CopyBgTilemapBufferToVram(0);
    gTasks[taskId].func = Task_Tourmaline_LanguageMenuDone;
}

// Birch's scene keeps the windows set up here and redraws its dialogue frame
static void Task_Tourmaline_LanguageMenuDone(u8 taskId)
{
    gTasks[taskId].tTimer = 0x30;
    gTasks[taskId].func = Task_NewGameBirchSpeech_WaitToShowBirch;
}

static void Task_NewGameBirchSpeech_Init(u8 taskId)
{'''),
    ('''            InitWindows(sNewGameBirchSpeechTextWindows);
            LoadMainMenuWindowFrameTiles(0, 0xF3);
            LoadMessageBoxGfx(0, BIRCH_DLG_BASE_TILE_NUM, BG_PLTT_ID(15));''', '''            // the windows were set up by the language menu
            LoadMainMenuWindowFrameTiles(0, 0xF3);
            LoadMessageBoxGfx(0, BIRCH_DLG_BASE_TILE_NUM, BG_PLTT_ID(15));'''),
    ('StringExpandPlaceholders(gStringVar4, gText_Birch_Welcome);',
     'StringExpandPlaceholders(gStringVar4, TM_TEXT(gText_Birch_Welcome, gText_Birch_Welcome_DE));'),
    ('StringExpandPlaceholders(gStringVar4, gText_ThisIsAPokemon);',
     'StringExpandPlaceholders(gStringVar4, TM_TEXT(gText_ThisIsAPokemon, sText_ThisIsAPokemon_DE));'),
    ('StringExpandPlaceholders(gStringVar4, gText_Birch_MainSpeech);',
     'StringExpandPlaceholders(gStringVar4, TM_TEXT(gText_Birch_MainSpeech, gText_Birch_MainSpeech_DE));'),
    ('StringExpandPlaceholders(gStringVar4, gText_Birch_AndYouAre);',
     'StringExpandPlaceholders(gStringVar4, TM_TEXT(gText_Birch_AndYouAre, gText_Birch_AndYouAre_DE));'),
    ('StringExpandPlaceholders(gStringVar4, gText_Birch_BoyOrGirl);',
     'StringExpandPlaceholders(gStringVar4, TM_TEXT(gText_Birch_BoyOrGirl, gText_Birch_BoyOrGirl_DE));'),
    ('StringExpandPlaceholders(gStringVar4, gText_Birch_WhatsYourName);',
     'StringExpandPlaceholders(gStringVar4, TM_TEXT(gText_Birch_WhatsYourName, gText_Birch_WhatsYourName_DE));'),
    ('StringExpandPlaceholders(gStringVar4, gText_Birch_SoItsPlayer);',
     'StringExpandPlaceholders(gStringVar4, TM_TEXT(gText_Birch_SoItsPlayer, gText_Birch_SoItsPlayer_DE));'),
    ('StringExpandPlaceholders(gStringVar4, gText_Birch_YourePlayer);',
     'StringExpandPlaceholders(gStringVar4, TM_TEXT(gText_Birch_YourePlayer, gText_Birch_YourePlayer_DE));'),
    ('StringExpandPlaceholders(gStringVar4, gText_Birch_AreYouReady);',
     'StringExpandPlaceholders(gStringVar4, TM_TEXT(gText_Birch_AreYouReady, gText_Birch_AreYouReady_DE));'),
    ('        CreateYesNoMenuParameterized(2, 1, 0xF3, 0xDF, 2, 15);\n',
     '''        {
            struct WindowTemplate template = CreateWindowTemplate(0, 3, 2, 5, 4, 15, 0xDF);
            CreateYesNoMenuWithText(&template, 0xF3, 2, 0, TM_TEXT(gText_YesNo, sText_YesNo_DE));
        }
'''),
    ('''    [BUILDER_ROW_DONE]   = COMPOUND_STRING("DONE"),
};
''', '''    [BUILDER_ROW_DONE]   = COMPOUND_STRING("DONE"),
};

static const u8 *const sBuilderRowLabels_DE[BUILDER_ROW_COUNT] =
{
    [BUILDER_ROW_HEAD]   = COMPOUND_STRING("KOPF"),
    [BUILDER_ROW_OUTFIT] = COMPOUND_STRING("OUTFIT"),
    [BUILDER_ROW_HAIR]   = COMPOUND_STRING("HAARE"),
    [BUILDER_ROW_SKIN]   = COMPOUND_STRING("HAUT"),
    [BUILDER_ROW_HAT]    = COMPOUND_STRING("MÜTZE"),
    [BUILDER_ROW_TOP]    = COMPOUND_STRING("SHIRT"),
    [BUILDER_ROW_BOTTOM] = COMPOUND_STRING("HOSE"),
    [BUILDER_ROW_DONE]   = COMPOUND_STRING("FERTIG"),
};
'''),
    ('TEXT_SKIP_DRAW, sBuilderRowLabels[row]);',
     'TEXT_SKIP_DRAW, TM_TEXT(sBuilderRowLabels[row], sBuilderRowLabels_DE[row]));'),
]
patch(mm, pairs)

# ---------------------------------------------------------------- builder colour names
patch('src/player_custom.c', [
    ('#include "global.h"\n', '#include "global.h"\n#include "tourmaline_lang.h"\n#include "string_util.h"\n'),
    ('''const u8 *PlayerCustom_GetColorPresetName(enum PlayerCustomColorRole role, u8 preset)
{
    if (preset >= sColorRoles[role].count)
        preset = 0;
    return sColorRoles[role].presets[preset].name;
}''', '''// Tourmaline: German names of the colour presets
static const u8 *const sColorNames_DE[][2] =
{
    {COMPOUND_STRING("BLACK"),    COMPOUND_STRING("SCHWARZ")},
    {COMPOUND_STRING("BROWN"),    COMPOUND_STRING("BRAUN")},
    {COMPOUND_STRING("CHESTNUT"), COMPOUND_STRING("KASTANIE")},
    {COMPOUND_STRING("BLONDE"),   COMPOUND_STRING("BLOND")},
    {COMPOUND_STRING("RED"),      COMPOUND_STRING("ROT")},
    {COMPOUND_STRING("GINGER"),   COMPOUND_STRING("KUPFER")},
    {COMPOUND_STRING("SILVER"),   COMPOUND_STRING("SILBER")},
    {COMPOUND_STRING("BLUE"),     COMPOUND_STRING("BLAU")},
    {COMPOUND_STRING("GREEN"),    COMPOUND_STRING("GRÜN")},
    {COMPOUND_STRING("PURPLE"),   COMPOUND_STRING("LILA")},
    {COMPOUND_STRING("LIGHT"),    COMPOUND_STRING("HELL")},
    {COMPOUND_STRING("MEDIUM"),   COMPOUND_STRING("MITTEL")},
    {COMPOUND_STRING("TAN"),      COMPOUND_STRING("BRONZE")},
    {COMPOUND_STRING("DARK"),     COMPOUND_STRING("DUNKEL")},
    {COMPOUND_STRING("WHITE"),    COMPOUND_STRING("WEISS")},
    {COMPOUND_STRING("GRAY"),     COMPOUND_STRING("GRAU")},
    {COMPOUND_STRING("YELLOW"),   COMPOUND_STRING("GELB")},
    {COMPOUND_STRING("TEAL"),     COMPOUND_STRING("PETROL")},
    {COMPOUND_STRING("NAVY"),     COMPOUND_STRING("MARINE")},
};

const u8 *PlayerCustom_GetColorPresetName(enum PlayerCustomColorRole role, u8 preset)
{
    const u8 *name;
    u32 i;

    if (preset >= sColorRoles[role].count)
        preset = 0;
    name = sColorRoles[role].presets[preset].name;
    if (Tourmaline_IsGerman())
    {
        for (i = 0; i < ARRAY_COUNT(sColorNames_DE); i++)
        {
            if (StringCompare(name, sColorNames_DE[i][0]) == 0)
                return sColorNames_DE[i][1];
        }
    }
    return name;
}'''),
])

# ---------------------------------------------------------------- naming screen title
patch('src/naming_screen.c', [
    ('#include "global.h"\n', '#include "global.h"\n#include "tourmaline_lang.h"\n'),
    ('AddTextPrinterParameterized(sNamingScreen->windows[WIN_TEXT_ENTRY_BOX], FONT_NORMAL, sNamingScreen->template->title, 8, 1, 0, 0);',
     'AddTextPrinterParameterized(sNamingScreen->windows[WIN_TEXT_ENTRY_BOX], FONT_NORMAL, NamingScreen_GetTitle(), 8, 1, 0, 0);'),
    ('StringAppendN(end, sNamingScreen->template->title, 15);',
     'StringAppendN(end, NamingScreen_GetTitle(), 15);'),
])
s = open('src/naming_screen.c', encoding='utf-8').read()
anchor = s.index('static void DrawNormalTextEntryBox(void)\n{')
helper = '''// Tourmaline: the player's naming screen follows the chosen story language
static const u8 sText_PlayerNameTitle_DE[] = _("Und wie heißt du?");

static const u8 *NamingScreen_GetTitle(void)
{
    if (sNamingScreen->templateNum == NAMING_SCREEN_PLAYER && Tourmaline_IsGerman())
        return sText_PlayerNameTitle_DE;
    return sNamingScreen->template->title;
}

'''
s = s[:anchor] + helper + s[anchor:]
open('src/naming_screen.c', 'w', encoding='utf-8').write(s)
print('patched')

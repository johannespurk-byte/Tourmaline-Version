#include "ui_kit.h"
#include "event_data.h"
#include "item.h"
#include "item_icon.h"
#include "main.h"
#include "malloc.h"
#include "palette.h"
#include "pokemon_icon.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "tourmaline_quest_log.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/vars.h"

// Tourmaline: the quest book in the start menu. The first line is the main story with the next
// step, below it stand the seven side stories of CORALIA ISLE. Everything is read from the flags
// and variables of the scripts (dev_scripts/tourmaline/island/stories.py and quests.py), nothing
// of its own is saved.
//
// A new story: write its texts, a Step_... function and one line in sQuests.

#define ROW_COUNT       (1 + ARRAY_COUNT(sQuests))
#define ROW_Y       25
#define ROW_HEIGHT  13
#define TAG_REWARD  0x6B10

enum { STATE_FADE_IN, STATE_INPUT, STATE_LEAVE };
enum { QUEST_NEW, QUEST_OPEN, QUEST_DONE };

struct Step
{
    u8 state;
    const u8 *text;
};

struct Quest
{
    const u8 *names[2];             // English, German
    u16 species;                    // its face in the book
    u16 reward;
    struct Step (*step)(void);
};

struct Log
{
    MainCallback back;
    u8 state;
    u8 cursor;
    u8 icon;
    u8 reward;
};

static EWRAM_DATA struct Log *sLog = NULL;

TEXT2(sText_Title, "QUESTS", "AUFGABEN");
TEXT2(sText_Help, "{DPAD_UPDOWN} Choose   {B_BUTTON} Back", "{DPAD_UPDOWN} Wählen   {B_BUTTON} Zurück");
TEXT2(sText_Story, "Main story", "Geschichte");
TEXT2(sText_New, "New", "Neu");
TEXT2(sText_Open, "Under way", "Läuft");
TEXT2(sText_Done, "Done", "Erledigt");
TEXT2(sText_Reward, "Reward: ", "Belohnung: ");
static const u8 sText_Unknown[] = _("???");
static const u8 sText_Count[] = _("{STR_VAR_1}/{STR_VAR_2}");

#define STEP(_state, _name) return (struct Step){_state, T2(_name)}

// ---------------------------------------------------------------- the main story

TEXT2(sMain_Home, "A strange dream woke you up. Have a look around the house. MOM is waiting downstairs.", "Ein seltsamer Traum hat dich geweckt. Schau dich im Haus um. Unten wartet MAMA.");
TEXT2(sMain_Lab, "PROF. CEDAR is waiting in his LAB, the white house with the dome south of the fountain.", "PROF. ZEDER wartet in seinem LABOR, dem weißen Haus mit der Kuppel südlich vom Brunnen.");
TEXT2(sMain_Trail, "Follow the INLAND PATH north to MOSSGROVE. LINNEA and CORVIN are already there.", "Folge dem INSELPFAD nach Norden bis MOOSHAIN. LINNEA und CORVIN sind schon dort.");
TEXT2(sMain_Silvan, "The GYM is closed. Visit SILVAN in the house in the far south east of MOSSGROVE.", "Die ARENA ist zu. Besuch SILVAN im Haus ganz unten rechts in MOOSHAIN.");
TEXT2(sMain_Trial, "Gather the six ingredients of the rhyme in the BLOSSOM WOODS and call the totem at the altar.", "Sammle im BLÜTENWALD die sechs Zutaten aus dem Spruch und ruf am Altar das Totem.");
TEXT2(sMain_Back, "You have beaten the totem! Go back to MOSSGROVE.", "Du hast das Totem besiegt! Geh zurück nach MOOSHAIN.");
TEXT2(sMain_Dream, "MOSSGROVE is asleep. SERICA at the well needs a RING of old wood and a FEATHER.", "MOOSHAIN schläft. SERICA am Brunnen braucht einen RING aus altem Holz und eine FEDER.");
TEXT2(sMain_Well, "The DREAMCATCHER points to the well. Call into it!", "Der TRAUMFÄNGER zeigt auf den Brunnen. Ruf hinein!");
TEXT2(sMain_Gym, "The GYM of MOSSGROVE is open. Beat SERICA for the SILK BADGE!", "Die ARENA von MOOSHAIN ist offen. Besiege SERICA und hol dir den SEIDEN-ORDEN!");
TEXT2(sMain_Badge, "You have the SILK BADGE! LINNEA is waiting outside the GYM.", "Du hast den SEIDEN-ORDEN! Vor der ARENA wartet LINNEA.");
TEXT2(sMain_Light, "The lighthouse in the east shines in broad daylight. Meet LINNEA at its door.", "Der Leuchtturm im Osten leuchtet am hellen Tag. Triff LINNEA an seiner Tür.");
TEXT2(sMain_Tower, "Climb up the lighthouse, floor by floor. Somebody is on the roof!", "Steig den Leuchtturm hinauf, Etage für Etage. Auf dem Dach ist jemand!");
TEXT2(sMain_Cellar, "The light is off. Free OLE from the cellar of the lighthouse.", "Das Licht ist aus. Befreie OLE aus dem Keller des Leuchtturms.");
TEXT2(sMain_Chart, "TEAM LICHT asked for the old sea chart. It hangs in the LAB of PROF. CEDAR.", "TEAM LICHT hat nach der alten Seekarte gefragt. Sie hängt im LABOR von PROF. ZEDER.");
TEXT2(sMain_Thieves, "The chart is gone! CORVIN is chasing the thieves to the beach in the west.", "Die Karte ist weg! CORVIN verfolgt die Diebe zum Strand im Westen.");
TEXT2(sMain_ChartBack, "You have the chart. Bring it back to the LAB.", "Du hast die Karte. Bring sie zurück ins LABOR.");
TEXT2(sMain_Sailor, "You are sailing to ETERNIA! Tell the sailor at the end of the southern pier.", "Ihr fahrt nach ETERNIA! Sag dem Seemann am Ende vom Steg am Südstrand Bescheid.");
TEXT2(sMain_Parts, "The boat needs a sail (SERICA, GYM), an anchor (LIGHTHOUSE WAY, ask OLE) and its compass (INLAND PATH). Found: {STR_VAR_1} of 3.", "Das Boot braucht ein Segel (SERICA, ARENA), einen Anker (LEUCHTTURMWEG, frag OLE) und den Kompass (INSELPFAD). Gefunden: {STR_VAR_1} von 3.");
TEXT2(sMain_PartsBack, "You have the sail, the anchor and the compass. Back to the sailor at the pier!", "Du hast Segel, Anker und Kompass. Zurück zum Seemann am Steg!");
TEXT2(sMain_Fire, "The last evening: LINNEA is waiting at the camp fire on the southern beach.", "Der letzte Abend: LINNEA wartet am Lagerfeuer am Südstrand.");
TEXT2(sMain_Pier, "It is time to say goodbye. Everybody is waiting at the pier of the southern beach.", "Zeit für den Abschied. Alle warten am Steg am Südstrand.");
TEXT2(sMain_Boat, "The boat to PALMERA is ready. Talk to the sailor at the pier.", "Das Boot nach PALMERA liegt bereit. Sprich am Steg mit dem Matrosen.");
TEXT2(sMain_Kaia, "A white flash on PALMERA BEACH! LINNEA and CORVIN have run northeast, near the way into the village.", "Ein weißer Blitz am PALMERA-STRAND! LINNEA und CORVIN sind nach Nordosten gelaufen, nahe am Weg ins Dorf.");
TEXT2(sMain_Watch, "KAIA, the GYM LEADER of PALMERA, keeps watch at the camp fire on the beach. Join her at night.", "KAIA, die ARENALEITERIN von PALMERA, hält am Lagerfeuer am Strand Wache. Setz dich zu ihr.");
TEXT2(sMain_Tide, "The sea is dreaming badly. Talk to KAIA at the camp fire and wake it up!", "Das Meer träumt schlecht. Sprich am Lagerfeuer mit KAIA und weck es auf!");
TEXT2(sMain_Mainland, "The tide is calm again. KAIA is pumping out her GYM, and the bridge to the south is being repaired. The story goes on here soon.", "Das Meer ist wieder ruhig. KAIA pumpt ihre ARENA aus, und die Brücke im Süden wird repariert. Hier geht die Geschichte bald weiter.");

static u32 CountFlags(u32 first, u32 count);

// a boat for three, before the last evening
static const u8 *GetBoatStep(void)
{
    u32 parts = CountFlags(FLAG_BOAT_SAIL, 3);

    if (VarGet(VAR_CORALIA_BOAT) == 0)
        return T2(sMain_Sailor);
    if (parts == 3)
        return T2(sMain_PartsBack);
    ConvertIntToDecimalStringN(gStringVar1, parts, STR_CONV_MODE_LEFT_ALIGN, 1);
    StringExpandPlaceholders(gStringVar4, T2(sMain_Parts));
    return gStringVar4;
}

static const u8 *GetMainStep(void)
{
    u32 tower = VarGet(VAR_CORALIA_TOWER), dream = VarGet(VAR_CORALIA_DREAM), trial = VarGet(VAR_CORALIA_TRIAL), lab = VarGet(VAR_CORALIA_LAB);

    if (tower >= 16)
    {
        switch (VarGet(VAR_PALMERA_STORY))
        {
        case 0:
        case 1:
            return T2(sMain_Kaia);
        case 2:
            return T2(sMain_Watch);
        case 3:
            return T2(sMain_Tide);
        }
        return T2(sMain_Mainland);
    }
    if (tower == 15)
        return T2(sMain_Boat);
    if (tower == 14 && VarGet(VAR_CORALIA_NIGHT) == 0 && VarGet(VAR_CORALIA_BOAT) < 2)
        return GetBoatStep();
    if (tower == 14)
        return VarGet(VAR_CORALIA_NIGHT) >= 2 ? T2(sMain_Pier) : T2(sMain_Fire);
    if (tower == 13)
        return T2(sMain_ChartBack);
    if (tower == 12)
        return T2(sMain_Thieves);
    if (tower == 11)
        return T2(sMain_Chart);
    if (tower >= 9)
        return T2(sMain_Cellar);
    if (tower >= 3)
        return T2(sMain_Tower);
    if (tower == 2)
        return T2(sMain_Light);
    if (FlagGet(FLAG_BADGE01_GET))
        return T2(sMain_Badge);
    if (dream >= 5)
        return T2(sMain_Gym);
    if (dream == 4)
        return T2(sMain_Well);
    if (dream >= 2)
        return T2(sMain_Dream);
    if (trial >= 4)
        return T2(sMain_Back);
    if (trial >= 1)
        return T2(sMain_Trial);
    if (lab >= 4)
        return T2(sMain_Silvan);
    if (lab == 3)
        return T2(sMain_Trail);
    if (VarGet(VAR_CORALIA_STATE) >= 2 || lab != 0)
        return T2(sMain_Lab);
    return T2(sMain_Home);
}

// ---------------------------------------------------------------- the side stories

static u32 CountFlags(u32 first, u32 count)
{
    u32 i, n = 0;

    for (i = 0; i < count; i++)
        n += FlagGet(first + i);
    return n;
}

TEXT2(sLog_New, "OLE, the keeper of the lighthouse, is missing the first pages of his log book. Search the isle: driftwood, a stump, a well, a boat…", "OLE vom Leuchtturm fehlen die ersten Seiten des Logbuchs. Such auf der Insel: Treibholz, Baumstumpf, Brunnen, Boot…");
TEXT2(sLog_Open, "Pages: {STR_VAR_1} of 4. Where the sea brings its wood, where a tree stood, where it is deep and wet, and in a boat that never sails.", "Seiten: {STR_VAR_1} von 4. Wo das Meer sein Holz hinlegt, wo ein Baum stand, wo es tief und nass ist und im Boot, das nie ausläuft.");
TEXT2(sLog_Ole, "All four pages! OLE will be happy about them, as soon as he is free. He lives in the lighthouse.", "Alle vier Seiten! OLE freut sich darüber, sobald er frei ist. Er wohnt im Leuchtturm.");
TEXT2(sLog_Done, "HEDDA, the first keeper, built the tower around a splinter of the TOURMALINE. “Even a light has to dream.”", "HEDDA, die erste Wärterin, baute den Turm um einen Splitter vom TURMALIN. “Auch ein Licht muss träumen.”");

static struct Step Step_LogBook(void)
{
    u32 pages = CountFlags(FLAG_KEEPER_PAGE_1, 4);

    ConvertIntToDecimalStringN(gStringVar1, pages, STR_CONV_MODE_LEFT_ALIGN, 1);
    if (FlagGet(FLAG_RECEIVED_KEEPER_GIFT))
        STEP(QUEST_DONE, sLog_Done);
    if (pages == 4)
        STEP(QUEST_OPEN, sLog_Ole);
    if (pages != 0)
        STEP(QUEST_OPEN, sLog_Open);
    STEP(QUEST_NEW, sLog_New);
}

TEXT2(sCat_New, "A little girl in CORALIA plays with a SKITTY. Is everything all right with them?", "Ein kleines Mädchen in CORALIA spielt mit einem ENECO. Ob bei den beiden alles in Ordnung ist?");
TEXT2(sCat_Open, "SKITTY has run away to the INLAND PATH, and it is afraid of big trees. Look for it near a stump.", "ENECO ist zum INSELPFAD gelaufen, und es hat Angst vor großen Bäumen. Such es bei einem Baumstumpf.");
TEXT2(sCat_Home, "SKITTY is on its way home. Have a look at the girl in the village!", "ENECO ist auf dem Heimweg. Schau bei dem Mädchen im Dorf vorbei!");
TEXT2(sCat_Done, "SKITTY has caught its tail. Now it does not know what to do with it.", "ENECO hat seinen Schwanz erwischt. Jetzt weiß es nicht, was es damit machen soll.");

static struct Step Step_Skitty(void)
{
    if (FlagGet(FLAG_RECEIVED_SKITTY_GIFT))
        STEP(QUEST_DONE, sCat_Done);
    if (FlagGet(FLAG_SKITTY_FOUND))
        STEP(QUEST_OPEN, sCat_Home);
    if (VarGet(VAR_CORALIA_LAB) >= 3)
        STEP(QUEST_OPEN, sCat_Open);
    STEP(QUEST_NEW, sCat_New);
}

TEXT2(sRaban_New, "The old carver next to the GYM of MOSSGROVE knows more than he says. Come back with a BADGE.", "Der alte Schnitzer neben der ARENA von MOOSHAIN weiß mehr, als er sagt. Komm mit einem ORDEN wieder.");
TEXT2(sRaban_Open, "The carver would like to see your BADGE. His old birds have not flown for years…", "Der Schnitzer will deinen ORDEN sehen. Seine alten Vögel sind seit Jahren nicht geflogen…");
TEXT2(sRaban_Done, "RABAN lost two hundred and twelve times. And two hundred and twelve times, he got up again.", "RABAN hat zweihundertzwölf Mal verloren. Und zweihundertzwölf Mal ist er wieder aufgestanden.");

static struct Step Step_Raban(void)
{
    if (FlagGet(FLAG_RECEIVED_RABAN_GIFT))
        STEP(QUEST_DONE, sRaban_Done);
    if (FlagGet(FLAG_BADGE01_GET))
        STEP(QUEST_OPEN, sRaban_Open);
    STEP(QUEST_NEW, sRaban_New);
}

TEXT2(sMail_New, "The storm has blown a postman into the fountain of CORALIA. He could use some help.", "Der Sturm hat einen Postboten in den Brunnen von CORALIA geweht. Er könnte Hilfe brauchen.");
TEXT2(sMail_Open, "Delivered: {STR_VAR_1} of 4. Night flowers, the same wave for years, a restless tower, bitter medicine. TRISTAN knows more.", "Zugestellt: {STR_VAR_1} von 4. Nachtblumen, immer dieselbe Welle, ein Turm, der nie stillhält, bittere Medizin. TRISTAN weiß mehr.");
TEXT2(sMail_Back, "All letters have been delivered. TRISTAN is waiting at the fountain.", "Alle Briefe sind zugestellt. TRISTAN wartet in der Nähe vom Brunnen.");
TEXT2(sMail_Done, "Captain JONTE dived for the black star. Do not look into the water at three o'clock at night!", "Kapitän JONTE ist nach dem schwarzen Stern getaucht. Schau um drei Uhr nachts nicht ins Wasser!");

static struct Step Step_Mail(void)
{
    u32 letters = CountFlags(FLAG_QUEST_LETTER_1, 4);

    ConvertIntToDecimalStringN(gStringVar1, letters, STR_CONV_MODE_LEFT_ALIGN, 1);
    if (VarGet(VAR_QUEST_MAIL) >= 2)
        STEP(QUEST_DONE, sMail_Done);
    if (letters == 4)
        STEP(QUEST_OPEN, sMail_Back);
    if (VarGet(VAR_QUEST_MAIL) == 1)
        STEP(QUEST_OPEN, sMail_Open);
    STEP(QUEST_NEW, sMail_New);
}

TEXT2(sSand_New, "Seven SANDYGAST live on the beach in the west. A boy counts them again and again.", "Am Strand im Westen leben sieben SANKABUH. Ein Junge zählt sie immer wieder durch.");
TEXT2(sSand_South, "A WINGULL has stolen the red shovel! It flew to the beach in the south.", "Ein WINGULL hat die rote Schaufel geklaut! Es ist zum Strand im Süden geflogen.");
TEXT2(sSand_Coast, "The WINGULL has flown on to the LIGHTHOUSE WAY in the east.", "Das WINGULL ist weiter zum LEUCHTTURMWEG im Osten geflogen.");
TEXT2(sSand_Back, "You have the shovel! Bring it to the boy on the beach in the west.", "Du hast die Schaufel! Bring sie dem Jungen am Strand im Westen.");
TEXT2(sSand_Done, "The King of the Beach has knighted you.", "Der König vom Strand hat dich zum Ritter geschlagen.");

static struct Step Step_Shovel(void)
{
    switch (VarGet(VAR_QUEST_SHOVEL))
    {
    case 0:
        STEP(QUEST_NEW, sSand_New);
    case 1:
        STEP(QUEST_OPEN, sSand_South);
    case 2:
        STEP(QUEST_OPEN, sSand_Coast);
    case 3:
        STEP(QUEST_OPEN, sSand_Back);
    default:
        STEP(QUEST_DONE, sSand_Done);
    }
}

TEXT2(sHide_New, "The well of MOSSGROVE answers when you call into it, says a boy. Ask him once the village has slept well.", "Der Brunnen von MOOSHAIN antwortet, wenn man hineinruft, sagt ein Junge. Frag ihn, wenn das Dorf ausgeschlafen hat.");
TEXT2(sHide_Open, "MISDREAVUS has hidden in MOSSGROVE. Found: {STR_VAR_1} of 3. The boy at the well knows the rhymes.", "TRAUNFUGIL hat sich in MOOSHAIN versteckt. Gefunden: {STR_VAR_1} von 3. Der Junge am Brunnen kennt die Reime.");
TEXT2(sHide_Well, "Found three times! Now it is sitting in its well again.", "Dreimal gefunden! Jetzt sitzt es wieder in seinem Brunnen.");
TEXT2(sHide_Done, "Whoever says boo has to be able to take a boo.", "Wer Buh macht, muss auch ein Buh vertragen.");

static struct Step Step_Hide(void)
{
    u32 round = VarGet(VAR_QUEST_HIDE);

    ConvertIntToDecimalStringN(gStringVar1, round == 0 ? 0 : round - 1, STR_CONV_MODE_LEFT_ALIGN, 1);
    if (round >= 5)
        STEP(QUEST_DONE, sHide_Done);
    if (round == 4)
        STEP(QUEST_OPEN, sHide_Well);
    if (round != 0)
        STEP(QUEST_OPEN, sHide_Open);
    STEP(QUEST_NEW, sHide_New);
}

TEXT2(sTrace_New, "The assistant in the LAB is building something, in secret. Have a word with him.", "Der Assistent im LABOR baut heimlich an etwas. Sprich mal mit ihm.");
TEXT2(sTrace_Open, "Measured: {STR_VAR_1} of 3. The fountain of CORALIA, the stump on the INLAND PATH, just before MOSSGROVE, and the tide pool on the LIGHTHOUSE WAY.", "Gemessen: {STR_VAR_1} von 3. Brunnen von CORALIA, Baumstumpf auf dem INSELPFAD kurz vor MOOSHAIN, Gezeitenbecken am LEUCHTTURMWEG.");
TEXT2(sTrace_Lab, "The needle points to the LAB. Take a strong team with you!", "Die Nadel zeigt auf das LABOR. Nimm ein starkes Team mit!");
TEXT2(sTrace_Done, "Somebody is collecting the black crumbs. Their sign: a circle that bites its own tail.", "Jemand sammelt die schwarzen Krümel ein. Das Zeichen: ein Kreis, der sich in den Schwanz beißt.");

static struct Step Step_Traces(void)
{
    ConvertIntToDecimalStringN(gStringVar1, CountFlags(FLAG_QUEST_TRACE_1, 3), STR_CONV_MODE_LEFT_ALIGN, 1);
    switch (VarGet(VAR_QUEST_TRACES))
    {
    case 0:
        STEP(QUEST_NEW, sTrace_New);
    case 1:
        STEP(QUEST_OPEN, sTrace_Open);
    case 2:
        STEP(QUEST_OPEN, sTrace_Lab);
    default:
        STEP(QUEST_DONE, sTrace_Done);
    }
}

static const struct Quest sQuests[] =
{
    {{COMPOUND_STRING("HEDDA's log book"), COMPOUND_STRING("HEDDAS Logbuch")}, SPECIES_VOLBEAT, ITEM_SHELL_BELL, Step_LogBook},
    {{COMPOUND_STRING("SKITTY is gone"), COMPOUND_STRING("ENECO ist weg")}, SPECIES_SKITTY, ITEM_SILK_SCARF, Step_Skitty},
    {{COMPOUND_STRING("The old carver"), COMPOUND_STRING("Der alte Schnitzer")}, SPECIES_SKARMORY, ITEM_SHARP_BEAK, Step_Raban},
    {{COMPOUND_STRING("The captain's post"), COMPOUND_STRING("Post vom Kapitän")}, SPECIES_PELIPPER, ITEM_NEVER_MELT_ICE, Step_Mail},
    {{COMPOUND_STRING("King of the Beach"), COMPOUND_STRING("König vom Strand")}, SPECIES_SANDYGAST, ITEM_SOFT_SAND, Step_Shovel},
    {{COMPOUND_STRING("Hide-and-seek"), COMPOUND_STRING("Versteckspiel")}, SPECIES_MISDREAVUS, ITEM_SPELL_TAG, Step_Hide},
    {{COMPOUND_STRING("Black traces"), COMPOUND_STRING("Schwarze Spuren")}, SPECIES_SABLEYE, ITEM_SCOPE_LENS, Step_Traces},
};

TEXT2(sAll_Done, "All seven side stories are done!\nThrow a coin into the fountain of CORALIA.", "Alle sieben Nebenquests sind geschafft!\nWirf eine Münze in den Brunnen von CORALIA.");

static u32 CountDone(void)
{
    u32 i, n = 0;

    for (i = 0; i < ARRAY_COUNT(sQuests); i++)
        n += sQuests[i].step().state == QUEST_DONE;
    return n;
}

u32 Tourmaline_CountQuestsDone(u32 *count)
{
    *count = ARRAY_COUNT(sQuests);
    return CountDone();
}

// ---------------------------------------------------------------- the screen

static const u8 *GetQuestName(u32 id)
{
    return TM_TEXT(sQuests[id].names[0], sQuests[id].names[1]);
}

static const u8 sPaperText[3] = {0, UC_FREE, UC_CLEAR}; // on a coloured stamp

static void DrawList(void) // the left page
{
    u32 i, done = CountDone();
    u8 str[12];

    UiKit_Text(13, 7, FONT_NORMAL, gUiAccent, T2(sText_Title));
    UiKit_Rect(13, 21, 76, 1, UC_ACCENT);
    for (i = 0; i < ROW_COUNT; i++)
    {
        s32 y = ROW_Y + i * ROW_HEIGHT;
        struct Step step = {QUEST_OPEN, NULL};

        if (i != 0)
            step = sQuests[i - 1].step();
        if (i == sLog->cursor) // marked with a highlighter
        {
            UiKit_Rect(12, y + 2, 79, ROW_HEIGHT - 3, UC_ACCENT2);
            UiKit_Rect(10, y + 4, 83, ROW_HEIGHT - 7, UC_ACCENT2);
        }
        if (step.state == QUEST_DONE) // a tick
        {
            UiKit_Line(13, y + 7, 15, y + 9, UC_GREEN);
            UiKit_Line(13, y + 8, 15, y + 10, UC_GREEN);
            UiKit_Line(15, y + 9, 19, y + 5, UC_GREEN);
            UiKit_Line(15, y + 10, 19, y + 6, UC_GREEN);
        }
        else
        {
            UiKit_Gem(13, y + 4, 7, i == 0 ? UC_GOLD : step.state == QUEST_OPEN ? UC_ACCENT : UC_CARD, i == 0 ? UC_RED : step.state == QUEST_OPEN ? UC_DEEP : UC_GREY);
        }
        UiKit_TextFit(23, y, FONT_SMALL, i == 0 ? gUiGold : step.state == QUEST_NEW || step.state == QUEST_DONE ? gUiGrey : gUiWhite,
                      i == 0 ? T2(sText_Story) : GetQuestName(i - 1), 69);
    }
    // how far the book is filled
    UiKit_Bar(13, 137, 50, 7, done, ARRAY_COUNT(sQuests), UC_GREEN);
    ConvertIntToDecimalStringN(gStringVar1, done, STR_CONV_MODE_LEFT_ALIGN, 1);
    ConvertIntToDecimalStringN(gStringVar2, ARRAY_COUNT(sQuests), STR_CONV_MODE_LEFT_ALIGN, 1);
    StringExpandPlaceholders(str, sText_Count);
    UiKit_TextRight(90, 133, FONT_SMALL, gUiGrey, str);
}

static void FreeReward(void)
{
    if (sLog->reward == MAX_SPRITES)
        return;
    FreeSpriteTilesByTag(TAG_REWARD);
    FreeSpritePaletteByTag(TAG_REWARD);
    DestroySprite(&gSprites[sLog->reward]);
    sLog->reward = MAX_SPRITES;
}

static void DrawDetail(void) // the right page
{
    struct Step step = {QUEST_OPEN, NULL};
    u32 species = SPECIES_CALYREX;
    const u8 *name = T2(sText_Story), *state;

    if (sLog->cursor != 0)
    {
        const struct Quest *quest = &sQuests[sLog->cursor - 1];

        step = quest->step();
        species = quest->species;
        name = GetQuestName(sLog->cursor - 1);
    }
    else
    {
        step.text = CountDone() == ARRAY_COUNT(sQuests) && !FlagGet(FLAG_QUEST_ALL_DONE) ? T2(sAll_Done) : GetMainStep();
    }

    UiKit_TextFit(103, 7, FONT_NORMAL, sLog->cursor == 0 ? gUiGold : gUiWhite, name, 74);
    UiKit_Rect(103, 21, 76, 1, UC_BORDER);
    // a stamp
    state = step.state == QUEST_DONE ? T2(sText_Done) : step.state == QUEST_OPEN ? T2(sText_Open) : T2(sText_New);
    UiKit_Chip(103, 27, 62, 15, step.state == QUEST_DONE ? UC_GREEN : step.state == QUEST_OPEN ? UC_ACCENT : UC_RED);
    UiKit_Rect(106, 29, 56, 1, UC_FREE);
    UiKit_Rect(106, 39, 56, 1, UC_FREE);
    UiKit_TextCenter(134, 28, FONT_SMALL, sPaperText, state, 54);
    // a photo, held by a strip of tape
    UiKit_Rect(183, 11, 32, 36, UC_BORDER);
    UiKit_Rect(182, 10, 32, 36, UC_FREE);
    UiKit_Rect(184, 12, 28, 27, UC_ACCENT2);
    UiKit_Rect(190, 8, 16, 5, UC_CARD2);
    if (sLog->icon != MAX_SPRITES)
        FreeAndDestroyMonIconSprite(&gSprites[sLog->icon]);
    sLog->icon = CreateMonIcon(species, SpriteCB_MonIcon, 198, 21, 1, 0);

    StringExpandPlaceholders(gStringVar4, step.text);
    UiKit_TextBlock(103, 56, FONT_SMALL_NARROW, gUiWhite, gStringVar4, 124, 6, 13);

    FreeReward();
    if (sLog->cursor != 0)
    {
        u8 str[48];
        enum Item item = sQuests[sLog->cursor - 1].reward;

        StringCopy(StringCopy(str, T2(sText_Reward)), step.state == QUEST_NEW ? sText_Unknown : GetItemName(item));
        UiKit_TextFit(103, 135, FONT_SMALL_NARROW, gUiGold, str, 100);
        if (step.state != QUEST_NEW)
        {
            sLog->reward = AddItemIconSprite(TAG_REWARD, TAG_REWARD, item);
            if (sLog->reward != MAX_SPRITES)
            {
                gSprites[sLog->reward].x = 220;
                gSprites[sLog->reward].y = 141;
            }
        }
    }
}

static void Draw(void)
{
    UiKit_Clear();
    DrawList();
    DrawDetail();
}

static void CB2_Log(void)
{
    UiKit_Frame();
    switch (sLog->state)
    {
    case STATE_FADE_IN:
        if (!gPaletteFade.active)
            sLog->state = STATE_INPUT;
        break;
    case STATE_INPUT:
        if (JOY_REPEAT(DPAD_UP | DPAD_DOWN))
        {
            PlaySE(SE_DEX_PAGE);
            if (JOY_REPEAT(DPAD_UP))
                sLog->cursor = (sLog->cursor + ROW_COUNT - 1) % ROW_COUNT;
            else
                sLog->cursor = (sLog->cursor + 1) % ROW_COUNT;
            Draw();
            UiKit_Copy();
        }
        else if (JOY_NEW(B_BUTTON | START_BUTTON))
        {
            PlaySE(SE_TM_BACK);
            UiKit_FadeOut();
            sLog->state = STATE_LEAVE;
        }
        break;
    case STATE_LEAVE:
        if (!gPaletteFade.active)
        {
            MainCallback back = sLog->back;

            UiKit_Close();
            Free(sLog);
            sLog = NULL;
            SetMainCallback2(back);
        }
        break;
    }
}

static void CB2_OpenLog(void)
{
    u32 i;
    static const u16 sInk[][2] = // the canvas is paper here
    {
        {UC_WHITE, RGB(7, 4, 6)}, {UC_SHADOW, RGB(27, 24, 19)}, {UC_GREY, RGB(16, 13, 12)}, {UC_DEEP, RGB(11, 9, 9)}, {UC_CARD, RGB(28, 26, 21)},
        {UC_CARD2, RGB(25, 21, 13)}, {UC_BORDER, RGB(20, 16, 12)}, {UC_ACCENT, RGB(2, 17, 14)}, {UC_ACCENT2, RGB(19, 27, 20)}, {UC_GOLD, RGB(22, 10, 2)},
        {UC_GREEN, RGB(4, 18, 6)}, {UC_RED, RGB(25, 5, 7)}, {UC_FREE, RGB(31, 30, 26)},
    };

    UiKit_SetArt(&gUiArt_Journal);
    UiKit_Open(&gUiTheme_Mint);
    for (i = 0; i < ARRAY_COUNT(sInk); i++)
        UiKit_SetColor(sInk[i][0], sInk[i][1]);
    LoadMonIconPalettes();
    sLog->icon = MAX_SPRITES;
    sLog->reward = MAX_SPRITES;
    Draw();
    UiKit_Show();
    SetMainCallback2(CB2_Log);
}

void Tourmaline_ShowQuestLog(MainCallback back)
{
    sLog = AllocZeroed(sizeof(*sLog));
    sLog->back = back;
    SetMainCallback2(CB2_OpenLog);
}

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

// Tourmaline: the quests in the start menu. The first page tells the main story, chapter by chapter,
// every other page has the side stories of one region. L and R (or left and right) turn the pages.
// Everything is read from the flags and variables of the scripts (dev_scripts/tourmaline/island),
// nothing of its own is saved.
//
// A new story: write its texts, a Step_... function and one line in the list of its region.
// A new chapter: one line in sChapters and a case in GetChapter().

#define ROWS        8       // rows on the screen
#define ROW_Y       24
#define ROW_HEIGHT  15
#define LIST_RIGHT  102
#define BOX_X       108
#define BOX_WIDTH   128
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
    u8 page;
    u8 cursor;
    u8 top;
    u8 icon;
    u8 reward;
    u8 pulse;
};

static EWRAM_DATA struct Log *sLog = NULL;

TEXT2(sText_Help, "{DPAD_UPDOWN} Choose  {L_BUTTON} {R_BUTTON} Page  {B_BUTTON} Back", "{DPAD_UPDOWN} Wählen  {L_BUTTON} {R_BUTTON} Seite  {B_BUTTON} Zurück");
TEXT2(sText_Story, "Story", "Geschichte");
TEXT2(sText_Isle, "Isle", "Insel");
TEXT2(sText_Mountain, "Peak", "Berg");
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

TEXT2(sFrost_Eira, "Drift ice is blocking the pier! Take the tunnel in the north of the INLAND PATH up to the FROSTHORN and find EIRA in the HUT.", "Treibeis blockiert den Steg! Geh durch den Tunnel im Norden vom INSELPFAD auf das FROSTHORN und such EIRA in der HÜTTE.");
TEXT2(sFrost_Summit, "Lights on the summit! Cross the SNOWFIELD and drive TEAM LICHT away from its sun catcher.", "Lichter auf dem GIPFEL! Geh über das SCHNEEFELD und vertreibe TEAM LICHT von seinem Sonnenfänger.");
TEXT2(sFrost_Hall, "The ICE HALL on the summit is open. EIRA is waiting inside for the second totem trial.", "Die EISHALLE auf dem GIPFEL ist offen. Drinnen wartet EIRA mit der zweiten Totem-Prüfung.");
TEXT2(sFrost_Flames, "Light the four fires of the ICE HALL in the order of the rhyme. EIRA will tell it to you again.", "Entzünde die vier Feuer der EISHALLE in der Reihenfolge des Spruchs. EIRA sagt ihn dir noch einmal auf.");
TEXT2(sFrost_Totem, "All four fires are burning! Call the totem at the altar of the ICE HALL.", "Alle vier Feuer brennen! Ruf am Altar der EISHALLE das Totem.");
TEXT2(sFrost_Town, "The snow wall has melted. The way to FIRNHEIM is open, and EINAR is waiting in its GYM!", "Die Schneewand ist geschmolzen. Der Weg nach FIRNHEIM ist frei, und in der ARENA wartet EINAR!");
TEXT2(sFrost_Linnea, "You have the AURORA BADGE! LINNEA is waiting outside the GYM of FIRNHEIM.", "Du hast den NORDLICHT-ORDEN! Vor der ARENA von FIRNHEIM wartet LINNEA.");
TEXT2(sFrost_Sailor, "The storm is over. Go and see whether the ice before the pier of the southern beach is gone.", "Der Sturm ist vorbei. Schau am Steg vom Südstrand nach, ob das Treibeis weg ist.");

static u32 CountFlags(u32 first, u32 count);

// the mountain in the north, before the boat is built
static bool32 IsFrostOpen(void)
{
    return VarGet(VAR_CORALIA_TOWER) == 14 && VarGet(VAR_CORALIA_NIGHT) == 0 && VarGet(VAR_CORALIA_BOAT) == 0 && VarGet(VAR_FROST_STORY) < 9;
}

static const u8 *GetFrostStep(void)
{
    switch (VarGet(VAR_FROST_STORY))
    {
    case 0:
        return T2(sMain_Sailor);
    case 1:
        return T2(sFrost_Eira);
    case 2:
        return T2(sFrost_Summit);
    case 3:
        return T2(sFrost_Hall);
    case 4:
        return T2(sFrost_Flames);
    case 5:
        return T2(sFrost_Totem);
    case 6:
        return T2(sFrost_Town);
    case 7:
        return T2(sFrost_Linnea);
    }
    return T2(sFrost_Sailor);
}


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

static bool32 IsFountainWaiting(void);
TEXT2(sAll_Done, "All side stories of the isle are done!\nThrow a coin into the fountain of CORALIA.", "Alle Nebenquests der Insel sind geschafft!\nWirf eine Münze in den Brunnen von CORALIA.");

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
    if (IsFrostOpen())
        return GetFrostStep();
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

TEXT2(sBell_New, "The sleigh of a granny in FIRNHEIM has been silent since the storm.", "Der Schlitten einer alten Dame in FIRNHEIM ist seit dem Sturm stumm.");
TEXT2(sBell_Open, "Bells: {STR_VAR_1} of 4. One lies on the SLOPE, two on the SNOWFIELD, one on the SUMMIT.", "Glöckchen: {STR_VAR_1} von 4. Eins liegt am HANG, zwei auf dem SCHNEEFELD, eins auf dem GIPFEL.");
TEXT2(sBell_Back, "All four bells! Bring them to the granny in FIRNHEIM.", "Alle vier Glöckchen! Bring sie der alten Dame in FIRNHEIM.");
TEXT2(sBell_Done, "Kling, klang, kling, klong. The last one has always been a bit out of tune.", "Kling, klang, kling, klong. Das letzte war schon immer ein bisschen verstimmt.");
TEXT2(sRolf_New, "In FIRNHEIM stands the biggest snowman in the world. Something is missing in his face.", "In FIRNHEIM steht der größte Schneemann der Welt. In seinem Gesicht fehlt etwas.");
TEXT2(sRolf_Open, "ROLF has {STR_VAR_1} of 3. Nose: kitchen of the HUT. Eyes: coal on the SLOPE. Scarf: bathhouse of FIRNHEIM.", "ROLF hat {STR_VAR_1} von 3. Nase: Küche der HÜTTE. Augen: Kohlen am HANG. Schal: Badehaus von FIRNHEIM.");
TEXT2(sRolf_Back, "Nose, eyes, scarf: everything is there. Off to ROLF in FIRNHEIM!", "Nase, Augen, Schal: alles da. Auf zu ROLF nach FIRNHEIM!");
TEXT2(sRolf_Done, "At night, ROLF watches over the village. In the morning, he stands a bit further to the left.", "Nachts passt ROLF auf das Dorf auf. Am Morgen steht er ein Stückchen weiter links.");
TEXT2(sBall_New, "A girl in FIRNHEIM is looking out of the window all day. Is she waiting for somebody?", "Ein Mädchen in FIRNHEIM schaut den ganzen Tag aus dem Fenster. Auf wen es wohl wartet?");
TEXT2(sBall_Summit, "SPHEAL has run away! Somebody has seen a ball with flippers on the SUMMIT.", "SEEMOPS ist weggelaufen! Auf dem GIPFEL hat jemand eine Kugel mit Flossen gesehen.");
TEXT2(sBall_Field, "SPHEAL has rolled down the stairs, all the way to the SNOWFIELD.", "SEEMOPS ist die Treppe hinuntergerollt, bis aufs SCHNEEFELD.");
TEXT2(sBall_Slope, "SPHEAL has rolled on to the SLOPE. It thinks this is a game.", "SEEMOPS ist weiter bis zum HANG gerollt. Es hält das Ganze für ein Spiel.");
TEXT2(sBall_Back, "You have caught SPHEAL! The girl in FIRNHEIM will be happy.", "Du hast SEEMOPS gefangen! Das Mädchen in FIRNHEIM wird sich freuen.");
TEXT2(sBall_Done, "SPHEAL sleeps in the bathtub now. The bathtub is no longer free.", "SEEMOPS schläft jetzt in der Badewanne. Die Badewanne ist nicht mehr frei.");
TEXT2(sFlag_New, "JOST of the mountain rescue sits in the HUT over a pile of red cloth.", "JOST von der Bergwacht sitzt in der HÜTTE vor einem Haufen rotem Stoff.");
TEXT2(sFlag_Open, "Flags tied: {STR_VAR_1} of 3. Two poles are on the SNOWFIELD, one is on the SUMMIT.", "Fahnen angebunden: {STR_VAR_1} von 3. Zwei Stangen stehen auf dem SCHNEEFELD, eine auf dem GIPFEL.");
TEXT2(sFlag_Back, "All poles have their flag again. Tell JOST in the HUT!", "Alle Stangen haben wieder eine Fahne. Sag JOST in der HÜTTE Bescheid!");
TEXT2(sFlag_Done, "Somebody will find the way home because of you. We only do not know who yet.", "Irgendwer findet deinetwegen nach Hause. Wir wissen nur noch nicht, wer.");
TEXT2(sSoup_New, "It smells like soup in the HUT. Much more soup than three people can eat.", "In der HÜTTE riecht es nach Suppe. Nach viel mehr Suppe, als drei Leute essen können.");
TEXT2(sSoup_Open, "Bowls: {STR_VAR_1} of 3. For a runner on the SLOPE, a fisherman on the frozen lake and somebody cold on the SUMMIT.", "Schüsseln: {STR_VAR_1} von 3. Für einen Läufer am HANG, einen Angler auf dem See und jemanden, der auf dem GIPFEL friert.");
TEXT2(sSoup_Back, "All bowls are empty. Bring them back to the kitchen of the HUT.", "Alle Schüsseln sind leer. Bring sie zurück in die Küche der HÜTTE.");
TEXT2(sSoup_Done, "The secret of the soup: a pinch more than one dares.", "Das Geheimnis der Suppe: eine Prise mehr, als man sich traut.");
TEXT2(sGiant_New, "A fisherman on the frozen lake of the SNOWFIELD has lost his sandwich to something very big.", "Ein Angler auf dem See im SCHNEEFELD hat sein Butterbrot an etwas sehr Großes verloren.");
TEXT2(sGiant_Open, "Something is humming under the ice. Hold the line for the fisherman!", "Unter dem Eis brummt etwas. Halte für den Angler die Schnur!");
TEXT2(sGiant_Done, "It was a CETITAN. Since then, it gets a sandwich of its own.", "Es war ein KOLOWAL. Seitdem bekommt es ein eigenes Butterbrot.");
TEXT2(sNorth_New, "An astronomer has set up a telescope on the SUMMIT.", "Auf dem GIPFEL hat jemand ein Fernrohr aufgebaut.");
TEXT2(sNorth_Open, "The northern lights only show themselves in the dark. Visit the astronomer in the evening or at night.", "Das Nordlicht zeigt sich nur im Dunkeln. Komm am Abend oder in der Nacht wieder auf den GIPFEL.");
TEXT2(sNorth_Done, "Dreams of sleeping POKéMON or particles from the sun? The first version is prettier.", "Träume von schlafenden POKéMON oder Teilchen von der Sonne? Die erste Erklärung ist schöner.");
TEXT2(sLady_New, "An old hunter in FIRNHEIM does not go into the forest any more. Ask him why.", "Ein alter Jäger in FIRNHEIM geht nicht mehr in den Wald. Frag ihn, warum.");
TEXT2(sLady_Open, "A lady in white hums between the trees of the SLOPE. Find out who she is!", "Zwischen den Bäumen am HANG summt eine Frau in Weiß. Finde heraus, wer sie ist!");
TEXT2(sLady_Back, "It was a FROSLASS. The old hunter in FIRNHEIM should know about it.", "Es war ein FROSDEDJE. Das sollte der alte Jäger in FIRNHEIM wissen.");
TEXT2(sLady_Done, "She only wanted to sing. Nobody had ever listened to the end.", "Sie wollte nur singen. Bis zum Ende hatte ihr nie jemand zugehört.");
TEXT2(sBath_New, "BERTHOLD, the bath master of FIRNHEIM, only battles against people with the AURORA BADGE.", "BERTHOLD, der Bademeister von FIRNHEIM, kämpft nur gegen Leute mit dem NORDLICHT-ORDEN.");
TEXT2(sBath_Open, "You have the AURORA BADGE. BERTHOLD is waiting at the edge of the pool, and it will get hot!", "Du hast den NORDLICHT-ORDEN. BERTHOLD wartet am Beckenrand, und es wird heiß!");
TEXT2(sBath_Done, "Free bathing, for life. The vest smells a bit of soup.", "Freies Baden, ein Leben lang. Die Weste riecht ein bisschen nach Suppe.");

// nine small stories with the same frame: nobody has asked yet, asked, everything found, thanked
static struct Step FrostStep(u32 n, const u8 *isNew, const u8 *isOpen, const u8 *isReady, const u8 *isDone, bool32 ready)
{
    if (FlagGet(FLAG_FROST_Q1_DONE + 2 * (n - 1)))
        return (struct Step){QUEST_DONE, isDone};
    if (!FlagGet(FLAG_FROST_Q1_OPEN + 2 * (n - 1)))
        return (struct Step){QUEST_NEW, isNew};
    return (struct Step){QUEST_OPEN, ready ? isReady : isOpen};
}

static u32 CountForText(u32 first, u32 count)
{
    u32 n = CountFlags(first, count);

    ConvertIntToDecimalStringN(gStringVar1, n, STR_CONV_MODE_LEFT_ALIGN, 1);
    return n;
}

static struct Step Step_Bells(void)
{
    return FrostStep(1, T2(sBell_New), T2(sBell_Open), T2(sBell_Back), T2(sBell_Done), CountForText(FLAG_FROST_BELL_1, 4) == 4);
}

static struct Step Step_Snowman(void)
{
    return FrostStep(2, T2(sRolf_New), T2(sRolf_Open), T2(sRolf_Back), T2(sRolf_Done), CountForText(FLAG_FROST_SNOWMAN_1, 3) == 3);
}

static struct Step Step_Spheal(void)
{
    u32 place = VarGet(VAR_FROST_SPHEAL);

    return FrostStep(3, T2(sBall_New), place == 3 ? T2(sBall_Slope) : place == 2 ? T2(sBall_Field) : T2(sBall_Summit), T2(sBall_Back), T2(sBall_Done), place == 4);
}

static struct Step Step_Flags(void)
{
    return FrostStep(4, T2(sFlag_New), T2(sFlag_Open), T2(sFlag_Back), T2(sFlag_Done), CountForText(FLAG_FROST_POLE_1, 3) == 3);
}

static struct Step Step_Soup(void)
{
    return FrostStep(5, T2(sSoup_New), T2(sSoup_Open), T2(sSoup_Back), T2(sSoup_Done), CountForText(FLAG_FROST_SOUP_1, 3) == 3);
}

static struct Step Step_Giant(void)
{
    return FrostStep(6, T2(sGiant_New), T2(sGiant_Open), T2(sGiant_Open), T2(sGiant_Done), FALSE);
}

static struct Step Step_NorthernLights(void)
{
    return FrostStep(7, T2(sNorth_New), T2(sNorth_Open), T2(sNorth_Open), T2(sNorth_Done), FALSE);
}

static struct Step Step_WhiteLady(void)
{
    return FrostStep(8, T2(sLady_New), T2(sLady_Open), T2(sLady_Back), T2(sLady_Done), FlagGet(FLAG_FROST_GIFT_6));
}

static struct Step Step_BathMaster(void)
{
    if (FlagGet(FLAG_BADGE02_GET) && !FlagGet(FLAG_FROST_Q9_DONE))
        STEP(QUEST_OPEN, sBath_Open);
    return FrostStep(9, T2(sBath_New), T2(sBath_Open), T2(sBath_Open), T2(sBath_Done), FALSE);
}

static const struct Quest sQuestsIsle[] =
{
    {{COMPOUND_STRING("HEDDA's log book"), COMPOUND_STRING("HEDDAS Logbuch")}, SPECIES_VOLBEAT, ITEM_SHELL_BELL, Step_LogBook},
    {{COMPOUND_STRING("SKITTY is gone"), COMPOUND_STRING("ENECO ist weg")}, SPECIES_SKITTY, ITEM_SILK_SCARF, Step_Skitty},
    {{COMPOUND_STRING("The old carver"), COMPOUND_STRING("Der alte Schnitzer")}, SPECIES_SKARMORY, ITEM_SHARP_BEAK, Step_Raban},
    {{COMPOUND_STRING("The captain's post"), COMPOUND_STRING("Post vom Kapitän")}, SPECIES_PELIPPER, ITEM_NEVER_MELT_ICE, Step_Mail},
    {{COMPOUND_STRING("King of the Beach"), COMPOUND_STRING("König vom Strand")}, SPECIES_SANDYGAST, ITEM_SOFT_SAND, Step_Shovel},
    {{COMPOUND_STRING("Hide-and-seek"), COMPOUND_STRING("Versteckspiel")}, SPECIES_MISDREAVUS, ITEM_SPELL_TAG, Step_Hide},
    {{COMPOUND_STRING("Black traces"), COMPOUND_STRING("Schwarze Spuren")}, SPECIES_SABLEYE, ITEM_SCOPE_LENS, Step_Traces},
};

static const struct Quest sQuestsMountain[] =
{
    {{COMPOUND_STRING("Four bells"), COMPOUND_STRING("Vier Glöckchen")}, SPECIES_CHIMECHO, ITEM_RAZOR_CLAW, Step_Bells},
    {{COMPOUND_STRING("A face for ROLF"), COMPOUND_STRING("Ein Gesicht für ROLF")}, SPECIES_SNOVER, ITEM_ICE_STONE, Step_Snowman},
    {{COMPOUND_STRING("The runaway ball"), COMPOUND_STRING("Die Ausreißerkugel")}, SPECIES_SPHEAL_ETERNIA, ITEM_QUICK_CLAW, Step_Spheal},
    {{COMPOUND_STRING("Red flags"), COMPOUND_STRING("Rote Fahnen")}, SPECIES_MACHOP, ITEM_FOCUS_BAND, Step_Flags},
    {{COMPOUND_STRING("Soup for everybody"), COMPOUND_STRING("Suppe für alle")}, SPECIES_SWINUB, ITEM_DAMP_ROCK, Step_Soup},
    {{COMPOUND_STRING("Under the ice"), COMPOUND_STRING("Unter dem Eis")}, SPECIES_CETITAN, ITEM_MYSTIC_WATER, Step_Giant},
    {{COMPOUND_STRING("Northern lights"), COMPOUND_STRING("Nordlicht")}, SPECIES_CRYOGONAL, ITEM_SHINY_STONE, Step_NorthernLights},
    {{COMPOUND_STRING("The lady in white"), COMPOUND_STRING("Die Frau in Weiß")}, SPECIES_FROSLASS, ITEM_DUSK_STONE, Step_WhiteLady},
    {{COMPOUND_STRING("The warm foot"), COMPOUND_STRING("Der warme Fuß")}, SPECIES_CAMERUPT, ITEM_ASSAULT_VEST, Step_BathMaster},
};

// the pages after the story
struct QuestRegion
{
    const u8 *names[2];
    const struct Quest *quests;
    u32 count;
};

static const struct QuestRegion sRegions[] =
{
    {{sText_Isle_EN, sText_Isle_DE}, sQuestsIsle, ARRAY_COUNT(sQuestsIsle)},
    {{sText_Mountain_EN, sText_Mountain_DE}, sQuestsMountain, ARRAY_COUNT(sQuestsMountain)},
};

#define PAGES (1 + ARRAY_COUNT(sRegions))

static u32 CountDone(u32 region)
{
    u32 i, n = 0;

    for (i = 0; i < sRegions[region].count; i++)
        n += sRegions[region].quests[i].step().state == QUEST_DONE;
    return n;
}

static bool32 IsFountainWaiting(void)
{
    return CountDone(0) == ARRAY_COUNT(sQuestsIsle) && !FlagGet(FLAG_QUEST_ALL_DONE);
}

u32 Tourmaline_CountQuestsDone(u32 *count)
{
    u32 i, n = 0;

    *count = 0;
    for (i = 0; i < ARRAY_COUNT(sRegions); i++)
    {
        n += CountDone(i);
        *count += sRegions[i].count;
    }
    return n;
}

// ---------------------------------------------------------------- the chapters of the story

struct Chapter
{
    const u8 *names[2];
    const u8 *ends[2];      // what has happened
    u16 species;
};

enum
{
    CHAPTER_HOME,
    CHAPTER_TRIAL,
    CHAPTER_DREAM,
    CHAPTER_TOWER,
    CHAPTER_CHART,
    CHAPTER_FROST,
    CHAPTER_BOAT,
    CHAPTER_PALMERA,
    CHAPTER_COUNT
};

#define CHAPTER(_en, _de, _endEn, _endDe, _species) \
    {{COMPOUND_STRING(_en), COMPOUND_STRING(_de)}, {COMPOUND_STRING(_endEn), COMPOUND_STRING(_endDe)}, _species}

static const struct Chapter sChapters[CHAPTER_COUNT] =
{
    [CHAPTER_HOME] = CHAPTER("The dream", "Der Traum",
        "A dream of a black crystal woke you up. PROF. CEDAR gave you your first partner, and with LINNEA and CORVIN you left for MOSSGROVE.",
        "Ein Traum von einem schwarzen Kristall hat dich geweckt. PROF. ZEDER gab dir deinen ersten Partner, und mit LINNEA und CORVIN ging es nach MOOSHAIN.", SPECIES_MUNNA),
    [CHAPTER_TRIAL] = CHAPTER("The first totem", "Das erste Totem",
        "Six ingredients, one rhyme, one altar: in the BLOSSOM WOODS you passed the first trial of the isle.",
        "Sechs Zutaten, ein Spruch, ein Altar: Im BLÜTENWALD hast du die erste Prüfung der Insel bestanden.", SPECIES_COMFEY),
    [CHAPTER_DREAM] = CHAPTER("The long sleep", "Der lange Schlaf",
        "MOSSGROVE would not wake up. With SERICA you went into the nightmare in the well, and then you won the SILK BADGE.",
        "MOOSHAIN wollte nicht mehr aufwachen. Mit SERICA bist du in den Albtraum im Brunnen gestiegen, und danach hast du den SEIDEN-ORDEN gewonnen.", SPECIES_DARKRAI),
    [CHAPTER_TOWER] = CHAPTER("Light at noon", "Licht am Mittag",
        "TEAM LICHT had taken the lighthouse. You drove them from the roof, and OLE out of the cellar is free again.",
        "TEAM LICHT hatte den Leuchtturm besetzt. Du hast sie vom Dach verjagt und OLE aus dem Keller befreit.", SPECIES_STARMIE),
    [CHAPTER_CHART] = CHAPTER("The old chart", "Die alte Karte",
        "The thieves did not get far. The sea chart hangs in the LAB again, and now you know what it shows.",
        "Weit sind die Diebe nicht gekommen. Die Seekarte hängt wieder im LABOR, und jetzt weißt du, was sie zeigt.", SPECIES_MURKROW),
    [CHAPTER_FROST] = CHAPTER("Winter in the north", "Winter im Norden",
        "TEAM LICHT wanted to melt the FROSTHORN. You stopped them, passed the second trial and won the AURORA BADGE in FIRNHEIM.",
        "TEAM LICHT wollte das FROSTHORN auftauen. Du hast sie aufgehalten, die zweite Prüfung bestanden und in FIRNHEIM den NORDLICHT-ORDEN gewonnen.", SPECIES_GLALIE),
    [CHAPTER_BOAT] = CHAPTER("A boat for three", "Ein Boot für drei",
        "A sail, an anchor, a compass and one last evening at the fire. Then you put out to sea.",
        "Ein Segel, ein Anker, ein Kompass und ein letzter Abend am Feuer. Dann seid ihr losgefahren.", SPECIES_WINGULL),
    [CHAPTER_PALMERA] = CHAPTER("PALMERA", "PALMERA", "", "", SPECIES_LUVDISC),
};

static u32 GetChapter(void)
{
    u32 tower = VarGet(VAR_CORALIA_TOWER);

    if (tower >= 16)
        return CHAPTER_PALMERA;
    if (tower >= 14)
        return IsFrostOpen() ? CHAPTER_FROST : CHAPTER_BOAT;
    if (tower >= 11)
        return CHAPTER_CHART;
    if (tower >= 2 || FlagGet(FLAG_BADGE01_GET))
        return CHAPTER_TOWER;
    if (VarGet(VAR_CORALIA_DREAM) >= 2)
        return CHAPTER_DREAM;
    if (VarGet(VAR_CORALIA_LAB) >= 4)
        return CHAPTER_TRIAL;
    return CHAPTER_HOME;
}

// ---------------------------------------------------------------- the screen

static const u8 sChipText[3] = {0, UC_DEEP, UC_CLEAR};

static u32 CountRows(void)
{
    return sLog->page == 0 ? min(CHAPTER_COUNT, GetChapter() + 2) : sRegions[sLog->page - 1].count;
}

// What a row shows; its text stands in gStringVar4
static u32 GetRow(u32 row, const u8 **name, u32 *species, enum Item *reward)
{
    *reward = ITEM_NONE;
    if (sLog->page == 0)
    {
        const struct Chapter *chapter = &sChapters[row];
        u32 now = GetChapter();

        *name = row > now ? sText_Unknown : TM_TEXT(chapter->names[0], chapter->names[1]);
        *species = row > now ? SPECIES_UNOWN : chapter->species;
        if (row < now)
            StringExpandPlaceholders(gStringVar4, TM_TEXT(chapter->ends[0], chapter->ends[1]));
        else
            StringExpandPlaceholders(gStringVar4, row > now ? sText_Unknown : IsFountainWaiting() ? T2(sAll_Done) : GetMainStep());
        return row < now ? QUEST_DONE : row == now ? QUEST_OPEN : QUEST_NEW;
    }
    else
    {
        const struct Quest *quest = &sRegions[sLog->page - 1].quests[row];
        struct Step step = quest->step();

        *name = TM_TEXT(quest->names[0], quest->names[1]);
        *species = quest->species;
        *reward = quest->reward;
        StringExpandPlaceholders(gStringVar4, step.text);
        return step.state;
    }
}

static void DrawTabs(void)
{
    u32 i, x = 4;

    UiKit_Rect(0, 0, 240, 19, UC_DEEP);
    UiKit_Rect(0, 19, 240, 1, UC_ACCENT2);
    for (i = 0; i < PAGES; i++)
    {
        const u8 *name = i == 0 ? T2(sText_Story) : TM_TEXT(sRegions[i - 1].names[0], sRegions[i - 1].names[1]);
        u32 width = GetStringWidth(FONT_NORMAL, name, 0) + 16;

        if (i == sLog->page)
            UiKit_Slant(x, 2, width, 16, UC_ACCENT, UC_WHITE);
        UiKit_TextCenter(x + width / 2, 2, FONT_NORMAL, i == sLog->page ? sChipText : gUiGrey, name, width);
        x += width + 2;
    }
    if (sLog->page != 0) // how much of the region is done
    {
        u8 str[12];
        u32 done = CountDone(sLog->page - 1), count = sRegions[sLog->page - 1].count;

        ConvertIntToDecimalStringN(gStringVar1, done, STR_CONV_MODE_LEFT_ALIGN, 2);
        ConvertIntToDecimalStringN(gStringVar2, count, STR_CONV_MODE_LEFT_ALIGN, 2);
        StringExpandPlaceholders(str, sText_Count);
        UiKit_TextRight(234, 3, FONT_SMALL, done == count ? gUiGold : gUiWhite, str);
        UiKit_Rect(171, 6, 38, 8, UC_BORDER);
        UiKit_Bar(172, 7, 36, 6, done, count, UC_GREEN);
    }
}

static void DrawMark(s32 x, s32 y, u32 state, bool32 chosen)
{
    if (state == QUEST_DONE) // a tick
    {
        u32 color = chosen ? UC_DEEP : UC_GREEN;

        UiKit_Line(x, y + 4, x + 2, y + 6, color);
        UiKit_Line(x, y + 5, x + 2, y + 7, color);
        UiKit_Line(x + 2, y + 6, x + 6, y + 2, color);
        UiKit_Line(x + 2, y + 7, x + 6, y + 3, color);
    }
    else
    {
        UiKit_Gem(x, y + 1, 7, state == QUEST_OPEN ? UC_GOLD : UC_CARD, chosen ? UC_DEEP : state == QUEST_OPEN ? UC_WHITE : UC_GREY);
    }
}

static void DrawList(void)
{
    u32 i, rows = CountRows();

    for (i = 0; i < ROWS && sLog->top + i < rows; i++)
    {
        u32 row = sLog->top + i, species, state;
        s32 y = ROW_Y + i * ROW_HEIGHT;
        bool32 chosen = row == sLog->cursor;
        const u8 *name;
        enum Item reward;

        state = GetRow(row, &name, &species, &reward);
        UiKit_Slant(3, y, LIST_RIGHT - 3, ROW_HEIGHT - 1, chosen ? UC_ACCENT : UC_CARD, chosen ? UC_FREE : UC_BORDER);
        if (sLog->page == 0 && row + 1 < rows && i + 1 < ROWS) // the chapters hang together
            UiKit_Rect(14, y + ROW_HEIGHT - 2, 2, 3, state == QUEST_DONE ? UC_GREEN : UC_BORDER);
        DrawMark(11, y + 2, state, chosen);
        UiKit_TextFit(22, y, FONT_SMALL, chosen ? sChipText : state == QUEST_OPEN ? gUiWhite : gUiGrey, name, LIST_RIGHT - 30);
    }
    if (rows > ROWS)
    {
        UiKit_Rect(104, ROW_Y, 2, ROWS * ROW_HEIGHT - 1, UC_DEEP);
        UiKit_Rect(104, ROW_Y + sLog->top * (ROWS * ROW_HEIGHT - 31) / (rows - ROWS), 2, 30, UC_ACCENT);
    }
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

static void DrawDetail(void)
{
    u32 species, state;
    enum Item reward;
    const u8 *name, *stamp;

    state = GetRow(sLog->cursor, &name, &species, &reward);
    UiKit_Card(BOX_X, ROW_Y, BOX_WIDTH, 120, UC_CARD, UC_ACCENT2);
    // the head: a face in a gem, the name and the stamp
    UiKit_Rect(BOX_X + 2, ROW_Y + 2, BOX_WIDTH - 4, 33, UC_CARD2);
    UiKit_Gem(BOX_X + 4, ROW_Y + 2, 33, UC_DEEP, state == QUEST_DONE ? UC_GREEN : state == QUEST_OPEN ? UC_ACCENT : UC_BORDER);
    UiKit_TextFit(BOX_X + 42, ROW_Y + 3, FONT_NORMAL, sLog->page == 0 ? gUiGold : gUiWhite, name, BOX_WIDTH - 46);
    stamp = state == QUEST_DONE ? T2(sText_Done) : state == QUEST_OPEN ? T2(sText_Open) : T2(sText_New);
    UiKit_Chip(BOX_X + 42, ROW_Y + 20, 46, 12, state == QUEST_DONE ? UC_GREEN : state == QUEST_OPEN ? UC_GOLD : UC_GREY);
    UiKit_TextCenter(BOX_X + 65, ROW_Y + 19, FONT_SMALL, sChipText, stamp, 42);
    UiKit_Rect(BOX_X + 2, ROW_Y + 35, BOX_WIDTH - 4, 1, UC_ACCENT2);
    if (sLog->icon != MAX_SPRITES)
        FreeAndDestroyMonIconSprite(&gSprites[sLog->icon]);
    sLog->icon = CreateMonIcon(species, SpriteCB_MonIcon, BOX_X + 20, ROW_Y + 14, 1, 0);

    UiKit_TextBlock(BOX_X + 6, ROW_Y + 37, FONT_SMALL_NARROW, gUiWhite, gStringVar4, BOX_WIDTH - 12, reward == ITEM_NONE ? 7 : 5, reward == ITEM_NONE ? 11 : 12);

    FreeReward();
    if (reward != ITEM_NONE)
    {
        u8 str[64];

        UiKit_Rect(BOX_X + 2, ROW_Y + 99, BOX_WIDTH - 4, 19, UC_DEEP);
        StringCopy(StringCopy(str, T2(sText_Reward)), state == QUEST_NEW ? sText_Unknown : GetItemName(reward));
        UiKit_TextFit(BOX_X + 6, ROW_Y + 101, FONT_SMALL_NARROW, gUiGold, str, BOX_WIDTH - 36);
        if (state != QUEST_NEW)
        {
            sLog->reward = AddItemIconSprite(TAG_REWARD, TAG_REWARD, reward);
            if (sLog->reward != MAX_SPRITES)
            {
                gSprites[sLog->reward].x = BOX_X + BOX_WIDTH - 12;
                gSprites[sLog->reward].y = ROW_Y + 111;
            }
        }
    }
}

static void Draw(void)
{
    UiKit_Clear();
    DrawTabs();
    DrawList();
    DrawDetail();
    UiKit_Footer(T2(sText_Help));
}

static void SetCursor(u32 row)
{
    u32 rows = CountRows();

    sLog->cursor = row;
    if (rows <= ROWS)
        sLog->top = 0;
    else
        sLog->top = min(rows - ROWS, row < 3 ? 0 : row - 3);
}

static void OpenPage(u32 page)
{
    sLog->page = page;
    SetCursor(page == 0 ? GetChapter() : 0);
}

static void HandleInput(void)
{
    u32 rows = CountRows();

    if (JOY_REPEAT(DPAD_UP))
        SetCursor((sLog->cursor + rows - 1) % rows);
    else if (JOY_REPEAT(DPAD_DOWN))
        SetCursor((sLog->cursor + 1) % rows);
    else if (JOY_NEW(DPAD_LEFT | L_BUTTON))
        OpenPage((sLog->page + PAGES - 1) % PAGES);
    else if (JOY_NEW(DPAD_RIGHT | R_BUTTON))
        OpenPage((sLog->page + 1) % PAGES);
    else
        return;
    PlaySE(JOY_NEW(DPAD_LEFT | DPAD_RIGHT | L_BUTTON | R_BUTTON) ? SE_DEX_PAGE : SE_SELECT);
    Draw();
    UiKit_Copy();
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
        if (++sLog->pulse % 4 == 0) // the frame of the chosen row breathes
            UiKit_SetColor(UC_FREE, UiKit_Mix(RGB_WHITE, RGB(6, 30, 20), sLog->pulse % 64 < 32 ? sLog->pulse % 32 : 32 - sLog->pulse % 32));
        if (JOY_NEW(B_BUTTON | START_BUTTON))
        {
            PlaySE(SE_TM_BACK);
            UiKit_FadeOut();
            sLog->state = STATE_LEAVE;
        }
        else
        {
            HandleInput();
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
    UiKit_SetArt(&gUiArt_Journal);
    UiKit_Open(&gUiTheme_Mint);
    UiKit_SetColor(UC_FREE, RGB_WHITE);
    LoadMonIconPalettes();
    sLog->icon = MAX_SPRITES;
    sLog->reward = MAX_SPRITES;
    OpenPage(0);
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

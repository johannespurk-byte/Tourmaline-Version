// Tourmaline: every message of the raid and totem battles: { English, German }.
// {B_OPPONENT_MON1_NAME} = the boss, {B_LAST_ITEM} = its item, {B_BUFF1} = whatever fits: the
// player's Pokémon, a type, an ability, a partner.

#define TX(_en, _de) { COMPOUND_STRING(_en), COMPOUND_STRING(_de) }

static const u8 *const sTexts[KIND_COUNT][BT_COUNT][2] =
{
    [KIND_RAID] =
    {
        [BT_INTRO]         = TX("The raid boss {B_OPPONENT_MON1_NAME}\nchallenges you!\p", "Der Raid-Boss {B_OPPONENT_MON1_NAME}\nstellt sich dir entgegen!\p"),
        [BT_AURA]          = TX("Raid energy surges\naround {B_OPPONENT_MON1_NAME}!", "Raid-Energie strömt\num {B_OPPONENT_MON1_NAME}!"),
        [BT_OPENING]       = TX("{B_OPPONENT_MON1_NAME} gives off\na menacing aura!", "Von {B_OPPONENT_MON1_NAME} geht eine\nbedrohliche Aura aus!"),
        [BT_STAGE]         = TX("{B_OPPONENT_MON1_NAME} refuses to fall!\nIts power is rising!", "{B_OPPONENT_MON1_NAME} will nicht fallen!\nSeine Kraft steigt!"),
        [BT_PULSE]         = TX("A wave of raid energy\nrolls across the arena!", "Eine Welle aus Raid-Energie\nrollt durch die Arena!"),
        [BT_PROTECT]       = TX("Raid energy protects\n{B_OPPONENT_MON1_NAME}!", "Raid-Energie schützt\n{B_OPPONENT_MON1_NAME}!"),
        [BT_SPECIES]       = TX("{B_BUFF1} transforms\ninto {B_BUFF2}!", "{B_BUFF1} verwandelt sich\nin {B_BUFF2}!"),
        [BT_ITEM]          = TX("{B_OPPONENT_MON1_NAME} now holds\n{B_LAST_ITEM}!", "{B_OPPONENT_MON1_NAME} trägt jetzt\n{B_LAST_ITEM}!"),
        [BT_MEGA]          = TX("{B_OPPONENT_MON1_NAME} is wrapped\nin a blinding light!", "{B_OPPONENT_MON1_NAME} wird von einem\ngrellen Licht umhüllt!"),
        [BT_MEGA_DONE]     = TX("{B_OPPONENT_MON1_NAME} has Mega Evolved!\nIts true power is unleashed!", "{B_OPPONENT_MON1_NAME} hat sich mega-\nentwickelt! Seine Kraft erwacht!"),
        [BT_ABILITY]       = TX("{B_OPPONENT_MON1_NAME} awakened the\nability {B_BUFF1}!", "{B_OPPONENT_MON1_NAME} erweckt die\nFähigkeit {B_BUFF1}!"),
        [BT_STATS]         = TX("Raid energy raises the stats\nof {B_OPPONENT_MON1_NAME}!", "Raid-Energie steigert die\nWerte von {B_OPPONENT_MON1_NAME}!"),
        [BT_STATS_DOWN]    = TX("{B_OPPONENT_MON1_NAME} gives up\npart of its strength!", "{B_OPPONENT_MON1_NAME} gibt einen\nTeil seiner Kraft auf!"),
        [BT_RECOVER]       = TX("{B_OPPONENT_MON1_NAME} shook off\nits lowered stats!", "{B_OPPONENT_MON1_NAME} schüttelt seine\ngesenkten Werte ab!"),
        [BT_MOVES]         = TX("{B_OPPONENT_MON1_NAME} now uses\nnew moves!", "{B_OPPONENT_MON1_NAME} setzt jetzt\nneue Attacken ein!"),
        [BT_SHIELD]        = TX("A mighty barrier now protects\n{B_OPPONENT_MON1_NAME}!", "Eine mächtige Barriere schützt\njetzt {B_OPPONENT_MON1_NAME}!"),
        [BT_SHATTER]       = TX("The barrier around\n{B_OPPONENT_MON1_NAME} shattered!", "Die Barriere um {B_OPPONENT_MON1_NAME}\nist zerbrochen!"),
        [BT_PLAYER_DAMAGE] = TX("{B_BUFF1} was caught by\nthe raid energy!", "{B_BUFF1} wurde von der\nRaid-Energie erfasst!"),
        [BT_PLAYER_DOWN]   = TX("Raid energy weakens\n{B_BUFF1}!", "Raid-Energie schwächt\n{B_BUFF1}!"),
        [BT_PLAYER_UP]     = TX("The stats of {B_BUFF1}\nare rising!", "Die Werte von {B_BUFF1}\nsteigen!"),
        [BT_PLAYER_CLEAR]  = TX("The stat boosts of {B_BUFF1}\nwere wiped out!", "Die Statuswert-Boni von\n{B_BUFF1} sind gelöscht!"),
        [BT_PLAYER_HEAL]   = TX("{B_BUFF1} regained HP!", "{B_BUFF1} bekommt\nKP zurück!"),
        [BT_PLAYER_CURE]   = TX("{B_BUFF1} was healed of\nits status problem!", "{B_BUFF1} ist von seinem\nStatusproblem geheilt!"),
        [BT_VICTORY]       = TX("The raid energy of\n{B_OPPONENT_MON1_NAME} bursts apart!", "Die Raid-Energie von\n{B_OPPONENT_MON1_NAME} zerbirst!"),
        [BT_TIME_UP]       = TX("The time is up!\nThe raid energy hurls you out!", "Die Zeit ist um! Die Raid-\nEnergie schleudert dich hinaus!"),

        [BT_DYNAMAX]       = TX("Dynamax energy surges\naround {B_OPPONENT_MON1_NAME}!", "Dynamax-Energie strömt\num {B_OPPONENT_MON1_NAME}!"),
        [BT_TERA_START]    = TX("{B_OPPONENT_MON1_NAME} shines with\nthe {B_BUFF1} Tera type!", "{B_OPPONENT_MON1_NAME} erstrahlt im\nTera-Typ {B_BUFF1}!"),
        [BT_TERA_CHANGE]   = TX("{B_OPPONENT_MON1_NAME} changed its\nTera type to {B_BUFF1}!", "{B_OPPONENT_MON1_NAME} wechselt seinen\nTera-Typ zu {B_BUFF1}!"),
        [BT_CHARGE]        = TX("{B_OPPONENT_MON1_NAME} is gathering\nan enormous amount of energy!", "{B_OPPONENT_MON1_NAME} sammelt\ngewaltige Energie!"),
        [BT_CHARGE_HINT]   = TX("Hit it hard to stop it,\nor protect yourself!", "Triff es hart, um es zu stoppen,\noder schütze dich!"),
        [BT_GATHERING]     = TX("{B_OPPONENT_MON1_NAME} is still\ngathering energy!", "{B_OPPONENT_MON1_NAME} sammelt\nweiter Energie!"),
        [BT_BLAST]         = TX("{B_OPPONENT_MON1_NAME} unleashes\nall of its energy!", "{B_OPPONENT_MON1_NAME} entfesselt\nseine ganze Energie!"),
        [BT_GUARDED]       = TX("{B_BUFF1} withstood it\nbehind its protection!", "{B_BUFF1} übersteht es\nhinter seinem Schutz!"),
        [BT_INTERRUPT]     = TX("The energy of {B_OPPONENT_MON1_NAME}\ngot out of control!", "Die Energie von {B_OPPONENT_MON1_NAME}\ngerät außer Kontrolle!"),
        [BT_STUN]          = TX("{B_OPPONENT_MON1_NAME} is stunned!\nNow is your chance!", "{B_OPPONENT_MON1_NAME} ist benommen!\nDas ist deine Chance!"),
        [BT_STUNNED]       = TX("{B_OPPONENT_MON1_NAME} is stunned\nand cannot move!", "{B_OPPONENT_MON1_NAME} ist benommen\nund kann nicht angreifen!"),
        [BT_CHEER]         = TX("The spectators cheer for\n{B_BUFF1}!", "Die Zuschauer feuern\n{B_BUFF1} an!"),
        [BT_FAINTS_UP]     = TX("Too many of your Pokémon fell!\nThe raid energy hurls you out!", "Zu viele deiner Pokémon fielen!\nDie Raid-Energie wirft dich raus!"),
    },
    [KIND_TOTEM] =
    {
        [BT_INTRO]         = TX("The totem Pokémon {B_OPPONENT_MON1_NAME}\nblocks your way!\p", "Das Totem-Pokémon {B_OPPONENT_MON1_NAME}\nversperrt dir den Weg!\p"),
        [BT_AURA]          = TX("The totem's aura flares up\naround {B_OPPONENT_MON1_NAME}!", "Die Totem-Aura lodert um\n{B_OPPONENT_MON1_NAME} auf!"),
        [BT_OPENING]       = TX("The arena bends to the will\nof {B_OPPONENT_MON1_NAME}!", "Die Arena beugt sich dem\nWillen von {B_OPPONENT_MON1_NAME}!"),
        [BT_STAGE]         = TX("The aura of {B_OPPONENT_MON1_NAME}\nis changing!", "Die Aura von {B_OPPONENT_MON1_NAME}\nwandelt sich!"),
        [BT_PULSE]         = TX("The totem's aura is pulsing!", "Die Totem-Aura pulsiert!"),
        [BT_PROTECT]       = TX("The totem's aura protects\n{B_OPPONENT_MON1_NAME}!", "Die Totem-Aura schützt\n{B_OPPONENT_MON1_NAME}!"),
        [BT_SPECIES]       = TX("{B_BUFF1} took on the form\nof {B_BUFF2}!", "{B_BUFF1} nimmt die Gestalt\nvon {B_BUFF2} an!"),
        [BT_ITEM]          = TX("{B_OPPONENT_MON1_NAME} now holds\n{B_LAST_ITEM}!", "{B_OPPONENT_MON1_NAME} trägt jetzt\n{B_LAST_ITEM}!"),
        [BT_MEGA]          = TX("The {B_LAST_ITEM} answers\nthe totem's aura!", "{B_LAST_ITEM} antwortet\nder Totem-Aura!"),
        [BT_MEGA_DONE]     = TX("{B_OPPONENT_MON1_NAME} has Mega Evolved!", "{B_OPPONENT_MON1_NAME} hat sich\nmega-entwickelt!"),
        [BT_ABILITY]       = TX("The aura awakened the\nability {B_BUFF1}!", "Die Aura erweckt die\nFähigkeit {B_BUFF1}!"),
        [BT_STATS]         = TX("The aura strengthens\n{B_OPPONENT_MON1_NAME}!", "Die Aura stärkt\n{B_OPPONENT_MON1_NAME}!"),
        [BT_STATS_DOWN]    = TX("{B_OPPONENT_MON1_NAME} gives up\npart of its strength!", "{B_OPPONENT_MON1_NAME} gibt einen\nTeil seiner Kraft auf!"),
        [BT_RECOVER]       = TX("{B_OPPONENT_MON1_NAME} shook off\nits lowered stats!", "{B_OPPONENT_MON1_NAME} schüttelt seine\ngesenkten Werte ab!"),
        [BT_MOVES]         = TX("{B_OPPONENT_MON1_NAME} recalls\nancient moves!", "{B_OPPONENT_MON1_NAME} erinnert sich\nan uralte Attacken!"),
        [BT_SHIELD]        = TX("A seal of light closes\naround {B_OPPONENT_MON1_NAME}!", "Ein Siegel aus Licht schließt\nsich um {B_OPPONENT_MON1_NAME}!"),
        [BT_SHATTER]       = TX("The seal around {B_OPPONENT_MON1_NAME}\nshattered!", "Das Siegel um {B_OPPONENT_MON1_NAME}\nzerspringt!"),
        [BT_PLAYER_DAMAGE] = TX("The aura wears down\n{B_BUFF1}!", "Die Aura zehrt an\n{B_BUFF1}!"),
        [BT_PLAYER_DOWN]   = TX("The aura weakens {B_BUFF1}!", "Die Aura schwächt {B_BUFF1}!"),
        [BT_PLAYER_UP]     = TX("The aura strengthens {B_BUFF1}!", "Die Aura stärkt {B_BUFF1}!"),
        [BT_PLAYER_CLEAR]  = TX("The aura takes the stat boosts\nof {B_BUFF1}!", "Die Aura nimmt {B_BUFF1}\nseine Statuswert-Boni!"),
        [BT_PLAYER_HEAL]   = TX("The aura heals {B_BUFF1}!", "Die Aura heilt {B_BUFF1}!"),
        [BT_PLAYER_CURE]   = TX("The aura cures {B_BUFF1}!", "Die Aura befreit {B_BUFF1}\nvon seinem Statusproblem!"),
        [BT_VICTORY]       = TX("The aura of {B_OPPONENT_MON1_NAME}\nfades away!", "Die Aura von {B_OPPONENT_MON1_NAME}\nerlischt!"),
        [BT_TIME_UP]       = TX("The time of the trial is over!\n{B_OPPONENT_MON1_NAME} leaves.", "Die Zeit der Prüfung ist um!\n{B_OPPONENT_MON1_NAME} zieht sich zurück."),

        [BT_RAGE]          = TX("{B_OPPONENT_MON1_NAME} is enraged by\nthe fall of its ally!", "Der Fall seines Helfers macht\n{B_OPPONENT_MON1_NAME} rasend!"),
        [BT_CALL]          = TX("{B_OPPONENT_MON1_NAME} called\nfor help!", "{B_OPPONENT_MON1_NAME} ruft\num Hilfe!"),
        [BT_ARRIVE]        = TX("{B_BUFF1} came to\nthe totem's aid!", "{B_BUFF1} eilt dem\nTotem zu Hilfe!"),
        [BT_PARTNER_AURA]  = TX("{B_BUFF1} is surrounded\nby the totem's aura!", "Die Aura des Totems\numhüllt {B_BUFF1}!"),
        [BT_PARTNER_HEAL]  = TX("{B_BUFF1} gives strength\nto the totem!", "{B_BUFF1} schenkt dem\nTotem neue Kraft!"),
        [BT_ADAPT]         = TX("The aura is getting used to\n{B_BUFF1}-type moves!", "Die Aura gewöhnt sich an\nAttacken vom Typ {B_BUFF1}!"),
        [BT_CRACK]         = TX("The {B_BUFF1}-type move tears\na crack in the aura!", "Der Typ {B_BUFF1} reißt\neinen Riss in die Aura!"),
    },
};

// the first message of a raid: 0, the number of stars, 1
static const u8 *const sText_RaidBegins[RAID_TYPE_COUNT][2][2] =
{
    [RAID_TYPE_NORMAL]  = { TX("A level ", "Ein Raid der Stufe "),         TX(" raid begins!\p", "\nbeginnt!\p") },
    [RAID_TYPE_MEGA]    = { TX("A level ", "Ein Mega-Raid der Stufe "),    TX(" Mega Raid begins!\p", "\nbeginnt!\p") },
    [RAID_TYPE_TERA]    = { TX("A level ", "Ein Tera-Raid der Stufe "),    TX(" Tera Raid begins!\p", "\nbeginnt!\p") },
    [RAID_TYPE_DYNAMAX] = { TX("A level ", "Ein Dynamax-Raid der Stufe "), TX(" Dynamax Raid begins!\p", "\nbeginnt!\p") },
};

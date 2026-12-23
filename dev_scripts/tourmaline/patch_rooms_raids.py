# Tourmaline: better Wonder Room and Magic Room; the new weathers, terrains and the rooms in raids.
import sys
ROOT = '/home/wargun/Tourmaline-Version/'
def rd(p): return open(ROOT + p, encoding='utf-8').read()
def wr(p, s): open(ROOT + p, 'w', encoding='utf-8').write(s)
def rep(p, old, new, count=1):
    s = rd(p)
    n = s.count(old)
    if n != count:
        sys.exit('ANCHOR %s x%d (want %d): %r' % (p, n, count, old[:90]))
    wr(p, s.replace(old, new))
def ins_after(p, a, t): rep(p, a, a + t)
def ins_before(p, a, t): rep(p, a, t + a)

if 'RAID_ROOM_KEEP' in rd('include/tourmaline_raid.h'):
    sys.exit('already patched')

# ---------- Wonder Room: secondary effects are twice as likely ----------
U = 'src/battle_util.c'
rep(U, '''    if (hasSereneGrace)
        secondaryEffectChance *= 2;
    if (hasRainbow)
        secondaryEffectChance *= 2;
''', '''    if (hasSereneGrace)
        secondaryEffectChance *= 2;
    if (hasRainbow)
        secondaryEffectChance *= 2;
    if (gFieldStatuses & STATUS_FIELD_WONDER_ROOM) // Tourmaline
        secondaryEffectChance *= 2;
''')
# ---------- Magic Room: status moves always hit ----------
rep(U, '''    if (gBattleMons[battlerAtk].volatiles.battlerWithSureHit == battlerDef + 1
     || CanMoveSkipAccuracyCheck(battlerAtk, cv->move)
     || gBattleMons[battlerDef].volatiles.glaiveRush)''', '''    if (gBattleMons[battlerAtk].volatiles.battlerWithSureHit == battlerDef + 1
     || CanMoveSkipAccuracyCheck(battlerAtk, cv->move)
     || gBattleMons[battlerDef].volatiles.glaiveRush
     || (gFieldStatuses & STATUS_FIELD_MAGIC_ROOM && IsBattleMoveStatus(cv->move))) // Tourmaline''')
I = 'src/battle_info.c'
rep(I, 'COMPOUND_STRING("Most held items do not work.")',
       'COMPOUND_STRING("Most held items, berries included, do not work, and status moves always hit.")')
rep(I, 'COMPOUND_STRING("Pokémon\'s Defense and Sp. Def stats are swapped.")',
       'COMPOUND_STRING("Pokémon\'s Defense and Sp. Def stats are swapped, and added effects of moves are twice as likely.")')
D = 'src/tourmaline_descs_de.c'
rep(D, '''    [MOVE_WONDER_ROOM] = COMPOUND_STRING(
        "{FONT_NARROW}Vert. und Spez.-Vert. tauschen\\n"
        "5 Runden die Plätze."),''', '''    [MOVE_WONDER_ROOM] = COMPOUND_STRING(
        "{FONT_NARROW}Tauscht 5 Runden Vert./Sp.-Vert.\\n"
        "Zusatzeffekte doppelt so oft."),''')
rep(D, '''    [MOVE_MAGIC_ROOM] = COMPOUND_STRING(
        "Getragene Items wirken 5\\n"
        "Runden lang nicht."),''', '''    [MOVE_MAGIC_ROOM] = COMPOUND_STRING(
        "{FONT_NARROW}5 Runden wirken keine Items und\\n"
        "Status-Attacken treffen immer."),''')

# ---------- raids ----------
H = 'include/tourmaline_raid.h'
rep(H, '    RAID_WEATHER_FOG,\n};', '    RAID_WEATHER_FOG,\n    RAID_WEATHER_THUNDERSTORM, // Tourmaline weathers\n    RAID_WEATHER_AURORA,\n    RAID_WEATHER_ECLIPSE,\n};')
rep(H, '    RAID_TERRAIN_PSYCHIC,\n};', '''    RAID_TERRAIN_PSYCHIC,
    RAID_TERRAIN_TOXIC,     // Tourmaline terrains
    RAID_TERRAIN_MAGMA,
};

enum RaidRoom
{
    RAID_ROOM_KEEP,         // leave the rooms as they are
    RAID_ROOM_TRICK,        // Trick Room, lasts until the raid ends
    RAID_ROOM_WONDER,       // Wonder Room
    RAID_ROOM_MAGIC,        // Magic Room
};''')
rep(H, '    u8 terrain;                 // RAID_TERRAIN_*: lasts until something else changes it\n',
       '    u8 terrain;                 // RAID_TERRAIN_*: lasts until something else changes it\n'
       '    u8 room;                    // RAID_ROOM_*: Trick, Wonder or Magic Room for the rest of the raid\n')
ins_after(H, 'bool32 Tourmaline_RaidTerrain(void);\n', 'bool32 Tourmaline_RaidRoom(void);\n') if 'bool32 Tourmaline_RaidTerrain(void);\n' in rd(H) else None

R = 'src/tourmaline_raid.c'
rep(R, '''    [RAID_WEATHER_FOG]       = { COMPOUND_STRING("{B_OPPONENT_MON1_NAME} shrouded\\nthe field in fog!"),
                                 COMPOUND_STRING("{B_OPPONENT_MON1_NAME} hüllt das\\nFeld in Nebel!") },
''', '''    [RAID_WEATHER_FOG]       = { COMPOUND_STRING("{B_OPPONENT_MON1_NAME} shrouded\\nthe field in fog!"),
                                 COMPOUND_STRING("{B_OPPONENT_MON1_NAME} hüllt das\\nFeld in Nebel!") },
    [RAID_WEATHER_THUNDERSTORM] = { COMPOUND_STRING("{B_OPPONENT_MON1_NAME} called down\\na raging thunderstorm!"),
                                 COMPOUND_STRING("{B_OPPONENT_MON1_NAME} ruft ein\\ntosendes Gewitter herbei!") },
    [RAID_WEATHER_AURORA]    = { COMPOUND_STRING("{B_OPPONENT_MON1_NAME} lit up\\nthe sky with an aurora!"),
                                 COMPOUND_STRING("{B_OPPONENT_MON1_NAME} lässt ein\\nPolarlicht erstrahlen!") },
    [RAID_WEATHER_ECLIPSE]   = { COMPOUND_STRING("{B_OPPONENT_MON1_NAME} swallowed\\nthe sun in darkness!"),
                                 COMPOUND_STRING("{B_OPPONENT_MON1_NAME} verschluckt\\ndie Sonne in Finsternis!") },
''')
rep(R, '    [RAID_WEATHER_FOG]       = BATTLE_WEATHER_FOG,\n',
       '    [RAID_WEATHER_FOG]       = BATTLE_WEATHER_FOG,\n    [RAID_WEATHER_THUNDERSTORM] = BATTLE_WEATHER_TM_THUNDERSTORM,\n'
       '    [RAID_WEATHER_AURORA]    = BATTLE_WEATHER_TM_AURORA,\n    [RAID_WEATHER_ECLIPSE]   = BATTLE_WEATHER_TM_ECLIPSE,\n')
rep(R, '''                                COMPOUND_STRING("{B_OPPONENT_MON1_NAME} erfüllt das Feld\\nmit Psycho-Kraft!") },
''', '''                                COMPOUND_STRING("{B_OPPONENT_MON1_NAME} erfüllt das Feld\\nmit Psycho-Kraft!") },
    [RAID_TERRAIN_TOXIC]    = { COMPOUND_STRING("{B_OPPONENT_MON1_NAME} flooded the\\nfield with toxic acid!"),
                                COMPOUND_STRING("{B_OPPONENT_MON1_NAME} flutet das Feld\\nmit giftiger Säure!") },
    [RAID_TERRAIN_MAGMA]    = { COMPOUND_STRING("{B_OPPONENT_MON1_NAME} covered the\\nfield in molten magma!"),
                                COMPOUND_STRING("{B_OPPONENT_MON1_NAME} bedeckt das Feld\\nmit glühendem Magma!") },
''')
rep(R, '    [RAID_TERRAIN_PSYCHIC]  = B_TERRAIN_PSYCHIC,\n',
       '    [RAID_TERRAIN_PSYCHIC]  = B_TERRAIN_PSYCHIC,\n    [RAID_TERRAIN_TOXIC]    = B_TERRAIN_TOXIC,\n    [RAID_TERRAIN_MAGMA]    = B_TERRAIN_MAGMA,\n')
rep(R, '''    gFieldTimers.terrainTimer = 0; // lasts until something else changes it
    gFieldTimers.terrainTimerTotal = 0;
    sRaidMessage = PickText(sText_Terrain[terrain]);
    return TRUE;
}
''', '''    gFieldTimers.terrainTimer = 0; // lasts until something else changes it
    gFieldTimers.terrainTimerTotal = 0;
    sRaidMessage = PickText(sText_Terrain[terrain]);
    return TRUE;
}

static const u8 *const sText_Room[][2] =
{
    [RAID_ROOM_TRICK]  = { COMPOUND_STRING("{B_OPPONENT_MON1_NAME} twisted\\nthe dimensions!"),
                           COMPOUND_STRING("{B_OPPONENT_MON1_NAME} verzerrt\\ndie Dimensionen!") },
    [RAID_ROOM_WONDER] = { COMPOUND_STRING("{B_OPPONENT_MON1_NAME} created\\na Wonder Room!"),
                           COMPOUND_STRING("{B_OPPONENT_MON1_NAME} erschafft\\neinen Wunderraum!") },
    [RAID_ROOM_MAGIC]  = { COMPOUND_STRING("{B_OPPONENT_MON1_NAME} created\\na Magic Room!"),
                           COMPOUND_STRING("{B_OPPONENT_MON1_NAME} erschafft\\neinen Magieraum!") },
};

// The room stays for the rest of the raid (a timer of 0 never runs out).
bool32 Tourmaline_RaidRoom(void)
{
    u32 room = GetCurrentPhase()->room;
    u32 status;

    switch (room)
    {
    case RAID_ROOM_TRICK:
        status = STATUS_FIELD_TRICK_ROOM;
        gFieldTimers.trickRoomTimer = 0;
        gBattleScripting.animArg1 = B_ANIM_TRICK_ROOM;
        break;
    case RAID_ROOM_WONDER:
        status = STATUS_FIELD_WONDER_ROOM;
        gFieldTimers.wonderRoomTimer = 0;
        gBattleScripting.animArg1 = B_ANIM_WONDER_ROOM;
        break;
    case RAID_ROOM_MAGIC:
        status = STATUS_FIELD_MAGIC_ROOM;
        gFieldTimers.magicRoomTimer = 0;
        gBattleScripting.animArg1 = B_ANIM_MAGIC_ROOM;
        break;
    default:
        return FALSE;
    }
    if (gFieldStatuses & status)
        return FALSE;
    gFieldStatuses |= status;
    sRaidMessage = PickText(sText_Room[room]);
    return TRUE;
}
''')

BS = 'data/battle_scripts_1.s'
rep(BS, '''	callnative BS_TourmalineRaidTerrain
	.4byte BattleScript_TourmalineRaidPlayerStatus
''', '''	callnative BS_TourmalineRaidTerrain
	.4byte BattleScript_TourmalineRaidRoom
''')
ins_before(BS, 'BattleScript_TourmalineRaidPlayerStatus:\n', '''BattleScript_TourmalineRaidRoom:
	callnative BS_TourmalineRaidRoom
	.4byte BattleScript_TourmalineRaidPlayerStatus
	playanimation_var BS_BATTLER_0, sB_ANIM_ARG1
	printstring STRINGID_TOURMALINE_RAID
	waitmessage B_WAIT_TIME_LONG
''')
C = 'src/battle_script_commands.c'
ins_before(C, 'void BS_TourmalineRaidPlayerStatus(void)\n', '''void BS_TourmalineRaidRoom(void)
{
    NATIVE_ARGS(const u8 *skipInstr);
    gBattleScripting.battler = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
    if (Tourmaline_RaidRoom())
        gBattlescriptCurrInstr = cmd->nextInstr;
    else
        gBattlescriptCurrInstr = cmd->skipInstr;
}

''')

# ---------- the raids use them ----------
RD = 'src/data/tourmaline_raids.h'
rep(RD, '//   .terrain       Feld, das bleibt: RAID_TERRAIN_GRASSY, _MISTY, _ELECTRIC, _PSYCHIC\n',
        '//   .terrain       Feld, das bleibt: RAID_TERRAIN_GRASSY, _MISTY, _ELECTRIC, _PSYCHIC, _TOXIC, _MAGMA\n'
        '//   .room          Raum bis zum Ende: RAID_ROOM_TRICK (Bizarroraum), _WONDER (Wunderraum), _MAGIC (Magieraum)\n')
rep(RD, '//   .weather       Wetter, das bleibt: RAID_WEATHER_RAIN, _SUN, _SANDSTORM, _HAIL, _SNOW, _FOG\n',
        '//   .weather       Wetter, das bleibt: RAID_WEATHER_RAIN, _SUN, _SANDSTORM, _HAIL, _SNOW, _FOG,\n'
        '//                  _THUNDERSTORM (Gewitter), _AURORA (Polarlicht), _ECLIPSE (Finsternis)\n')
s = rd(RD)
def raid_block(name):
    i = s.index('    [%s] =' % name)
    j = s.find('\n    [RAID_', i + 10)
    return i, (j if j != -1 else len(s))
def edit_raid(name, old, new):
    global s
    i, j = raid_block(name)
    blk = s[i:j]
    if blk.count(old) < 1:
        sys.exit('raid anchor missing in %s: %r' % (name, old))
    blk = blk.replace(old, new, 1)
    s = s[:i] + blk + s[j:]
edit_raid('RAID_MEGA_ABSOL', '.weather = RAID_WEATHER_FOG,', '.weather = RAID_WEATHER_ECLIPSE,')
edit_raid('RAID_MEGA_ABSOL', '.terrain = RAID_TERRAIN_PSYCHIC,', '.terrain = RAID_TERRAIN_PSYCHIC,\n                .room = RAID_ROOM_WONDER,')
edit_raid('RAID_PRIMAL_GROUDON', '.weather = RAID_WEATHER_SUN,', '.weather = RAID_WEATHER_SUN,\n                .terrain = RAID_TERRAIN_MAGMA,')
edit_raid('RAID_TERA_DRAGONITE', '.hpThreshold = 50,', '.hpThreshold = 50,\n                .weather = RAID_WEATHER_THUNDERSTORM,')
edit_raid('RAID_DYNAMAX_CHARIZARD', '.weather = RAID_WEATHER_SUN,', '.weather = RAID_WEATHER_SUN,\n                .terrain = RAID_TERRAIN_MAGMA,\n                .room = RAID_ROOM_MAGIC,')
wr(RD, s)
print('patched rooms and raids')

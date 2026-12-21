# Tourmaline: registers the backgrounds from make_battle_bgs.py and picks
# them by place (map, ground, weather) and by opponent (raids, Team Licht,
# Team Eternity, gym arenas, legendary Pokemon).
import re

def edit(path, fn):
    s = open(path, encoding='utf-8').read()
    n = fn(s)
    assert n != s, path
    open(path, 'w', encoding='utf-8').write(n)
    print('patched', path)

def once(s, old, new):
    assert s.count(old) == 1, (old[:60], s.count(old))
    return s.replace(old, new)

# theme dir, C suffix, enum name, entry anim, intro slide, is new enum
BGS = [
    ('forest', 'TmForest', 'FOREST', 'TallGrass', 1, True),
    ('city', 'TmCity', 'CITY', 'Building', 3, True),
    ('beach', 'TmBeach', 'BEACH', 'Sand', 2, True),
    ('desert', 'TmDesert', 'DESERT', 'Sand', 2, True),
    ('ash', 'TmAsh', 'ASH', 'Sand', 1, True),
    ('raid', 'TmRaid', 'RAID', 'Cave', 1, True),
    ('arena_normal', 'TmArenaNormal', 'ARENA_NORMAL', 'Building', 3, True),
    ('arena_rock', 'TmArenaRock', 'ARENA_ROCK', 'Building', 3, True),
    ('arena_fight', 'TmArenaFight', 'ARENA_FIGHT', 'Building', 3, True),
    ('arena_electric', 'TmArenaElectric', 'ARENA_ELECTRIC', 'Building', 3, True),
    ('arena_fire', 'TmArenaFire', 'ARENA_FIRE', 'Building', 3, True),
    ('arena_flying', 'TmArenaFlying', 'ARENA_FLYING', 'Building', 3, True),
    ('arena_psychic', 'TmArenaPsychic', 'ARENA_PSYCHIC', 'Building', 3, True),
    ('arena_water', 'TmArenaWater', 'ARENA_WATER', 'Building', 3, True),
    ('arena_grass', 'TmArenaGrass', 'ARENA_GRASS', 'Building', 3, True),
    ('arena_poison', 'TmArenaPoison', 'ARENA_POISON', 'Building', 3, True),
    ('arena_ground', 'TmArenaGround', 'ARENA_GROUND', 'Building', 3, True),
    ('licht', 'TmLicht', 'LICHT', 'Building', 3, True),
    ('eternity', 'TmEternity', 'ETERNITY', 'Building', 3, True),
    ('snow', 'TmSnow', 'SNOW', 'Building', 1, False),
    ('volcano', 'TmVolcano', 'VOLCANO', 'Rock', 1, False),
    ('burial_ground', 'TmBurialGround', 'BURIAL_GROUND', 'Building', 3, False),
    ('soaring', 'TmSoaring', 'SOARING', 'Building', 3, False),
    ('puddle', 'TmPuddle', 'PUDDLE', 'PondWater', 1, False),
    ('marsh', 'TmMarsh', 'MARSH', 'PondWater', 2, False),
    ('swamp', 'TmSwamp', 'SWAMP', 'PondWater', 2, False),
    ('ice', 'TmIce', 'ICE', 'Cave', 1, False),
    ('sky_pillar', 'TmSkyPillar', 'SKY_PILLAR', 'Building', 3, False),
    ('distortion_world', 'TmDistortionWorld', 'DISTORTION_WORLD', 'Building', 3, False),
    ('space', 'TmSpace', 'SPACE', 'Building', 3, False),
    ('ultra_space', 'TmUltraSpace', 'ULTRA_SPACE', 'Building', 3, False),
]
NEW = [b for b in BGS if b[5]]

# ---------------------------------------------------------------- enum
def enum(s):
    add = ''.join('    BATTLE_ENVIRONMENT_%s,\n' % b[2] for b in NEW)
    return once(s, '    BATTLE_ENVIRONMENT_ULTRA_SPACE,\n    BATTLE_ENVIRONMENT_COUNT,',
                '    BATTLE_ENVIRONMENT_ULTRA_SPACE,\n    // Tourmaline\n' + add + '    BATTLE_ENVIRONMENT_COUNT,')
edit('include/constants/battle.h', enum)

# ---------------------------------------------------------------- graphics
def gfx(s):
    out = '\n// Tourmaline battle backgrounds\n'
    for d, c, *_ in BGS:
        out += ('const u32 gBattleEnvironmentTiles_%s[] = INCGFX_U32("graphics/battle_environment/tm/%s/tiles.png", ".4bpp.smol");\n'
                'const u16 gBattleEnvironmentPalette_%s[] = INCGFX_U16("graphics/battle_environment/tm/%s/palette.pal", ".gbapal");\n'
                'const u32 gBattleEnvironmentTilemap_%s[] = INCGFX_U32("graphics/battle_environment/tm/%s/map.bin", ".smolTM");\n') % (c, d, c, d, c, d)
    return s.rstrip('\n') + '\n' + out
edit('src/data/graphics/battle_environment.h', gfx)

def gfx_h(s):
    out = ''
    for d, c, *_ in BGS:
        out += 'extern const u32 gBattleEnvironmentTiles_%s[];\nextern const u16 gBattleEnvironmentPalette_%s[];\nextern const u32 gBattleEnvironmentTilemap_%s[];\n' % (c, c, c)
    return once(s, 'extern const u32 gBattleEnvironmentTiles_TallGrass[];\n',
                'extern const u32 gBattleEnvironmentTiles_TallGrass[];\n' + out)
edit('include/graphics.h', gfx_h)

# ---------------------------------------------------------------- table
def looks(c, entry, slide):
    return ('        .entry = ENVIRONMENT_ENTRY(%s),\n        .background = ENVIRONMENT_BACKGROUND(%s),\n'
            '        .palette = gBattleEnvironmentPalette_%s,\n        .battleIntroSlide = BattleIntroSlide%d,\n') % (entry, c, c, slide)

NEW_INFO = {
    'FOREST': ('Forest', 'MOVE_ENERGY_BALL', 'gBattleAnimMove_NeedleArm', 'MOVE_EFFECT_SLEEP', 'TYPE_GRASS', 'RGB(12, 24, 2)'),
    'CITY': ('City', 'BUILDING_NATURE_POWER', 'BUILDING_SECRET_POWER_ANIMATION', 'BUILDING_SECRET_POWER_EFFECT', 'BUILDING_CAMOUFLAGE_TYPE', 'BUILDING_CAMOUFLAGE_BLEND'),
    'BEACH': ('Beach', 'MOVE_EARTH_POWER', 'gBattleAnimMove_MudSlap', 'SECRET_POWER_ACC_MINUS_1', 'TYPE_GROUND', 'RGB(30, 24, 11)'),
    'DESERT': ('Desert', 'MOVE_EARTH_POWER', 'gBattleAnimMove_MudSlap', 'SECRET_POWER_ACC_MINUS_1', 'TYPE_GROUND', 'RGB(30, 24, 11)'),
    'ASH': ('Volcanic Ash', 'MOVE_EARTH_POWER', 'gBattleAnimMove_MudSlap', 'SECRET_POWER_ACC_MINUS_1', 'TYPE_GROUND', 'RGB(20, 20, 20)'),
    'RAID': ('Raid Den', 'CAVE_NATURE_POWER', 'CAVE_SECRET_POWER_ANIMATION', 'CAVE_SECRET_POWER_EFFECT', 'CAVE_CAMOUFLAGE_TYPE', 'CAVE_CAMOUFLAGE_BLEND'),
    'LICHT': ('Team Licht', 'BUILDING_NATURE_POWER', 'BUILDING_SECRET_POWER_ANIMATION', 'BUILDING_SECRET_POWER_EFFECT', 'BUILDING_CAMOUFLAGE_TYPE', 'BUILDING_CAMOUFLAGE_BLEND'),
    'ETERNITY': ('Team Eternity', 'BUILDING_NATURE_POWER', 'BUILDING_SECRET_POWER_ANIMATION', 'BUILDING_SECRET_POWER_EFFECT', 'BUILDING_CAMOUFLAGE_TYPE', 'BUILDING_CAMOUFLAGE_BLEND'),
}

def table(s):
    for d, c, e, entry, slide, new in BGS:
        if new:
            continue
        key = '    [BATTLE_ENVIRONMENT_%s] =\n    {\n' % e
        a = s.index(key)
        b = s.index('    },\n', a)
        s = s[:b] + looks(c, entry, slide) + s[b:]
    add = ''
    for d, c, e, entry, slide, new in NEW:
        name, np, spa, spe, ct, cb = NEW_INFO.get(e, ('Arena', 'BUILDING_NATURE_POWER', 'BUILDING_SECRET_POWER_ANIMATION', 'BUILDING_SECRET_POWER_EFFECT', 'BUILDING_CAMOUFLAGE_TYPE', 'BUILDING_CAMOUFLAGE_BLEND'))
        add += ('\n    [BATTLE_ENVIRONMENT_%s] =\n    {\n        .name = _("%s"),\n        .naturePower = %s,\n'
                '        .secretPowerAnimation = %s,\n        .secretPowerEffect = %s,\n        .camouflageType = %s,\n'
                '        .camouflageBlend = %s,\n') % (e, name, np, spa, spe, ct, cb) + looks(c, entry, slide) + '    },\n'
    a = s.index('    [BATTLE_ENVIRONMENT_ULTRA_SPACE] =')
    b = s.index('};\n', a)
    return s[:b] + add.lstrip('\n') + s[b:]
edit('src/data/battle_environment.h', table)

# ---------------------------------------------------------------- by place
PLACES = [
    ('PETALBURG_WOODS', 'FOREST', 0), ('ROUTE119', 'FOREST', 0), ('ROUTE113', 'ASH', 0),
] + [('MT_PYRE_%s' % m, 'BURIAL_GROUND', 0) for m in ('1F', '2F', '3F', '4F', '5F', '6F', 'EXTERIOR', 'SUMMIT')] + [
    ('MT_CHIMNEY', 'VOLCANO', 0), ('JAGGED_PASS', 'VOLCANO', 0), ('FIERY_PATH', 'VOLCANO', 0),
] + [('MAGMA_HIDEOUT_%s' % m, 'VOLCANO', 0) for m in ('1F', '2F_1R', '2F_2R', '2F_3R', '3F_1R', '3F_2R', '3F_3R', '4F')] + [
    ('SHOAL_CAVE_LOW_TIDE_ICE_ROOM', 'ICE', 0),
] + [('SKY_PILLAR_%s' % m, 'SKY_PILLAR', 0) for m in ('1F', '2F', '3F', '4F', '5F')] + [
    ('SKY_PILLAR_TOP', 'SOARING', 0), ('SKY_PILLAR_OUTSIDE', 'SOARING', 0), ('FORTREE_CITY', 'SOARING', 0),
    ('MOSSDEEP_CITY_SPACE_CENTER_1F', 'SPACE', 0), ('MOSSDEEP_CITY_SPACE_CENTER_2F', 'SPACE', 0),
    ('RUSTBORO_CITY_GYM', 'ARENA_ROCK', 1), ('DEWFORD_TOWN_GYM', 'ARENA_FIGHT', 1), ('MAUVILLE_CITY_GYM', 'ARENA_ELECTRIC', 1),
    ('LAVARIDGE_TOWN_GYM_1F', 'ARENA_FIRE', 1), ('LAVARIDGE_TOWN_GYM_B1F', 'ARENA_FIRE', 1), ('PETALBURG_CITY_GYM', 'ARENA_NORMAL', 1),
    ('FORTREE_CITY_GYM', 'ARENA_FLYING', 1), ('MOSSDEEP_CITY_GYM', 'ARENA_PSYCHIC', 1),
    ('SOOTOPOLIS_CITY_GYM_1F', 'ARENA_WATER', 1), ('SOOTOPOLIS_CITY_GYM_B1F', 'ARENA_WATER', 1),
    ('PEWTER_CITY_GYM', 'ARENA_ROCK', 1), ('CERULEAN_CITY_GYM', 'ARENA_WATER', 1), ('VERMILION_CITY_GYM', 'ARENA_ELECTRIC', 1),
    ('CELADON_CITY_GYM', 'ARENA_GRASS', 1), ('FUCHSIA_CITY_GYM', 'ARENA_POISON', 1), ('SAFFRON_CITY_GYM', 'ARENA_PSYCHIC', 1),
    ('CINNABAR_ISLAND_GYM', 'ARENA_FIRE', 1), ('VIRIDIAN_CITY_GYM', 'ARENA_GROUND', 1),
]

SETUP_FN = '''// Tourmaline: backgrounds chosen by the place of the battle.
static const struct
{
    u16 map;
    u8 environment;
    bool8 onWater;
} sTourmalinePlaceEnvironments[] =
{
%s};

static enum BattleEnvironments Tourmaline_GetPlaceEnvironment(u16 tileBehavior)
{
    u16 map = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    bool32 onWater = MetatileBehavior_IsSurfableWaterOrUnderwater(tileBehavior)
                  || TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING);
    u32 weather = GetSavedWeather();
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sTourmalinePlaceEnvironments); i++)
    {
        if (sTourmalinePlaceEnvironments[i].map == map)
        {
            if (onWater && !sTourmalinePlaceEnvironments[i].onWater)
                break;
            return sTourmalinePlaceEnvironments[i].environment;
        }
    }
    if (onWater)
        return BATTLE_ENVIRONMENT_COUNT;
    if (MetatileBehavior_IsPuddle(tileBehavior))
        return BATTLE_ENVIRONMENT_PUDDLE;
    if (MetatileBehavior_IsShallowFlowingWater(tileBehavior))
        return BATTLE_ENVIRONMENT_MARSH;
    if (MetatileBehavior_IsIce(tileBehavior))
        return BATTLE_ENVIRONMENT_ICE;
    if (MetatileBehavior_IsAshGrass(tileBehavior) || weather == WEATHER_VOLCANIC_ASH)
        return BATTLE_ENVIRONMENT_ASH;
    if (MetatileBehavior_IsSandOrDeepSand(tileBehavior))
    {
        if (weather == WEATHER_SANDSTORM || map == MAP_ROUTE111)
            return BATTLE_ENVIRONMENT_DESERT;
        return BATTLE_ENVIRONMENT_BEACH;
    }
    if (MetatileBehavior_IsTallGrass(tileBehavior) || MetatileBehavior_IsLongGrass(tileBehavior))
        return BATTLE_ENVIRONMENT_COUNT;
    if (weather == WEATHER_SNOW)
        return BATTLE_ENVIRONMENT_SNOW;
    if (gMapHeader.mapType == MAP_TYPE_ROUTE || gMapHeader.mapType == MAP_TYPE_TOWN || gMapHeader.mapType == MAP_TYPE_CITY)
    {
        if (weather == WEATHER_RAIN || weather == WEATHER_RAIN_THUNDERSTORM || weather == WEATHER_DOWNPOUR)
            return BATTLE_ENVIRONMENT_PUDDLE;
        if (weather == WEATHER_FOG_HORIZONTAL || weather == WEATHER_FOG_DIAGONAL)
            return BATTLE_ENVIRONMENT_SWAMP;
    }
    return BATTLE_ENVIRONMENT_COUNT;
}

enum BattleEnvironments BattleSetup_GetEnvironmentId(void)
'''

def setup(s):
    rows = ''.join('    {MAP_%s, BATTLE_ENVIRONMENT_%s, %s},\n' % (m, e, 'TRUE' if w else 'FALSE') for m, e, w in PLACES)
    s = once(s, 'enum BattleEnvironments BattleSetup_GetEnvironmentId(void)\n', SETUP_FN % rows)
    s = once(s, '''    tileBehavior = MapGridGetMetatileBehaviorAt(x, y);

    if (MetatileBehavior_IsTallGrass(tileBehavior))
        return BATTLE_ENVIRONMENT_GRASS;''', '''    tileBehavior = MapGridGetMetatileBehaviorAt(x, y);

    {
        enum BattleEnvironments place = Tourmaline_GetPlaceEnvironment(tileBehavior);
        if (place != BATTLE_ENVIRONMENT_COUNT)
            return place;
    }

    if (MetatileBehavior_IsTallGrass(tileBehavior))
        return BATTLE_ENVIRONMENT_GRASS;''')
    s = once(s, '''    if (GetSavedWeather() == WEATHER_SANDSTORM)
        return BATTLE_ENVIRONMENT_SAND;

    return BATTLE_ENVIRONMENT_PLAIN;
}''', '''    if (GetSavedWeather() == WEATHER_SANDSTORM)
        return BATTLE_ENVIRONMENT_DESERT;
    if (gMapHeader.mapType == MAP_TYPE_CITY)
        return BATTLE_ENVIRONMENT_CITY;

    return BATTLE_ENVIRONMENT_PLAIN;
}''')
    return s
edit('src/battle_setup.c', setup)

# ---------------------------------------------------------------- by opponent
OPP_FN = '''// Tourmaline: backgrounds chosen by the opponent.
static u32 Tourmaline_GetLegendEnvironment(u32 species)
{
    if (gSpeciesInfo[species].isUltraBeast)
        return BATTLE_ENVIRONMENT_ULTRA_SPACE;
    switch (gSpeciesInfo[species].natDexNum)
    {
    case NATIONAL_DEX_ETERNATUS:
        return BATTLE_ENVIRONMENT_ETERNITY;
    case NATIONAL_DEX_GIRATINA:
        return BATTLE_ENVIRONMENT_DISTORTION_WORLD;
    case NATIONAL_DEX_DEOXYS:
    case NATIONAL_DEX_JIRACHI:
    case NATIONAL_DEX_DIALGA:
    case NATIONAL_DEX_PALKIA:
    case NATIONAL_DEX_ARCEUS:
        return BATTLE_ENVIRONMENT_SPACE;
    case NATIONAL_DEX_NECROZMA:
    case NATIONAL_DEX_SOLGALEO:
    case NATIONAL_DEX_LUNALA:
        return BATTLE_ENVIRONMENT_ULTRA_SPACE;
    case NATIONAL_DEX_HO_OH:
    case NATIONAL_DEX_LUGIA:
    case NATIONAL_DEX_LATIAS:
    case NATIONAL_DEX_LATIOS:
    case NATIONAL_DEX_ZAPDOS:
    case NATIONAL_DEX_TORNADUS:
    case NATIONAL_DEX_THUNDURUS:
    case NATIONAL_DEX_LANDORUS:
    case NATIONAL_DEX_ENAMORUS:
        return BATTLE_ENVIRONMENT_SOARING;
    case NATIONAL_DEX_ARTICUNO:
    case NATIONAL_DEX_REGICE:
    case NATIONAL_DEX_KYUREM:
    case NATIONAL_DEX_GLASTRIER:
        return BATTLE_ENVIRONMENT_SNOW;
    case NATIONAL_DEX_MOLTRES:
    case NATIONAL_DEX_ENTEI:
    case NATIONAL_DEX_HEATRAN:
    case NATIONAL_DEX_VOLCANION:
        return BATTLE_ENVIRONMENT_VOLCANO;
    case NATIONAL_DEX_MEW:
    case NATIONAL_DEX_CELEBI:
    case NATIONAL_DEX_SHAYMIN:
    case NATIONAL_DEX_VIRIZION:
    case NATIONAL_DEX_ZARUDE:
        return BATTLE_ENVIRONMENT_FOREST;
    case NATIONAL_DEX_MARSHADOW:
    case NATIONAL_DEX_SPECTRIER:
        return BATTLE_ENVIRONMENT_BURIAL_GROUND;
    default:
        break;
    }
    return BATTLE_ENVIRONMENT_COUNT;
}

static u32 Tourmaline_GetOpponentEnvironment(void)
{
    if (Tourmaline_IsRaidActive())
        return BATTLE_ENVIRONMENT_RAID;
    if (IsTrainerBattle())
    {
        switch (GetTrainerClassFromId(TRAINER_BATTLE_PARAM.opponentA))
        {
        case TRAINER_CLASS_TEAM_LICHT:
        case TRAINER_CLASS_LICHT_ADMIN:
        case TRAINER_CLASS_LICHT_LEADER:
            return BATTLE_ENVIRONMENT_LICHT;
        case TRAINER_CLASS_TEAM_ETERNITY:
        case TRAINER_CLASS_ETERNITY_ADMIN:
        case TRAINER_CLASS_ETERNITY_LEADER:
            return BATTLE_ENVIRONMENT_ETERNITY;
        default:
            break;
        }
        if (gBattleEnvironment >= BATTLE_ENVIRONMENT_ARENA_NORMAL && gBattleEnvironment <= BATTLE_ENVIRONMENT_ARENA_GROUND)
            return gBattleEnvironment;
        return BATTLE_ENVIRONMENT_COUNT;
    }
    return Tourmaline_GetLegendEnvironment(GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES));
}

static u8 GetBattleEnvironmentOverride(void)
'''

def bg(s):
    s = once(s, 'static u8 GetBattleEnvironmentOverride(void)\n', OPP_FN)
    s = once(s, '''        return BATTLE_ENVIRONMENT_FRONTIER;
    else if (HasAnyBattleFlags(BATTLE_TYPE_LEGENDARY))''', '''        return BATTLE_ENVIRONMENT_FRONTIER;
    else if (Tourmaline_GetOpponentEnvironment() != BATTLE_ENVIRONMENT_COUNT)
        return Tourmaline_GetOpponentEnvironment();
    else if (HasAnyBattleFlags(BATTLE_TYPE_LEGENDARY))''')
    if '#include "tourmaline_raid.h"' not in s:
        s = once(s, '#include "data/battle_environment.h"\n', '#include "data/battle_environment.h"\n#include "tourmaline_raid.h"\n')
    return s
edit('src/battle_bg.c', bg)

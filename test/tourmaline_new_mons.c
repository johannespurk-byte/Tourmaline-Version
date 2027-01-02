#include "global.h"
#include "field_weather.h"
#include "constants/weather.h"
#include "battle.h"
#include "daycare.h"
#include "event_data.h"
#include "item.h"
#include "wild_encounter.h"
#include "constants/item.h"
#include "pokemon.h"
#include "test/test.h"

// Tourmaline: data and evolutions of the Pokemon in dev_scripts/tourmaline/new_mons

TEST("Tourmaline: base stat totals of the new Pokemon")
{
    u32 species;
    for (species = SPECIES_PLAGUIN; species <= SPECIES_ZEPHYREON; species++)
    {
        const struct SpeciesInfo *s = &gSpeciesInfo[species];
        u32 sum = s->baseHP + s->baseAttack + s->baseDefense + s->baseSpeed + s->baseSpAttack + s->baseSpDefense;
        EXPECT_EQ(sum, species == SPECIES_PLAGUIN ? 520 : 525);
        EXPECT((u32)s->cryId != CRY_NONE);
        EXPECT(s->frontPic != NULL && s->backPic != NULL && s->overworldData.images != NULL);
    }
}

TEST("Tourmaline: Eevee's evolution stones")
{
    static const u16 pairs[][2] = {
        {ITEM_DUSK_STONE, SPECIES_PHANTEON}, {ITEM_DRAGON_SCALE, SPECIES_DRACEON}, {ITEM_METAL_COAT, SPECIES_FERREON},
        {ITEM_FIRE_STONE, SPECIES_FLAREON}, {ITEM_LEAF_STONE, SPECIES_LEAFEON}, {ITEM_WATER_STONE, SPECIES_VAPOREON},
        {ITEM_THUNDER_STONE, SPECIES_JOLTEON}, {ITEM_ICE_STONE, SPECIES_GLACEON},
    };
    bool32 canStop;
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_EEVEE, 20, 1, OTID_STRUCT_PLAYER_ID);
    for (u32 i = 0; i < ARRAY_COUNT(pairs); i++)
        EXPECT_EQ(GetEvolutionTargetSpecies(&gParties[B_TRAINER_PLAYER][0], EVO_MODE_ITEM_USE, pairs[i][0], NULL, &canStop, CHECK_EVO), pairs[i][1]);
}

TEST("Tourmaline: Eevee's evolutions by level, crits and spinning")
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
    enum Item item = ITEM_NONE;
    u32 expected = SPECIES_NONE, friendship = 0, mode = EVO_MODE_NORMAL, arg = ITEM_NONE;
    enum Move move = MOVE_TACKLE;
    bool32 canStop;

    PARAMETRIZE { expected = SPECIES_NONE; }
    PARAMETRIZE { item = ITEM_HARD_STONE; expected = SPECIES_LITHOREON; }
    PARAMETRIZE { item = ITEM_BLACK_SLUDGE; friendship = 255; expected = SPECIES_TOXEON; }
    PARAMETRIZE { item = ITEM_SOFT_SAND; expected = SPECIES_TERREON; }
    PARAMETRIZE { item = ITEM_SILVER_POWDER; expected = SPECIES_CHITINEON; }
    PARAMETRIZE { item = ITEM_THROAT_SPRAY; friendship = 255; expected = SPECIES_SONEON; }
    PARAMETRIZE { move = MOVE_GROWL; expected = SPECIES_NONE; } // every EEVEE knows it, and it is a SOUND move
    PARAMETRIZE { friendship = 255; move = MOVE_GROWL; expected = SPECIES_ESPEON; }
    PARAMETRIZE { friendship = 255; move = MOVE_FAIRY_WIND; expected = SPECIES_SYLVEON; }
    PARAMETRIZE { mode = EVO_MODE_BATTLE_SPECIAL; arg = 0; expected = SPECIES_VALOREON; }
    PARAMETRIZE { mode = EVO_MODE_OVERWORLD_SPECIAL; item = ITEM_SHARP_BEAK; expected = SPECIES_ZEPHYREON; }
    PARAMETRIZE { mode = EVO_MODE_OVERWORLD_SPECIAL; expected = SPECIES_NONE; }

    CreateMon(mon, SPECIES_EEVEE, 20, 1, OTID_STRUCT_PLAYER_ID);
    SetMonData(mon, MON_DATA_HELD_ITEM, &item);
    SetMonData(mon, MON_DATA_FRIENDSHIP, &friendship);
    for (u32 slot = 0; slot < MAX_MON_MOVES; slot++)
    {
        u16 m = (slot == 0) ? move : MOVE_NONE;
        SetMonData(mon, MON_DATA_MOVE1 + slot, &m);
    }
    gPartyCriticalHits[0] = 3;
    gSpecialVar_0x8000 = SPIN_CW_SHORT;
    EXPECT_EQ(GetEvolutionTargetSpecies(mon, mode, arg, NULL, &canStop, CHECK_EVO), expected);
    gPartyCriticalHits[0] = 0;
}

TEST("Tourmaline: the dream sheep of Eternia are forms of Mareep's line")
{
    static const u16 forms[][2] = { {SPECIES_MAREEP, SPECIES_MAREEP_ETERNIA}, {SPECIES_FLAAFFY, SPECIES_FLAAFFY_ETERNIA}, {SPECIES_AMPHAROS, SPECIES_AMPHAROS_ETERNIA} };
    bool32 canStop;

    for (u32 k = 0; k < ARRAY_COUNT(forms); k++)
    {
        const struct SpeciesInfo *a = &gSpeciesInfo[forms[k][0]], *b = &gSpeciesInfo[forms[k][1]];
        EXPECT_EQ(b->formSpeciesIdTable[0], forms[k][0]);
        EXPECT_EQ(SpeciesToNationalPokedexNum(forms[k][1]), SpeciesToNationalPokedexNum(forms[k][0]));
        EXPECT_EQ(a->baseHP + a->baseAttack + a->baseDefense + a->baseSpeed + a->baseSpAttack + a->baseSpDefense,
                  b->baseHP + b->baseAttack + b->baseDefense + b->baseSpeed + b->baseSpAttack + b->baseSpDefense);
        EXPECT_EQ((u32)a->cryId, (u32)b->cryId); // the voice of the original
        EXPECT_EQ(GetEggSpecies(forms[k][1]), SPECIES_MAREEP_ETERNIA);
        EXPECT_EQ(GetEggSpecies(forms[k][0]), SPECIES_MAREEP);
    }
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_MAREEP_ETERNIA, 15, 1, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetEvolutionTargetSpecies(&gParties[B_TRAINER_PLAYER][0], EVO_MODE_NORMAL, ITEM_NONE, NULL, &canStop, CHECK_EVO), SPECIES_FLAAFFY_ETERNIA);
}

TEST("Tourmaline: package 2 of the forms of Eternia belongs to the originals")
{
    static const u16 lines[][3] = {
        {SPECIES_BUDEW, SPECIES_ROSELIA, SPECIES_ROSERADE}, {SPECIES_ROLYCOLY, SPECIES_CARKOL, SPECIES_COALOSSAL}, {SPECIES_CATERPIE, SPECIES_METAPOD, SPECIES_BUTTERFREE},
        {SPECIES_SNIVY, SPECIES_SERVINE, SPECIES_SERPERIOR}, {SPECIES_CHIMCHAR, SPECIES_MONFERNO, SPECIES_INFERNAPE}, {SPECIES_SPHEAL, SPECIES_SEALEO, SPECIES_WALREIN},
    };

    for (u32 k = 0; k < ARRAY_COUNT(lines) * 3; k++)
    {
        u32 orig = lines[k / 3][k % 3], form = SPECIES_BUDEW_ETERNIA + k;
        const struct SpeciesInfo *a = &gSpeciesInfo[orig], *b = &gSpeciesInfo[form];
        EXPECT(a->formSpeciesIdTable == b->formSpeciesIdTable);
        EXPECT_EQ(b->formSpeciesIdTable[0], orig);
        EXPECT_EQ(SpeciesToNationalPokedexNum(form), SpeciesToNationalPokedexNum(orig));
        EXPECT_EQ(a->baseHP, b->baseHP);
        EXPECT_EQ(a->baseAttack, b->baseAttack);
        EXPECT_EQ(a->baseDefense, b->baseDefense);
        EXPECT_EQ(a->baseSpeed, b->baseSpeed);
        EXPECT_EQ(a->baseSpAttack, b->baseSpAttack);
        EXPECT_EQ(a->baseSpDefense, b->baseSpDefense);
        EXPECT((u32)b->cryId != CRY_NONE && (u32)a->cryId == (u32)b->cryId); // the voice of the original
        EXPECT(b->frontPic != NULL && b->backPic != NULL && b->overworldData.images != NULL);
        EXPECT_EQ(GetEggSpecies(form), SPECIES_BUDEW_ETERNIA + k / 3 * 3);
        EXPECT_EQ(GetEggSpecies(orig), lines[k / 3][0]);
    }
}

TEST("Tourmaline: evolutions of the forms of Eternia, package 2")
{
    static const u16 evos[][3] = { // species, level, item
        {SPECIES_ROSELIA_ETERNIA, 20, ITEM_FIRE_STONE}, {SPECIES_ROLYCOLY_ETERNIA, 18, ITEM_NONE}, {SPECIES_CARKOL_ETERNIA, 20, ITEM_THUNDER_STONE}, {SPECIES_CATERPIE_ETERNIA, 7, ITEM_NONE},
        {SPECIES_SNIVY_ETERNIA, 17, ITEM_NONE}, {SPECIES_SERVINE_ETERNIA, 36, ITEM_NONE}, {SPECIES_CHIMCHAR_ETERNIA, 14, ITEM_NONE}, {SPECIES_MONFERNO_ETERNIA, 36, ITEM_NONE},
        {SPECIES_SPHEAL_ETERNIA, 32, ITEM_NONE}, {SPECIES_SEALEO_ETERNIA, 44, ITEM_NONE},
    };
    bool32 canStop;

    for (u32 k = 0; k < ARRAY_COUNT(evos); k++)
    {
        enum EvolutionMode mode = evos[k][2] ? EVO_MODE_ITEM_USE : EVO_MODE_NORMAL;
        CreateMon(&gParties[B_TRAINER_PLAYER][0], evos[k][0], evos[k][1], 1, OTID_STRUCT_PLAYER_ID);
        EXPECT_EQ(GetEvolutionTargetSpecies(&gParties[B_TRAINER_PLAYER][0], mode, evos[k][2], NULL, &canStop, CHECK_EVO), evos[k][0] + 1);
    }
}

TEST("Tourmaline: package 3 of the forms of Eternia belongs to the originals")
{
    static const u16 orig[] = {
        SPECIES_CARVANHA, SPECIES_SHARPEDO, SPECIES_SWABLU, SPECIES_ALTARIA, SPECIES_ARON, SPECIES_LAIRON, SPECIES_AGGRON, SPECIES_GASTLY, SPECIES_HAUNTER, SPECIES_GENGAR,
        SPECIES_BELDUM, SPECIES_METANG, SPECIES_METAGROSS, SPECIES_WAILMER, SPECIES_WAILORD, SPECIES_SKORUPI, SPECIES_DRAPION,
    };

    for (u32 k = 0; k < ARRAY_COUNT(orig); k++)
    {
        u32 form = SPECIES_CARVANHA_ETERNIA + k;
        const struct SpeciesInfo *a = &gSpeciesInfo[orig[k]], *b = &gSpeciesInfo[form];
        EXPECT(a->formSpeciesIdTable == b->formSpeciesIdTable);
        EXPECT_EQ(b->formSpeciesIdTable[0], orig[k]);
        EXPECT_EQ(SpeciesToNationalPokedexNum(form), SpeciesToNationalPokedexNum(orig[k]));
        EXPECT_EQ(a->baseHP + a->baseAttack + a->baseDefense + a->baseSpeed + a->baseSpAttack + a->baseSpDefense,
                  b->baseHP + b->baseAttack + b->baseDefense + b->baseSpeed + b->baseSpAttack + b->baseSpDefense);
        EXPECT_EQ(a->genderRatio, b->genderRatio);
        EXPECT((u32)b->cryId != CRY_NONE && (u32)a->cryId == (u32)b->cryId); // the voice of the original
        EXPECT(b->frontPic != NULL && b->backPic != NULL && b->overworldData.images != NULL);
    }
    EXPECT_EQ(GetEggSpecies(SPECIES_SHARPEDO_ETERNIA), SPECIES_CARVANHA_ETERNIA);
    EXPECT_EQ(GetEggSpecies(SPECIES_AGGRON_ETERNIA), SPECIES_ARON_ETERNIA);
    EXPECT_EQ(GetEggSpecies(SPECIES_METAGROSS_ETERNIA), SPECIES_BELDUM_ETERNIA);
    EXPECT_EQ(GetEggSpecies(SPECIES_METAGROSS), SPECIES_BELDUM);
}

TEST("Tourmaline: evolutions of the forms of Eternia, package 3")
{
    static const u16 evos[][3] = { // species, level, item
        {SPECIES_SWABLU_ETERNIA, 35, ITEM_NONE}, {SPECIES_ARON_ETERNIA, 32, ITEM_NONE}, {SPECIES_LAIRON_ETERNIA, 32, ITEM_LEAF_STONE}, {SPECIES_GASTLY_ETERNIA, 25, ITEM_NONE},
        {SPECIES_HAUNTER_ETERNIA, 25, ITEM_SHINY_STONE}, {SPECIES_BELDUM_ETERNIA, 20, ITEM_NONE}, {SPECIES_METANG_ETERNIA, 42, ITEM_NONE}, {SPECIES_SKORUPI_ETERNIA, 40, ITEM_NONE},
    };
    bool32 canStop;

    for (u32 k = 0; k < ARRAY_COUNT(evos); k++)
    {
        enum EvolutionMode mode = evos[k][2] ? EVO_MODE_ITEM_USE : EVO_MODE_NORMAL;
        CreateMon(&gParties[B_TRAINER_PLAYER][0], evos[k][0], evos[k][1], 1, OTID_STRUCT_PLAYER_ID);
        EXPECT_EQ(GetEvolutionTargetSpecies(&gParties[B_TRAINER_PLAYER][0], mode, evos[k][2], NULL, &canStop, CHECK_EVO), evos[k][0] + 1);
    }
}

TEST("Tourmaline: Carvanha of Eternia evolves in a sandstorm only")
{
    u32 old = gWeatherPtr->currWeather, shouldEvolve;
    bool32 canStop;
    PARAMETRIZE { shouldEvolve = FALSE; }
    PARAMETRIZE { shouldEvolve = TRUE; }

    gWeatherPtr->currWeather = shouldEvolve ? WEATHER_SANDSTORM : WEATHER_NONE;
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_CARVANHA_ETERNIA, 30, 1, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetEvolutionTargetSpecies(&gParties[B_TRAINER_PLAYER][0], EVO_MODE_NORMAL, ITEM_NONE, NULL, &canStop, CHECK_EVO), shouldEvolve ? SPECIES_SHARPEDO_ETERNIA : SPECIES_NONE);
    gWeatherPtr->currWeather = old;
}

TEST("Tourmaline: Infinite Candy, Infinite Repel and PokeVial are never used up")
{
    static const u16 items[] = { ITEM_INFINITE_CANDY, ITEM_INFINITE_REPEL, ITEM_POKE_VIAL };

    for (u32 k = 0; k < ARRAY_COUNT(items); k++)
    {
        EXPECT(AddBagItem(items[k], 1));
        EXPECT(RemoveBagItem(items[k], 1));
        EXPECT(CheckBagHasItem(items[k], 1));
    }
}

TEST("Tourmaline: the Infinite Repel does not wear off and keeps every level away")
{
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_WOBBUFFET, 5, 1, OTID_STRUCT_PLAYER_ID);
    VarSet(VAR_REPEL_STEP_COUNT, REPEL_ENDLESS);
    for (u32 k = 0; k < 300; k++)
        EXPECT(!UpdateRepelCounter());
    EXPECT_EQ(VarGet(VAR_REPEL_STEP_COUNT), REPEL_ENDLESS);
    EXPECT(!IsWildLevelAllowedByRepel(100));
    VarSet(VAR_REPEL_STEP_COUNT, 0);
    EXPECT(IsWildLevelAllowedByRepel(2));
}

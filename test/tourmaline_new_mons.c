#include "global.h"
#include "battle.h"
#include "event_data.h"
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
        {ITEM_FIRE_STONE, SPECIES_FLAREON}, {ITEM_LEAF_STONE, SPECIES_LEAFEON},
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
    PARAMETRIZE { friendship = 255; move = MOVE_GROWL; expected = SPECIES_SONEON; }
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

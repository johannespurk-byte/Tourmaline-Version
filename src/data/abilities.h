const struct AbilityInfo gAbilitiesInfo[ABILITIES_COUNT] =
{
    [ABILITY_NONE] =
    {
        .name = _("-------"),
        .description = COMPOUND_STRING("No Ability."),
        .aiRating = 0,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
    },

    [ABILITY_STENCH] =
    {
        .name = _("Stench"),
        .description = COMPOUND_STRING("Ups Poison moves."),
        .aiRating = 4,
    },

    [ABILITY_DRIZZLE] =
    {
        .name = _("Drizzle"),
        .description = COMPOUND_STRING("Summons rain in battle."),
        .aiRating = 9,
    },

    [ABILITY_SPEED_BOOST] =
    {
        .name = _("Speed Boost"),
        .description = COMPOUND_STRING("Speed raises every turn."),
        .aiRating = 9,
    },

    [ABILITY_BATTLE_ARMOR] =
    {
        .name = _("Battle Armor"),
        .description = COMPOUND_STRING("No crits, more Defense."),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_STURDY] =
    {
        .name = _("Sturdy"),
        .description = COMPOUND_STRING("Negates 1-hit KO attacks."),
        .aiRating = 6,
        .breakable = TRUE,
    },

    [ABILITY_DAMP] =
    {
        .name = _("Damp"),
        .description = COMPOUND_STRING("Halves Fire damage."),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_LIMBER] =
    {
        .name = _("Limber"),
        .description = COMPOUND_STRING("Prevents paralysis."),
        .aiRating = 3,
        .breakable = TRUE,
    },

    [ABILITY_SAND_VEIL] =
    {
        .name = _("Sand Veil"),
        .description = COMPOUND_STRING("Ups evasion in a sandstorm."),
        .aiRating = 3,
        .breakable = TRUE,
    },

    [ABILITY_STATIC] =
    {
        .name = _("Static"),
        .description = COMPOUND_STRING("May paralyze on contact."),
        .aiRating = 4,
    },

    [ABILITY_VOLT_ABSORB] =
    {
        .name = _("Volt Absorb"),
        .description = COMPOUND_STRING("Restores if hit by Electric."),
        .aiRating = 7,
        .breakable = TRUE,
    },

    [ABILITY_WATER_ABSORB] =
    {
        .name = _("Water Absorb"),
        .description = COMPOUND_STRING("Restores HP if hit by Water."),
        .aiRating = 7,
        .breakable = TRUE,
    },

    [ABILITY_OBLIVIOUS] =
    {
        .name = _("Oblivious"),
        .description = COMPOUND_STRING(
        #if B_OBLIVIOUS_TAUNT >= GEN_6
            "Blocks Attract and Taunt."),
        #else
            "Prevents attraction."),
        #endif
        .aiRating = 2,
        .breakable = TRUE,
    },

    [ABILITY_CLOUD_NINE] =
    {
        .name = _("Cloud Nine"),
        .description = COMPOUND_STRING("Negates weather effects."),
        .aiRating = 5,
    },

    [ABILITY_COMPOUND_EYES] =
    {
        .name = _("Compound Eyes"),
        .description = COMPOUND_STRING("Boosts accuracy."),
        .aiRating = 7,
    },

    [ABILITY_INSOMNIA] =
    {
        .name = _("Insomnia"),
        .description = COMPOUND_STRING("Prevents sleep."),
        .aiRating = 4,
        .breakable = TRUE,
    },

    [ABILITY_COLOR_CHANGE] =
    {
        .name = _("Color Change"),
        .description = COMPOUND_STRING("Changes type to foe's move."),
        .aiRating = 2,
    },

    [ABILITY_IMMUNITY] =
    {
        .name = _("Immunity"),
        .description = COMPOUND_STRING("Prevents poisoning."),
        .aiRating = 4,
        .breakable = TRUE,
    },

    [ABILITY_FLASH_FIRE] =
    {
        .name = _("Flash Fire"),
        .description = COMPOUND_STRING("Powers up Fire if hit by it."),
        .aiRating = 6,
        .breakable = TRUE,
    },

    [ABILITY_SHIELD_DUST] =
    {
        .name = _("Shield Dust"),
        .description = COMPOUND_STRING("Blocks foes' added effects."),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_OWN_TEMPO] =
    {
        .name = _("Own Tempo"),
        .description = COMPOUND_STRING("Prevents confusion."),
        .aiRating = 3,
        .breakable = TRUE,
    },

    [ABILITY_SUCTION_CUPS] =
    {
        .name = _("Suction Cups"),
        .description = COMPOUND_STRING("Can't be forced out."),
        .aiRating = 4,
        .breakable = TRUE,
    },

    [ABILITY_INTIMIDATE] =
    {
        .name = _("Intimidate"),
        .description = COMPOUND_STRING("Lowers foes' Atk on entry."),
        .aiRating = 7,
    },

    [ABILITY_SHADOW_TAG] =
    {
        .name = _("Shadow Tag"),
        .description = COMPOUND_STRING("Prevents the foes' escape."),
        .aiRating = 10,
    },

    [ABILITY_ROUGH_SKIN] =
    {
        .name = _("Rough Skin"),
        .description = COMPOUND_STRING("Damages foe on contact."),
        .aiRating = 6,
    },

    [ABILITY_WONDER_GUARD] =
    {
        .name = _("Wonder Guard"),
        .description = COMPOUND_STRING("Only “supereffective” hits."),
        .aiRating = 10,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .breakable = TRUE,
    },

    [ABILITY_LEVITATE] =
    {
        .name = _("Levitate"),
        .description = COMPOUND_STRING("Floats: Ground immune and a third Flying type."),
        .aiRating = 7,
        .breakable = TRUE,
    },

    [ABILITY_EFFECT_SPORE] =
    {
        .name = _("Effect Spore"),
        .description = COMPOUND_STRING("Contact may psn/slp/par."),
        .aiRating = 4,
    },

    [ABILITY_SYNCHRONIZE] =
    {
        .name = _("Synchronize"),
        .description = COMPOUND_STRING("Passes on brn/par/psn."),
        .aiRating = 4,
    },

    [ABILITY_CLEAR_BODY] =
    {
        .name = _("Clear Body"),
        .description = COMPOUND_STRING("Stats can't be lowered."),
        .aiRating = 4,
        .breakable = TRUE,
    },

    [ABILITY_NATURAL_CURE] =
    {
        .name = _("Natural Cure"),
        .description = COMPOUND_STRING("Heals status upon switch."),
        .aiRating = 7,
    },

    [ABILITY_LIGHTNING_ROD] =
    {
        .name = _("Lightning Rod"),
        .description = COMPOUND_STRING(
        #if B_REDIRECT_ABILITY_IMMUNITY >= GEN_4
            "Draws Electr. to up Sp. Atk."),
        #else
            "Draws Electric moves."),
        #endif
        .aiRating = 7,
        .breakable = TRUE,
    },

    [ABILITY_SERENE_GRACE] =
    {
        .name = _("Serene Grace"),
        .description = COMPOUND_STRING("Promotes added effects."),
        .aiRating = 8,
    },

    [ABILITY_SWIFT_SWIM] =
    {
        .name = _("Swift Swim"),
        .description = COMPOUND_STRING("Boosts Speed in rain."),
        .aiRating = 6,
    },

    [ABILITY_CHLOROPHYLL] =
    {
        .name = _("Chlorophyll"),
        .description = COMPOUND_STRING("Boosts Speed in sunlight."),
        .aiRating = 6,
    },

    [ABILITY_ILLUMINATE] =
    {
        .name = _("Illuminate"),
        .description =
        #if B_ILLUMINATE_EFFECT >= GEN_9
            COMPOUND_STRING("Accuracy can't be lowered."),
        #else
            COMPOUND_STRING("Encounter rate increases."),
        #endif
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_TRACE] =
    {
        .name = _("Trace"),
        .description = COMPOUND_STRING("Copies a foe's Ability."),
        .aiRating = 6,
        .cantBeCopied = TRUE,
        .cantBeTraced = TRUE, //B_UPDATED_ABILITY_DATA >= GEN_4
    },

    [ABILITY_HUGE_POWER] =
    {
        .name = _("Huge Power"),
        .description = COMPOUND_STRING("Doubles Attack."),
        .aiRating = 10,
    },

    [ABILITY_POISON_POINT] =
    {
        .name = _("Poison Point"),
        .description = COMPOUND_STRING("May poison foe on contact."),
        .aiRating = 4,
    },

    [ABILITY_INNER_FOCUS] =
    {
        .name = _("Inner Focus"),
        .description = COMPOUND_STRING("Prevents flinching."),
        .aiRating = 2,
        .breakable = TRUE,
    },

    [ABILITY_MAGMA_ARMOR] =
    {
        .name = _("Magma Armor"),
        .description = COMPOUND_STRING(
        #if B_USE_FROSTBITE
            "Prevents frostbite."),
        #else
            "Prevents freezing."),
        #endif
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_WATER_VEIL] =
    {
        .name = _("Water Veil"),
        .description = COMPOUND_STRING("Prevents burns."),
        .aiRating = 4,
        .breakable = TRUE,
    },

    [ABILITY_MAGNET_PULL] =
    {
        .name = _("Magnet Pull"),
        .description = COMPOUND_STRING("Traps Steel-type foes."),
        .aiRating = 9,
    },

    [ABILITY_SOUNDPROOF] =
    {
        .name = _("Soundproof"),
        .description = COMPOUND_STRING("Avoids sound-based moves."),
        .aiRating = 4,
        .breakable = TRUE,
    },

    [ABILITY_RAIN_DISH] =
    {
        .name = _("Rain Dish"),
        .description = COMPOUND_STRING("Slight HP recovery in rain."),
        .aiRating = 3,
    },

    [ABILITY_SAND_STREAM] =
    {
        .name = _("Sand Stream"),
        .description = COMPOUND_STRING("Summons a sandstorm."),
        .aiRating = 9,
    },

    [ABILITY_PRESSURE] =
    {
        .name = _("Pressure"),
        .description = COMPOUND_STRING("Raises foe's PP usage."),
        .aiRating = 5,
    },

    [ABILITY_THICK_FAT] =
    {
        .name = _("Thick Fat"),
        .description = COMPOUND_STRING("Halves Fire and Ice damage."),
        .aiRating = 7,
        .breakable = TRUE,
    },

    [ABILITY_EARLY_BIRD] =
    {
        .name = _("Early Bird"),
        .description = COMPOUND_STRING("Awakens twice as fast."),
        .aiRating = 4,
    },

    [ABILITY_FLAME_BODY] =
    {
        .name = _("Flame Body"),
        .description = COMPOUND_STRING("May burn foe on contact."),
        .aiRating = 4,
    },

    [ABILITY_RUN_AWAY] =
    {
        .name = _("Run Away"),
        .description = COMPOUND_STRING("Faster when in a pinch."),
        .aiRating = 4,
    },

    [ABILITY_KEEN_EYE] =
    {
        .name = _("Keen Eye"),
        .description = COMPOUND_STRING("Accuracy can't be lowered."),
        .aiRating = 1,
        .breakable = TRUE,
    },

    [ABILITY_HYPER_CUTTER] =
    {
        .name = _("Hyper Cutter"),
        .description = COMPOUND_STRING("Attack can't be lowered."),
        .aiRating = 3,
        .breakable = TRUE,
    },

    [ABILITY_PICKUP] =
    {
        .name = _("Pickup"),
        .description = COMPOUND_STRING("May pick up items."),
        .aiRating = 1,
    },

    [ABILITY_TRUANT] =
    {
        .name = _("Truant"),
        .description = COMPOUND_STRING("Loafs every second turn."),
        .aiRating = -2,
        .cantBeOverwritten = TRUE,
    },

    [ABILITY_HUSTLE] =
    {
        .name = _("Hustle"),
        .description = COMPOUND_STRING("Trades accuracy for power."),
        .aiRating = 7,
    },

    [ABILITY_CUTE_CHARM] =
    {
        .name = _("Cute Charm"),
        .description = COMPOUND_STRING("May infatuate on contact."),
        .aiRating = 2,
    },

    [ABILITY_PLUS] =
    {
        .name = _("Plus"),
        .description =
        #if B_PLUS_MINUS_INTERACTION >= GEN_5
            COMPOUND_STRING("Ups Sp. Atk with Minus."),
        #else
            COMPOUND_STRING("Plus or Minus ups Sp. Atk."),
        #endif
        .aiRating = 5,
    },

    [ABILITY_MINUS] =
    {
        .name = _("Minus"),
        .description =
        #if B_PLUS_MINUS_INTERACTION >= GEN_5
            COMPOUND_STRING("Ups Sp. Atk with Plus."),
        #else
            COMPOUND_STRING("Plus or Minus ups Sp. Atk."),
        #endif
        .aiRating = 5,
    },

    [ABILITY_FORECAST] =
    {
        .name = _("Forecast"),
        .description = COMPOUND_STRING("Changes with the weather."),
        .aiRating = 6,
        .cantBeCopied = TRUE,
        .cantBeTraced = B_UPDATED_ABILITY_DATA >= GEN_4,
        .failsOnImposter = B_UPDATED_ABILITY_DATA >= GEN_5,
    },

    [ABILITY_STICKY_HOLD] =
    {
        .name = _("Sticky Hold"),
        .description = COMPOUND_STRING("Held item can't be removed."),
        .aiRating = 3,
        .breakable = TRUE,
    },

    [ABILITY_SHED_SKIN] =
    {
        .name = _("Shed Skin"),
        .description = COMPOUND_STRING("May heal status problems."),
        .aiRating = 7,
    },

    [ABILITY_GUTS] =
    {
        .name = _("Guts"),
        .description = COMPOUND_STRING("Boosts Attack if statused."),
        .aiRating = 6,
    },

    [ABILITY_MARVEL_SCALE] =
    {
        .name = _("Marvel Scale"),
        .description = COMPOUND_STRING("Ups Defense if statused."),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_LIQUID_OOZE] =
    {
        .name = _("Liquid Ooze"),
        .description = COMPOUND_STRING("Damages HP-draining foes."),
        .aiRating = 3,
    },

    [ABILITY_OVERGROW] =
    {
        .name = _("Overgrow"),
        .description = COMPOUND_STRING("Grass up, more in a pinch."),
        .aiRating = 5,
    },

    [ABILITY_BLAZE] =
    {
        .name = _("Blaze"),
        .description = COMPOUND_STRING("Fire up, more in a pinch."),
        .aiRating = 5,
    },

    [ABILITY_TORRENT] =
    {
        .name = _("Torrent"),
        .description = COMPOUND_STRING("Water up, more in a pinch."),
        .aiRating = 5,
    },

    [ABILITY_SWARM] =
    {
        .name = _("Swarm"),
        .description = COMPOUND_STRING("Bug up, more in a pinch."),
        .aiRating = 5,
    },

    [ABILITY_ROCK_HEAD] =
    {
        .name = _("Rock Head"),
        .description = COMPOUND_STRING("Prevents recoil damage."),
        .aiRating = 5,
    },

    [ABILITY_DROUGHT] =
    {
        .name = _("Drought"),
        .description = COMPOUND_STRING("Summons sunlight in battle."),
        .aiRating = 9,
    },

    [ABILITY_ARENA_TRAP] =
    {
        .name = _("Arena Trap"),
        .description = COMPOUND_STRING("Prevents foes from fleeing."),
        .aiRating = 9,
    },

    [ABILITY_VITAL_SPIRIT] =
    {
        .name = _("Vital Spirit"),
        .description = COMPOUND_STRING("Prevents sleep."),
        .aiRating = 4,
        .breakable = TRUE,
    },

    [ABILITY_WHITE_SMOKE] =
    {
        .name = _("White Smoke"),
        .description = COMPOUND_STRING("Stats can't be lowered."),
        .aiRating = 4,
        .breakable = TRUE,
    },

    [ABILITY_PURE_POWER] =
    {
        .name = _("Pure Power"),
        .description = COMPOUND_STRING("Doubles Attack."),
        .aiRating = 10,
    },

    [ABILITY_SHELL_ARMOR] =
    {
        .name = _("Shell Armor"),
        .description = COMPOUND_STRING("No crits, more Sp. Def."),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_AIR_LOCK] =
    {
        .name = _("Air Lock"),
        .description = COMPOUND_STRING("Negates weather effects."),
        .aiRating = 5,
    },

    [ABILITY_TANGLED_FEET] =
    {
        .name = _("Tangled Feet"),
        .description = COMPOUND_STRING("Faster when confused."),
        .aiRating = 4,
        .breakable = TRUE,
    },

    [ABILITY_MOTOR_DRIVE] =
    {
        .name = _("Motor Drive"),
        .description = COMPOUND_STRING("Ups Speed if hit by Electr."),
        .aiRating = 6,
        .breakable = TRUE,
    },

    [ABILITY_RIVALRY] =
    {
        .name = _("Rivalry"),
        .description = COMPOUND_STRING("Stronger vs same gender."),
        .aiRating = 1,
    },

    [ABILITY_STEADFAST] =
    {
        .name = _("Steadfast"),
        .description = COMPOUND_STRING("Flinching raises Speed."),
        .aiRating = 2,
    },

    [ABILITY_SNOW_CLOAK] =
    {
        .name = _("Snow Cloak"),
        .description = COMPOUND_STRING(
        #if B_PREFERRED_ICE_WEATHER == B_ICE_WEATHER_HAIL
            "Boosts evasion in hail."),
        #elif B_PREFERRED_ICE_WEATHER == B_ICE_WEATHER_SNOW
            "Boosts evasion in snow."),
        #else
            "Ups evasion in hail or snow."),
        #endif
        .aiRating = 3,
        .breakable = TRUE,
    },

    [ABILITY_GLUTTONY] =
    {
        .name = _("Gluttony"),
        .description = COMPOUND_STRING("Eats Berries at half HP."),
        .aiRating = 3,
    },

    [ABILITY_ANGER_POINT] =
    {
        .name = _("Anger Point"),
        .description = COMPOUND_STRING("Maxes Attack when crit."),
        .aiRating = 4,
    },

    [ABILITY_UNBURDEN] =
    {
        .name = _("Unburden"),
        .description = COMPOUND_STRING("Item loss boosts Speed."),
        .aiRating = 7,
    },

    [ABILITY_HEATPROOF] =
    {
        .name = _("Heatproof"),
        .description = COMPOUND_STRING("Halves Fire-type damage."),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_SIMPLE] =
    {
        .name = _("Simple"),
        .description = COMPOUND_STRING("Doubles stat changes."),
        .aiRating = 8,
        .breakable = TRUE,
    },

    [ABILITY_DRY_SKIN] =
    {
        .name = _("Dry Skin"),
        .description = COMPOUND_STRING("Heat hurts, Water restores."),
        .aiRating = 6,
        .breakable = TRUE,
    },

    [ABILITY_DOWNLOAD] =
    {
        .name = _("Download"),
        .description = COMPOUND_STRING("Ups offense based on foe."),
        .aiRating = 7,
    },

    [ABILITY_IRON_FIST] =
    {
        .name = _("Iron Fist"),
        .description = COMPOUND_STRING("Powers up punching moves."),
        .aiRating = 6,
    },

    [ABILITY_POISON_HEAL] =
    {
        .name = _("Poison Heal"),
        .description = COMPOUND_STRING("Restores HP if poisoned."),
        .aiRating = 8,
    },

    [ABILITY_ADAPTABILITY] =
    {
        .name = _("Adaptability"),
        .description = COMPOUND_STRING("Powers up same-type moves."),
        .aiRating = 8,
    },

    [ABILITY_SKILL_LINK] =
    {
        .name = _("Skill Link"),
        .description = COMPOUND_STRING("Maxes multistrike hits."),
        .aiRating = 7,
    },

    [ABILITY_HYDRATION] =
    {
        .name = _("Hydration"),
        .description = COMPOUND_STRING("Cures status in rain."),
        .aiRating = 4,
    },

    [ABILITY_SOLAR_POWER] =
    {
        .name = _("Solar Power"),
        .description = COMPOUND_STRING("Sunlight boosts, but hurts."),
        .aiRating = 3,
    },

    [ABILITY_QUICK_FEET] =
    {
        .name = _("Quick Feet"),
        .description = COMPOUND_STRING("Boosts Speed if statused."),
        .aiRating = 5,
    },

    [ABILITY_NORMALIZE] =
    {
        .name = _("Normalize"),
        .description = COMPOUND_STRING("Moves become Normal-type."),
        .aiRating = -1,
    },

    [ABILITY_SNIPER] =
    {
        .name = _("Sniper"),
        .description = COMPOUND_STRING("Powers up critical hits."),
        .aiRating = 3,
    },

    [ABILITY_MAGIC_GUARD] =
    {
        .name = _("Magic Guard"),
        .description = COMPOUND_STRING("Only damaged by attacks."),
        .aiRating = 9,
    },

    [ABILITY_NO_GUARD] =
    {
        .name = _("No Guard"),
        .description = COMPOUND_STRING("Ensures all attacks land."),
        .aiRating = 8,
    },

    [ABILITY_STALL] =
    {
        .name = _("Stall"),
        .description = COMPOUND_STRING("Moves last, but tougher."),
        .aiRating = 4,
    },

    [ABILITY_TECHNICIAN] =
    {
        .name = _("Technician"),
        .description = COMPOUND_STRING("Powers up weak moves."),
        .aiRating = 8,
    },

    [ABILITY_LEAF_GUARD] =
    {
        .name = _("Leaf Guard"),
        .description = COMPOUND_STRING("Heals and guards in sun."),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_KLUTZ] =
    {
        .name = _("Klutz"),
        .description = COMPOUND_STRING("No item, but stronger."),
        .aiRating = 5,
    },

    [ABILITY_MOLD_BREAKER] =
    {
        .name = _("Mold Breaker"),
        .description = COMPOUND_STRING("Moves ignore Abilities."),
        .aiRating = 7,
    },

    [ABILITY_SUPER_LUCK] =
    {
        .name = _("Super Luck"),
        .description = COMPOUND_STRING("Raises critical-hit ratio."),
        .aiRating = 3,
    },

    [ABILITY_AFTERMATH] =
    {
        .name = _("Aftermath"),
        .description = COMPOUND_STRING("Fainting damages the foe."),
        .aiRating = 5,
    },

    [ABILITY_ANTICIPATION] =
    {
        .name = _("Anticipation"),
        .description = COMPOUND_STRING("Raises Sp. Def."),
        .aiRating = 5,
    },

    [ABILITY_FOREWARN] =
    {
        .name = _("Forewarn"),
        .description = COMPOUND_STRING("Sp. Atk up at full HP."),
        .aiRating = 5,
    },

    [ABILITY_UNAWARE] =
    {
        .name = _("Unaware"),
        .description = COMPOUND_STRING("Ignores foes' stat changes."),
        .aiRating = 6,
        .breakable = TRUE,
    },

    [ABILITY_TINTED_LENS] =
    {
        .name = _("Tinted Lens"),
        .description = COMPOUND_STRING("Ups “not very effective”."),
        .aiRating = 7,
    },

    [ABILITY_FILTER] =
    {
        .name = _("Filter"),
        .description = COMPOUND_STRING("Weakens “supereffective”."),
        .aiRating = 6,
        .breakable = TRUE,
    },

    [ABILITY_SLOW_START] =
    {
        .name = _("Quick Start"),
        .description = COMPOUND_STRING("Atk and Speed up early."),
        .aiRating = 7,
    },

    [ABILITY_SCRAPPY] =
    {
        .name = _("Scrappy"),
        .description = COMPOUND_STRING("Normal & Fight. hit Ghosts."),
        .aiRating = 6,
    },

    [ABILITY_STORM_DRAIN] =
    {
        .name = _("Storm Drain"),
        .description = COMPOUND_STRING(
        #if B_REDIRECT_ABILITY_IMMUNITY >= GEN_4
            "Draws Water to up Sp. Atk."),
        #else
            "Draws Water-type moves."),
        #endif
        .aiRating = 7,
        .breakable = TRUE,
    },

    [ABILITY_ICE_BODY] =
    {
        .name = _("Ice Body"),
        .description = COMPOUND_STRING(
        #if B_PREFERRED_ICE_WEATHER == B_ICE_WEATHER_HAIL
            "Slight HP recovery in hail."),
        #elif B_PREFERRED_ICE_WEATHER == B_ICE_WEATHER_SNOW
            "Slight HP recovery in snow."),
        #else
            "HP recovery in hail or snow."),
        #endif
        .aiRating = 3,
    },

    [ABILITY_SOLID_ROCK] =
    {
        .name = _("Solid Rock"),
        .description = COMPOUND_STRING("Weakens “supereffective”."),
        .aiRating = 6,
        .breakable = TRUE,
    },

    [ABILITY_SNOW_WARNING] =
    {
        .name = _("Snow Warning"),
    #if B_SNOW_WARNING >= GEN_9
        .description = COMPOUND_STRING("Summons snow in battle."),
    #else
        .description = COMPOUND_STRING("Summons hail in battle."),
    #endif
        .aiRating = 8,
    },

    [ABILITY_HONEY_GATHER] =
    {
        .name = _("Honey Gather"),
        .description = COMPOUND_STRING("Heals HP every turn."),
        .aiRating = 6,
    },

    [ABILITY_FRISK] =
    {
        .name = _("Frisk"),
        .description = COMPOUND_STRING("Checks a foe's held item."),
        .aiRating = 3,
    },

    [ABILITY_RECKLESS] =
    {
        .name = _("Reckless"),
        .description = COMPOUND_STRING("Powers up recoil moves."),
        .aiRating = 6,
    },

    [ABILITY_MULTITYPE] =
    {
        .name = _("Multitype"),
        .description = COMPOUND_STRING("Matches Plate or Z-Crystal."),
        .aiRating = 8,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .cantBeSuppressed = TRUE,
        .cantBeOverwritten = TRUE,
        .failsOnImposter = B_UPDATED_ABILITY_DATA >= GEN_5,
    },

    [ABILITY_FLOWER_GIFT] =
    {
        .name = _("Flower Gift"),
        .description = COMPOUND_STRING("Sun ups allies' Atk & Sp.Def."),
        .aiRating = 4,
        .cantBeCopied = TRUE,
        .cantBeTraced = B_UPDATED_ABILITY_DATA >= GEN_5,
        .breakable = TRUE,
    },

    [ABILITY_BAD_DREAMS] =
    {
        .name = _("Bad Dreams"),
        .description = COMPOUND_STRING("Damages sleeping foes."),
        .aiRating = 4,
    },

    [ABILITY_PICKPOCKET] =
    {
        .name = _("Pickpocket"),
        .description = COMPOUND_STRING("Steals foe's item if hit."),
        .aiRating = 3,
    },

    [ABILITY_SHEER_FORCE] =
    {
        .name = _("Sheer Force"),
        .description = COMPOUND_STRING("Trades effects for power."),
        .aiRating = 8,
    },

    [ABILITY_CONTRARY] =
    {
        .name = _("Contrary"),
        .description = COMPOUND_STRING("Reverses stat changes."),
        .aiRating = 8,
        .breakable = TRUE,
    },

    [ABILITY_UNNERVE] =
    {
        .name = _("Unnerve"),
        .description = COMPOUND_STRING("Foes can't eat Berries."),
        .aiRating = 3,
    },

    [ABILITY_DEFIANT] =
    {
        .name = _("Defiant"),
        .description = COMPOUND_STRING("Stat-lowering ups Attack."),
        .aiRating = 5,
    },

    [ABILITY_DEFEATIST] =
    {
        .name = _("Defeatist"),
        .description = COMPOUND_STRING("Speed doubles in a pinch."),
        .aiRating = 5,
    },

    [ABILITY_CURSED_BODY] =
    {
        .name = _("Cursed Body"),
        .description = COMPOUND_STRING("Contact may disable move."),
        .aiRating = 4,
    },

    [ABILITY_HEALER] =
    {
        .name = _("Healer"),
        .description = COMPOUND_STRING("Heals itself each turn."),
        .aiRating = 5,
    },

    [ABILITY_FRIEND_GUARD] =
    {
        .name = _("Friend Guard"),
        .description = COMPOUND_STRING("Reduces damage to allies."),
        .aiRating = 0,
        .breakable = TRUE,
    },

    [ABILITY_WEAK_ARMOR] =
    {
        .name = _("Weak Armor"),
        .description = COMPOUND_STRING("Hits change Def and Speed."),
        .aiRating = 2,
    },

    [ABILITY_HEAVY_METAL] =
    {
        .name = _("Heavy Metal"),
        .description = COMPOUND_STRING("Heavy and tougher."),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_LIGHT_METAL] =
    {
        .name = _("Light Metal"),
        .description = COMPOUND_STRING("Light and faster."),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_MULTISCALE] =
    {
        .name = _("Multiscale"),
        .description = COMPOUND_STRING("Reduces damage at full HP."),
        .aiRating = 8,
        .breakable = TRUE,
    },

    [ABILITY_TOXIC_BOOST] =
    {
        .name = _("Toxic Boost"),
        .description = COMPOUND_STRING("Boosts Attack if poisoned."),
        .aiRating = 6,
    },

    [ABILITY_FLARE_BOOST] =
    {
        .name = _("Flare Boost"),
        .description = COMPOUND_STRING("Boosts Sp. Atk if burned."),
        .aiRating = 5,
    },

    [ABILITY_HARVEST] =
    {
        .name = _("Harvest"),
        .description = COMPOUND_STRING("May create another Berry."),
        .aiRating = 5,
    },

    [ABILITY_TELEPATHY] =
    {
        .name = _("Telepathy"),
        .description = COMPOUND_STRING("Dodges ally's attacks."),
        .aiRating = 0,
        .breakable = TRUE,
    },

    [ABILITY_MOODY] =
    {
        .name = _("Moody"),
        .description = COMPOUND_STRING("Stats change every turn."),
        .aiRating = 10,
    },

    [ABILITY_OVERCOAT] =
    {
        .name = _("Overcoat"),
        .description = COMPOUND_STRING(
        #if B_POWDER_OVERCOAT >= GEN_6
            "Blocks weather and powder."),
        #else
            "Prevents weather damage."),
        #endif
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_POISON_TOUCH] =
    {
        .name = _("Poison Touch"),
        .description = COMPOUND_STRING("Contact moves may poison."),
        .aiRating = 4,
    },

    [ABILITY_REGENERATOR] =
    {
        .name = _("Regenerator"),
        .description = COMPOUND_STRING("Restores HP upon switch."),
        .aiRating = 8,
    },

    [ABILITY_BIG_PECKS] =
    {
        .name = _("Big Pecks"),
        .description = COMPOUND_STRING("Ups Flying moves."),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_SAND_RUSH] =
    {
        .name = _("Sand Rush"),
        .description = COMPOUND_STRING("Ups Speed in a sandstorm."),
        .aiRating = 6,
    },

    [ABILITY_WONDER_SKIN] =
    {
        .name = _("Wonder Skin"),
        .description = COMPOUND_STRING("May avoid status moves."),
        .aiRating = 4,
        .breakable = TRUE,
    },

    [ABILITY_ANALYTIC] =
    {
        .name = _("Analytic"),
        .description = COMPOUND_STRING("Boosts power if last to act."),
        .aiRating = 5,
    },

    [ABILITY_ILLUSION] =
    {
        .name = _("Illusion"),
        .description = COMPOUND_STRING("Disguises as a partner."),
        .aiRating = 8,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
    },

    [ABILITY_IMPOSTER] =
    {
        .name = _("Imposter"),
        .description = COMPOUND_STRING("Transforms into the foe."),
        .aiRating = 9,
        .cantBeCopied = TRUE,
        .cantBeTraced = TRUE,
    },

    [ABILITY_INFILTRATOR] =
    {
        .name = _("Infiltrator"),
        .description = COMPOUND_STRING("Passes through barriers."),
        .aiRating = 6,
    },

    [ABILITY_MUMMY] =
    {
        .name = _("Mummy"),
        .description = COMPOUND_STRING("Ability spreads on contact."),
        .aiRating = 5,
    },

    [ABILITY_MOXIE] =
    {
        .name = _("Moxie"),
        .description = COMPOUND_STRING("Raises Attack after KOs."),
        .aiRating = 7,
    },

    [ABILITY_JUSTIFIED] =
    {
        .name = _("Justified"),
        .description = COMPOUND_STRING("Ups Attack if hit by Dark."),
        .aiRating = 4,
    },

    [ABILITY_RATTLED] =
    {
        .name = _("Rattled"),
        .description = COMPOUND_STRING("Raises Speed when scared."),
        .aiRating = 3,
    },

    [ABILITY_MAGIC_BOUNCE] =
    {
        .name = _("Magic Bounce"),
        .description = COMPOUND_STRING("Reflects status moves."),
        .aiRating = 9,
        .breakable = TRUE,
    },

    [ABILITY_SAP_SIPPER] =
    {
        .name = _("Sap Sipper"),
        .description = COMPOUND_STRING("Ups Attack if hit by Grass."),
        .aiRating = 7,
        .breakable = TRUE,
    },

    [ABILITY_PRANKSTER] =
    {
        .name = _("Prankster"),
        .description = COMPOUND_STRING("Status moves have priority."),
        .aiRating = 8,
    },

    [ABILITY_SAND_FORCE] =
    {
        .name = _("Sand Force"),
        .description = COMPOUND_STRING("Powers up in a sandstorm."),
        .aiRating = 4,
    },

    [ABILITY_IRON_BARBS] =
    {
        .name = _("Iron Barbs"),
        .description = COMPOUND_STRING("Damages foe on contact."),
        .aiRating = 6,
    },

    [ABILITY_ZEN_MODE] =
    {
        .name = _("Zen Mode"),
        .description = COMPOUND_STRING("Changes shape at half HP."),
        .aiRating = -1,
        .cantBeCopied = TRUE,
        .cantBeSwapped = B_UPDATED_ABILITY_DATA >= GEN_7,
        .cantBeTraced = TRUE,
        .cantBeSuppressed = B_UPDATED_ABILITY_DATA >= GEN_7,
        .cantBeOverwritten = B_UPDATED_ABILITY_DATA >= GEN_7,
        .failsOnImposter = TRUE,
    },

    [ABILITY_VICTORY_STAR] =
    {
        .name = _("Victory Star"),
        .description = COMPOUND_STRING("Boosts allies' accuracy."),
        .aiRating = 6,
    },

    [ABILITY_TURBOBLAZE] =
    {
        .name = _("Turboblaze"),
        .description = COMPOUND_STRING("Moves ignore Abilities."),
        .aiRating = 7,
    },

    [ABILITY_TERAVOLT] =
    {
        .name = _("Teravolt"),
        .description = COMPOUND_STRING("Moves ignore Abilities."),
        .aiRating = 7,
    },

    [ABILITY_AROMA_VEIL] =
    {
        .name = _("Aroma Veil"),
        .description = COMPOUND_STRING("Allies can't be move-bound."),
        .aiRating = 3,
        .breakable = TRUE,
    },

    [ABILITY_FLOWER_VEIL] =
    {
        .name = _("Flower Veil"),
        .description = COMPOUND_STRING("Mist for Grass-type allies."),
        .aiRating = 0,
        .breakable = TRUE,
    },

    [ABILITY_CHEEK_POUCH] =
    {
        .name = _("Cheek Pouch"),
        .description = COMPOUND_STRING("Eating a Berry restores HP."),
        .aiRating = 4,
    },

    [ABILITY_PROTEAN] =
    {
        .name = _("Protean"),
        .description = COMPOUND_STRING("Changes type to used move."),
        .aiRating = 8,
    },

    [ABILITY_FUR_COAT] =
    {
        .name = _("Fur Coat"),
        .description = COMPOUND_STRING("Halves physical damage."),
        .aiRating = 7,
        .breakable = TRUE,
    },

    [ABILITY_MAGICIAN] =
    {
        .name = _("Magician"),
        .description = COMPOUND_STRING("Steals the foe's held item."),
        .aiRating = 3,
    },

    [ABILITY_BULLETPROOF] =
    {
        .name = _("Bulletproof"),
        .description = COMPOUND_STRING("Blocks ball and bomb moves."),
        .breakable = TRUE,
        .aiRating = 7,
    },

    [ABILITY_COMPETITIVE] =
    {
        .name = _("Competitive"),
        .description = COMPOUND_STRING("Stat-lowering ups Sp. Atk."),
        .aiRating = 5,
    },

    [ABILITY_STRONG_JAW] =
    {
        .name = _("Strong Jaw"),
        .description = COMPOUND_STRING("Boosts biting moves."),
        .aiRating = 6,
    },

    [ABILITY_REFRIGERATE] =
    {
        .name = _("Refrigerate"),
        .description = COMPOUND_STRING("Normal moves become Ice."),
        .aiRating = 8,
    },

    [ABILITY_SWEET_VEIL] =
    {
        .name = _("Sweet Veil"),
        .description = COMPOUND_STRING("Protects allies from sleep."),
        .aiRating = 4,
        .breakable = TRUE,
    },

    [ABILITY_STANCE_CHANGE] =
    {
        .name = _("Stance Change"),
        .description = COMPOUND_STRING("Swaps Forme as it battles."),
        .aiRating = 10,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .cantBeSuppressed = TRUE,
        .cantBeOverwritten = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_GALE_WINGS] =
    {
        .name = _("Gale Wings"),
        .description = COMPOUND_STRING("Flying moves have priority."),
        .aiRating = 6,
    },

    [ABILITY_MEGA_LAUNCHER] =
    {
        .name = _("Mega Launcher"),
        .description = COMPOUND_STRING("Powers up pulse moves."),
        .aiRating = 7,
    },

    [ABILITY_GRASS_PELT] =
    {
        .name = _("Grass Pelt"),
        .description = COMPOUND_STRING("Grassy Terrain ups Defense."),
        .aiRating = 2,
        .breakable = TRUE,
    },

    [ABILITY_SYMBIOSIS] =
    {
        .name = _("Symbiosis"),
        .description = COMPOUND_STRING("Passes held item to ally."),
        .aiRating = 0,
    },

    [ABILITY_TOUGH_CLAWS] =
    {
        .name = _("Tough Claws"),
        .description = COMPOUND_STRING("Powers up contact moves."),
        .aiRating = 7,
    },

    [ABILITY_PIXILATE] =
    {
        .name = _("Pixilate"),
        .description = COMPOUND_STRING("Normal moves become Fairy."),
        .aiRating = 8,
    },

    [ABILITY_GOOEY] =
    {
        .name = _("Gooey"),
        .description = COMPOUND_STRING("Contact lowers foe's Speed."),
        .aiRating = 5,
    },

    [ABILITY_AERILATE] =
    {
        .name = _("Aerilate"),
        .description = COMPOUND_STRING("Normal moves become Flying."),
        .aiRating = 8,
    },

    [ABILITY_PARENTAL_BOND] =
    {
        .name = _("Parental Bond"),
        .description = COMPOUND_STRING("Parent & child each attack."),
        .aiRating = 10,
    },

    [ABILITY_DARK_AURA] =
    {
        .name = _("Dark Aura"),
        .description = COMPOUND_STRING("Ups all Dark-type moves."),
        .aiRating = 6,
        .breakable = B_UPDATED_ABILITY_DATA < GEN_8,
    },

    [ABILITY_FAIRY_AURA] =
    {
        .name = _("Fairy Aura"),
        .description = COMPOUND_STRING("Ups all Fairy-type moves."),
        .aiRating = 6,
        .breakable = B_UPDATED_ABILITY_DATA < GEN_8,
    },

    [ABILITY_AURA_BREAK] =
    {
        .name = _("Aura Break"),
        .description = COMPOUND_STRING("Reverses Aura Abilities."),
        .aiRating = 3,
        .breakable = TRUE,
    },

    [ABILITY_PRIMORDIAL_SEA] =
    {
        .name = _("Primordial Sea"),
        .description = COMPOUND_STRING("Summons heavy rain."),
        .aiRating = 10,
    },

    [ABILITY_DESOLATE_LAND] =
    {
        .name = _("Desolate Land"),
        .description = COMPOUND_STRING("Summons extreme sunlight."),
        .aiRating = 10,
    },

    [ABILITY_DELTA_STREAM] =
    {
        .name = _("Delta Stream"),
        .description = COMPOUND_STRING("Summons strong winds."),
        .aiRating = 10,
    },

    [ABILITY_STAMINA] =
    {
        .name = _("Stamina"),
        .description = COMPOUND_STRING("Raises Defense when hit."),
        .aiRating = 6,
    },

    [ABILITY_WIMP_OUT] =
    {
        .name = _("Wimp Out"),
        .description = COMPOUND_STRING("Switches out at half HP."),
        .aiRating = 3,
    },

    [ABILITY_EMERGENCY_EXIT] =
    {
        .name = _("Emergency Exit"),
        .description = COMPOUND_STRING("Switches out at half HP."),
        .aiRating = 3,
    },

    [ABILITY_WATER_COMPACTION] =
    {
        .name = _("Water Compaction"),
        .description = COMPOUND_STRING("Ups Defense if hit by Water."),
        .aiRating = 4,
    },

    [ABILITY_MERCILESS] =
    {
        .name = _("Merciless"),
        .description = COMPOUND_STRING("Critical hits poisoned foes."),
        .aiRating = 4,
    },

    [ABILITY_SHIELDS_DOWN] =
    {
        .name = _("Shields Down"),
        .description = COMPOUND_STRING("Shell breaks at half HP."),
        .aiRating = 6,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .cantBeSuppressed = TRUE,
        .cantBeOverwritten = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_STAKEOUT] =
    {
        .name = _("Stakeout"),
        .description = COMPOUND_STRING("Stronger on foe's switch in."),
        .aiRating = 6,
    },

    [ABILITY_WATER_BUBBLE] =
    {
        .name = _("Water Bubble"),
        .description = COMPOUND_STRING("Guards from Fire and burns."),
        .aiRating = 8,
        .breakable = TRUE,
    },

    [ABILITY_STEELWORKER] =
    {
        .name = _("Steelworker"),
        .description = COMPOUND_STRING("Ups Steel-type moves."),
        .aiRating = 6,
    },

    [ABILITY_BERSERK] =
    {
        .name = _("Berserk"),
        .description = COMPOUND_STRING("Boosts Sp. Atk at half HP."),
        .aiRating = 5,
    },

    [ABILITY_SLUSH_RUSH] =
    {
        .name = _("Slush Rush"),
        .description = COMPOUND_STRING(
        #if B_PREFERRED_ICE_WEATHER == B_ICE_WEATHER_HAIL
            "Boosts Speed in hail."),
        #elif B_PREFERRED_ICE_WEATHER == B_ICE_WEATHER_SNOW
            "Boosts Speed in snow."),
        #else
            "Ups Speed in hail or snow."),
        #endif
        .aiRating = 5,
    },

    [ABILITY_LONG_REACH] =
    {
        .name = _("Long Reach"),
        .description = COMPOUND_STRING("Moves don't make contact."),
        .aiRating = 3,
    },

    [ABILITY_LIQUID_VOICE] =
    {
        .name = _("Liquid Voice"),
        .description = COMPOUND_STRING("Sound moves become Water."),
        .aiRating = 5,
    },

    [ABILITY_TRIAGE] =
    {
        .name = _("Triage"),
        .description = COMPOUND_STRING("Healing moves have priority."),
        .aiRating = 7,
    },

    [ABILITY_GALVANIZE] =
    {
        .name = _("Galvanize"),
        .description = COMPOUND_STRING("Normal moves turn Electric."),
        .aiRating = 8,
    },

    [ABILITY_SURGE_SURFER] =
    {
        .name = _("Surge Surfer"),
        .description = COMPOUND_STRING("Electric Terrain ups Speed."),
        .aiRating = 4,
    },

    [ABILITY_SCHOOLING] =
    {
        .name = _("Schooling"),
        .description = COMPOUND_STRING("Forms a school at high HP."),
        .aiRating = 6,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .cantBeSuppressed = TRUE,
        .cantBeOverwritten = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_DISGUISE] =
    {
        .name = _("Disguise"),
        .description = COMPOUND_STRING("Shroud protects once."),
        .aiRating = 8,
        .breakable = TRUE,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .cantBeSuppressed = TRUE,
        .cantBeOverwritten = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_BATTLE_BOND] =
    {
        .name = _("Battle Bond"),
        .description = COMPOUND_STRING("Changes form after a KO."),
        .aiRating = 6,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .cantBeSuppressed = TRUE,
        .cantBeOverwritten = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_POWER_CONSTRUCT] =
    {
        .name = _("Power Construct"),
        .description = COMPOUND_STRING("Changes Forme at half HP."),
        .aiRating = 10,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .cantBeSuppressed = TRUE,
        .cantBeOverwritten = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_CORROSION] =
    {
        .name = _("Corrosion"),
        .description = COMPOUND_STRING("Can poison Steel & Poison."),
        .aiRating = 5,
    },

    [ABILITY_COMATOSE] =
    {
        .name = _("Comatose"),
        .description = COMPOUND_STRING("Always drowsing."),
        .aiRating = 6,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .cantBeSuppressed = TRUE,
        .cantBeOverwritten = TRUE,
    },

    [ABILITY_QUEENLY_MAJESTY] =
    {
        .name = _("Queenly Majesty"),
        .description = COMPOUND_STRING("Allies block priority moves."),
        .aiRating = 6,
        .breakable = TRUE,
    },

    [ABILITY_INNARDS_OUT] =
    {
        .name = _("Innards Out"),
        .description = COMPOUND_STRING("Damages the foe if KO'd."),
        .aiRating = 5,
    },

    [ABILITY_DANCER] =
    {
        .name = _("Dancer"),
        .description = COMPOUND_STRING("Dances along with others."),
        .aiRating = 5,
    },

    [ABILITY_BATTERY] =
    {
        .name = _("Battery"),
        .description = COMPOUND_STRING("Boosts ally's Sp. Atk."),
        .aiRating = 0,
    },

    [ABILITY_FLUFFY] =
    {
        .name = _("Fluffy"),
        .description = COMPOUND_STRING("Halves contact, heat hurts."),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_DAZZLING] =
    {
        .name = _("Dazzling"),
        .description = COMPOUND_STRING("Allies block priority moves."),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_SOUL_HEART] =
    {
        .name = _("Soul-Heart"),
        .description = COMPOUND_STRING("Others fainting ups Sp. Atk."),
        .aiRating = 7,
    },

    [ABILITY_TANGLING_HAIR] =
    {
        .name = _("Tangling Hair"),
        .description = COMPOUND_STRING("Contact lowers foe's Speed."),
        .aiRating = 5,
    },

    [ABILITY_RECEIVER] =
    {
        .name = _("Receiver"),
        .description = COMPOUND_STRING("Copies fainted ally Ability."),
        .aiRating = 0,
        .cantBeCopied = TRUE,
        .cantBeTraced = TRUE,
    },

    [ABILITY_POWER_OF_ALCHEMY] =
    {
        .name = _("Power Of Alchemy"),
        .description = COMPOUND_STRING("Copies fainted ally Ability."),
        .aiRating = 0,
        .cantBeCopied = TRUE,
        .cantBeTraced = TRUE,
    },

    [ABILITY_BEAST_BOOST] =
    {
        .name = _("Beast Boost"),
        .description = COMPOUND_STRING("Raises best stat after KOs."),
        .aiRating = 7,
    },

    [ABILITY_RKS_SYSTEM] =
    {
        .name = _("RKS System"),
        .description = COMPOUND_STRING("Matches held memory's type."),
        .aiRating = 8,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .cantBeSuppressed = TRUE,
        .cantBeOverwritten = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_ELECTRIC_SURGE] =
    {
        .name = _("Electric Surge"),
        .description = COMPOUND_STRING("Makes the field electrified."),
        .aiRating = 8,
    },

    [ABILITY_PSYCHIC_SURGE] =
    {
        .name = _("Psychic Surge"),
        .description = COMPOUND_STRING("Makes the field weird."),
        .aiRating = 8,
    },

    [ABILITY_TOXIC_SURGE] =
    {
        .name = _("Toxic Surge"),
        .description = COMPOUND_STRING("Makes the field toxic."),
        .aiRating = 8,
    },

    [ABILITY_MAGMA_SURGE] =
    {
        .name = _("Magma Surge"),
        .description = COMPOUND_STRING("Covers the field in magma."),
        .aiRating = 8,
    },

    [ABILITY_STORM_BRINGER] =
    {
        .name = _("Storm Bringer"),
        .description = COMPOUND_STRING("Summons a thunderstorm."),
        .aiRating = 8,
    },

    [ABILITY_AURORA_GLOW] =
    {
        .name = _("Aurora Glow"),
        .description = COMPOUND_STRING("Summons an aurora."),
        .aiRating = 8,
    },

    [ABILITY_ECLIPSE_CALL] =
    {
        .name = _("Eclipse Call"),
        .description = COMPOUND_STRING("Summons an eclipse."),
        .aiRating = 8,
    },

    [ABILITY_EMBER_SOUL] =
    {
        .name = _("Ember Soul"),
        .description = COMPOUND_STRING("Gives it the Fire type as a third type."),
        .aiRating = 6,
    },

    [ABILITY_TIDE_SOUL] =
    {
        .name = _("Tide Soul"),
        .description = COMPOUND_STRING("Gives it the Water type as a third type."),
        .aiRating = 6,
    },

    [ABILITY_GROVE_SOUL] =
    {
        .name = _("Grove Soul"),
        .description = COMPOUND_STRING("Gives it the Grass type as a third type."),
        .aiRating = 6,
    },

    [ABILITY_SPARK_SOUL] =
    {
        .name = _("Spark Soul"),
        .description = COMPOUND_STRING("Gives it the Electric type as a third type."),
        .aiRating = 6,
    },

    [ABILITY_FROST_SOUL] =
    {
        .name = _("Frost Soul"),
        .description = COMPOUND_STRING("Gives it the Ice type as a third type."),
        .aiRating = 6,
    },

    [ABILITY_WARRIOR_SOUL] =
    {
        .name = _("Warrior Soul"),
        .description = COMPOUND_STRING("Gives it the Fighting type as a third type."),
        .aiRating = 6,
    },

    [ABILITY_VENOM_SOUL] =
    {
        .name = _("Venom Soul"),
        .description = COMPOUND_STRING("Gives it the Poison type as a third type."),
        .aiRating = 6,
    },

    [ABILITY_EARTH_SOUL] =
    {
        .name = _("Earth Soul"),
        .description = COMPOUND_STRING("Gives it the Ground type as a third type."),
        .aiRating = 6,
    },

    [ABILITY_SKY_SOUL] =
    {
        .name = _("Sky Soul"),
        .description = COMPOUND_STRING("Gives it the Flying type as a third type."),
        .aiRating = 6,
    },

    [ABILITY_PSI_SOUL] =
    {
        .name = _("Psi Soul"),
        .description = COMPOUND_STRING("Gives it the Psychic type as a third type."),
        .aiRating = 6,
    },

    [ABILITY_SWARM_SOUL] =
    {
        .name = _("Swarm Soul"),
        .description = COMPOUND_STRING("Gives it the Bug type as a third type."),
        .aiRating = 6,
    },

    [ABILITY_STONE_SOUL] =
    {
        .name = _("Stone Soul"),
        .description = COMPOUND_STRING("Gives it the Rock type as a third type."),
        .aiRating = 6,
    },

    [ABILITY_PHANTOM_SOUL] =
    {
        .name = _("Phantom Soul"),
        .description = COMPOUND_STRING("Gives it the Ghost type as a third type."),
        .aiRating = 6,
    },

    [ABILITY_DRAGON_SOUL] =
    {
        .name = _("Dragon Soul"),
        .description = COMPOUND_STRING("Gives it the Dragon type as a third type."),
        .aiRating = 6,
    },

    [ABILITY_SHADE_SOUL] =
    {
        .name = _("Shade Soul"),
        .description = COMPOUND_STRING("Gives it the Dark type as a third type."),
        .aiRating = 6,
    },

    [ABILITY_STEEL_SOUL] =
    {
        .name = _("Steel Soul"),
        .description = COMPOUND_STRING("Gives it the Steel type as a third type."),
        .aiRating = 6,
    },

    [ABILITY_FAE_SOUL] =
    {
        .name = _("Fae Soul"),
        .description = COMPOUND_STRING("Gives it the Fairy type as a third type."),
        .aiRating = 6,
    },

    [ABILITY_ECHO_SOUL] =
    {
        .name = _("Echo Soul"),
        .description = COMPOUND_STRING("Gives it the Sound type as a third type."),
        .aiRating = 6,
    },

    [ABILITY_PSI_OVERLORD] =
    {
        .name = _("Psi Overlord"),
        .description = COMPOUND_STRING("Psychic moves and super effective hits are stronger."),
        .aiRating = 9,
    },

    [ABILITY_ORIGIN_GENE] =
    {
        .name = _("Origin Gene"),
        .description = COMPOUND_STRING("Raises Attack and Sp. Atk when it enters battle."),
        .aiRating = 9,
    },

    [ABILITY_GLACIAL_WINGS] =
    {
        .name = _("Glacial Wings"),
        .description = COMPOUND_STRING("Stronger Ice moves; takes less from Fire and Rock."),
        .aiRating = 9,
    },

    [ABILITY_THUNDER_WINGS] =
    {
        .name = _("Thunder Wings"),
        .description = COMPOUND_STRING("Stronger Electric moves; its hits may paralyze."),
        .aiRating = 9,
    },

    [ABILITY_PHOENIX_FLAME] =
    {
        .name = _("Phoenix Flame"),
        .description = COMPOUND_STRING("Stronger Fire moves; heals a little every turn."),
        .aiRating = 9,
    },

    [ABILITY_STORM_GUARDIAN] =
    {
        .name = _("Storm Guardian"),
        .description = COMPOUND_STRING("Takes much less damage, above all from special moves."),
        .aiRating = 9,
    },

    [ABILITY_HOLY_PHOENIX] =
    {
        .name = _("Holy Phoenix"),
        .description = COMPOUND_STRING("Heals every turn and cannot get a status problem."),
        .aiRating = 9,
    },

    [ABILITY_THUNDER_BEAST] =
    {
        .name = _("Thunder Beast"),
        .description = COMPOUND_STRING("Stronger Electric moves, which go first at full HP."),
        .aiRating = 9,
    },

    [ABILITY_VOLCANO_BEAST] =
    {
        .name = _("Volcano Beast"),
        .description = COMPOUND_STRING("Stronger Fire moves; a KO raises its Attack."),
        .aiRating = 9,
    },

    [ABILITY_PURE_SPRING] =
    {
        .name = _("Pure Spring"),
        .description = COMPOUND_STRING("Stronger Water moves and no status problems."),
        .aiRating = 9,
    },

    [ABILITY_TIME_BLOOM] =
    {
        .name = _("Time Bloom"),
        .description = COMPOUND_STRING("Stronger Grass moves; heals every turn."),
        .aiRating = 9,
    },

    [ABILITY_LIVING_STONE] =
    {
        .name = _("Living Stone"),
        .description = COMPOUND_STRING("Stronger Rock moves; takes less physical damage."),
        .aiRating = 9,
    },

    [ABILITY_LIVING_ICE] =
    {
        .name = _("Living Ice"),
        .description = COMPOUND_STRING("Stronger Ice moves; takes less special damage."),
        .aiRating = 9,
    },

    [ABILITY_LIVING_STEEL] =
    {
        .name = _("Living Steel"),
        .description = COMPOUND_STRING("Takes less damage from every attack."),
        .aiRating = 9,
    },

    [ABILITY_EON_SHIELD] =
    {
        .name = _("Eon Shield"),
        .description = COMPOUND_STRING("Takes less special damage and heals every turn."),
        .aiRating = 9,
    },

    [ABILITY_EON_LANCE] =
    {
        .name = _("Eon Lance"),
        .description = COMPOUND_STRING("Powers up Dragon and Psychic moves."),
        .aiRating = 9,
    },

    [ABILITY_WISH_STAR] =
    {
        .name = _("Wish Star"),
        .description = COMPOUND_STRING("Powers up Steel and Psychic moves."),
        .aiRating = 9,
    },

    [ABILITY_COSMIC_VIRUS] =
    {
        .name = _("Cosmic Virus"),
        .description = COMPOUND_STRING("Raises Speed on entry; super effective hits hurt more."),
        .aiRating = 9,
    },

    [ABILITY_TIME_LORD] =
    {
        .name = _("Time Lord"),
        .description = COMPOUND_STRING("Powers up Dragon and Steel moves."),
        .aiRating = 9,
    },

    [ABILITY_SPACE_LORD] =
    {
        .name = _("Space Lord"),
        .description = COMPOUND_STRING("Powers up Dragon and Water moves."),
        .aiRating = 9,
    },

    [ABILITY_SHADOW_LORD] =
    {
        .name = _("Shadow Lord"),
        .description = COMPOUND_STRING("Powers up Ghost and Dragon moves."),
        .aiRating = 9,
    },

    [ABILITY_MAGMA_CORE] =
    {
        .name = _("Magma Core"),
        .description = COMPOUND_STRING("Stronger Fire moves; takes less from Water and Ground."),
        .aiRating = 9,
    },

    [ABILITY_LUNAR_VEIL] =
    {
        .name = _("Lunar Veil"),
        .description = COMPOUND_STRING("Takes less special damage and cannot fall asleep."),
        .aiRating = 9,
    },

    [ABILITY_NIGHTMARE_LORD] =
    {
        .name = _("Nightmare Lord"),
        .description = COMPOUND_STRING("Stronger Dark moves; its hits may put foes to sleep."),
        .aiRating = 9,
    },

    [ABILITY_MIND_KEEPER] =
    {
        .name = _("Mind Keeper"),
        .description = COMPOUND_STRING("Takes less damage from every attack."),
        .aiRating = 9,
    },

    [ABILITY_HEART_KEEPER] =
    {
        .name = _("Heart Keeper"),
        .description = COMPOUND_STRING("Heals every turn and cannot get a status problem."),
        .aiRating = 9,
    },

    [ABILITY_WILL_KEEPER] =
    {
        .name = _("Will Keeper"),
        .description = COMPOUND_STRING("Stronger Psychic moves; raises Speed on entry."),
        .aiRating = 9,
    },

    [ABILITY_SWORD_OATH] =
    {
        .name = _("Sword Oath"),
        .description = COMPOUND_STRING("Stronger slicing moves; a KO raises its Attack."),
        .aiRating = 9,
    },

    [ABILITY_PHOENIX_ASH] =
    {
        .name = _("Phoenix Ash"),
        .description = COMPOUND_STRING("Once per battle, rises again with full HP instead of fainting."),
        .aiRating = 10,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
    },

    [ABILITY_PHANTOM_MIRAGE] =
    {
        .name = _("Phantom Mirage"),
        .description = COMPOUND_STRING("The first hit after entering misses. Stronger Ghost moves."),
        .aiRating = 8,
        .breakable = TRUE,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
    },

    [ABILITY_X_RAY_EYES] =
    {
        .name = _("X-Ray Eyes"),
        .description = COMPOUND_STRING("Sees the foes' items. Its moves ignore their abilities."),
        .aiRating = 7,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
    },

    [ABILITY_ENLIGHTEN] =
    {
        .name = _("Enlighten"),
        .description = COMPOUND_STRING("After a status move, its next attack is 1.5x stronger."),
        .aiRating = 6,
    },

    [ABILITY_FROSTFIRE] =
    {
        .name = _("Frostfire"),
        .description = COMPOUND_STRING("Fire may freeze, Ice may burn. Takes half Fire/Ice damage."),
        .aiRating = 7,
        .breakable = TRUE,
    },

    [ABILITY_VENOM_GILLS] =
    {
        .name = _("Venom Gills"),
        .description = COMPOUND_STRING("Contact may badly poison. Its Water moves may poison."),
        .aiRating = 6,
    },

    [ABILITY_SOUND_CASCADE] =
    {
        .name = _("Sound Cascade"),
        .description = COMPOUND_STRING("Sound moves in a row grow stronger each time."),
        .aiRating = 7,
    },

    [ABILITY_FROST_PLAGUE] =
    {
        .name = _("Frost Plague"),
        .description = COMPOUND_STRING("Poison and Ice moves are strong against Steel."),
        .aiRating = 8,
    },

    [ABILITY_CHARGED_WEB] =
    {
        .name = _("Charged Web"),
        .description = COMPOUND_STRING("Lays a Sticky Web around the foes that can't be removed."),
        .aiRating = 8,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
    },

    [ABILITY_MISTY_SURGE] =
    {
        .name = _("Misty Surge"),
        .description = COMPOUND_STRING("Makes the field misty."),
        .aiRating = 8,
    },

    [ABILITY_GRASSY_SURGE] =
    {
        .name = _("Grassy Surge"),
        .description = COMPOUND_STRING("Makes the field grassy."),
        .aiRating = 8,
    },

    [ABILITY_FULL_METAL_BODY] =
    {
        .name = _("Full Metal Body"),
        .description = COMPOUND_STRING("Stats can't be lowered."),
        .aiRating = 4,
    },

    [ABILITY_SHADOW_SHIELD] =
    {
        .name = _("Shadow Shield"),
        .description = COMPOUND_STRING("Reduces damage at full HP."),
        .aiRating = 8,
    },

    [ABILITY_PRISM_ARMOR] =
    {
        .name = _("Prism Armor"),
        .description = COMPOUND_STRING("Weakens “supereffective”."),
        .aiRating = 6,
    },

    [ABILITY_NEUROFORCE] =
    {
        .name = _("Neuroforce"),
        .description = COMPOUND_STRING("Ups “supereffective” hits."),
        .aiRating = 6,
    },

    [ABILITY_INTREPID_SWORD] =
    {
        .name = _("Intrepid Sword"),
        .description = COMPOUND_STRING(
        #if B_INTREPID_SWORD >= GEN_9
            "Ups Attack on entry once."),
        #else
            "Raises Attack on entry."),
        #endif
        .aiRating = 3,
    },

    [ABILITY_DAUNTLESS_SHIELD] =
    {
        .name = _("Dauntless Shield"),
        .description = COMPOUND_STRING(
        #if B_DAUNTLESS_SHIELD >= GEN_9
            "Ups Defense on entry once."),
        #else
            "Raises Defense on entry."),
        #endif
        .aiRating = 3,
    },

    [ABILITY_LIBERO] =
    {
        .name = _("Libero"),
        .description = COMPOUND_STRING("Changes type to used move."),
    },

    [ABILITY_BALL_FETCH] =
    {
        .name = _("Ball Fetch"),
        .description = COMPOUND_STRING("Ups ball and bomb moves."),
        .aiRating = 5,
    },

    [ABILITY_COTTON_DOWN] =
    {
        .name = _("Cotton Down"),
        .description = COMPOUND_STRING("Lowers others' Speed if hit."),
        .aiRating = 3,
    },

    [ABILITY_PROPELLER_TAIL] =
    {
        .name = _("Propeller Tail"),
        .description = COMPOUND_STRING("Ignores foes' move-drawing."),
        .aiRating = 2,
    },

    [ABILITY_MIRROR_ARMOR] =
    {
        .name = _("Mirror Armor"),
        .description = COMPOUND_STRING("Bounces stat-lowering."),
        .aiRating = 6,
        .breakable = TRUE,
    },

    [ABILITY_GULP_MISSILE] =
    {
        .name = _("Gulp Missile"),
        .description = COMPOUND_STRING("Spits when hit after Dive."),
        .aiRating = 3,
        .cantBeSwapped = B_UPDATED_ABILITY_DATA < GEN_9,
        .cantBeCopied = B_UPDATED_ABILITY_DATA < GEN_9,
        .cantBeTraced = B_UPDATED_ABILITY_DATA < GEN_9,
        .cantBeSuppressed = TRUE,
        .cantBeOverwritten = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_STALWART] =
    {
        .name = _("Stalwart"),
        .description = COMPOUND_STRING("Ignores foes' move-drawing."),
        .aiRating = 2,
    },

    [ABILITY_STEAM_ENGINE] =
    {
        .name = _("Steam Engine"),
        .description = COMPOUND_STRING("Fire & Water hits up Speed."),
        .aiRating = 3,
    },

    [ABILITY_PUNK_ROCK] =
    {
        .name = _("Punk Rock"),
        .description = COMPOUND_STRING("Boosts and resists sound."),
        .aiRating = 2,
        .breakable = TRUE,
    },

    [ABILITY_SAND_SPIT] =
    {
        .name = _("Sand Spit"),
        .description = COMPOUND_STRING("Summons a sandstorm if hit."),
        .aiRating = 5,
    },

    [ABILITY_ICE_SCALES] =
    {
        .name = _("Ice Scales"),
        .description = COMPOUND_STRING("Halves special damage."),
        .aiRating = 7,
        .breakable = TRUE,
    },

    [ABILITY_RIPEN] =
    {
        .name = _("Ripen"),
        .description = COMPOUND_STRING("Doubles Berry effects."),
        .aiRating = 4,
    },

    [ABILITY_ICE_FACE] =
    {
        .name = _("Ice Face"),
        .description = COMPOUND_STRING(
        #if B_PREFERRED_ICE_WEATHER == B_ICE_WEATHER_HAIL
            "Hail renews one free hit."),
        #elif B_PREFERRED_ICE_WEATHER == B_ICE_WEATHER_SNOW
            "Snow renews one free hit."),
        #else
            "Hail & snow renew free hit."),
        #endif
        .aiRating = 4,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .cantBeSuppressed = TRUE,
        .cantBeOverwritten = TRUE,
        .breakable = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_POWER_SPOT] =
    {
        .name = _("Power Spot"),
        .description = COMPOUND_STRING("Powers up ally's moves."),
        .aiRating = 2,
    },

    [ABILITY_MIMICRY] =
    {
        .name = _("Mimicry"),
        .description = COMPOUND_STRING("Changes type on terrain."),
        .aiRating = 2,
    },

    [ABILITY_SCREEN_CLEANER] =
    {
        .name = _("Screen Cleaner"),
        .description = COMPOUND_STRING("Nullifies barriers on entry."),
        .aiRating = 3,
    },

    [ABILITY_STEELY_SPIRIT] =
    {
        .name = _("Steely Spirit"),
        .description = COMPOUND_STRING("Ups allies' Steel moves."),
        .aiRating = 2,
    },

    [ABILITY_PERISH_BODY] =
    {
        .name = _("Perish Body"),
        .description = COMPOUND_STRING("Foe faints in 3 turns if hit."),
        .aiRating = -1,
    },

    [ABILITY_WANDERING_SPIRIT] =
    {
        .name = _("Wandering Spirit"),
        .description = COMPOUND_STRING("Swaps Abilities on contact."),
        .aiRating = 2,
    },

    [ABILITY_GORILLA_TACTICS] =
    {
        .name = _("Gorilla Tactics"),
        .description = COMPOUND_STRING("Ups Attack and locks move."),
        .aiRating = 4,
    },

    [ABILITY_NEUTRALIZING_GAS] =
    {
        .name = _("Neutralizing Gas"),
        .description = COMPOUND_STRING("Nullifies others' Abilities."),
        .aiRating = 5,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_PASTEL_VEIL] =
    {
        .name = _("Pastel Veil"),
        .description = COMPOUND_STRING("Allies can't be poisoned."),
        .aiRating = 4,
        .breakable = TRUE,
    },

    [ABILITY_HUNGER_SWITCH] =
    {
        .name = _("Hunger Switch"),
        .description = COMPOUND_STRING("Changes form every turn."),
        .aiRating = 2,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_QUICK_DRAW] =
    {
        .name = _("Quick Draw"),
        .description = COMPOUND_STRING("Occasionally moves first."),
        .aiRating = 4,
    },

    [ABILITY_UNSEEN_FIST] =
    {
        .name = _("Unseen Fist"),
        .description = COMPOUND_STRING("Contact evades protection."),
        .aiRating = 6,
    },

    [ABILITY_CURIOUS_MEDICINE] =
    {
        .name = _("Curious Medicine"),
        .description = COMPOUND_STRING("Removes ally stat changes."),
        .aiRating = 3,
    },

    [ABILITY_TRANSISTOR] =
    {
        .name = _("Transistor"),
        .description = COMPOUND_STRING("Ups Electric-type moves."),
        .aiRating = 6,
    },

    [ABILITY_DRAGONS_MAW] =
    {
        .name = _("Dragon's Maw"),
        .description = COMPOUND_STRING("Ups Dragon-type moves."),
        .aiRating = 6,
    },

    [ABILITY_CHILLING_NEIGH] =
    {
        .name = _("Chilling Neigh"),
        .description = COMPOUND_STRING("Raises Attack after KOs."),
        .aiRating = 7,
    },

    [ABILITY_GRIM_NEIGH] =
    {
        .name = _("Grim Neigh"),
        .description = COMPOUND_STRING("Raises Sp. Atk after KOs."),
        .aiRating = 7,
    },

    [ABILITY_AS_ONE_ICE_RIDER] =
    {
        .name = _("As One"),
        .description = COMPOUND_STRING("Unnerve and Chilling Neigh."),
        .aiRating = 10,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .cantBeSuppressed = TRUE,
        .cantBeOverwritten = TRUE,
    },

    [ABILITY_AS_ONE_SHADOW_RIDER] =
    {
        .name = _("As One"),
        .description = COMPOUND_STRING("Unnerve and Grim Neigh."),
        .aiRating = 10,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .cantBeSuppressed = TRUE,
        .cantBeOverwritten = TRUE,
    },

    [ABILITY_LINGERING_AROMA] =
    {
        .name = _("Lingering Aroma"),
        .description = COMPOUND_STRING("Ability spreads on contact."),
        .aiRating = 5,
    },

    [ABILITY_SEED_SOWER] =
    {
        .name = _("Seed Sower"),
        .description = COMPOUND_STRING("Makes field grassy if hit."),
        .aiRating = 5,
    },

    [ABILITY_THERMAL_EXCHANGE] =
    {
        .name = _("Thermal Exchange"),
        .description = COMPOUND_STRING("Ups Attack if hit by Fire."),
        .aiRating = 4,
        .breakable = TRUE,
    },

    [ABILITY_ANGER_SHELL] =
    {
        .name = _("Anger Shell"),
        .description = COMPOUND_STRING("Changes stats at half HP."),
        .aiRating = 3,
    },

    [ABILITY_PURIFYING_SALT] =
    {
        .name = _("Purifying Salt"),
        .description = COMPOUND_STRING("Guards from status & Ghost."),
        .aiRating = 6,
        .breakable = TRUE,
    },

    [ABILITY_WELL_BAKED_BODY] =
    {
        .name = _("Well-Baked Body"),
        .description = COMPOUND_STRING("Ups Defense if hit by Fire."),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_WIND_RIDER] =
    {
        .name = _("Wind Rider"),
        .description = COMPOUND_STRING("Wind moves raise Attack."),
        .aiRating = 4,
        .breakable = TRUE,
    },

    [ABILITY_GUARD_DOG] =
    {
        .name = _("Guard Dog"),
        .description = COMPOUND_STRING("Raises Atk if intimidated."),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_ROCKY_PAYLOAD] =
    {
        .name = _("Rocky Payload"),
        .description = COMPOUND_STRING("Powers up Rock-type moves."),
        .aiRating = 6,
    },

    [ABILITY_WIND_POWER] =
    {
        .name = _("Wind Power"),
        .description = COMPOUND_STRING("Gets charged if hit by wind."),
        .aiRating = 4,
    },

    [ABILITY_ZERO_TO_HERO] =
    {
        .name = _("Zero to Hero"),
        .description = COMPOUND_STRING("Changes form upon switch."),
        .aiRating = 10,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .cantBeSuppressed = TRUE,
        .cantBeOverwritten = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_COMMANDER] =
    {
        .name = _("Commander"),
        .description = COMPOUND_STRING("Commands from ally Dondozo."),
        .aiRating = 10,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
    },

    [ABILITY_ELECTROMORPHOSIS] =
    {
        .name = _("Electromorphosis"),
        .description = COMPOUND_STRING("Becomes charged when hit."),
        .aiRating = 5,
    },

    [ABILITY_PROTOSYNTHESIS] =
    {
        .name = _("Protosynthesis"),
        .description = COMPOUND_STRING("Sunlight boosts best stat."),
        .aiRating = 7,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_QUARK_DRIVE] =
    {
        .name = _("Quark Drive"),
        .description = COMPOUND_STRING("Electr. field ups best stat."),
        .aiRating = 7,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_GOOD_AS_GOLD] =
    {
        .name = _("Good as Gold"),
        .description = COMPOUND_STRING("Immunity to status moves."),
        .aiRating = 8,
        .breakable = TRUE,
    },

    [ABILITY_VESSEL_OF_RUIN] =
    {
        .name = _("Vessel of Ruin"),
        .description = COMPOUND_STRING("Reduces others' Sp. Atk."),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_SWORD_OF_RUIN] =
    {
        .name = _("Sword of Ruin"),
        .description = COMPOUND_STRING("Reduces others' Defense."),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_TABLETS_OF_RUIN] =
    {
        .name = _("Tablets of Ruin"),
        .description = COMPOUND_STRING("Reduces others' Attack."),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_BEADS_OF_RUIN] =
    {
        .name = _("Beads of Ruin"),
        .description = COMPOUND_STRING("Reduces others' Sp. Def."),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_ORICHALCUM_PULSE] =
    {
        .name = _("Orichalcum Pulse"),
        .description = COMPOUND_STRING("Summons sun and ups Atk."),
        .aiRating = 8,
    },

    [ABILITY_HADRON_ENGINE] =
    {
        .name = _("Hadron Engine"),
        .description = COMPOUND_STRING("Electr. Surge & ups Sp. Atk."),
        .aiRating = 8,
    },

    [ABILITY_OPPORTUNIST] =
    {
        .name = _("Opportunist"),
        .description = COMPOUND_STRING("Copies a foe's stat boost."),
        .aiRating = 5,
    },

    [ABILITY_CUD_CHEW] =
    {
        .name = _("Cud Chew"),
        .description = COMPOUND_STRING("Eats Berry again next turn."),
        .aiRating = 4,
    },

    [ABILITY_SHARPNESS] =
    {
        .name = _("Sharpness"),
        .description = COMPOUND_STRING("Powers up slicing moves."),
        .aiRating = 7,
    },

    [ABILITY_SUPREME_OVERLORD] =
    {
        .name = _("Supreme Overlord"),
        .description = COMPOUND_STRING("Fainted partners up power."),
        .aiRating = 6,
    },

    [ABILITY_COSTAR] =
    {
        .name = _("Costar"),
        .description = COMPOUND_STRING("Copies ally's stat changes."),
        .aiRating = 5,
    },

    [ABILITY_TOXIC_DEBRIS] =
    {
        .name = _("Toxic Debris"),
        .description = COMPOUND_STRING("Lays poison spikes if hit."),
        .aiRating = 4,
    },

    [ABILITY_ARMOR_TAIL] =
    {
        .name = _("Armor Tail"),
        .description = COMPOUND_STRING("Allies block priority moves."),
        .aiRating = 5,
        .breakable = TRUE,
    },

    [ABILITY_EARTH_EATER] =
    {
        .name = _("Earth Eater"),
        .description = COMPOUND_STRING("Restores if hit by Ground."),
        .aiRating = 7,
        .breakable = TRUE,
    },

    [ABILITY_MYCELIUM_MIGHT] =
    {
        .name = _("Mycelium Might"),
        .description = COMPOUND_STRING("Status moves can't fail."),
        .aiRating = 2,
    },

    [ABILITY_HOSPITALITY] =
    {
        .name = _("Hospitality"),
        .description = COMPOUND_STRING("Restores ally's HP on entry."),
        .aiRating = 5,
    },

    [ABILITY_MINDS_EYE] =
    {
        .name = _("Mind's Eye"),
        .description = COMPOUND_STRING("Grants Foresight."),
        .aiRating = 8,
        .breakable = TRUE,
    },

    [ABILITY_EMBODY_ASPECT_TEAL_MASK] =
    {
        .name = _("Embody Aspect"),
        .description = COMPOUND_STRING("Terastal raises Speed."),
        .aiRating = 6,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_EMBODY_ASPECT_HEARTHFLAME_MASK] =
    {
        .name = _("Embody Aspect"),
        .description = COMPOUND_STRING("Terastal raises Attack."),
        .aiRating = 6,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_EMBODY_ASPECT_WELLSPRING_MASK] =
    {
        .name = _("Embody Aspect"),
        .description = COMPOUND_STRING("Terastal raises Sp. Def."),
        .aiRating = 6,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_EMBODY_ASPECT_CORNERSTONE_MASK] =
    {
        .name = _("Embody Aspect"),
        .description = COMPOUND_STRING("Terastal raises Defense."),
        .aiRating = 6,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_TOXIC_CHAIN] =
    {
        .name = _("Toxic Chain"),
        .description = COMPOUND_STRING("Attacks may badly poison."),
        .aiRating = 8,
    },

    [ABILITY_SUPERSWEET_SYRUP] =
    {
        .name = _("Supersweet Syrup"),
        .description = COMPOUND_STRING("Lowers foes' evasion once."),
        .aiRating = 5,
    },

    [ABILITY_TERA_SHIFT] =
    {
        .name = _("Tera Shift"),
        .description = COMPOUND_STRING("Changes form on entry."),
        .aiRating = 10,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .cantBeSuppressed = TRUE,
        .cantBeOverwritten = TRUE,
        .failsOnImposter = TRUE,
    },

    [ABILITY_TERA_SHELL] =
    {
        .name = _("Tera Shell"),
        .description = COMPOUND_STRING("Resists all types at full HP."),
        .aiRating = 10,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
        .breakable = TRUE,
    },

    [ABILITY_TERAFORM_ZERO] =
    {
        .name = _("Teraform Zero"),
        .description = COMPOUND_STRING("Zeroes weather and terrain."),
        .aiRating = 10,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
    },

    [ABILITY_POISON_PUPPETEER] =
    {
        .name = _("Poison Puppeteer"),
        .description = COMPOUND_STRING("Poisoning also confuses."),
        .aiRating = 8,
        .cantBeCopied = TRUE,
        .cantBeSwapped = TRUE,
        .cantBeTraced = TRUE,
    },

    [ABILITY_PIERCING_DRILL] =
    {
        .name = _("Piercing Drill"),
        .description = COMPOUND_STRING("Contact evades protection."),
    },

    [ABILITY_DRAGONIZE] =
    {
        .name = _("Dragonize"),
        .description = COMPOUND_STRING("Normal moves turn Dragon."),
    },

    [ABILITY_EELEVATE] =
    {
        .name = _("Eelevate"),
        .description = COMPOUND_STRING("Levitate and Beast Boost."),
    },

    [ABILITY_314] =
    {
        .name = _("-------"),
        .description = COMPOUND_STRING("No special ability."),
    },

    [ABILITY_MEGA_SOL] =
    {
        .name = _("Mega Sol"),
        .description = COMPOUND_STRING("Acts like under sun."),
    },

    [ABILITY_FIRE_MANE] =
    {
        .name = _("Fire Mane"),
        .description = COMPOUND_STRING("Ups Fire-type moves."),
    },

    [ABILITY_317] =
    {
        .name = _("-------"),
        .description = COMPOUND_STRING("No special ability."),
    },

    [ABILITY_SPICY_SPRAY] =
    {
        .name = _("Spicy Spray"),
        .description = COMPOUND_STRING("Burns the foe when damaged."),
    },

    [ABILITY_AURA_GUARD] =
    {
        .name = _("Aura Guard"),
        .description = COMPOUND_STRING("Halves damage from contact."),
    },

    // Tourmaline
    [ABILITY_SPEARHEAD] =
    {
        .name = _("Spearhead"),
        .description = COMPOUND_STRING("Ups horn and jab moves."),
        .aiRating = 7,
    },
    [ABILITY_MIND_MENACE] =
    {
        .name = _("Mind Menace"),
        .description = COMPOUND_STRING("Lowers the foes' Sp. Atk."),
        .aiRating = 7,
    },

    [ABILITY_CHILLING_GAZE] =
    {
        .name = _("Chilling Gaze"),
        .description = COMPOUND_STRING("Lowers the foes' Speed."),
        .aiRating = 7,
    },

    [ABILITY_CRUSHING_GLARE] =
    {
        .name = _("Crushing Glare"),
        .description = COMPOUND_STRING("Lowers the foes' Defense."),
        .aiRating = 7,
    },

    [ABILITY_HEX_GLARE] =
    {
        .name = _("Hex Glare"),
        .description = COMPOUND_STRING("Lowers the foes' Sp. Def."),
        .aiRating = 7,
    },

    [ABILITY_DAZZLE_GLOW] =
    {
        .name = _("Dazzle Glow"),
        .description = COMPOUND_STRING("Lowers the foes' accuracy."),
        .aiRating = 7,
    },

    [ABILITY_DREAD_AURA] =
    {
        .name = _("Dread Aura"),
        .description = COMPOUND_STRING("Lowers foes' Atk and Sp. Atk."),
        .aiRating = 9,
    },

    [ABILITY_ARCANE_SPARK] =
    {
        .name = _("Arcane Spark"),
        .description = COMPOUND_STRING("Ups Sp. Atk on entry."),
        .aiRating = 6,
    },

    [ABILITY_WARD_SPIRIT] =
    {
        .name = _("Ward Spirit"),
        .description = COMPOUND_STRING("Ups Sp. Def on entry."),
        .aiRating = 6,
    },

    [ABILITY_SPRINT_START] =
    {
        .name = _("Sprint Start"),
        .description = COMPOUND_STRING("Ups Speed on entry."),
        .aiRating = 6,
    },

    [ABILITY_PURE_FORCE] =
    {
        .name = _("Pure Force"),
        .description = COMPOUND_STRING("Powers up Normal moves."),
        .aiRating = 7,
    },

    [ABILITY_KINDLING] =
    {
        .name = _("Kindling"),
        .description = COMPOUND_STRING("Powers up Fire moves."),
        .aiRating = 7,
    },

    [ABILITY_TIDAL_HEART] =
    {
        .name = _("Tidal Heart"),
        .description = COMPOUND_STRING("Powers up Water moves."),
        .aiRating = 7,
    },

    [ABILITY_VERDANT_HEART] =
    {
        .name = _("Verdant Heart"),
        .description = COMPOUND_STRING("Powers up Grass moves."),
        .aiRating = 7,
    },

    [ABILITY_FROST_HEART] =
    {
        .name = _("Frost Heart"),
        .description = COMPOUND_STRING("Powers up Ice moves."),
        .aiRating = 7,
    },

    [ABILITY_MARTIAL_SPIRIT] =
    {
        .name = _("Martial Spirit"),
        .description = COMPOUND_STRING("Powers up Fighting moves."),
        .aiRating = 7,
    },

    [ABILITY_VENOM_GLAND] =
    {
        .name = _("Venom Gland"),
        .description = COMPOUND_STRING("Powers up Poison moves."),
        .aiRating = 7,
    },

    [ABILITY_BEDROCK_POWER] =
    {
        .name = _("Bedrock Power"),
        .description = COMPOUND_STRING("Powers up Ground moves."),
        .aiRating = 7,
    },

    [ABILITY_SKY_LORD] =
    {
        .name = _("Sky Lord"),
        .description = COMPOUND_STRING("Powers up Flying moves."),
        .aiRating = 7,
    },

    [ABILITY_PSI_FOCUS] =
    {
        .name = _("Psi Focus"),
        .description = COMPOUND_STRING("Powers up Psychic moves."),
        .aiRating = 7,
    },

    [ABILITY_HIVE_MIND] =
    {
        .name = _("Hive Mind"),
        .description = COMPOUND_STRING("Powers up Bug moves."),
        .aiRating = 7,
    },

    [ABILITY_SPECTRAL_HEART] =
    {
        .name = _("Spectral Heart"),
        .description = COMPOUND_STRING("Powers up Ghost moves."),
        .aiRating = 7,
    },

    [ABILITY_SHADOW_HEART] =
    {
        .name = _("Shadow Heart"),
        .description = COMPOUND_STRING("Powers up Dark moves."),
        .aiRating = 7,
    },

    [ABILITY_FAE_HEART] =
    {
        .name = _("Fae Heart"),
        .description = COMPOUND_STRING("Powers up Fairy moves."),
        .aiRating = 7,
    },

    [ABILITY_RESONANCE] =
    {
        .name = _("Resonance"),
        .description = COMPOUND_STRING("Powers up Sound moves."),
        .aiRating = 7,
    },

    [ABILITY_LAST_STAND] =
    {
        .name = _("Last Stand"),
        .description = COMPOUND_STRING("Normal moves up, more in a pinch."),
        .aiRating = 6,
    },

    [ABILITY_OVERCHARGE] =
    {
        .name = _("Overcharge"),
        .description = COMPOUND_STRING("Electric moves up, more in a pinch."),
        .aiRating = 6,
    },

    [ABILITY_PERMAFROST] =
    {
        .name = _("Permafrost"),
        .description = COMPOUND_STRING("Ice moves up, more in a pinch."),
        .aiRating = 6,
    },

    [ABILITY_IRON_WILL] =
    {
        .name = _("Iron Will"),
        .description = COMPOUND_STRING("Fighting moves up, more in a pinch."),
        .aiRating = 6,
    },

    [ABILITY_TOXIC_RAGE] =
    {
        .name = _("Toxic Rage"),
        .description = COMPOUND_STRING("Poison moves up, more in a pinch."),
        .aiRating = 6,
    },

    [ABILITY_LANDSLIDE] =
    {
        .name = _("Landslide"),
        .description = COMPOUND_STRING("Ground moves up, more in a pinch."),
        .aiRating = 6,
    },

    [ABILITY_UPDRAFT] =
    {
        .name = _("Updraft"),
        .description = COMPOUND_STRING("Flying moves up, more in a pinch."),
        .aiRating = 6,
    },

    [ABILITY_MIND_SURGE] =
    {
        .name = _("Mind Surge"),
        .description = COMPOUND_STRING("Psychic moves up, more in a pinch."),
        .aiRating = 6,
    },

    [ABILITY_BEDROCK] =
    {
        .name = _("Bedrock"),
        .description = COMPOUND_STRING("Rock moves up, more in a pinch."),
        .aiRating = 6,
    },

    [ABILITY_PHANTOM_RAGE] =
    {
        .name = _("Phantom Rage"),
        .description = COMPOUND_STRING("Ghost moves up, more in a pinch."),
        .aiRating = 6,
    },

    [ABILITY_WYRM_FURY] =
    {
        .name = _("Wyrm Fury"),
        .description = COMPOUND_STRING("Dragon moves up, more in a pinch."),
        .aiRating = 6,
    },

    [ABILITY_NIGHT_FURY] =
    {
        .name = _("Night Fury"),
        .description = COMPOUND_STRING("Dark moves up, more in a pinch."),
        .aiRating = 6,
    },

    [ABILITY_FORGE_HEART] =
    {
        .name = _("Forge Heart"),
        .description = COMPOUND_STRING("Steel moves up, more in a pinch."),
        .aiRating = 6,
    },

    [ABILITY_FAE_FURY] =
    {
        .name = _("Fae Fury"),
        .description = COMPOUND_STRING("Fairy moves up, more in a pinch."),
        .aiRating = 6,
    },

    [ABILITY_CRESCENDO] =
    {
        .name = _("Crescendo"),
        .description = COMPOUND_STRING("Sound moves up, more in a pinch."),
        .aiRating = 6,
    },

    [ABILITY_PYROLATE] =
    {
        .name = _("Pyrolate"),
        .description = COMPOUND_STRING("Normal moves become Fire."),
        .aiRating = 8,
    },

    [ABILITY_HYDROLATE] =
    {
        .name = _("Hydrolate"),
        .description = COMPOUND_STRING("Normal moves become Water."),
        .aiRating = 8,
    },

    [ABILITY_FLORALATE] =
    {
        .name = _("Floralate"),
        .description = COMPOUND_STRING("Normal moves become Grass."),
        .aiRating = 8,
    },

    [ABILITY_BRAWLIZE] =
    {
        .name = _("Brawlize"),
        .description = COMPOUND_STRING("Normal moves become Fighting."),
        .aiRating = 8,
    },

    [ABILITY_TOXILATE] =
    {
        .name = _("Toxilate"),
        .description = COMPOUND_STRING("Normal moves become Poison."),
        .aiRating = 8,
    },

    [ABILITY_TERRALATE] =
    {
        .name = _("Terralate"),
        .description = COMPOUND_STRING("Normal moves become Ground."),
        .aiRating = 8,
    },

    [ABILITY_PSYCHILATE] =
    {
        .name = _("Psychilate"),
        .description = COMPOUND_STRING("Normal moves become Psychic."),
        .aiRating = 8,
    },

    [ABILITY_INSECTIZE] =
    {
        .name = _("Insectize"),
        .description = COMPOUND_STRING("Normal moves become Bug."),
        .aiRating = 8,
    },

    [ABILITY_PETRILATE] =
    {
        .name = _("Petrilate"),
        .description = COMPOUND_STRING("Normal moves become Rock."),
        .aiRating = 8,
    },

    [ABILITY_SPECTRATE] =
    {
        .name = _("Spectrate"),
        .description = COMPOUND_STRING("Normal moves become Ghost."),
        .aiRating = 8,
    },

    [ABILITY_UMBRATE] =
    {
        .name = _("Umbrate"),
        .description = COMPOUND_STRING("Normal moves become Dark."),
        .aiRating = 8,
    },

    [ABILITY_METALLIZE] =
    {
        .name = _("Metallize"),
        .description = COMPOUND_STRING("Normal moves become Steel."),
        .aiRating = 8,
    },

    [ABILITY_SONATE] =
    {
        .name = _("Sonate"),
        .description = COMPOUND_STRING("Normal moves become Sound."),
        .aiRating = 8,
    },

    [ABILITY_EMBER_EATER] =
    {
        .name = _("Ember Eater"),
        .description = COMPOUND_STRING("Heals if hit by Fire moves."),
        .aiRating = 7,
    },

    [ABILITY_ICE_EATER] =
    {
        .name = _("Ice Eater"),
        .description = COMPOUND_STRING("Heals if hit by Ice moves."),
        .aiRating = 7,
    },

    [ABILITY_VENOM_EATER] =
    {
        .name = _("Venom Eater"),
        .description = COMPOUND_STRING("Heals if hit by Poison moves."),
        .aiRating = 7,
    },

    [ABILITY_MIND_EATER] =
    {
        .name = _("Mind Eater"),
        .description = COMPOUND_STRING("Heals if hit by Psychic moves."),
        .aiRating = 7,
    },

    [ABILITY_BUG_EATER] =
    {
        .name = _("Bug Eater"),
        .description = COMPOUND_STRING("Heals if hit by Bug moves."),
        .aiRating = 7,
    },

    [ABILITY_ROCK_EATER] =
    {
        .name = _("Rock Eater"),
        .description = COMPOUND_STRING("Heals if hit by Rock moves."),
        .aiRating = 7,
    },

    [ABILITY_SOUL_EATER] =
    {
        .name = _("Soul Eater"),
        .description = COMPOUND_STRING("Heals if hit by Ghost moves."),
        .aiRating = 7,
    },

    [ABILITY_SHADOW_EATER] =
    {
        .name = _("Shadow Eater"),
        .description = COMPOUND_STRING("Heals if hit by Dark moves."),
        .aiRating = 7,
    },

    [ABILITY_FAE_EATER] =
    {
        .name = _("Fae Eater"),
        .description = COMPOUND_STRING("Heals if hit by Fairy moves."),
        .aiRating = 7,
    },

    [ABILITY_ECHO_EATER] =
    {
        .name = _("Echo Eater"),
        .description = COMPOUND_STRING("Heals if hit by Sound moves."),
        .aiRating = 7,
    },

    [ABILITY_DRAGON_EATER] =
    {
        .name = _("Dragon Eater"),
        .description = COMPOUND_STRING("Heals if hit by Dragon moves."),
        .aiRating = 7,
    },

    [ABILITY_METAL_EATER] =
    {
        .name = _("Metal Eater"),
        .description = COMPOUND_STRING("Heals if hit by Steel moves."),
        .aiRating = 7,
    },

    [ABILITY_FIRE_CATCHER] =
    {
        .name = _("Fire Catcher"),
        .description = COMPOUND_STRING("Fire moves up its Sp. Atk."),
        .aiRating = 7,
    },

    [ABILITY_ICE_CATCHER] =
    {
        .name = _("Ice Catcher"),
        .description = COMPOUND_STRING("Ice moves up its Sp. Def."),
        .aiRating = 7,
    },

    [ABILITY_COUNTERFORCE] =
    {
        .name = _("Counterforce"),
        .description = COMPOUND_STRING("Fighting moves up its Attack."),
        .aiRating = 7,
    },

    [ABILITY_VENOM_SIPHON] =
    {
        .name = _("Venom Siphon"),
        .description = COMPOUND_STRING("Poison moves up its Sp. Atk."),
        .aiRating = 7,
    },

    [ABILITY_WIND_CATCHER] =
    {
        .name = _("Wind Catcher"),
        .description = COMPOUND_STRING("Flying moves up its Speed."),
        .aiRating = 7,
    },

    [ABILITY_MIND_SHIELD] =
    {
        .name = _("Mind Shield"),
        .description = COMPOUND_STRING("Psychic moves up its Sp. Def."),
        .aiRating = 7,
    },

    [ABILITY_ROCK_CATCHER] =
    {
        .name = _("Rock Catcher"),
        .description = COMPOUND_STRING("Rock moves up its Defense."),
        .aiRating = 7,
    },

    [ABILITY_LEAF_CATCHER] =
    {
        .name = _("Leaf Catcher"),
        .description = COMPOUND_STRING("Grass moves up its Sp. Atk."),
        .aiRating = 7,
    },

    [ABILITY_RINGING_BODY] =
    {
        .name = _("Ringing Body"),
        .description = COMPOUND_STRING("Contact may daze."),
        .aiRating = 5,
    },

    [ABILITY_FROST_BODY] =
    {
        .name = _("Frost Body"),
        .description = COMPOUND_STRING("Contact may frostbite."),
        .aiRating = 5,
    },

    [ABILITY_DROWSY_FUR] =
    {
        .name = _("Drowsy Fur"),
        .description = COMPOUND_STRING("Contact may sleep."),
        .aiRating = 5,
    },

    [ABILITY_DIZZY_BODY] =
    {
        .name = _("Dizzy Body"),
        .description = COMPOUND_STRING("Contact may confuse."),
        .aiRating = 5,
    },

    [ABILITY_TOXIN_SPINES] =
    {
        .name = _("Toxin Spines"),
        .description = COMPOUND_STRING("Contact may badly poison."),
        .aiRating = 5,
    },

    [ABILITY_STICKY_SLIME] =
    {
        .name = _("Sticky Slime"),
        .description = COMPOUND_STRING("Contact lowers Attack."),
        .aiRating = 5,
    },

    [ABILITY_CORROSIVE_SKIN] =
    {
        .name = _("Corrosive Skin"),
        .description = COMPOUND_STRING("Contact lowers Defense."),
        .aiRating = 5,
    },

    [ABILITY_MUDDLE_FUR] =
    {
        .name = _("Muddle Fur"),
        .description = COMPOUND_STRING("Contact lowers Sp. Atk."),
        .aiRating = 5,
    },

    [ABILITY_EMBER_TOUCH] =
    {
        .name = _("Ember Touch"),
        .description = COMPOUND_STRING("Contact may burn."),
        .aiRating = 6,
    },

    [ABILITY_SHOCK_TOUCH] =
    {
        .name = _("Shock Touch"),
        .description = COMPOUND_STRING("Contact may paralyze."),
        .aiRating = 6,
    },

    [ABILITY_FROST_TOUCH] =
    {
        .name = _("Frost Touch"),
        .description = COMPOUND_STRING("Contact may frostbite."),
        .aiRating = 6,
    },

    [ABILITY_DAZE_TOUCH] =
    {
        .name = _("Daze Touch"),
        .description = COMPOUND_STRING("Contact may daze."),
        .aiRating = 6,
    },

    [ABILITY_LULL_TOUCH] =
    {
        .name = _("Lull Touch"),
        .description = COMPOUND_STRING("Contact may cause sleep."),
        .aiRating = 6,
    },

    [ABILITY_DIZZY_TOUCH] =
    {
        .name = _("Dizzy Touch"),
        .description = COMPOUND_STRING("Contact may confuse."),
        .aiRating = 6,
    },

    [ABILITY_DEAFENING] =
    {
        .name = _("Deafening"),
        .description = COMPOUND_STRING("Sound moves may daze."),
        .aiRating = 6,
    },

    [ABILITY_VENOM_JAWS] =
    {
        .name = _("Venom Jaws"),
        .description = COMPOUND_STRING("Bites may poison."),
        .aiRating = 6,
    },

    [ABILITY_SEARING_BLADE] =
    {
        .name = _("Searing Blade"),
        .description = COMPOUND_STRING("Slashes may burn."),
        .aiRating = 6,
    },

    [ABILITY_THUNDER_FIST] =
    {
        .name = _("Thunder Fist"),
        .description = COMPOUND_STRING("Punches may paralyze."),
        .aiRating = 6,
    },

    [ABILITY_VENOM_TIP] =
    {
        .name = _("Venom Tip"),
        .description = COMPOUND_STRING("Stabs may poison."),
        .aiRating = 6,
    },

    [ABILITY_RESILIENCE] =
    {
        .name = _("Resilience"),
        .description = COMPOUND_STRING("Hits up its Sp. Def."),
        .aiRating = 6,
    },

    [ABILITY_GRUDGE_FURY] =
    {
        .name = _("Grudge Fury"),
        .description = COMPOUND_STRING("Physical hits up Attack."),
        .aiRating = 6,
    },

    [ABILITY_SPELL_ECHO] =
    {
        .name = _("Spell Echo"),
        .description = COMPOUND_STRING("Special hits up Sp. Atk."),
        .aiRating = 6,
    },

    [ABILITY_FLIGHT_REFLEX] =
    {
        .name = _("Flight Reflex"),
        .description = COMPOUND_STRING("Hits up its Speed."),
        .aiRating = 6,
    },

    [ABILITY_COMEBACK] =
    {
        .name = _("Comeback"),
        .description = COMPOUND_STRING("Super hits up Atk & Sp. Atk."),
        .aiRating = 6,
    },

    [ABILITY_HAUNTED] =
    {
        .name = _("Haunted"),
        .description = COMPOUND_STRING("Ghost hits up Sp. Atk."),
        .aiRating = 6,
    },

    [ABILITY_IRON_HIDE] =
    {
        .name = _("Iron Hide"),
        .description = COMPOUND_STRING("Fighting hits up Defense."),
        .aiRating = 6,
    },

    [ABILITY_FAE_SPITE] =
    {
        .name = _("Fae Spite"),
        .description = COMPOUND_STRING("Fairy hits up Attack."),
        .aiRating = 6,
    },

    [ABILITY_HOT_FOOT] =
    {
        .name = _("Hot Foot"),
        .description = COMPOUND_STRING("Fire hits up Speed."),
        .aiRating = 6,
    },

    [ABILITY_FROST_ARMOR] =
    {
        .name = _("Frost Armor"),
        .description = COMPOUND_STRING("Ice hits up Defense."),
        .aiRating = 6,
    },

    [ABILITY_CONDUCTOR] =
    {
        .name = _("Conductor"),
        .description = COMPOUND_STRING("Electric hits up Sp. Atk."),
        .aiRating = 6,
    },

    [ABILITY_SLIPSTREAM] =
    {
        .name = _("Slipstream"),
        .description = COMPOUND_STRING("Water hits up Speed."),
        .aiRating = 6,
    },

    [ABILITY_ANTIBODIES] =
    {
        .name = _("Antibodies"),
        .description = COMPOUND_STRING("Poison hits up Sp. Def."),
        .aiRating = 6,
    },

    [ABILITY_RUBBLE_ARMOR] =
    {
        .name = _("Rubble Armor"),
        .description = COMPOUND_STRING("Rock hits up Defense."),
        .aiRating = 6,
    },

    [ABILITY_MOMENTUM] =
    {
        .name = _("Momentum"),
        .description = COMPOUND_STRING("KOs raise its Speed."),
        .aiRating = 7,
    },

    [ABILITY_CONQUEROR] =
    {
        .name = _("Conqueror"),
        .description = COMPOUND_STRING("KOs raise its Defense."),
        .aiRating = 7,
    },

    [ABILITY_COMPOSURE] =
    {
        .name = _("Composure"),
        .description = COMPOUND_STRING("KOs raise its Sp. Def."),
        .aiRating = 7,
    },

    [ABILITY_SAND_FORTRESS] =
    {
        .name = _("Sand Fortress"),
        .description = COMPOUND_STRING("Ups Defense each turn in sand."),
        .aiRating = 7,
    },

    [ABILITY_SNOW_MANTLE] =
    {
        .name = _("Snow Mantle"),
        .description = COMPOUND_STRING("Ups Sp. Def each turn in snow."),
        .aiRating = 7,
    },

    [ABILITY_SOLAR_CHARGE] =
    {
        .name = _("Solar Charge"),
        .description = COMPOUND_STRING("Ups Sp. Atk each turn in sun."),
        .aiRating = 7,
    },

    [ABILITY_STORM_RAGE] =
    {
        .name = _("Storm Rage"),
        .description = COMPOUND_STRING("Ups Attack each turn in rain."),
        .aiRating = 7,
    },

    [ABILITY_INNER_CALM] =
    {
        .name = _("Inner Calm"),
        .description = COMPOUND_STRING("Ups Sp. Def every turn."),
        .aiRating = 8,
    },

    [ABILITY_SUN_BATHER] =
    {
        .name = _("Sun Bather"),
        .description = COMPOUND_STRING("Heals a little in sun."),
        .aiRating = 6,
    },

    [ABILITY_SAND_BATHER] =
    {
        .name = _("Sand Bather"),
        .description = COMPOUND_STRING("Heals a little in sand."),
        .aiRating = 6,
    },

    [ABILITY_REGROWTH] =
    {
        .name = _("Regrowth"),
        .description = COMPOUND_STRING("Heals a little each turn."),
        .aiRating = 6,
    },

    [ABILITY_STUBBORN] =
    {
        .name = _("Stubborn"),
        .description = COMPOUND_STRING("Heals while statused."),
        .aiRating = 6,
    },

    [ABILITY_MIST_BLOOM] =
    {
        .name = _("Mist Bloom"),
        .description = COMPOUND_STRING("Heals on Misty Terrain."),
        .aiRating = 6,
    },

    [ABILITY_SECOND_WIND] =
    {
        .name = _("Second Wind"),
        .description = COMPOUND_STRING("Heals when below half HP."),
        .aiRating = 6,
    },

    [ABILITY_LIVE_WIRE] =
    {
        .name = _("Live Wire"),
        .description = COMPOUND_STRING("Electric moves first at full HP."),
        .aiRating = 8,
    },

    [ABILITY_RIPTIDE] =
    {
        .name = _("Riptide"),
        .description = COMPOUND_STRING("Water moves first at full HP."),
        .aiRating = 8,
    },

    [ABILITY_SKITTER] =
    {
        .name = _("Skitter"),
        .description = COMPOUND_STRING("Bug moves first at full HP."),
        .aiRating = 8,
    },

    [ABILITY_FIRST_STRIKE] =
    {
        .name = _("First Strike"),
        .description = COMPOUND_STRING("Fighting moves first at full HP."),
        .aiRating = 8,
    },

    [ABILITY_COLD_SNAP] =
    {
        .name = _("Cold Snap"),
        .description = COMPOUND_STRING("Ice moves first at full HP."),
        .aiRating = 8,
    },

    [ABILITY_OVERTURE] =
    {
        .name = _("Overture"),
        .description = COMPOUND_STRING("Sound moves first at full HP."),
        .aiRating = 8,
    },

    [ABILITY_FAE_STEP] =
    {
        .name = _("Fae Step"),
        .description = COMPOUND_STRING("Fairy moves first at full HP."),
        .aiRating = 8,
    },

    [ABILITY_PHANTOM_STEP] =
    {
        .name = _("Phantom Step"),
        .description = COMPOUND_STRING("Ghost moves first at full HP."),
        .aiRating = 8,
    },

    [ABILITY_FIERY_WILL] =
    {
        .name = _("Fiery Will"),
        .description = COMPOUND_STRING("Sp. Atk up if statused."),
        .aiRating = 7,
    },

    [ABILITY_SAND_ARMOR] =
    {
        .name = _("Sand Armor"),
        .description = COMPOUND_STRING("Defense up in sand."),
        .aiRating = 7,
    },

    [ABILITY_RAIN_VEIL] =
    {
        .name = _("Rain Veil"),
        .description = COMPOUND_STRING("Sp. Def up in rain."),
        .aiRating = 7,
    },

    [ABILITY_STORM_MIND] =
    {
        .name = _("Storm Mind"),
        .description = COMPOUND_STRING("Sp. Atk up in rain."),
        .aiRating = 7,
    },

    [ABILITY_SUN_STRENGTH] =
    {
        .name = _("Sun Strength"),
        .description = COMPOUND_STRING("Attack up in sun."),
        .aiRating = 7,
    },

    [ABILITY_FROST_FURY] =
    {
        .name = _("Frost Fury"),
        .description = COMPOUND_STRING("Attack up in snow."),
        .aiRating = 7,
    },

    [ABILITY_SAND_SAGE] =
    {
        .name = _("Sand Sage"),
        .description = COMPOUND_STRING("Sp. Atk up in sand."),
        .aiRating = 7,
    },

    [ABILITY_MIND_RUSH] =
    {
        .name = _("Mind Rush"),
        .description = COMPOUND_STRING("Speed up on Psychic field."),
        .aiRating = 7,
    },

    [ABILITY_MIST_DANCER] =
    {
        .name = _("Mist Dancer"),
        .description = COMPOUND_STRING("Speed up on Misty field."),
        .aiRating = 7,
    },

    [ABILITY_MEADOW_RUSH] =
    {
        .name = _("Meadow Rush"),
        .description = COMPOUND_STRING("Speed up on Grassy field."),
        .aiRating = 7,
    },

    [ABILITY_FULL_VIGOR] =
    {
        .name = _("Full Vigor"),
        .description = COMPOUND_STRING("Attack up at full HP."),
        .aiRating = 7,
    },

    [ABILITY_CLEAR_MIND] =
    {
        .name = _("Clear Mind"),
        .description = COMPOUND_STRING("Sp. Atk up at full HP."),
        .aiRating = 7,
    },

    [ABILITY_LAST_BASTION] =
    {
        .name = _("Last Bastion"),
        .description = COMPOUND_STRING("Defense up in a pinch."),
        .aiRating = 7,
    },

    [ABILITY_LAST_WARD] =
    {
        .name = _("Last Ward"),
        .description = COMPOUND_STRING("Sp. Def up in a pinch."),
        .aiRating = 7,
    },

    [ABILITY_ESCAPE_ARTIST] =
    {
        .name = _("Escape Artist"),
        .description = COMPOUND_STRING("Speed up in a pinch."),
        .aiRating = 7,
    },

    [ABILITY_RAGE_MODE] =
    {
        .name = _("Rage Mode"),
        .description = COMPOUND_STRING("Attack up in a pinch."),
        .aiRating = 7,
    },

    [ABILITY_DESPERATION] =
    {
        .name = _("Desperation"),
        .description = COMPOUND_STRING("Sp. Atk up in a pinch."),
        .aiRating = 7,
    },

    [ABILITY_IRON_MIND] =
    {
        .name = _("Iron Mind"),
        .description = COMPOUND_STRING("Sp. Def up if statused."),
        .aiRating = 7,
    },

    [ABILITY_WEATHER_RIDER] =
    {
        .name = _("Weather Rider"),
        .description = COMPOUND_STRING("Speed up in any weather."),
        .aiRating = 7,
    },

    [ABILITY_FIELD_LORD] =
    {
        .name = _("Field Lord"),
        .description = COMPOUND_STRING("Attack up on any field."),
        .aiRating = 7,
    },

    [ABILITY_THICK_HIDE] =
    {
        .name = _("Thick Hide"),
        .description = COMPOUND_STRING("Raises Sp. Def."),
        .aiRating = 7,
    },

    [ABILITY_STURDY_SHELL] =
    {
        .name = _("Sturdy Shell"),
        .description = COMPOUND_STRING("Raises Defense."),
        .aiRating = 7,
    },

    [ABILITY_FLEET_FOOT] =
    {
        .name = _("Fleet Foot"),
        .description = COMPOUND_STRING("Raises Speed."),
        .aiRating = 7,
    },

    [ABILITY_MYSTIC_AURA] =
    {
        .name = _("Mystic Aura"),
        .description = COMPOUND_STRING("Ups Sp. Atk and Sp. Def."),
        .aiRating = 7,
    },

    [ABILITY_BRAWN] =
    {
        .name = _("Brawn"),
        .description = COMPOUND_STRING("Ups Attack and Defense."),
        .aiRating = 7,
    },

    [ABILITY_ROCK_HIDE] =
    {
        .name = _("Rock Hide"),
        .description = COMPOUND_STRING("Halves Fighting and Rock damage."),
        .aiRating = 6,
    },

    [ABILITY_GROUNDING] =
    {
        .name = _("Grounding"),
        .description = COMPOUND_STRING("Halves Electric damage."),
        .aiRating = 6,
    },

    [ABILITY_SWAMP_HIDE] =
    {
        .name = _("Swamp Hide"),
        .description = COMPOUND_STRING("Halves Water and Grass damage."),
        .aiRating = 6,
    },

    [ABILITY_ANTIDOTE] =
    {
        .name = _("Antidote"),
        .description = COMPOUND_STRING("Halves Poison damage."),
        .aiRating = 6,
    },

    [ABILITY_MIND_WARD] =
    {
        .name = _("Mind Ward"),
        .description = COMPOUND_STRING("Halves Psychic and Ghost damage."),
        .aiRating = 6,
    },

    [ABILITY_HOLY_LIGHT] =
    {
        .name = _("Holy Light"),
        .description = COMPOUND_STRING("Halves Dark and Ghost damage."),
        .aiRating = 6,
    },

    [ABILITY_MYTHIC_HIDE] =
    {
        .name = _("Mythic Hide"),
        .description = COMPOUND_STRING("Halves Dragon and Fairy damage."),
        .aiRating = 6,
    },

    [ABILITY_WINTER_COAT] =
    {
        .name = _("Winter Coat"),
        .description = COMPOUND_STRING("Halves Ice damage."),
        .aiRating = 6,
    },

    [ABILITY_HARD_SHELL] =
    {
        .name = _("Hard Shell"),
        .description = COMPOUND_STRING("Halves Bug and Flying damage."),
        .aiRating = 6,
    },

    [ABILITY_SHOCK_ABSORBER] =
    {
        .name = _("Shock Absorber"),
        .description = COMPOUND_STRING("Halves Ground damage."),
        .aiRating = 6,
    },

    [ABILITY_EARMUFFS] =
    {
        .name = _("Earmuffs"),
        .description = COMPOUND_STRING("Halves Sound damage."),
        .aiRating = 6,
    },

    [ABILITY_STEAM_HIDE] =
    {
        .name = _("Steam Hide"),
        .description = COMPOUND_STRING("Halves Fire and Water damage."),
        .aiRating = 6,
    },

    [ABILITY_TOUGH_HIDE] =
    {
        .name = _("Tough Hide"),
        .description = COMPOUND_STRING("Takes less physical damage."),
        .aiRating = 7,
    },

    [ABILITY_MYSTIC_WARD] =
    {
        .name = _("Mystic Ward"),
        .description = COMPOUND_STRING("Takes less special damage."),
        .aiRating = 7,
    },

    [ABILITY_WEAK_SPOT] =
    {
        .name = _("Weak Spot"),
        .description = COMPOUND_STRING("Super hits deal more."),
        .aiRating = 7,
    },

    [ABILITY_CANNONEER] =
    {
        .name = _("Cannoneer"),
        .description = COMPOUND_STRING("Ups ball and bomb moves."),
        .aiRating = 7,
    },

    [ABILITY_DANCE_FEVER] =
    {
        .name = _("Dance Fever"),
        .description = COMPOUND_STRING("Ups dance moves."),
        .aiRating = 7,
    },

    [ABILITY_GALE_FORCE] =
    {
        .name = _("Gale Force"),
        .description = COMPOUND_STRING("Ups wind moves."),
        .aiRating = 7,
    },

    [ABILITY_LONG_RANGE] =
    {
        .name = _("Long Range"),
        .description = COMPOUND_STRING("Ups non-contact moves."),
        .aiRating = 7,
    },

    [ABILITY_BARRAGE] =
    {
        .name = _("Barrage"),
        .description = COMPOUND_STRING("Ups multi-hit moves."),
        .aiRating = 7,
    },

    [ABILITY_AMBUSHER] =
    {
        .name = _("Ambusher"),
        .description = COMPOUND_STRING("Ups priority moves."),
        .aiRating = 7,
    },

    [ABILITY_ARCANE_POWER] =
    {
        .name = _("Arcane Power"),
        .description = COMPOUND_STRING("Ups special moves."),
        .aiRating = 7,
    },

    [ABILITY_BRUTE_FORCE] =
    {
        .name = _("Brute Force"),
        .description = COMPOUND_STRING("Ups physical moves."),
        .aiRating = 7,
    },

    [ABILITY_THERMAL_SKIN] =
    {
        .name = _("Thermal Skin"),
        .description = COMPOUND_STRING("Blocks burns and frostbite."),
        .aiRating = 5,
    },

    [ABILITY_STEADY_NERVES] =
    {
        .name = _("Steady Nerves"),
        .description = COMPOUND_STRING("Blocks paralysis and daze."),
        .aiRating = 5,
    },

    [ABILITY_CLEAN_BLOOD] =
    {
        .name = _("Clean Blood"),
        .description = COMPOUND_STRING("Blocks poison and sleep."),
        .aiRating = 5,
    },

    [ABILITY_PURE_SPIRIT] =
    {
        .name = _("Pure Spirit"),
        .description = COMPOUND_STRING("Blocks all status problems."),
        .aiRating = 5,
    },

    [ABILITY_DEEP_CALM] =
    {
        .name = _("Deep Calm"),
        .description = COMPOUND_STRING("Blocks daze and sleep."),
        .aiRating = 5,
    },
};

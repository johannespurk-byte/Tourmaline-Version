const struct ContestEffect gContestEffects[] =
{
    [CONTEST_EFFECT_HIGHLY_APPEALING] =
    {
        #if C_UPDATED_MOVE_EFFECTS >= GEN_6
        .description = COMPOUND_STRING("{TM_DE}Quite the appealing move.$Eine recht\nansprechende Attacke."),
        #else
        .description = COMPOUND_STRING("{TM_DE}A highly appealing move.$Eine äußerst\nansprechende Attacke."),
        #endif
        .effectType = CONTEST_EFFECT_TYPE_APPEAL,
        .appeal = 40,
        .jam = 0,
        .function = ContestEffect_HighlyAppealing,
    },
    [CONTEST_EFFECT_USER_MORE_EASILY_STARTLED] =
    {
        .description = COMPOUND_STRING("{TM_DE}After this move, the user is\nmore easily startled.$Danach lässt sich der\nAnwender leicht erschrecken."),
        .effectType = CONTEST_EFFECT_TYPE_APPEAL,
        .appeal = 60,
        .jam = 0,
        .function = ContestEffect_UserMoreEasilyStartled,
    },
    [CONTEST_EFFECT_GREAT_APPEAL_BUT_NO_MORE_MOVES] =
    {
        .description = COMPOUND_STRING("{TM_DE}Makes a great appeal, but\nallows no more to the end.$Toller Auftritt, danach\naber kein weiterer."),
        .effectType = CONTEST_EFFECT_TYPE_APPEAL,
        .appeal = 80,
        .jam = 0,
        .function = ContestEffect_GreatAppealButNoMoreMoves,
    },
    [CONTEST_EFFECT_REPETITION_NOT_BORING] =
    {
        .description = COMPOUND_STRING("{TM_DE}Can be repeatedly used\nwithout boring the JUDGE.$Wiederholbar, ohne den\nJUROR zu langweilen."),
        .effectType = CONTEST_EFFECT_TYPE_APPEAL,
        .appeal = 30,
        .jam = 0,
        .function = ContestEffect_RepetitionNotBoring,
    },
    [CONTEST_EFFECT_AVOID_STARTLE_ONCE] =
    {
        .description = COMPOUND_STRING("{TM_DE}Can avoid being startled\nby others once.$Schützt einmal davor,\nerschreckt zu werden."),
        .effectType = CONTEST_EFFECT_TYPE_AVOID_STARTLE,
        .appeal = 20,
        .jam = 0,
        .function = ContestEffect_AvoidStartleOnce,
    },
    [CONTEST_EFFECT_AVOID_STARTLE] =
    {
        .description = COMPOUND_STRING("{TM_DE}Can avoid being startled\nby others.$Schützt davor, von anderen\nerschreckt zu werden."),
        .effectType = CONTEST_EFFECT_TYPE_AVOID_STARTLE,
        .appeal = 10,
        .jam = 0,
        .function = ContestEffect_AvoidStartle,
    },
    [CONTEST_EFFECT_AVOID_STARTLE_SLIGHTLY] =
    {
        .description = COMPOUND_STRING("{TM_DE}Can avoid being startled\nby others a little.$Schützt etwas davor,\nerschreckt zu werden."),
        .effectType = CONTEST_EFFECT_TYPE_AVOID_STARTLE,
        .appeal = 30,
        .jam = 0,
        .function = ContestEffect_AvoidStartleSlightly,
    },
    [CONTEST_EFFECT_USER_LESS_EASILY_STARTLED] =
    {
        .description = COMPOUND_STRING("{TM_DE}After this move, the user is\nless likely to be startled.$Danach erschrickt der\nAnwender nicht so leicht."),
        .effectType = CONTEST_EFFECT_TYPE_AVOID_STARTLE,
        .appeal = 30,
        .jam = 0,
        .function = ContestEffect_UserLessEasilyStartled,
    },
    [CONTEST_EFFECT_STARTLE_FRONT_MON] =
    {
        .description = COMPOUND_STRING("{TM_DE}Slightly startles the\nPOKéMON in front.$Erschreckt das POKéMON\ndavor ein wenig."),
        .effectType = CONTEST_EFFECT_TYPE_STARTLE_MON,
        .appeal = 30,
        .jam = 20,
        .function = ContestEffect_StartleFrontMon,
    },
    [CONTEST_EFFECT_SLIGHTLY_STARTLE_PREV_MONS] =
    {
        .description = COMPOUND_STRING("{TM_DE}Slightly startles those\nthat have made appeals.$Erschreckt alle, die schon\nauftraten, ein wenig."),
        .effectType = CONTEST_EFFECT_TYPE_STARTLE_MONS,
        .appeal = 30,
        .jam = 10,
        .function = ContestEffect_StartlePrevMons,
    },
    [CONTEST_EFFECT_STARTLE_PREV_MON] =
    {
        #if C_UPDATED_MOVE_EFFECTS >= GEN_6
        .description = COMPOUND_STRING("{TM_DE}Startles the last Pokémon\nto act before the user.$Erschreckt das letzte\nPokémon vor dem Anwender."),
        #else
        .description = COMPOUND_STRING("{TM_DE}Startles the POKéMON that\nappealed before the user.$Erschreckt das POKéMON,\ndas vorher auftrat."),
        #endif
        .effectType = CONTEST_EFFECT_TYPE_STARTLE_MON,
        .appeal = 20,
        .jam = 30,
        .function = ContestEffect_StartleFrontMon,
    },
    [CONTEST_EFFECT_STARTLE_PREV_MONS] =
    {
        #if C_UPDATED_MOVE_EFFECTS >= GEN_6
        .description = COMPOUND_STRING("{TM_DE}Startles all of the Pokémon\nto act before the user.$Erschreckt alle Pokémon\nvor dem Anwender."),
        #else
        .description = COMPOUND_STRING("{TM_DE}Startles all POKéMON that\nhave done their appeals.$Erschreckt alle POKéMON,\ndie schon auftraten."),
        #endif
        .effectType = CONTEST_EFFECT_TYPE_STARTLE_MONS,
        .appeal = 20,
        .jam = 20,
        .function = ContestEffect_StartlePrevMons,
    },
    [CONTEST_EFFECT_BADLY_STARTLE_FRONT_MON] =
    {
        .description = COMPOUND_STRING("{TM_DE}Badly startles the\nPOKéMON in front.$Erschreckt das POKéMON\ndavor sehr."),
        .effectType = CONTEST_EFFECT_TYPE_STARTLE_MON,
        .appeal = 10,
        .jam = 40,
        .function = ContestEffect_StartleFrontMon,
    },
    [CONTEST_EFFECT_BADLY_STARTLE_PREV_MONS] =
    {
        .description = COMPOUND_STRING("{TM_DE}Badly startles those that\nhave made appeals.$Erschreckt alle, die schon\nauftraten, sehr."),
        .effectType = CONTEST_EFFECT_TYPE_STARTLE_MONS,
        .appeal = 10,
        .jam = 30,
        .function = ContestEffect_StartlePrevMons,
    },
    [CONTEST_EFFECT_STARTLE_PREV_MON_2] =
    {
        .description = COMPOUND_STRING("{TM_DE}Startles the POKéMON that\nappealed before the user.$Erschreckt das POKéMON,\ndas vorher auftrat."),
        .effectType = CONTEST_EFFECT_TYPE_STARTLE_MON,
        .appeal = 30,
        .jam = 20,
        .function = ContestEffect_StartlePrevMon2,
    },
    [CONTEST_EFFECT_STARTLE_PREV_MONS_2] =
    {
        .description = COMPOUND_STRING("{TM_DE}Startles all POKéMON that\nhave done their appeals.$Erschreckt alle POKéMON,\ndie schon auftraten."),
        .effectType = CONTEST_EFFECT_TYPE_STARTLE_MONS,
        .appeal = 30,
        .jam = 10,
        .function = ContestEffect_StartlePrevMons2,
    },
    [CONTEST_EFFECT_SHIFT_JUDGE_ATTENTION] =
    {
        #if C_UPDATED_MOVE_EFFECTS >= GEN_6
        .description = COMPOUND_STRING("{TM_DE}Makes audience expect\nlittle of other contestants.$Das Publikum erwartet von\nden anderen nur wenig."),
        #else
        .description = COMPOUND_STRING("{TM_DE}Shifts the JUDGE's\nattention from others.$Lenkt den JUROR von den\nanderen ab."),
        #endif
        .effectType = CONTEST_EFFECT_TYPE_WORSEN,
        .appeal = 30,
        .jam = 0,
        .function = ContestEffect_ShiftJudgeAttention,
    },
    [CONTEST_EFFECT_STARTLE_MON_WITH_JUDGES_ATTENTION] =
    {
        .description = COMPOUND_STRING("{TM_DE}Startles the POKéMON that\nhas the JUDGE's attention.$Erschreckt das POKéMON,\ndas der JUROR beachtet."),
        .effectType = CONTEST_EFFECT_TYPE_STARTLE_MONS,
        .appeal = 20,
        .jam = 10,
        .function = ContestEffect_StartleMonWithJudgesAttention,
    },
    [CONTEST_EFFECT_JAMS_OTHERS_BUT_MISS_ONE_TURN] =
    {
        .description = COMPOUND_STRING("{TM_DE}Jams the others, and misses\none turn of appeals.$Stört die anderen, setzt\naber eine Runde aus."),
        .effectType = CONTEST_EFFECT_TYPE_STARTLE_MONS,
        .appeal = 40,
        .jam = 40,
        .function = ContestEffect_JamsOthersButMissOneTurn,
    },
    [CONTEST_EFFECT_STARTLE_MONS_SAME_TYPE_APPEAL] =
    {
        .description = COMPOUND_STRING("{TM_DE}Startles POKéMON that\nmade a same-type appeal.$Erschreckt POKéMON mit\nAuftritt vom gleichen Typ."),
        .effectType = CONTEST_EFFECT_TYPE_STARTLE_MONS,
        .appeal = 20,
        .jam = 10,
        .function = ContestEffect_StartleMonsSameTypeAppeal,
    },
    [CONTEST_EFFECT_STARTLE_MONS_COOL_APPEAL] =
    {
        .description = COMPOUND_STRING("{TM_DE}Badly startles POKéMON\nthat made COOL appeals.$Erschreckt POKéMON mit\ncoolem Auftritt sehr."),
        .effectType = CONTEST_EFFECT_TYPE_STARTLE_MONS,
        .appeal = 20,
        .jam = 10,
        .function = ContestEffect_StartleMonsCoolAppeal,
    },
    [CONTEST_EFFECT_STARTLE_MONS_BEAUTY_APPEAL] =
    {
        .description = COMPOUND_STRING("{TM_DE}Badly startles POKéMON\nthat made BEAUTY appeals.$Erschreckt POKéMON mit\nschönem Auftritt sehr."),
        .effectType = CONTEST_EFFECT_TYPE_STARTLE_MONS,
        .appeal = 20,
        .jam = 10,
        .function = ContestEffect_StartleMonsBeautyAppeal,
    },
    [CONTEST_EFFECT_STARTLE_MONS_CUTE_APPEAL] =
    {
        .description = COMPOUND_STRING("{TM_DE}Badly startles POKéMON\nthat made CUTE appeals.$Erschreckt POKéMON mit\nanmutigem Auftritt sehr."),
        .effectType = CONTEST_EFFECT_TYPE_STARTLE_MONS,
        .appeal = 20,
        .jam = 10,
        .function = ContestEffect_StartleMonsCuteAppeal,
    },
    [CONTEST_EFFECT_STARTLE_MONS_SMART_APPEAL] =
    {
        .description = COMPOUND_STRING("{TM_DE}Badly startles POKéMON\nthat made SMART appeals.$Erschreckt POKéMON mit\nklugem Auftritt sehr."),
        .effectType = CONTEST_EFFECT_TYPE_STARTLE_MONS,
        .appeal = 20,
        .jam = 10,
        .function = ContestEffect_StartleMonsSmartAppeal,
    },
    [CONTEST_EFFECT_STARTLE_MONS_TOUGH_APPEAL] =
    {
        .description = COMPOUND_STRING("{TM_DE}Badly startles POKéMON\nthat made TOUGH appeals.$Erschreckt POKéMON mit\nstarkem Auftritt sehr."),
        .effectType = CONTEST_EFFECT_TYPE_STARTLE_MONS,
        .appeal = 20,
        .jam = 10,
        .function = ContestEffect_StartleMonsToughAppeal,
    },
    [CONTEST_EFFECT_MAKE_FOLLOWING_MON_NERVOUS] =
    {
        .description = COMPOUND_STRING("{TM_DE}Makes one POKéMON after\nthe user nervous.$Macht ein POKéMON nach\ndem Anwender nervös."),
        .effectType = CONTEST_EFFECT_TYPE_WORSEN,
        .appeal = 20,
        .jam = 0,
        .function = ContestEffect_MakeFollowingMonNervous,
    },
    [CONTEST_EFFECT_MAKE_FOLLOWING_MONS_NERVOUS] =
    {
        #if C_UPDATED_MOVE_EFFECTS >= GEN_6
        .description = COMPOUND_STRING("{TM_DE}Makes the remaining\nPokémon nervous.$Macht die übrigen\nPokémon nervös."),
        #else
        .description = COMPOUND_STRING("{TM_DE}Makes all POKéMON after\nthe user nervous.$Macht alle POKéMON nach\ndem Anwender nervös."),
        #endif
        .effectType = CONTEST_EFFECT_TYPE_WORSEN,
        .appeal = 20,
        .jam = 0,
        .function = ContestEffect_MakeFollowingMonsNervous,
    },
    [CONTEST_EFFECT_WORSEN_CONDITION_OF_PREV_MONS] =
    {
        .description = COMPOUND_STRING("{TM_DE}Worsens the condition of\nthose that made appeals.$Verschlechtert die Form\naller, die schon auftraten."),
        .effectType = CONTEST_EFFECT_TYPE_WORSEN,
        .appeal = 30,
        .jam = 0,
        .function = ContestEffect_WorsenConditionOfPrevMons,
    },
    [CONTEST_EFFECT_BADLY_STARTLES_MONS_IN_GOOD_CONDITION] =
    {
        .description = COMPOUND_STRING("{TM_DE}Badly startles POKéMON in\ngood condition.$Erschreckt POKéMON in\nguter Form sehr."),
        .effectType = CONTEST_EFFECT_TYPE_STARTLE_MONS,
        .appeal = 30,
        .jam = 10,
        .function = ContestEffect_BadlyStartlesMonsInGoodCondition,
    },
    [CONTEST_EFFECT_BETTER_IF_FIRST] =
    {
        .description = COMPOUND_STRING("{TM_DE}The appeal works great if\nperformed first.$Wirkt toll, wenn man\nzuerst auftritt."),
        .effectType = CONTEST_EFFECT_TYPE_SPECIAL_APPEAL,
        .appeal = 20,
        .jam = 0,
        .function = ContestEffect_BetterIfFirst,
    },
    [CONTEST_EFFECT_BETTER_IF_LAST] =
    {
        .description = COMPOUND_STRING("{TM_DE}The appeal works great if\nperformed last.$Wirkt toll, wenn man\nzuletzt auftritt."),
        .effectType = CONTEST_EFFECT_TYPE_SPECIAL_APPEAL,
        .appeal = 20,
        .jam = 0,
        .function = ContestEffect_BetterIfLast,
    },
    [CONTEST_EFFECT_APPEAL_AS_GOOD_AS_PREV_ONES] =
    {
        .description = COMPOUND_STRING("{TM_DE}Makes the appeal as good\nas those before it.$Der Auftritt ist so gut\nwie alle davor."),
        .effectType = CONTEST_EFFECT_TYPE_SPECIAL_APPEAL,
        .appeal = 10,
        .jam = 0,
        .function = ContestEffect_AppealAsGoodAsPrevOnes,
    },
    [CONTEST_EFFECT_APPEAL_AS_GOOD_AS_PREV_ONE] =
    {
        .description = COMPOUND_STRING("{TM_DE}Makes the appeal as good\nas the one before it.$Der Auftritt ist so gut\nwie der davor."),
        .effectType = CONTEST_EFFECT_TYPE_SPECIAL_APPEAL,
        .appeal = 10,
        .jam = 0,
        .function = ContestEffect_AppealAsGoodAsPrevOne,
    },
    [CONTEST_EFFECT_BETTER_WHEN_LATER] =
    {
        .description = COMPOUND_STRING("{TM_DE}The appeal works better\nthe later it is performed.$Wirkt besser, je später\nman auftritt."),
        .effectType = CONTEST_EFFECT_TYPE_SPECIAL_APPEAL,
        .appeal = 10,
        .jam = 0,
        .function = ContestEffect_BetterWhenLater,
    },
    [CONTEST_EFFECT_QUALITY_DEPENDS_ON_TIMING] =
    {
        #if C_UPDATED_MOVE_EFFECTS >= GEN_6
        .description = COMPOUND_STRING("{TM_DE}Effectiveness varies\ndepending on when it is used.$Die Wirkung hängt vom\nZeitpunkt ab."),
        #else
        .description = COMPOUND_STRING("{TM_DE}The appeal's quality varies\ndepending on its timing.$Wie gut der Auftritt ist,\nhängt vom Zeitpunkt ab."),
        #endif
        .effectType = CONTEST_EFFECT_TYPE_SPECIAL_APPEAL,
        .appeal = 10,
        .jam = 0,
        .function = ContestEffect_QualityDependsOnTiming,
    },
    [CONTEST_EFFECT_BETTER_IF_SAME_TYPE] =
    {
        .description = COMPOUND_STRING("{TM_DE}Works well if it's the same\ntype as the one before.$Wirkt gut beim gleichen\nTyp wie davor."),
        .effectType = CONTEST_EFFECT_TYPE_SPECIAL_APPEAL,
        .appeal = 20,
        .jam = 0,
        .function = ContestEffect_BetterIfSameType,
    },
    [CONTEST_EFFECT_BETTER_IF_DIFF_TYPE] =
    {
        .description = COMPOUND_STRING("{TM_DE}Works well if different in\ntype than the one before.$Wirkt gut bei einem\nanderen Typ als davor."),
        .effectType = CONTEST_EFFECT_TYPE_SPECIAL_APPEAL,
        .appeal = 20,
        .jam = 0,
        .function = ContestEffect_BetterIfDiffType,
    },
    [CONTEST_EFFECT_AFFECTED_BY_PREV_APPEAL] =
    {
        #if C_UPDATED_MOVE_EFFECTS >= GEN_6
        .description = COMPOUND_STRING("{TM_DE}Affected by how well the\nprevious Pokémon's move went.$Hängt vom Erfolg des\nPokémon davor ab."),
        #else
        .description = COMPOUND_STRING("{TM_DE}Affected by how well the\nappeal in front goes.$Hängt vom Erfolg des\nAuftritts davor ab."),
        #endif
        .effectType = CONTEST_EFFECT_TYPE_SPECIAL_APPEAL,
        .appeal = 30,
        .jam = 0,
        .function = ContestEffect_AffectedByPrevAppeal,
    },
    [CONTEST_EFFECT_IMPROVE_CONDITION_PREVENT_NERVOUSNESS] =
    {
        .description = COMPOUND_STRING("{TM_DE}Ups the user's condition.\nHelps prevent nervousness.$Verbessert die Form und\nschützt vor Nervosität."),
        .effectType = CONTEST_EFFECT_TYPE_SPECIAL_APPEAL,
        .appeal = 10,
        .jam = 0,
        .function = ContestEffect_ImproveConditionPreventNervousness,
    },
    [CONTEST_EFFECT_BETTER_WITH_GOOD_CONDITION] =
    {
        .description = COMPOUND_STRING("{TM_DE}The appeal works well if the\nuser's condition is good.$Wirkt gut, wenn der\nAnwender gut in Form ist."),
        .effectType = CONTEST_EFFECT_TYPE_SPECIAL_APPEAL,
        .appeal = 10,
        .jam = 0,
        .function = ContestEffect_BetterWithGoodCondition,
    },
    [CONTEST_EFFECT_NEXT_APPEAL_EARLIER] =
    {
        #if C_UPDATED_MOVE_EFFECTS >= GEN_6
        .description = COMPOUND_STRING("{TM_DE}Causes the user to move\nearlier on the next turn.$Der Anwender ist nächste\nRunde früher dran."),
        #else
        .description = COMPOUND_STRING("{TM_DE}The next appeal can be\nmade earlier next turn.$Der nächste Auftritt kommt\neher an die Reihe."),
        #endif
        .effectType = CONTEST_EFFECT_TYPE_TURN_ORDER,
        .appeal = 30,
        .jam = 0,
        .function = ContestEffect_NextAppealEarlier,
    },
    [CONTEST_EFFECT_NEXT_APPEAL_LATER] =
    {
        #if C_UPDATED_MOVE_EFFECTS >= GEN_6
        .description = COMPOUND_STRING("{TM_DE}Causes the user to move\nlater on the next turn.$Der Anwender ist nächste\nRunde später dran."),
        #else
        .description = COMPOUND_STRING("{TM_DE}The next appeal can be\nmade later next turn.$Der nächste Auftritt kommt\nspäter an die Reihe."),
        #endif
        .effectType = CONTEST_EFFECT_TYPE_TURN_ORDER,
        .appeal = 30,
        .jam = 0,
        .function = ContestEffect_NextAppealLater,
    },
    [CONTEST_EFFECT_MAKE_SCRAMBLING_TURN_ORDER_EASIER] =
    {
        .description = COMPOUND_STRING("{TM_DE}Makes the next turn's order\nmore easily scrambled.$Die nächste Reihenfolge\nkommt leicht durcheinander."),
        .effectType = CONTEST_EFFECT_TYPE_TURN_ORDER,
        .appeal = 30,
        .jam = 0,
        .function = ContestEffect_MakeScramblingTurnOrderEasier,
    },
    [CONTEST_EFFECT_SCRAMBLE_NEXT_TURN_ORDER] =
    {
        .description = COMPOUND_STRING("{TM_DE}Scrambles the order of\nappeals on the next turn.$Wirbelt die Reihenfolge\nder nächsten Runde auf."),
        .effectType = CONTEST_EFFECT_TYPE_TURN_ORDER,
        .appeal = 30,
        .jam = 0,
        .function = ContestEffect_ScrambleNextTurnOrder,
    },
    [CONTEST_EFFECT_EXCITE_AUDIENCE_IN_ANY_CONTEST] =
    {
        .description = COMPOUND_STRING("{TM_DE}An appeal that excites the\naudience in any CONTEST.$Begeistert das Publikum\nin jedem WETTBEWERB."),
        .effectType = CONTEST_EFFECT_TYPE_SPECIAL_APPEAL,
        .appeal = C_UPDATED_MOVE_EFFECTS >= GEN_6 ? 20 : 10,
        .jam = 0,
        .function = ContestEffect_ExciteAudienceInAnyContest,
    },
    [CONTEST_EFFECT_BADLY_STARTLE_MONS_WITH_GOOD_APPEALS] =
    {
        .description = COMPOUND_STRING("{TM_DE}Badly startles all POKéMON\nthat made good appeals.$Erschreckt alle POKéMON\nmit gutem Auftritt sehr."),
        .effectType = CONTEST_EFFECT_TYPE_STARTLE_MONS,
        .appeal = 20,
        .jam = 10,
        .function = ContestEffect_BadlyStartleMonsWithGoodAppeals,
    },
    [CONTEST_EFFECT_BETTER_WHEN_AUDIENCE_EXCITED] =
    {
        .description = COMPOUND_STRING("{TM_DE}The appeal works best the\nmore the crowd is excited.$Wirkt am besten, wenn das\nPublikum begeistert ist."),
        .effectType = CONTEST_EFFECT_TYPE_SPECIAL_APPEAL,
        .appeal = 10,
        .jam = 0,
        .function = ContestEffect_BetterWhenAudienceExcited,
    },
    [CONTEST_EFFECT_DONT_EXCITE_AUDIENCE] =
    {
        .description = COMPOUND_STRING("{TM_DE}Temporarily stops the\ncrowd from growing excited.$Das Publikum lässt sich\nkurz nicht begeistern."),
        .effectType = CONTEST_EFFECT_TYPE_WORSEN,
        .appeal = 30,
        .jam = 0,
        .function = ContestEffect_DontExciteAudience,
    },
};

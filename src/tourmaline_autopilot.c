// Tourmaline: a headless test drive of the real game (dev tool, only built when
// TOURMALINE_AUTOPILOT is defined; see dev_scripts/tourmaline/autopilot.sh).
// It starts a new game, warps to a place, runs a scenario with simulated button presses and
// writes what happens to the mGBA log, then ends the emulator with an exit code.
#include "global.h"
#include "metatile_behavior.h"
#include "difficulty.h"
#include "region_map.h"
#include "pokedex.h"
#include "option_menu.h"
#include "tourmaline_totem.h"
#include "constants/abilities.h"
#include "constants/tourmaline_totems.h"
#include "battle_main.h"
#ifdef TOURMALINE_AUTOPILOT
#include "gpu_regs.h"
#include "new_game.h"
#include "load_save.h"
#include "main.h"
#include "battle.h"
#include "battle_main.h"
#include "event_data.h"
#include "field_screen_effect.h"
#include "overworld.h"
#include "script.h"
#include "script_pokemon_util.h"
#include "battle_setup.h"
#include "battle_controllers.h"
#include "battle_anim.h"
#include "palette.h"
#include "tourmaline_raid.h"
#include "constants/tourmaline_raids.h"
#include "sprite.h"
#include "sound.h"
#include "battle_gfx_sfx_util.h"
#include "save.h"
#include "gba/flash_internal.h"
#include "item.h"
#include "tourmaline_difficulty.h"
#include "random.h"
#include "rtc.h"
#include "trainer_util.h"
#include "battle_gimmick.h"
#include "constants/opponents.h"
#include "data.h"
#include "pokemon.h"
#include "string_util.h"
#include "task.h"
#include "title_screen.h"
#include "tourmaline_autopilot.h"
#include "difficulty.h"
#include "constants/difficulty.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/species.h"
#include "constants/vars.h"

#define REG_DEBUG_ENABLE (*(vu16 *)0x4FFF780)
#define REG_DEBUG_FLAGS  (*(vu16 *)0x4FFF700)
#define REG_DEBUG_STRING ((char *)0x4FFF600)

extern const u8 Common_EventScript_Raid[];
extern const u8 Common_EventScript_Totem[];

enum { AP_BOOT, AP_WAIT_OW, AP_RAID, AP_WARP, AP_DOOR, AP_FUZZ, AP_OPTIONS, AP_DONE, AP_PROF, AP_MONKEY, AP_ANIMS, AP_PLACES, AP_SHOW, AP_ITEMS, AP_START, AP_MENUS, AP_TITLE };

#if TOURMALINE_AUTOPILOT == 8 || TOURMALINE_AUTOPILOT == 10 || TOURMALINE_AUTOPILOT == 11 || TOURMALINE_AUTOPILOT == 12 || TOURMALINE_AUTOPILOT == 13 || TOURMALINE_AUTOPILOT == 16 || TOURMALINE_AUTOPILOT == 31 || defined(AP_OLD_SAVE)
// the player's save, written into flash before it is loaded (autopilot.sav in the repo root)
static const u8 sApSave[] = INCBIN_U8("autopilot.sav");
#endif

const u8 *Tourmaline_DebugAnimPtr(void);
extern u32 gOamMatrixAllocBitmap;
extern u32 gApLastMain;
extern u32 gApDestroyed[MAX_SPRITES + 1][3];
// monkey.sh writes another seed into each copy of the ROM
const volatile u32 gTourmalineApSeed[2] = { 0x5EED1234, 1 };
#ifndef AP_BATTLES
#define AP_BATTLES 40
#endif

static EWRAM_DATA u32 sFrame = 0;
static EWRAM_DATA u32 sState = 0;
static EWRAM_DATA u32 sTimer = 0;
static EWRAM_DATA u32 sMark = 0;
static EWRAM_DATA u32 sWarps = 0;
static EWRAM_DATA bool8 sSeenBattle = FALSE;
static EWRAM_DATA bool8 sOpened = FALSE;

static char *PutStr(char *dst, const char *src)
{
    while (*src)
        *dst++ = *src++;
    return dst;
}

static char *PutHex(char *dst, u32 v)
{
    s32 i;
    *dst++ = '0';
    *dst++ = 'x';
    for (i = 28; i >= 0; i -= 4)
        *dst++ = "0123456789abcdef"[(v >> i) & 0xF];
    return dst;
}

// writes "label a b c ..." to the mGBA log
static void ApLog(const char *label, u32 n, const u32 *vals)
{
    char *p = REG_DEBUG_STRING;
    u32 i;

    if (!sOpened)
    {
        REG_DEBUG_ENABLE = 0xC0DE;
        sOpened = TRUE;
    }
    p = PutStr(p, "AP ");
    p = PutStr(p, label);
    for (i = 0; i < n; i++)
    {
        *p++ = ' ';
        p = PutHex(p, vals[i]);
    }
    *p = '\0';
    REG_DEBUG_FLAGS = 3 | 0x100; // info
}

static void ApExit(u32 code)
{
    u32 v[1] = { code };
    ApLog("exit", 1, v);
    {
        register u32 _exitCode asm("r0") = code;
        asm("swi 0x3" :: "r" (_exitCode));
    }
}

void gApAssertInfo(void) // assertf.c: the battle at a failed assertion, at most 60 times
{
    static EWRAM_DATA u32 sCount = 0;
    u32 b;

    if (!gMain.inBattle || gBattleStruct == NULL || ++sCount > 60)
        return;
    for (b = 0; b < gBattlersCount; b++)
    {
        u32 w[7] = { b | gBattlerAttacker << 4, gChosenActionByBattler[b], gChosenMoveByBattler[b], gBattleStruct->chosenMovePositions[b], gBattleMons[b].moves[0] | gBattleMons[b].moves[1] << 16, gBattleMons[b].moves[2] | gBattleMons[b].moves[3] << 16, gBattleMons[b].species };
        ApLog("ainfo", 7, w);
    }
}

void gApFatal(void) // assertf.c
{
    ApExit(96);
}

static void PressA(void)
{
    if (sFrame % 6 == 0)
    {
        gMain.newKeys |= A_BUTTON;
        gMain.newAndRepeatedKeys |= A_BUTTON;
        gMain.heldKeys |= A_BUTTON;
    }
}

#if TOURMALINE_AUTOPILOT == 12 || TOURMALINE_AUTOPILOT >= 14
// Writes the screen to the log ("AP scr ..." lines): the GPU registers, the palette, OAM and VRAM
// as hex. dev_scripts/tourmaline/ap_screens.py turns them into pictures.
static void ApDumpBytes(const char *label, const u8 *src, u32 size)
{
    u32 off, i;

    for (off = 0; off < size; off += 100)
    {
        char *p = REG_DEBUG_STRING;
        p = PutStr(p, "AP scr ");
        p = PutStr(p, label);
        *p++ = ' ';
        for (i = 16; i <= 16; i -= 4)
            *p++ = "0123456789abcdef"[(off >> i) & 0xF];
        *p++ = ' ';
        for (i = 0; i < 100 && off + i < size; i++)
        {
            *p++ = "0123456789abcdef"[src[off + i] >> 4];
            *p++ = "0123456789abcdef"[src[off + i] & 0xF];
        }
        *p = '\0';
        REG_DEBUG_FLAGS = 3 | 0x100;
    }
}

extern u32 gTmFxFailed; // pictures of a move that found no room (battle_anim_tourmaline_moves.c)

static void ApDumpScreen(u32 step)
{
    u16 regs[0x30];
    u32 i, v[2] = { sFrame, step };

    for (i = 0; i < 0x30; i++)
        regs[i] = GetGpuReg(i * 2);
    ApLog("shot", 2, v);
    ApDumpBytes("io", (const u8 *)regs, sizeof(regs));
    ApDumpBytes("pal", (const u8 *)PLTT, PLTT_SIZE);
    ApDumpBytes("oam", (const u8 *)OAM, OAM_SIZE);
    ApDumpBytes("vram", (const u8 *)VRAM, 0x18000);
}

#if TOURMALINE_AUTOPILOT == 12 || TOURMALINE_AUTOPILOT >= 16
#ifdef AP_BOSS
#define IS_BOSS_SHOW TRUE
#else
#define IS_BOSS_SHOW FALSE
#endif
// pictures of the general animations (B_ANIM_...) in a battle: one every AP_SHOT_EVERY frames
#ifndef AP_SHOT_EVERY
#define AP_SHOT_EVERY (TOURMALINE_AUTOPILOT >= 17 ? 90 : TOURMALINE_AUTOPILOT == 16 ? 7 : 14)
#endif
#ifndef AP_MOVE
#define AP_MOVE MOVE_DARK_PULSE
#endif
#ifndef AP_ATK
#define AP_ATK 999
#endif
#ifndef AP_MAX_SHOTS
#define AP_MAX_SHOTS 160
#endif
static EWRAM_DATA u32 sShots = 0;
static EWRAM_DATA UNUSED u32 sAnimFrame = 0;
static UNUSED void ApAnimShots(void)
{
    if (!gMain.inBattle || gMain.callback2 != BattleMainCB2)
        return;
    static EWRAM_DATA u32 sIdle = 0;
    if (gAnimScriptActive)
        sAnimFrame++, sIdle = 0;
    else
        sAnimFrame = 0, sIdle++;
    // during an animation, and once shortly after it: is anything left over?
    if (sShots < AP_MAX_SHOTS && ((gAnimScriptActive && sAnimFrame % AP_SHOT_EVERY == 4) || sIdle == 12))
    {
        ApDumpScreen(sAnimFrame);
        sShots++;
    }
}
#endif

#if TOURMALINE_AUTOPILOT == 14 || TOURMALINE_AUTOPILOT == 15
static void ApPress(u16 keys)
{
    gMain.newKeys |= keys;
    gMain.newAndRepeatedKeys |= keys;
    gMain.heldKeys |= keys;
}

// plays the scene with button presses; a picture 50 frames after each new step
static void ApProfFrame(void)
{
    u32 step = Autopilot_ProfStep();

    if (step != sMark)
    {
        sMark = step;
        sTimer = 0;
        sSeenBattle = FALSE; // here: "picture taken"
    }
    sTimer++;
    if (!sSeenBattle && sTimer == 50 && sWarps < 40)
    {
        ApDumpScreen(step);
        sSeenBattle = TRUE;
        sWarps++;
    }
    if (Autopilot_InBuilder())
    {
        // change the head, roll the dice, take a picture of each, then DONE
        switch (sTimer)
        {
        case 70:  ApPress(DPAD_RIGHT); break;
        case 90:  ApPress(DPAD_DOWN); break;
        case 100: ApPress(DPAD_RIGHT); break;
        case 130: ApDumpScreen(step); break;
        case 140: case 148: case 156: case 164: case 172: case 180: ApPress(DPAD_DOWN); break;
        case 190: ApPress(A_BUTTON); break;
        case 230: ApDumpScreen(step); break;
        case 240: ApPress(DPAD_DOWN); break;
        case 250: ApPress(A_BUTTON); break;
        }
    }
    else if (!Autopilot_InMainMenu())
    {
        // the naming screen: START jumps to OK, then A
        if (gMain.callback2 == CB2_NewGame)
            ApExit(0);
        if (sFrame % 60 == 20)
            ApPress(START_BUTTON);
        else if (sFrame % 60 == 50)
            ApPress(A_BUTTON);
    }
    else if (sTimer > 60 && sTimer % 20 == 0)
    {
        ApPress(A_BUTTON);
    }
}
#endif
#endif

static void LogBattleState(void)
{
    u32 v[9];
    v[0] = sFrame;
    v[1] = (u32)gMain.callback2;
    v[2] = (u32)gBattleMainFunc;
    v[3] = (u32)gBattlescriptCurrInstr;
    v[4] = gBattleCommunication[0];
    v[5] = gBattleControllerExecFlags;
    v[6] = gBattleOutcome;
    v[7] = gMain.inBattle;
    v[8] = gBattleMons[1].hp;
    ApLog("state", 9, v);
}

#if TOURMALINE_AUTOPILOT == 25
// Pictures of the menus in German (AP_ENGLISH: in English), then the code BEGINNING, flying to
// CORALIA ISLE, and fishing and surfing there.
#include "field_weather.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "item_menu.h"
#include "metatile_behavior.h"
#include "party_menu.h"
#include "pokedex.h"
#include "pokemon_storage_system.h"
#include "pokenav.h"
#include "region_map.h"
#include "shop.h"
#include "trainer_card.h"
#include "tourmaline_start_menu.h"
#include "constants/songs.h"
void BedroomPC(void);
const u8 *Autopilot_RedeemCode(const u8 *code);
bool32 Autopilot_IsFishOnHook(void);

static void ApKey(u16 key)
{
    gMain.newKeys |= key;
    gMain.newAndRepeatedKeys |= key;
}

static bool32 ApFree(void)
{
    return gMain.callback2 == CB2_Overworld && !ArePlayerFieldControlsLocked();
}

static void ApMart(void)
{
    static const u16 items[] = { ITEM_POKE_BALL, ITEM_POTION, ITEM_ANTIDOTE, ITEM_NONE };
    CreatePokemartMenu(items);
}

static void ApStorage(void) { ShowPokemonStorageSystemPC(); }
static void ApRoomPC(void) { BedroomPC(); }
static void ApCard(void) { ShowPlayerTrainerCard(CB2_ReturnToFieldWithOpenMenu); }

#define SHOT 0xFFFF
#define L DPAD_LEFT
#define R DPAD_RIGHT
#define U DPAD_UP
#define D DPAD_DOWN
#define A A_BUTTON
#define B B_BUTTON
static const struct { void (*open)(void); bool8 field; u16 keys[26]; } sPages[] =
{
    { CB2_BagMenuFromStartMenu, FALSE, { SHOT, A, SHOT, B, R, SHOT, R, SHOT, R, SHOT, R, SHOT, START_BUTTON, SHOT } },
    { CB2_PartyMenuFromStartMenu, FALSE, { SHOT, A, SHOT, A, 0, SHOT, R, SHOT, R, SHOT, A, 0, SHOT, B, R, SHOT } },
    { CB2_InitOptionMenu, FALSE, { SHOT } },
    { ApCard, FALSE, { 0, 0, SHOT, A, 0, SHOT } },
    { CB2_OpenPokedex, FALSE, { 0, SHOT, SELECT_BUTTON, 0, SHOT, A, SHOT } },
    { ApStorage, TRUE, { SHOT, D, SHOT, A, 0, 0, 0, SHOT, A, SHOT, B, B, SHOT } },
    { ApRoomPC, TRUE, { SHOT, A, SHOT, D, SHOT, A, 0, SHOT } },
    { ApMart, TRUE, { SHOT, A, 0, 0, SHOT, A, SHOT, A, SHOT } },
    { CB2_InitPokeNav, FALSE, { 0, 0, SHOT, D, SHOT, A, 0, SHOT, B, 0, U, A, 0, 0, SHOT } },
};
#undef L
#undef R
#undef U
#undef D
#undef A
#undef B

static void ApMenusFrame(void)
{
    static EWRAM_DATA u32 sPage = 0;
    static EWRAM_DATA u32 sStep = 0;
    static EWRAM_DATA u16 sDir = 0;
    static EWRAM_DATA u32 sTries = 0;
    static EWRAM_DATA s16 sX = 0;
    static EWRAM_DATA s16 sY = 0;
    u32 t = sFrame - sMark, n, v[5] = {0};

    if (sTimer++ == 0)
    {
#ifdef AP_ENGLISH
        gSaveBlock2Ptr->optionsLanguage = 1;
#endif
        for (n = 0; n < NUM_BADGES; n++)
            FlagSet(gBadgeFlags[n]);
        FlagSet(FLAG_SYS_POKEDEX_GET);
        FlagSet(FLAG_SYS_POKENAV_GET);
        FlagSet(FLAG_VISITED_CORALIA_ISLE);
        EnableNationalPokedex();
        GetSetPokedexFlag(SpeciesToNationalPokedexNum(SPECIES_KROOKODILE), FLAG_SET_SEEN);
        GetSetPokedexFlag(SpeciesToNationalPokedexNum(SPECIES_KROOKODILE), FLAG_SET_CAUGHT);
        AddBagItem(ITEM_ORAN_BERRY, 5);
        AddBagItem(ITEM_TM_PROTECT, 1);
        AddBagItem(ITEM_SUPER_ROD, 1);
        gSaveBlock1Ptr->registeredItem = ITEM_SUPER_ROD;
        n = MOVE_SURF;
        SetMonData(&gPlayerParty[0], MON_DATA_MOVE1, &n);
        n = 15;
        SetMonData(&gPlayerParty[0], MON_DATA_PP1, &n);
        n = MOVE_FLY;
        SetMonData(&gPlayerParty[1], MON_DATA_MOVE1, &n);
#ifdef AP_NO_MENUS
        sStep = 3;
#endif
        sMark = sFrame;
        return;
    }
    switch (sStep)
    {
    case 0: // open a page
        if (t < 90)
            break;
        v[0] = sPage;
        ApLog("page", 1, v);
        if (sPages[sPage].field)
        {
            LockPlayerFieldControls();
            sPages[sPage].open();
        }
        else
        {
            PlayRainStoppingSoundEffect();
            CleanupOverworldWindowsAndTilemaps();
            if (sPages[sPage].open == ApCard)
            {
                ApCard();
            }
            else
            {
                gMain.savedCallback = CB2_ReturnToFieldWithOpenMenu;
                SetMainCallback2(sPages[sPage].open);
            }
        }
        sStep = 1;
        sMark = sFrame;
        break;
    case 1:
        if (t < 90 || t % 45 != 0)
            break;
        n = (t - 90) / 45;
        if (n < ARRAY_COUNT(sPages[0].keys) && sPages[sPage].keys[n] == SHOT)
            ApDumpScreen(sPage * 100 + n);
        else if (n < ARRAY_COUNT(sPages[0].keys))
            ApKey(sPages[sPage].keys[n]);
        else
        {
            sStep = 2;
            sMark = sFrame;
        }
        break;
    case 2: // B until the field is back
        if (t % 12 == 0)
            ApKey(B_BUTTON);
        if (t > 60 && t % 12 == 6 && ApFree())
        {
            sMark = sFrame;
            sStep = 0;
            if (++sPage == ARRAY_COUNT(sPages))
                sStep = 3;
        }
        if (t > 2400)
        {
            ApDumpScreen(sPage * 100 + 99);
            ApExit(40 + sPage);
        }
        break;
    case 3: // the code
    {
        u32 balls = CountTotalItemQuantityInBag(ITEM_POKE_BALL), potions = CountTotalItemQuantityInBag(ITEM_POTION), candies = CountTotalItemQuantityInBag(ITEM_RARE_CANDY);
        const u8 *msg = Autopilot_RedeemCode(COMPOUND_STRING("Beginning"));
        v[0] = CountTotalItemQuantityInBag(ITEM_POKE_BALL) - balls;
        v[1] = CountTotalItemQuantityInBag(ITEM_POTION) - potions;
        v[2] = CountTotalItemQuantityInBag(ITEM_RARE_CANDY) - candies;
        v[3] = StringLength(msg);
        Autopilot_RedeemCode(COMPOUND_STRING("BEGINNING")); // a second time: nothing
        v[4] = CountTotalItemQuantityInBag(ITEM_POKE_BALL) - balls;
        ApLog("code", 5, v);
        sStep = 4;
        sMark = sFrame;
        break;
    }
    case 4: // fly: the cursor is already on the isle
        if (t == 30)
        {
            gPartyMenu.slotId = 1;
            CleanupOverworldWindowsAndTilemaps();
            SetMainCallback2(CB2_OpenFlyMap);
        }
        if (t == 260)
            ApDumpScreen(900);
        if (t == 270)
            ApKey(A_BUTTON);
        if (t > 600 && ApFree())
        {
            v[0] = gSaveBlock1Ptr->location.mapGroup;
            v[1] = gSaveBlock1Ptr->location.mapNum;
            v[2] = v[0] == MAP_GROUP(MAP_CORALIA_ISLE) && v[1] == MAP_NUM(MAP_CORALIA_ISLE);
            ApLog("flown", 3, v);
            ApDumpScreen(901);
            if (!v[2])
                ApExit(50);
            sX = 20; // the south beach: sand on the edge of the water
            sY = 15;
            sDir = DPAD_DOWN;
            v[0] = sX;
            v[1] = sY;
            v[2] = sDir;
            ApLog("shore", 3, v);
            SetWarpDestination(MAP_GROUP(MAP_CORALIA_ISLE_SOUTH_BEACH), MAP_NUM(MAP_CORALIA_ISLE_SOUTH_BEACH), WARP_ID_NONE, sX, sY);
            DoWarp();
            sStep = 5;
            sMark = sFrame;
        }
        if (t > 2000)
        {
            ApDumpScreen(998);
            ApExit(52);
        }
        break;
    case 5: // fish
        if (t < 150)
            break;
        if (t == 150 && ApFree())
        {
            ApKey(sDir);
            gMain.heldKeys |= sDir;
        }
        if (t == 190 && !gMain.inBattle)
            ApKey(SELECT_BUTTON);
        if (t > 230 && t % 14 == 0 && !gMain.inBattle && !ApFree() && Autopilot_IsFishOnHook())
            ApKey(A_BUTTON);
        if (t == 300 && sTries == 0)
            ApDumpScreen(910);
        if (gMain.inBattle && gBattleMons[1].species != SPECIES_NONE)
        {
            v[0] = gBattleMons[1].species;
            v[1] = sTries;
            ApLog("fished", 2, v);
            sStep = 6;
            sMark = sFrame;
        }
        else if (t > 500 && ApFree())
        {
            sMark = sFrame - 160;
            if (++sTries > 25)
                ApExit(53);
        }
        break;
    case 6: // win the battle
    case 9:
        if (gMain.inBattle && gMain.callback2 == BattleMainCB2 && gBattleMons[1].hp > 1)
            gBattleMons[1].hp = 1;
        if (gMain.inBattle)
            gBattleMons[1].ability = ABILITY_NONE; // WATER ABSORB would heal it from SURF forever
        if (t == 700)
            ApDumpScreen(920 + sStep);
        if (t % 10 == 0 && !(t > 640 && t < 720))
            ApKey(A_BUTTON);
        if (t > 300 && !gMain.inBattle && ApFree())
        {
            if (sStep == 9)
                ApExit(0);
            sStep = 7;
            sMark = sFrame;
        }
        if (t > 6000)
        {
            ApDumpScreen(997);
            ApExit(54);
        }
        break;
    case 7: // onto the water
        if (t == 30)
        {
            HealPlayerParty();
            ApKey(A_BUTTON);
        }
        if (t == 110)
            ApDumpScreen(930);
        if (t > 120 && t % 20 == 0 && !ApFree())
            ApKey(A_BUTTON);
        if (t > 200 && ApFree() && TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING))
        {
            ApLog("surfing", 0, v);
            ApDumpScreen(931);
            sStep = 8;
            sMark = sFrame;
        }
        if (t > 1500)
        {
            ApDumpScreen(996);
            ApExit(55);
        }
        break;
    case 8: // back and forth until a wild battle starts
        if (ApFree())
            gMain.heldKeys |= (t / 32) % 2 ? DPAD_LEFT : DPAD_RIGHT;
        if (gMain.inBattle && gBattleMons[1].species != SPECIES_NONE)
        {
            v[0] = gBattleMons[1].species;
            v[1] = TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING);
            v[2] = t;
            ApLog("surfbattle", 3, v);
            sStep = 9;
            sMark = sFrame;
        }
        if (t > 9000)
            ApExit(56);
        break;
    }
}
#endif

#if TOURMALINE_AUTOPILOT == 22
// Shows every species from AP_FROM to AP_TO: as a follower, in battle from the back and (the next
// one) from the front. Then the evolution pages of AP_DEX (a National Dex number) in the Pokedex.
#include "pokedex.h"
#include "event_object_movement.h"
#ifndef AP_FROM
#define AP_FROM SPECIES_PLAGUIN
#define AP_TO   SPECIES_ZEPHYREON
#endif
#ifndef AP_DEX
#define AP_DEX  NATIONAL_DEX_EEVEE
#endif
static void ApKey(u16 key)
{
    gMain.newKeys |= key;
    gMain.newAndRepeatedKeys |= key;
}

static void ApShowFrame(void)
{
    static EWRAM_DATA u32 sNow = 0;
    static EWRAM_DATA u32 sPhase = 0;
    u32 v[2];

    if (sTimer == 0)
        sNow = AP_FROM;
    sTimer++;
    switch (sPhase)
    {
    case 0: // the follower
        if (sTimer < 30)
            break;
        ZeroPlayerPartyMons();
        ScriptGiveMon(sNow, 50, ITEM_NONE);
        UpdateFollowingPokemon();
        sPhase = 1;
        sMark = sFrame;
        break;
    case 1:
        if (sFrame - sMark < 60)
            gMain.heldKeys |= (sFrame - sMark < 30) ? DPAD_RIGHT : DPAD_LEFT;
        if (sFrame - sMark == 90)
        {
            ApDumpScreen(sNow);
            CreateScriptedWildMon(sNow + 1 > AP_TO ? AP_FROM : sNow + 1, 5, ITEM_NONE);
            BattleSetup_StartScriptedWildBattle();
            sPhase = 2;
        }
        break;
    case 2: // the battle
        if (gMain.inBattle && gMain.callback2 == BattleMainCB2 && Tourmaline_IsChoosingAction())
        {
            v[0] = sNow;
            ApLog("shown", 1, v);
            ApDumpScreen(sNow);
            gBattleMons[1].hp = 1;
            gBattleMons[0].moves[0] = MOVE_SURF; // hits every type
            gBattleMons[0].pp[0] = 15;
            sPhase = 3;
        }
        else if (sFrame % 8 == 0)
        {
            ApKey(A_BUTTON);
        }
        break;
    case 3:
        if (sFrame % 9 == 0)
            ApKey(A_BUTTON);
        if (!gMain.inBattle && gMain.callback2 == CB2_Overworld && !ArePlayerFieldControlsLocked())
        {
            sPhase = 0;
            sTimer = 1;
            if (++sNow > AP_TO)
            {
                EnableNationalPokedex();
                GetSetPokedexFlag(AP_DEX, FLAG_SET_SEEN);
                GetSetPokedexFlag(AP_DEX, FLAG_SET_CAUGHT);
                sPhase = 4;
                sMark = sFrame;
                SetMainCallback2(CB2_OpenPokedex);
            }
        }
        break;
    case 4:
        {
            u32 t = sFrame - sMark, right = 0, down = 0; // the list starts at the first Pokemon that was seen
            if (t >= 200 && t % 40 == 0)
            {
                u32 n = (t - 200) / 40;
                if (n == 0)
                    ApDumpScreen(1);
                if (n < right)
                    ApKey(DPAD_RIGHT);
                else if (n < right + down)
                    ApKey(DPAD_DOWN);
                else if (n == right + down)
                    ApKey(A_BUTTON);
                else if (n >= right + down + 6)
                {
                    static const u16 keys[] = { 0, DPAD_RIGHT, 0, DPAD_RIGHT, 0, SELECT_BUTTON, 0, SELECT_BUTTON, 0, DPAD_LEFT, 0, DPAD_RIGHT, 0 };
                    u32 m = n - right - down - 6;
                    if (m % 3 == 0 && m / 3 < ARRAY_COUNT(keys))
                    {
                        if (keys[m / 3] != 0)
                            ApKey(keys[m / 3]);
                        else
                            ApDumpScreen(m);
                    }
                    if (m / 3 >= ARRAY_COUNT(keys))
                        ApExit(0);
                }
            }
        }
        break;
    }
}
#endif

#if TOURMALINE_AUTOPILOT == 23
// The nurse of Oldale Town with a stop watch, then the three items that are never used up:
// with SELECT and from the Bag.
#include "field_effect.h"
#include "item_menu.h"
#include "wild_encounter.h"
#include "constants/field_effects.h"
static void ApKey(u16 key)
{
    gMain.newKeys |= key;
    gMain.newAndRepeatedKeys |= key;
}

static bool32 ApFree(void)
{
    return gMain.callback2 == CB2_Overworld && !ArePlayerFieldControlsLocked();
}

static void ApHurt(void)
{
    u32 hp = 1;
    SetMonData(&gPlayerParty[0], MON_DATA_HP, &hp);
}

static void ApItemsLog(u32 step)
{
    u32 v[7] = { step, GetMonData(&gPlayerParty[0], MON_DATA_HP), GetMonData(&gPlayerParty[0], MON_DATA_LEVEL), VarGet(VAR_REPEL_STEP_COUNT), IsWildLevelAllowedByRepel(100),
                 CheckBagHasItem(ITEM_POKE_VIAL, 1) + CheckBagHasItem(ITEM_INFINITE_REPEL, 1) + CheckBagHasItem(ITEM_INFINITE_CANDY, 1), sFrame };
    ApLog("items", 7, v);
}

static void ApItemsFrame(void)
{
    static const u16 items[] = { ITEM_POKE_VIAL, ITEM_INFINITE_REPEL, ITEM_INFINITE_REPEL, ITEM_INFINITE_CANDY, ITEM_INFINITE_CANDY };
    static EWRAM_DATA u32 sStep = 0;
    static EWRAM_DATA u32 sHeal = 0;
    u32 t = sFrame - sMark;

    switch (sStep)
    {
    case 0:
        for (t = 0; t < NUM_BADGES; t++) // no level cap
            FlagSet(gBadgeFlags[t]);
        FlagSet(FLAG_IS_CHAMPION);
        FlagSet(TRAINER_FLAG_ID(TRAINER_ISLE_SERICA));
        AddBagItem(ITEM_POKE_VIAL, 1);
        AddBagItem(ITEM_INFINITE_REPEL, 1);
        AddBagItem(ITEM_INFINITE_CANDY, 1);
        ApHurt();
        SetWarpDestination(MAP_GROUP(MAP_MOSSGROVE_POKEMON_CENTER_1F), MAP_NUM(MAP_MOSSGROVE_POKEMON_CENTER_1F), WARP_ID_NONE, 7, 4);
        DoWarp();
        sStep = 1;
        sMark = sFrame;
        break;
    case 1:
        if (t < 120 || !ApFree())
            break;
        ApKey(DPAD_UP);
        gMain.heldKeys |= DPAD_UP;
        sStep = 2;
        sMark = sFrame;
        break;
    case 2: // the nurse
        if (t == 30)
            ApKey(A_BUTTON);
        if (t > 40 && t % 8 == 0)
            ApKey(A_BUTTON);
        if (FieldEffectActiveListContains(FLDEFF_POKECENTER_HEAL))
        {
            sHeal++;
            if (sHeal == 40)
                ApDumpScreen(sHeal);
        }
        if (t > 60 && sHeal != 0 && !FieldEffectActiveListContains(FLDEFF_POKECENTER_HEAL) && ApFree())
        {
            u32 v[2] = { sHeal, t };
            ApLog("nurse", 2, v);
            ApItemsLog(2);
            sStep = 3;
            sTimer = 0;
            sMark = sFrame;
        }
        break;
    case 3: // SELECT
        if (t == 1)
        {
            ApHurt();
            gSaveBlock1Ptr->registeredItem = items[sTimer];
            ApItemsLog(100 + sTimer);
        }
        if (t == 60)
            ApKey(SELECT_BUTTON);
        if (t == 160)
            ApDumpScreen(sTimer);
        if (t > 170 && t % 30 == 0)
            ApKey(t > 900 ? B_BUTTON : A_BUTTON);
        if (t > 260 && ApFree())
        {
            ApItemsLog(110 + sTimer);
            sMark = sFrame;
            if (++sTimer == 4)
            {
                sStep = 4;
                sTimer = 0;
            }
        }
        if (t > 2500)
        {
            ApDumpScreen(99);
            ApExit(30);
        }
        break;
    case 4: // the Bag: the key items are one pocket to the left
        if (t == 60)
        {
            ApHurt();
            ApItemsLog(200);
            gFieldCallback = FieldCB_ContinueScript;
            PlayRainStoppingSoundEffect();
            CleanupOverworldWindowsAndTilemaps();
            SetMainCallback2(CB2_BagMenuFromStartMenu);
        }
        if (t == 160)
            ApKey(DPAD_LEFT);
        if (t >= 240 && t < 2000 && t % 40 == 0)
        {
            static const u16 keys[] = { DPAD_DOWN, DPAD_DOWN, DPAD_DOWN, DPAD_DOWN, A_BUTTON, A_BUTTON, 0, 0, 0, 0, 0, 0, A_BUTTON, 0, DPAD_DOWN, 0, A_BUTTON, 0,
                                        A_BUTTON, 0, 0, 0, A_BUTTON, 0, 0, A_BUTTON, 0, 0, 0, A_BUTTON, 0, 0, A_BUTTON, 0, 0, 0 };
            u32 n = (t - 240) / 40;
            if (n < ARRAY_COUNT(keys) && keys[n] != 0)
                ApKey(keys[n]);
            else
                ApDumpScreen(n);
        }
        if (t == 2000)
        {
            ApItemsLog(210);
            ApExit(0);
        }
        break;
    }
}
#endif

#if TOURMALINE_AUTOPILOT == 21
// Goes to every place of a raid or totem on the maps, takes pictures and touches it.
// AP_BADGES = n: with n badges and without the code RAIDALARM; AP_HOUR = the time (21); AP_MOVE = its attack.
// AP_PLAY = n: only place n, fights the battle (with a very strong lead) and looks again.
#ifndef AP_PLAY
#define AP_PLAY 0xFF
#endif
static bool32 ApIsPlaceThere(void)
{
    u32 i;

    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (gObjectEvents[i].active && gObjectEvents[i].localId >= 70 && gObjectEvents[i].localId <= 99)
            return TRUE;
    }
    return FALSE;
}

static void ApPlacesFrame(void)
{
    static EWRAM_DATA u32 sPlace = 0;
    struct BossPlace place;
    u32 v[4];

    if (AP_PLAY != 0xFF && sTimer == 0)
        sPlace = AP_PLAY;
#ifdef AP_FIRST
    if (sTimer == 0 && sPlace < AP_FIRST)
        sPlace = AP_FIRST;
#endif
    if (sTimer == 0)
    {
        if (!Tourmaline_GetPlaceNumber(sPlace, &place))
            ApExit(0);
        SetWarpDestination(place.map >> 8, place.map & 0xFF, WARP_ID_NONE, place.x, place.y + 1);
        DoWarp();
        sTimer = 1;
        return;
    }
    if (sTimer == 1)
    {
        if (gMain.callback2 != CB2_Overworld || ArePlayerFieldControlsLocked())
            return;
    }
    sTimer++;
    if (sTimer == 60 || sTimer == 75 || sTimer == 90)
        ApDumpScreen(sPlace * 10 + (sTimer - 60) / 15);
    if (sTimer >= 95 && sTimer < 100)
        gMain.heldKeys = gMain.newKeys = DPAD_UP;
    if (sTimer == 120)
    {
        v[0] = sPlace;
        v[1] = ApIsPlaceThere();
        ApLog("place", 2, v);
        gMain.newKeys = A_BUTTON;
    }
    if (sTimer == 300)
    {
        v[0] = sPlace;
        v[1] = ArePlayerFieldControlsLocked(); // the script has started
        ApLog("touched", 2, v);
        ApDumpScreen(sPlace * 10 + 3);
    }
    if (AP_PLAY != 0xFF && sTimer > 300)
    {
        static EWRAM_DATA u32 sAfter = 0;
        if (gBattleOutcome != 0 && !gMain.inBattle) // slowly: the screen with the rewards
        {
            sAfter++;
            if (sAfter % 8 == 0 && sAfter < 1600)
                ApDumpScreen(2000 + sAfter / 8);
            if (sAfter % 160 == 0)
                gMain.newKeys = A_BUTTON;
            if (sAfter < 1600)
                return;
        }
        if (sTimer % 16 == 0)
            gMain.newKeys = A_BUTTON;
        else if (gMain.inBattle && sTimer % 128 == 8) // out of a menu again
            gMain.newKeys = sTimer % 256 == 8 ? B_BUTTON : DPAD_LEFT;
        if (gMain.inBattle && gBattleMons[0].hp != 0 && gBattleMons[0].hp < 700) // it must win
            gBattleMons[0].hp = 999, SetMonData(&gPlayerParty[0], MON_DATA_HP, &gBattleMons[0].hp);
        if (gMain.inBattle && gBattleMons[0].hp != 0)
            gBattleMons[0].spAttack = 999, gBattleMons[0].pp[0] = 20, gBattleMons[0].volatiles.disabledMove = MOVE_NONE; // it only knows one move
        if (gMain.inBattle && sTimer % 600 == 0)
        {
            u32 w[6] = { gBattleTurnCounter, gBattleMons[0].hp, gBattleMons[1].hp, (u32)gBattlescriptCurrInstr, (u32)gBattlerControllerFuncs[0], gBattleControllerExecFlags };
            ApLog("place battle", 6, w);
            ApDumpScreen(5000 + sTimer / 600);
        }
        if (sTimer % 120 == 0 && !gMain.inBattle)
            ApDumpScreen(1000 + sTimer / 120);
        if (sTimer > 600 && gMain.callback2 == CB2_Overworld && !ArePlayerFieldControlsLocked())
        {
            v[0] = ApIsPlaceThere();
            v[1] = gBattleOutcome;
            ApLog("after", 2, v);
            ApDumpScreen(9999);
            ApExit(0);
        }
        return;
    }
    if (sTimer > 300 && sTimer % 16 == 0)
        gMain.newKeys = B_BUTTON;
    if (sTimer > 340 && !ArePlayerFieldControlsLocked())
    {
        sPlace++;
        sTimer = 0;
    }
}
#endif

// main.c, every frame after the buttons are read
#if TOURMALINE_AUTOPILOT == 24 || TOURMALINE_AUTOPILOT == 26 || TOURMALINE_AUTOPILOT == 27
// 24: the start of the game: nightmare, house, the way to the laboratory with LINNEA, both battles there, then all five trainers to MOSSGROVE
// 26: the sights of the isle: camp fire, sand castles, lighthouse, waterfall, shops, a visible wild POKéMON, a save from the old isle
#include "tourmaline_nightmare.h"
#include "tourmaline_boss.h"
#include "field_message_box.h"
#include "field_name_box.h"
#include "event_scripts.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "wild_encounter_ow.h"
#include "constants/event_objects.h"
#include "constants/moves.h"
#define WALK(x, y) {x, y, 0}
#define KEY(k)     {-1, -1, k}   // press a key once
#define SHOT       {-2, 0, 0}
#define PUSH(k)    {-3, 0, k}    // hold a key until the map changes
#define GIVE       {-4, 0, 0}
#define GRASS      {-5, 0, 0}    // walk up and down until a battle has been won
#define WARP(m, x, y) {-6, m, (x) << 8 | (y)}
#define TIME(h)    {-7, h, 0}
#define WAIT(n)    {-8, 0, n}
#define OLDSAVE    {-9, 0, 0}
#define HAS(i)     {-10, 0, i}
#define LOSE(f)    {-11, 0, f}    // as if the last battle had been lost, with the parents at home or not
#define PARTY      {-12, 0, 0}   // two strong POKéMON
#define TEXT(i)    {-13, i, 0}   // a text with speakers
#define ENGLISH    {-14, 0, 0}
#define GOTO(x, y) {-15, x, y}   // finds the way itself, around people and webs; goes on if there is none
#define SET(v, n)  {-16, n, v}   // a variable
#define ANSWER(k)  {-17, 0, k}   // the button for the next script instead of A
#define STATE      {-18, 0, 0}   // writes the first totem trial, the badge and the party to the log
#define HATCH      {-19, 0, 0}   // the EGGS of the party hatch after the next steps
#define FULL       {-20, 0, 0}   // a full party
#define SLIDE(k)   {-21, 0, k}   // one step in this direction, then wait until the oil lets go
#define SIGNALS    {-22, 0, 0}   // answers the signals on the 5th floor of the lighthouse
#define FIGHT(t, d) {-23, d, t}  // a battle against this trainer in this difficulty
#define FLYMAP     {-24, 0, 0}   // opens the map for flying
#define SEEN(s)    {-25, 0, s}   // the POKéDEX knows this species
#define OLDGAME(g, m) {-26, g, m} // goes on as a game that was saved on map m of group g, when ETERNIA was still group 75
#define TALK(x, y, k) GOTO(x, y), KEY(k), KEY(A_BUTTON), WAIT(60)
#if TOURMALINE_AUTOPILOT == 27 // the names of speakers in the name box
extern const u8 gTVPokemonTodayFailedText00[], ContestLiveUpdates_Text_Intro[], MatchCall_Text_Mom1[],
    CoraliaIsle_Text_LinneaGreets[], CoraliaIsle_SouthBeach_Text_MomPacked[], CoraliaIsle_SouthBeach_Text_CorvinStop[], CoraliaIsle_Text_Skitty[], CoraliaIsle_Text_SignLab[];
static const u8 *const sApTexts[] = {CoraliaIsle_Text_LinneaGreets, CoraliaIsle_SouthBeach_Text_MomPacked, CoraliaIsle_SouthBeach_Text_CorvinStop, CoraliaIsle_Text_Skitty, CoraliaIsle_Text_SignLab, gTVPokemonTodayFailedText00, ContestLiveUpdates_Text_Intro, MatchCall_Text_Mom1};
#endif
#ifndef AP_STARTER
#define AP_STARTER 0
#endif
static const s16 sWay[][3] =
{
#if TOURMALINE_AUTOPILOT == 27
    WARP(MAP_CORALIA_ISLE_SOUTH_BEACH, 24, 12), WAIT(60), TEXT(0), TEXT(1), TEXT(2), TEXT(3), TEXT(4), TEXT(5), TEXT(6), TEXT(7), 
    WARP(MAP_CORALIA_ISLE_SOUTH_BEACH, 24, 12), WAIT(60), ENGLISH, TEXT(0), TEXT(3), TEXT(6), SHOT,
#elif TOURMALINE_AUTOPILOT == 26
#ifdef TOURMALINE_SOAK // many battles with visible wild POKéMON on the water
    GIVE, TIME(14), WARP(MAP_CORALIA_ISLE_TRAIL, 45, 21), WALK(45, 19), KEY(DPAD_UP), KEY(A_BUTTON), WALK(45, 15),
    GRASS, GRASS, GRASS, GRASS, GRASS, GRASS, GRASS, GRASS, GRASS, GRASS, GRASS, GRASS,
#endif
    GIVE, TIME(14), WARP(MAP_CORALIA_ISLE_SOUTH_BEACH, 50, 11), SHOT, KEY(DPAD_RIGHT), WALK(52, 11), KEY(DPAD_UP), KEY(A_BUTTON),
    WALK(50, 11), WALK(50, 10), TIME(21), WAIT(9000), SHOT, KEY(DPAD_LEFT), KEY(A_BUTTON), TIME(9), WAIT(9000), SHOT,
    WARP(MAP_CORALIA_ISLE_SOUTH_BEACH, 36, 8), WALK(36, 7), KEY(DPAD_UP), KEY(A_BUTTON), SHOT, WARP(MAP_CORALIA_ISLE_SOUTH_BEACH, 24, 12), SHOT, WARP(MAP_CORALIA_ISLE_SOUTH_BEACH, 58, 9), SHOT,
    WARP(MAP_CORALIA_ISLE_WEST_BEACH, 14, 18), SHOT, KEY(DPAD_LEFT), KEY(A_BUTTON), WARP(MAP_CORALIA_ISLE_WEST_BEACH, 8, 23), KEY(DPAD_LEFT), KEY(A_BUTTON), SHOT, WARP(MAP_CORALIA_ISLE_WEST_BEACH, 18, 6), SHOT,
    WARP(MAP_CORALIA_ISLE_COAST, 7, 13), SHOT, WARP(MAP_CORALIA_ISLE_COAST, 38, 24), SHOT, WARP(MAP_CORALIA_ISLE_COAST, 21, 45), SHOT, WARP(MAP_CORALIA_ISLE_COAST, 40, 35), SHOT,
    WARP(MAP_CORALIA_ISLE_COAST, 16, 22), WALK(16, 21), WARP(MAP_CORALIA_ISLE_COAST, 20, 46), WALK(19, 46), WARP(MAP_CORALIA_ISLE_COAST, 27, 31), WALK(27, 29), // the three trainers
    WARP(MAP_CORALIA_ISLE_TRAIL, 45, 21), SHOT, WALK(45, 19), KEY(DPAD_UP), KEY(A_BUTTON), WALK(45, 11), SHOT, KEY(DPAD_UP), KEY(A_BUTTON), SHOT, WALK(45, 3), WALK(49, 3), KEY(DPAD_RIGHT), KEY(A_BUTTON), SHOT, HAS(ITEM_KINGDRANITE),
    TIME(22), WARP(MAP_MOSSGROVE, 14, 28), SHOT, WARP(MAP_MOSSGROVE, 24, 18), SHOT, WARP(MAP_CORALIA_ISLE, 18, 14), SHOT, TIME(12),
    WARP(MAP_MOSSGROVE_POKEMON_CENTER_1F, 7, 5), WALK(7, 4), KEY(DPAD_UP), KEY(A_BUTTON), SHOT, WALK(10, 4), WALK(10, 2), KEY(DPAD_UP), KEY(A_BUTTON), WAIT(60), SHOT,
    WALK(12, 2), PUSH(DPAD_UP), SHOT, WALK(2, 6), PUSH(DPAD_LEFT), WAIT(60), SHOT, WALK(12, 4), // up the stairs, down again
    WARP(MAP_MOSSGROVE_HERB_SHOP, 3, 5), SHOT, WALK(3, 4), KEY(DPAD_UP), KEY(A_BUTTON), SHOT, WARP(MAP_MOSSGROVE_MART, 4, 3), KEY(DPAD_LEFT), SHOT, WALK(3, 3), KEY(DPAD_LEFT), KEY(A_BUTTON),
    WARP(MAP_MOSSGROVE_HOUSE1, 3, 6), SHOT, WARP(MAP_MOSSGROVE_HOUSE2, 3, 6), SHOT, WARP(MAP_MOSSGROVE_HOUSE3, 3, 6), SHOT, WARP(MAP_MOSSGROVE_HOUSE4, 3, 6), SHOT,
    OLDSAVE, WAIT(200), SHOT,
#elif defined(AP_LEAVE) // the first totem trial: leaving is asked, giving up starts it again, a lost battle does not lead out of the woods
    GIVE, SET(VAR_CORALIA_TRIAL, 1), WARP(MAP_MOSSGROVE_TRIAL_WOODS, 0, 20), WAIT(60), WALK(2, 20), WAIT(30), STATE, GOTO(5, 34), KEY(DPAD_LEFT), KEY(A_BUTTON), WAIT(60), STATE,
    GOTO(3, 20), SHOT, ANSWER(B_BUTTON), WALK(1, 20), WAIT(30), SHOT, STATE, LOSE(0), WAIT(300), SHOT, STATE,
    ANSWER(A_BUTTON), GOTO(2, 20), WALK(1, 20), WAIT(60), SHOT, STATE, WALK(39, 20), PUSH(DPAD_RIGHT), WALK(2, 20), WAIT(30), SHOT, STATE,
    WARP(MAP_MOSSGROVE, 20, 14), WAIT(60), STATE, // out in any other way
#elif defined(AP_LOSE_LAMP) // the roof of the lighthouse: the battles against SOLARA and HELIO are both lost once
    GIVE, SET(VAR_CORALIA_TOWER, 8), WARP(MAP_CORALIA_ISLE_LIGHTHOUSE_LAMP, 3, 9), WAIT(200), SHOT, STATE,
    WARP(MAP_CORALIA_ISLE_LIGHTHOUSE_LAMP, 3, 9), WAIT(200), SHOT, STATE, WARP(MAP_CORALIA_ISLE_LIGHTHOUSE_LAMP, 3, 9), WAIT(200), SHOT, STATE,
#elif defined(AP_LIGHT) // the story of the lighthouse, from the GYM to the roof and into the cellar
    GIVE, SET(VAR_CORALIA_TRIAL, 5), SET(VAR_CORALIA_LAB, 4), WARP(MAP_MOSSGROVE_GYM, 10, 24), WAIT(60), GOTO(10, 25), PUSH(DPAD_DOWN), WAIT(60), SHOT, STATE,
    WARP(MAP_CORALIA_ISLE_COAST, 41, 28), WAIT(60), GOTO(41, 25), SHOT, KEY(DPAD_UP), KEY(A_BUTTON), WAIT(60), SHOT, STATE, GOTO(41, 24), PUSH(DPAD_UP), WAIT(60), SHOT, STATE,
    TALK(5, 7, DPAD_UP), TALK(4, 4, DPAD_UP), SHOT, GOTO(12, 4), PUSH(DPAD_UP), WAIT(60), SHOT, // 1: the wrong order twice, then the right one
    TALK(4, 4, DPAD_UP), TALK(4, 10, DPAD_UP), TALK(12, 9, DPAD_UP), TALK(8, 5, DPAD_UP), SHOT, TALK(12, 9, DPAD_UP), TALK(4, 10, DPAD_UP), SHOT, TALK(8, 5, DPAD_UP), SHOT, STATE, GOTO(4, 4), PUSH(DPAD_UP), WAIT(60), SHOT,
    SLIDE(DPAD_DOWN), SLIDE(DPAD_RIGHT), SLIDE(DPAD_UP), SLIDE(DPAD_LEFT), SLIDE(DPAD_DOWN), SHOT, SLIDE(DPAD_RIGHT), SLIDE(DPAD_UP), SLIDE(DPAD_RIGHT), SLIDE(DPAD_UP), SLIDE(DPAD_RIGHT), SHOT, GOTO(12, 4), PUSH(DPAD_UP), WAIT(60), SHOT,
    TALK(7, 3, DPAD_UP), SHOT, TALK(8, 10, DPAD_UP), TALK(9, 3, DPAD_UP), SHOT, TALK(10, 4, DPAD_UP), SHOT, TALK(11, 4, DPAD_UP), TALK(9, 3, DPAD_UP), TALK(8, 3, DPAD_UP), SHOT, STATE, GOTO(4, 4), PUSH(DPAD_UP), WAIT(60), SHOT, // 3
    TALK(5, 9, DPAD_UP), SHOT, TALK(5, 6, DPAD_UP), SHOT, TALK(9, 6, DPAD_UP), SHOT, TALK(9, 10, DPAD_DOWN), SHOT, TALK(12, 10, DPAD_DOWN), SHOT, STATE, GOTO(12, 4), PUSH(DPAD_UP), WAIT(60), SHOT, // 4
    TALK(8, 9, DPAD_UP), SHOT, SIGNALS, WAIT(60), SHOT, STATE, GOTO(4, 4), PUSH(DPAD_UP), WAIT(60), SHOT, STATE, // 5, 6
    TALK(8, 9, DPAD_UP), HAS(ITEM_SUN_STONE), SHOT, GOTO(3, 9), PUSH(DPAD_UP), WAIT(60), SHOT,
    WARP(MAP_CORALIA_ISLE_LIGHTHOUSE_HALL, 8, 11), WAIT(60), SHOT, GOTO(4, 4), PUSH(DPAD_UP), WAIT(60), SHOT, STATE, HAS(ITEM_WIDE_LENS), TALK(2, 7, DPAD_LEFT), SHOT, HAS(ITEM_STARMINITE),
    GOTO(15, 3), PUSH(DPAD_UP), WAIT(60), SHOT, TALK(4, 8, DPAD_UP), GOTO(8, 12), PUSH(DPAD_DOWN), WAIT(60), SHOT,
#elif defined(AP_FINALE) // after the lighthouse: the LAB, the thieves, CORVIN, the crossing and the arrival; back and forth again
    GIVE, SET(VAR_CORALIA_LAB, 4), SET(VAR_CORALIA_TOWER, 11), WARP(MAP_CORALIA_ISLE_LAB, 6, 10), WAIT(60), SHOT, STATE, WARP(MAP_CORALIA_ISLE_WEST_BEACH, 11, 24), WAIT(60), TALK(13, 23, DPAD_UP), SHOT, STATE,
    WARP(MAP_CORALIA_ISLE_LAB, 6, 10), WAIT(60), SHOT, STATE, HAS(ITEM_TOWN_MAP), WARP(MAP_CORALIA_ISLE_SOUTH_BEACH, 44, 11), WAIT(60), GOTO(43, 13), WAIT(60), SHOT, STATE, HAS(ITEM_AMULET_COIN),
    TALK(45, 19, DPAD_DOWN), SHOT, STATE, GOTO(16, 38), WAIT(60), SHOT, TALK(15, 41, DPAD_DOWN), SHOT, STATE, TALK(45, 19, DPAD_DOWN), SHOT, STATE,
#elif defined(AP_BEACH) // the beach of PALMERA with all its TRAINERS, the village and the ways that are still closed
    GIVE, SET(VAR_CORALIA_TOWER, 16), WARP(MAP_PALMERA_BEACH, 15, 40), WAIT(60), SHOT, STATE, TALK(12, 20, DPAD_UP), SHOT, GOTO(24, 17), WAIT(60), SHOT, GOTO(33, 29), WAIT(60), SHOT, GOTO(26, 35), WAIT(60), SHOT,
    GOTO(38, 21), WAIT(60), SHOT, GOTO(41, 20), PUSH(DPAD_RIGHT), WAIT(60), SHOT, TALK(28, 20, DPAD_UP), SHOT, TALK(23, 27, DPAD_UP), SHOT, TALK(35, 30, DPAD_UP), SHOT, TALK(42, 31, DPAD_RIGHT), SHOT, TALK(21, 44, DPAD_DOWN), SHOT, STATE,
    WARP(MAP_PALMERA_BEACH, 37, 27), WAIT(60), GRASS, GRASS,
#elif defined(AP_OLD_GAME) // games from the time when the maps of HOENN came first: at a place of ETERNIA, then at one that is gone
    GIVE, WARP(MAP_PALMERA, 9, 32), WAIT(60), SHOT, OLDGAME(75, MAP_NUM(MAP_PALMERA)), WAIT(200), SHOT, STATE, GOTO(7, 30), PUSH(DPAD_UP), WAIT(60), SHOT, GOTO(7, 8), PUSH(DPAD_DOWN), WAIT(60),
    OLDGAME(0, 9), WAIT(200), SHOT, STATE, GOTO(14, 12), LOSE(0), WAIT(300), SHOT, STATE,
#elif defined(AP_WILD) // the wild POKéMON of the beach
    GIVE, WARP(MAP_PALMERA_BEACH, 37, 27), WAIT(60), GRASS, GRASS,
#elif defined(AP_EXTRAS) // Pre Status, Stat Boosts, Environment and the texts of the party files, in all difficulties
    GIVE, WARP(MAP_CORALIA_ISLE_SOUTH_BEACH, 24, 12), WAIT(60), FIGHT(TRAINER_ISLE_LINNEA, 3), WAIT(60), FIGHT(TRAINER_ISLE_CORVIN_2, 2), WAIT(60), FIGHT(TRAINER_ISLE_SERICA, 1), WAIT(60), FIGHT(TRAINER_ISLE_SERICA, 2), WAIT(60),
    FIGHT(TRAINER_ISLE_SERICA, 3), WAIT(60), FIGHT(TRAINER_ISLE_SILVAN, 3), WAIT(60), FIGHT(TRAINER_ISLE_CORVIN_3, 3), WAIT(60), FIGHT(TRAINER_ISLE_SOLARA, 3), WAIT(60), FIGHT(TRAINER_ISLE_HELIO, 3), WAIT(60),
#elif defined(AP_TRAINERS_1) // every normal TRAINER once, first half
    GIVE, WARP(MAP_CORALIA_ISLE_SOUTH_BEACH, 24, 12), WAIT(60),
    FIGHT(TRAINER_ISLE_JONAS, 1), WAIT(60), FIGHT(TRAINER_ISLE_MIRA, 1), WAIT(60), FIGHT(TRAINER_ISLE_BENNO, 1), WAIT(60), FIGHT(TRAINER_ISLE_LEONIE, 1), WAIT(60),
    FIGHT(TRAINER_ISLE_HANNES, 1), WAIT(60), FIGHT(TRAINER_ISLE_NELE, 1), WAIT(60), FIGHT(TRAINER_ISLE_OLAF, 1), WAIT(60), FIGHT(TRAINER_ISLE_KAI, 1), WAIT(60),
    FIGHT(TRAINER_ISLE_FLORA, 1), WAIT(60), FIGHT(TRAINER_ISLE_TILL, 1), WAIT(60), FIGHT(TRAINER_ISLE_RUNA, 1), WAIT(60), FIGHT(TRAINER_ISLE_LUIS, 1), WAIT(60),
    FIGHT(TRAINER_ISLE_ANNI, 1), WAIT(60),
#elif defined(AP_TRAINERS_2) // every normal TRAINER once, second half
    GIVE, WARP(MAP_CORALIA_ISLE_SOUTH_BEACH, 24, 12), WAIT(60),
    FIGHT(TRAINER_ISLE_ROSALIE, 1), WAIT(60), FIGHT(TRAINER_ISLE_KURT, 1), WAIT(60), FIGHT(TRAINER_ISLE_FRIEDA, 1), WAIT(60), FIGHT(TRAINER_ISLE_NADJA, 1), WAIT(60),
    FIGHT(TRAINER_ISLE_LICHT_1, 1), WAIT(60), FIGHT(TRAINER_ISLE_LICHT_2, 1), WAIT(60), FIGHT(TRAINER_ISLE_LICHT_3, 1), WAIT(60), FIGHT(TRAINER_ISLE_LICHT_4, 1), WAIT(60),
    FIGHT(TRAINER_PALMERA_LENI, 1), WAIT(60), FIGHT(TRAINER_PALMERA_RICO, 1), WAIT(60), FIGHT(TRAINER_PALMERA_MARISOL, 1), WAIT(60), FIGHT(TRAINER_PALMERA_PEDRO, 1), WAIT(60),
    FIGHT(TRAINER_PALMERA_JARO, 1), WAIT(60),
#elif defined(AP_BOSS_TEAMS_1) // both rivals with their teams for every starter; the value is the difficulty
    GIVE, WARP(MAP_CORALIA_ISLE_SOUTH_BEACH, 24, 12), WAIT(60),
    SET(VAR_STARTER_MON, 0), FIGHT(TRAINER_ISLE_LINNEA_LAB, AP_BOSS_TEAMS_1), WAIT(60), FIGHT(TRAINER_ISLE_CORVIN_1, AP_BOSS_TEAMS_1), WAIT(60), FIGHT(TRAINER_ISLE_CORVIN_2, AP_BOSS_TEAMS_1), WAIT(60), FIGHT(TRAINER_ISLE_LINNEA, AP_BOSS_TEAMS_1), WAIT(60), FIGHT(TRAINER_ISLE_CORVIN_3, AP_BOSS_TEAMS_1), WAIT(60),
    SET(VAR_STARTER_MON, 1), FIGHT(TRAINER_ISLE_LINNEA_LAB, AP_BOSS_TEAMS_1), WAIT(60), FIGHT(TRAINER_ISLE_CORVIN_1, AP_BOSS_TEAMS_1), WAIT(60), FIGHT(TRAINER_ISLE_CORVIN_2, AP_BOSS_TEAMS_1), WAIT(60), FIGHT(TRAINER_ISLE_LINNEA, AP_BOSS_TEAMS_1), WAIT(60), FIGHT(TRAINER_ISLE_CORVIN_3, AP_BOSS_TEAMS_1), WAIT(60),
    SET(VAR_STARTER_MON, 2), FIGHT(TRAINER_ISLE_LINNEA_LAB, AP_BOSS_TEAMS_1), WAIT(60), FIGHT(TRAINER_ISLE_CORVIN_1, AP_BOSS_TEAMS_1), WAIT(60), FIGHT(TRAINER_ISLE_CORVIN_2, AP_BOSS_TEAMS_1), WAIT(60), FIGHT(TRAINER_ISLE_LINNEA, AP_BOSS_TEAMS_1), WAIT(60), FIGHT(TRAINER_ISLE_CORVIN_3, AP_BOSS_TEAMS_1), WAIT(60),
#elif defined(AP_BOSS_TEAMS_2) // the other important TRAINERS
    GIVE, WARP(MAP_CORALIA_ISLE_SOUTH_BEACH, 24, 12), WAIT(60),
    FIGHT(TRAINER_ISLE_SILVAN, AP_BOSS_TEAMS_2), WAIT(60), FIGHT(TRAINER_ISLE_SERICA, AP_BOSS_TEAMS_2), WAIT(60), FIGHT(TRAINER_ISLE_SOLARA, AP_BOSS_TEAMS_2), WAIT(60), FIGHT(TRAINER_ISLE_HELIO, AP_BOSS_TEAMS_2), WAIT(60),
#elif defined(AP_MAP) // the map of ETERNIA: flying, and the areas of a wild POKéMON
    SEEN(SPECIES_WINGULL), WARP(MAP_PALMERA, 9, 32), WAIT(60), SHOT, FLYMAP, WAIT(100), SHOT, STATE, WARP(MAP_CORALIA_ISLE, 18, 12), WAIT(60), FLYMAP, WAIT(100), SHOT, KEY(START_BUTTON), KEY(A_BUTTON), WAIT(60),
#elif defined(AP_PALMERA) // all the rooms of PALMERA
    GIVE, SET(VAR_CORALIA_TOWER, 16), WARP(MAP_PALMERA, 9, 32), WAIT(60), GOTO(7, 30), PUSH(DPAD_UP), WAIT(60), SHOT, TALK(7, 4, DPAD_UP), SHOT, STATE, GOTO(7, 8), PUSH(DPAD_DOWN), WAIT(60), GOTO(15, 30), PUSH(DPAD_UP), WAIT(60), SHOT,
    GOTO(3, 7), PUSH(DPAD_DOWN), WAIT(60), GOTO(6, 20), PUSH(DPAD_UP), WAIT(60), SHOT, GOTO(3, 6), PUSH(DPAD_DOWN), WAIT(60), GOTO(13, 20), PUSH(DPAD_UP), WAIT(60), SHOT, TALK(4, 5, DPAD_UP), HAS(ITEM_SHELL_BELL),
    GOTO(3, 6), PUSH(DPAD_DOWN), WAIT(60), GOTO(20, 20), PUSH(DPAD_UP), WAIT(60), SHOT, GOTO(3, 6), PUSH(DPAD_DOWN), WAIT(60), GOTO(38, 20), PUSH(DPAD_UP), WAIT(60), SHOT, TALK(2, 6, DPAD_UP), HAS(ITEM_KINGS_ROCK),
    GOTO(3, 6), PUSH(DPAD_DOWN), WAIT(60), GOTO(33, 40), PUSH(DPAD_UP), WAIT(60), SHOT, GOTO(3, 6), PUSH(DPAD_DOWN), WAIT(60), GOTO(6, 40), PUSH(DPAD_UP), WAIT(60), SHOT, GOTO(3, 6), PUSH(DPAD_DOWN), WAIT(60),
    GOTO(13, 40), PUSH(DPAD_UP), WAIT(60), SHOT, GOTO(3, 6), PUSH(DPAD_DOWN), WAIT(60), GOTO(26, 40), PUSH(DPAD_UP), WAIT(60), SHOT, TALK(2, 6, DPAD_UP), HAS(ITEM_RARE_CANDY), GOTO(3, 6), PUSH(DPAD_DOWN), WAIT(60),
    GOTO(39, 40), PUSH(DPAD_UP), WAIT(60), SHOT, GOTO(3, 6), PUSH(DPAD_DOWN), WAIT(60), SHOT, LOSE(1), WAIT(300), SHOT, STATE,
#elif defined(AP_GATE) // nobody gets to MOSSGROVE before the way has been opened
    GIVE, SET(VAR_CORALIA_ROUTES, 1), WARP(MAP_CORALIA_ISLE, 18, 4), WAIT(60), WALK(18, 2), WAIT(60), SHOT, STATE,
    SET(VAR_CORALIA_ROUTES, 2), WARP(MAP_CORALIA_ISLE, 18, 4), WAIT(60), WALK(18, 1), PUSH(DPAD_UP), WAIT(60), STATE, SHOT,
#elif defined(AP_GYM) // the GYM of MOSSGROVE: closed before the trial, then the shortest way through the webs (gym_plan.py), all TRAINERS and SERICA
    GIVE, SET(VAR_CORALIA_TRIAL, 3), SET(VAR_CORALIA_LAB, 4), WARP(MAP_MOSSGROVE, 20, 14), WAIT(60), WALK(20, 13), KEY(DPAD_UP), KEY(DPAD_UP), WAIT(60), KEY(A_BUTTON), WAIT(60), SHOT, STATE,
    SET(VAR_CORALIA_TRIAL, 4), WARP(MAP_MOSSGROVE, 20, 14), WAIT(60), KEY(DPAD_RIGHT), WAIT(30), SHOT, WALK(20, 13), PUSH(DPAD_UP), WAIT(60), SHOT, GOTO(12, 25), KEY(DPAD_RIGHT), KEY(A_BUTTON), WAIT(60),
    GOTO(10, 20), GOTO(10, 15), GOTO(9, 13), KEY(DPAD_LEFT), KEY(A_BUTTON), WAIT(40), SHOT, GOTO(10, 20), GOTO(12, 18), KEY(DPAD_RIGHT), KEY(A_BUTTON), WAIT(40), GOTO(5, 20), WAIT(60), SHOT,
    GOTO(3, 16), WAIT(60), SHOT, GOTO(5, 9), WAIT(60), SHOT, GOTO(2, 8), KEY(DPAD_LEFT), KEY(A_BUTTON), WAIT(40), SHOT, GOTO(3, 15), GOTO(3, 20), GOTO(10, 20), GOTO(12, 18), KEY(DPAD_RIGHT), KEY(A_BUTTON), WAIT(40),
    GOTO(10, 15), GOTO(9, 13), KEY(DPAD_LEFT), KEY(A_BUTTON), WAIT(40), GOTO(10, 20), GOTO(12, 18), KEY(DPAD_RIGHT), KEY(A_BUTTON), WAIT(40), SHOT, GOTO(3, 20), GOTO(3, 15), GOTO(10, 15), GOTO(18, 16), WAIT(60), SHOT,
    GOTO(16, 9), WAIT(60), SHOT, GOTO(17, 15), GOTO(10, 15), GOTO(3, 15), GOTO(3, 20), GOTO(10, 20), GOTO(12, 18), KEY(DPAD_RIGHT), KEY(A_BUTTON), WAIT(40), GOTO(10, 15), GOTO(9, 13), KEY(DPAD_LEFT), KEY(A_BUTTON), WAIT(40),
    GOTO(10, 20), GOTO(12, 18), KEY(DPAD_RIGHT), KEY(A_BUTTON), WAIT(40), GOTO(3, 20), GOTO(3, 15), GOTO(3, 10), GOTO(10, 9), KEY(DPAD_UP), KEY(A_BUTTON), WAIT(60), SHOT, GOTO(10, 8), WAIT(60), SHOT,
    GOTO(10, 4), SHOT, KEY(DPAD_UP), KEY(A_BUTTON), WAIT(60), SHOT, HAS(ITEM_TM_SILK_SNARE), STATE, KEY(DPAD_UP), KEY(A_BUTTON), WAIT(60),
    GOTO(9, 24), KEY(DPAD_LEFT), GOTO(8, 24), KEY(DPAD_UP), KEY(A_BUTTON), WAIT(60), SHOT, GOTO(10, 25), PUSH(DPAD_DOWN), WAIT(60), SHOT, GOTO(22, 15), KEY(DPAD_UP), KEY(A_BUTTON), WAIT(60),
#elif defined(AP_ALTAR) // only the end of the trial: the altar with all ingredients, twice, because the first battle may be lost (AP_LOSE_TOTEM)
    GIVE,
#ifdef AP_FULL
    FULL,
#endif
    WARP(MAP_MOSSGROVE_TRIAL_WOODS, 24, 7), WAIT(60), WALK(24, 6), KEY(DPAD_UP), KEY(A_BUTTON), WAIT(200), SHOT,
    WARP(MAP_MOSSGROVE_TRIAL_WOODS, 23, 7), WAIT(60), WALK(23, 6), KEY(DPAD_UP), KEY(A_BUTTON), WAIT(200), SHOT, HAS(ITEM_LEAF_STONE), STATE,
    WARP(MAP_MOSSGROVE_TRIAL_WOODS, 23, 10), WAIT(60), SHOT, WARP(MAP_MOSSGROVE_HOUSE4, 7, 6), WAIT(60), STATE, HATCH, WALK(3, 6), WALK(7, 6), WALK(3, 6), WALK(7, 6), WAIT(60), STATE,
#elif defined(AP_TRIAL) // SILVAN, the woods of the first totem trial, all ingredients, the altar and the totem
    GIVE, WARP(MAP_MOSSGROVE, 36, 20), WAIT(60), WALK(37, 20), SHOT, KEY(DPAD_RIGHT), KEY(A_BUTTON), WAIT(30),
    WARP(MAP_MOSSGROVE_HOUSE4, 3, 6), WAIT(60), WALK(7, 6), WALK(7, 5), SHOT, KEY(DPAD_UP), KEY(A_BUTTON), WAIT(60), SHOT, WALK(7, 6), WALK(3, 6), WALK(3, 7), PUSH(DPAD_DOWN),
    WALK(28, 33), WALK(28, 20), WALK(39, 20), SHOT, PUSH(DPAD_RIGHT), WALK(1, 20), WALK(2, 20), WAIT(60), SHOT, KEY(DPAD_UP), WALK(3, 20), WALK(4, 20), KEY(DPAD_UP), KEY(A_BUTTON), WAIT(60),
    WALK(6, 20), WALK(6, 31), KEY(DPAD_LEFT), KEY(A_BUTTON), WAIT(30), WALK(6, 34), WALK(5, 34), SHOT, KEY(DPAD_LEFT), KEY(A_BUTTON), WAIT(60), WALK(6, 34), WALK(6, 36), WALK(7, 36), KEY(DPAD_DOWN), KEY(A_BUTTON), WAIT(60),
    WALK(10, 36), KEY(DPAD_RIGHT), KEY(A_BUTTON), WAIT(30), WALK(6, 36), WALK(6, 8), SHOT, KEY(DPAD_UP), KEY(A_BUTTON), WAIT(60), SHOT,
    WALK(6, 20), WALK(22, 20), WALK(22, 17), WALK(28, 17), SHOT, KEY(DPAD_DOWN), KEY(A_BUTTON), WAIT(60), WALK(36, 17), WALK(36, 12), WALK(37, 12), WAIT(60), SHOT, WALK(37, 10), WALK(43, 10), KEY(DPAD_RIGHT), KEY(A_BUTTON), WAIT(60),
    WALK(43, 14), KEY(DPAD_RIGHT), KEY(A_BUTTON), WAIT(30), WALK(36, 14), WALK(36, 17), WALK(22, 17), WALK(22, 24), WALK(36, 24), WALK(36, 26), WALK(37, 26), WAIT(60), SHOT, WALK(37, 25), WALK(44, 25), WALK(44, 33), SHOT, KEY(DPAD_RIGHT), KEY(A_BUTTON), WAIT(60),
    WALK(44, 25), WALK(36, 25), WALK(36, 24), WALK(22, 24), WALK(22, 20), WALK(6, 20), WALK(6, 8), WALK(10, 8), WALK(10, 7), SHOT, KEY(DPAD_UP), KEY(A_BUTTON), WAIT(60),
    WALK(10, 8), WALK(6, 8), WALK(6, 20), WALK(22, 20), WALK(22, 9), WAIT(60), WALK(22, 6), SHOT, KEY(DPAD_UP), KEY(A_BUTTON), WAIT(200), SHOT,
    WARP(MAP_MOSSGROVE_TRIAL_WOODS, 23, 7), WAIT(60), WALK(23, 6), KEY(DPAD_UP), KEY(A_BUTTON), WAIT(200), SHOT, HAS(ITEM_LEAF_STONE),
    WARP(MAP_MOSSGROVE_HOUSE4, 7, 6), WAIT(60), WALK(7, 5), KEY(DPAD_UP), KEY(A_BUTTON), WAIT(60), SHOT,
#elif defined(AP_GROVE) // the way inland with its trainers and both rivals at the entrance of MOSSGROVE
#ifdef AP_RETRY
    GIVE, WARP(MAP_CORALIA_ISLE_TRAIL, 66, 19), WAIT(60), PUSH(DPAD_RIGHT), WAIT(60), SHOT, WALK(17, 18), SHOT,
#endif
    GIVE, WARP(MAP_CORALIA_ISLE_TRAIL, 18, 37), WAIT(60), WALK(18, 36), SHOT, WALK(18, 33), SHOT, WALK(18, 26), WALK(30, 26), SHOT, WALK(38, 26), WALK(38, 25), WALK(48, 25), SHOT,
    WALK(56, 25), WALK(56, 24), SHOT, WALK(59, 24), WALK(59, 18), WALK(66, 18), SHOT, PUSH(DPAD_RIGHT), WAIT(60), SHOT, WALK(17, 18), SHOT, WALK(17, 28), WALK(14, 28), WALK(14, 27), SHOT, PUSH(DPAD_UP), SHOT, HAS(ITEM_POKE_VIAL),
    WARP(MAP_CORALIA_ISLE_LAB, 6, 8), SHOT, WARP(MAP_CORALIA_ISLE_LAB, 2, 8), KEY(DPAD_LEFT), SHOT,
#else
    SHOT, WALK(4, 3), WALK(4, 6), WALK(5, 6), WALK(5, 9), PUSH(DPAD_DOWN),
    SHOT, WALK(2, 3), WALK(15, 3), WALK(15, 2), KEY(DPAD_UP), KEY(A_BUTTON), WALK(15, 3), WALK(12, 3), WALK(12, 2), KEY(DPAD_UP), KEY(A_BUTTON), WALK(12, 3), WALK(8, 3), WALK(8, 6), PUSH(DPAD_DOWN),
    SHOT, WALK(8, 11), PUSH(DPAD_DOWN), WAIT(30), // LINNEA takes the player to the laboratory
    SHOT, WALK(6, 8), KEY(DPAD_DOWN), WAIT(30), WALK(5 + AP_STARTER, 8), WALK(5 + AP_STARTER, 5), KEY(DPAD_UP), SHOT, KEY(A_BUTTON), WAIT(100), SHOT,
    WALK(9, 6), WALK(9, 3), WALK(7, 3), KEY(DPAD_LEFT), KEY(A_BUTTON), WAIT(60), WALK(9, 3), WALK(9, 6), WALK(6, 6), WALK(6, 9), PUSH(DPAD_DOWN),
    // back to the parents, then to the pier: there is no boat
    SHOT, WALK(18, 31), WALK(18, 24), WALK(14, 24), WALK(14, 12), WALK(11, 12), WALK(11, 9), PUSH(DPAD_UP),
    WALK(8, 8), WALK(7, 8), WALK(7, 7), KEY(DPAD_UP), KEY(A_BUTTON), WAIT(60), WALK(7, 8), WALK(3, 8), WALK(3, 7), KEY(DPAD_UP), KEY(A_BUTTON), WAIT(60), WALK(3, 8), WALK(8, 8), WALK(8, 11), PUSH(DPAD_DOWN),
    WALK(11, 12), WALK(14, 12), WALK(14, 24), WALK(18, 24), WALK(18, 33), PUSH(DPAD_DOWN), WALK(44, 11), WALK(44, 19), WALK(45, 19), SHOT,
#ifndef AP_SHORT
    WALK(44, 19), WALK(44, 0), PUSH(DPAD_UP), WALK(18, 24), WALK(14, 24), WALK(14, 12),
    WALK(11, 12), WALK(25, 12), WALK(25, 9), PUSH(DPAD_UP), SHOT, WALK(4, 4), WALK(4, 3), KEY(DPAD_LEFT), KEY(A_BUTTON), WALK(4, 7), PUSH(DPAD_DOWN),
    WALK(25, 12), WALK(14, 12), WALK(14, 24), WALK(6, 24), WALK(6, 22), SHOT, PUSH(DPAD_UP), SHOT, WALK(3, 7), PUSH(DPAD_DOWN),
    WALK(6, 24), WALK(28, 24), WALK(28, 23), PUSH(DPAD_UP), SHOT, WALK(3, 8), PUSH(DPAD_DOWN), WALK(28, 24), WALK(14, 24), WALK(14, 12), GIVE,
    PUSH(DPAD_LEFT), SHOT, WALK(15, 12), WALK(15, 16), SHOT, WALK(15, 12), PUSH(DPAD_RIGHT),
    WALK(18, 12), PUSH(DPAD_UP), WALK(18, 27), SHOT, WALK(18, 26), WALK(38, 26), SHOT, WALK(38, 25), WALK(56, 25), WALK(56, 24), WALK(59, 24), WALK(59, 18), SHOT, PUSH(DPAD_RIGHT),
    SHOT, WALK(17, 18), SHOT, WALK(17, 28), WALK(14, 28), WALK(14, 27), PUSH(DPAD_UP), SHOT, WALK(7, 8), PUSH(DPAD_DOWN),
    WALK(14, 28), WALK(24, 28), WALK(24, 27), SHOT, PUSH(DPAD_UP), SHOT, WALK(3, 7), PUSH(DPAD_DOWN),
    WALK(24, 28), WALK(28, 28), WALK(28, 14), WALK(33, 14), WALK(33, 12), SHOT, PUSH(DPAD_UP), SHOT, WALK(3, 7), PUSH(DPAD_DOWN),
    WALK(33, 14), WALK(28, 14), WALK(28, 18), WALK(20, 18), WALK(20, 13), KEY(DPAD_UP), KEY(A_BUTTON), SHOT,
    WALK(20, 18), WALK(19, 18), WALK(19, 15), KEY(DPAD_UP), KEY(A_BUTTON), WAIT(60), // CORVIN
    WARP(MAP_CORALIA_ISLE_HOME_HALL, 15, 3), WAIT(60), WALK(15, 2), PUSH(DPAD_UP), SHOT, WARP(MAP_CORALIA_ISLE_HOME_KITCHEN, 3, 7), WAIT(60), KEY(DPAD_UP), KEY(A_BUTTON), WAIT(60),
    WARP(MAP_MOSSGROVE, 2, 18), WAIT(60), PUSH(DPAD_LEFT), WALK(62, 18), WALK(62, 22), GRASS,
#endif
#endif
};

static bool32 ApSomeoneAt(s32 x, s32 y)
{
    for (u32 i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (gObjectEvents[i].active && !gObjectEvents[i].isPlayer && gObjectEvents[i].localId != OBJ_EVENT_ID_FOLLOWER
         && gObjectEvents[i].currentCoords.x == x && gObjectEvents[i].currentCoords.y == y)
            return TRUE;
    }
    return FALSE;
}

static void ApStartFrame(void)
{
    static u16 sPathKey;
    static u32 sStep, sWait, sMap, sLocked;
    static u32 sFightEnd;
    static s16 sOldX, sOldY;
    static u16 sAnswer; // 0: A
    const s16 *step = sWay[sStep];
    s16 x = gSaveBlock1Ptr->pos.x, y = gSaveBlock1Ptr->pos.y;
    u32 map = gSaveBlock1Ptr->location.mapNum | (gSaveBlock1Ptr->location.mapGroup << 8);
    u32 v[7] = {sStep, map, x, y, VarGet(VAR_CORALIA_STATE), gLocalTime.hours, gLocalTime.minutes};
    static bool8 sFought;
    gMain.heldKeys = gMain.newKeys = 0;
    if (gMain.callback2 != CB2_Overworld || ArePlayerFieldControlsLocked())
    {
        // the nightmare, scripts and doors
        sLocked++;
        if (sLocked % 90 == 89 && (gMain.callback2 != CB2_Overworld || sLocked < 14000))
            ApDumpScreen(10000 + sFrame);
        if (sLocked % (gMain.inBattle ? 20 : 90) == 0)
            gMain.newKeys = sLocked > 1500 && !gMain.inBattle && (TOURMALINE_AUTOPILOT == 26 || (map != MAP_CORALIA_ISLE_LAB && map != MAP_MOSSGROVE_TRIAL_WOODS && map != MAP_MOSSGROVE_HOUSE4 && map != MAP_MOSSGROVE_GYM && (map < MAP_CORALIA_ISLE_LIGHTHOUSE_HALL || map > MAP_CORALIA_ISLE_LIGHTHOUSE_LAMP) && map != MAP_CORALIA_ISLE_LIGHTHOUSE_CELLAR && map != MAP_CORALIA_ISLE_WEST_BEACH && map != MAP_CORALIA_ISLE_SOUTH_BEACH && map != MAP_CORALIA_ISLE_COAST && map != MAP_MOSSGROVE && map != MAP_PALMERA_BEACH)) ? B_BUTTON : sAnswer ? sAnswer : A_BUTTON; // B: out of the shops
#ifdef AP_WRONG // mix up the ingredients
        static u8 sWrong;
        if (map == MAP_MOSSGROVE_TRIAL_WOODS && !gMain.inBattle && gSpecialVar_0x8009 == 2 && sLocked % 90 == 80 && sWrong < 4 && ++sWrong)
            gMain.newKeys = gMain.newAndRepeatedKeys = DPAD_DOWN;
#endif
#ifdef AP_LOSE_TOTEM // lose the first battle against the totem
        static bool8 sLost, sLostBefore;
        if (gMain.inBattle && gBattleOutcome == B_OUTCOME_LOST)
            sLostBefore = TRUE;
        if (gMain.inBattle && Tourmaline_IsTotemActive() && !sLost && gMain.callback2 == BattleMainCB2)
        {
            gBattleMons[1].hp = gBattleMons[1].maxHP;
            if (gBattleMons[0].hp > 1)
                gBattleMons[0].hp = 1;
        }
        else if (!gMain.inBattle && sLostBefore && gMain.callback2 == CB2_Overworld)
            sLost = TRUE;
        if (gMain.inBattle && Tourmaline_IsTotemActive() && !sLost)
            ;
        else
#endif
#ifdef AP_LOSE_LAMP // lose the first battle against SOLARA and the first one against HELIO
        static bool8 sLostLamp[2];
        bool32 again = TRAINER_BATTLE_PARAM.opponentA != TRAINER_ISLE_SOLARA;
        if (gMain.inBattle && gBattleOutcome == B_OUTCOME_LOST)
            sLostLamp[again] = TRUE;
        if (gMain.inBattle && !sLostLamp[again] && gMain.callback2 == BattleMainCB2)
        {
            gBattleMons[1].hp = gBattleMons[1].maxHP;
            if (gBattleMons[0].hp > 1)
                gBattleMons[0].hp = 1;
        }
        else
#endif
#ifdef AP_LOSE_LAB // lose the battle in the laboratory
        if (gMain.inBattle && map == MAP_CORALIA_ISLE_LAB && gMain.callback2 == BattleMainCB2)
        {
            gBattleMons[1].hp = gBattleMons[1].maxHP;
            if (gBattleMons[0].hp > 1)
                gBattleMons[0].hp = 1;
        }
        else
#endif
#ifdef AP_PARTNERS // the totem holds out until it has called all its partners
        static u32 sCalls, sPartner;
        if (gMain.inBattle && Tourmaline_IsTotemActive() && gMain.callback2 == BattleMainCB2)
        {
            if (gBattleMons[3].species != sPartner && gBattleMons[3].hp != 0)
            {
                sPartner = gBattleMons[3].species;
                v[0] = ++sCalls;
                v[1] = sPartner;
                v[2] = gBattleMons[3].level;
                ApLog("partner", 3, v);
                ApDumpScreen(30000 + sCalls);
            }
            if (gBattleMons[3].hp > 1)
                gBattleMons[3].hp = 1;
        }
        if (gMain.inBattle && Tourmaline_IsTotemActive() && sCalls < 3 && gMain.callback2 == BattleMainCB2)
            gBattleMons[1].hp = gBattleMons[1].maxHP;
        else
#endif
        if (gMain.inBattle && gBattleMons[1].hp > 1 && gMain.callback2 == BattleMainCB2)
            gBattleMons[1].hp = 1;
        if (gMain.inBattle && gMain.callback2 == BattleMainCB2 && gBattleMons[0].hp != 0)
            gBattleMons[0].pp[0] = 10;
#ifdef AP_EXTRAS
        if (gMain.inBattle && gMain.callback2 == BattleMainCB2 && gBattleMons[0].hp != 0)
            gBattleMons[0].hp = gBattleMons[0].maxHP, gBattleMons[0].defense = gBattleMons[0].spDefense = 9999;
#endif
#ifdef AP_LOSE_TOTEM
        if (gMain.inBattle && Tourmaline_IsTotemActive() && sLost && gBattleMons[0].hp != 0)
#else
        if (gMain.inBattle && Tourmaline_IsTotemActive() && gBattleMons[0].hp != 0) // the KROOKODILE is weak against LILLIGANT
#endif
            gBattleMons[0].hp = gBattleMons[0].maxHP, gBattleMons[0].defense = gBattleMons[0].spDefense = 9999;
#if TOURMALINE_AUTOPILOT == 27
        if (gMain.inBattle && gMain.callback2 == BattleMainCB2)
        {
            if (gBattleMons[3].hp > 1)
                gBattleMons[3].hp = 1;
            for (u32 i = 0; i < 4; i += 2)
            {
                gBattleMons[i].hp = gBattleMons[i].maxHP;
                gBattleMons[i].defense = gBattleMons[i].spDefense = 9999;
                gBattleMons[i].speed = 999;
            }
        }
#endif
        if (gMain.inBattle && gMain.callback2 == BattleMainCB2) // status, stat stages, weather, terrain and backdrop, whenever they change
        {
            static u32 sOldSum;
            u32 b[8] = {gBattleMons[1].species, gBattleMons[1].status1, gBattleMons[1].statStages[STAT_ATK] | gBattleMons[1].statStages[STAT_DEF] << 4 | gBattleMons[1].statStages[STAT_SPEED] << 8 | gBattleMons[1].statStages[STAT_SPATK] << 12 | gBattleMons[1].statStages[STAT_SPDEF] << 16, gBattleWeather, gBattleEnvironment, gBattleMons[1].maxHP, gBattleMons[1].level, gBattleMons[1].item};
            u32 sum = 0;
            for (u32 i = 0; i < 8; i++)
                sum = sum * 31 + b[i];
            if (sum != sOldSum)
                ApLog("mon", 8, b);
            sOldSum = sum;
        }
        if (gMain.inBattle && !sFought)
        {
            sFought = TRUE;
            v[2] = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES);
            v[3] = GetMonData(&gParties[B_TRAINER_OPPONENT_A][1], MON_DATA_SPECIES);
            v[4] = TRAINER_BATTLE_PARAM.opponentA;
            v[5] = gBattleTypeFlags;
            v[6] = sFrame - sFightEnd; // how long the last battle has been over
            ApLog("battle", 7, v);
        }
        if (gMain.inBattle)
            sFightEnd = sFrame;
        if (step[0] == -1 && sWait >= 20)
            sStep++;
        sWait = 0;
        if (sLocked > 30000)
            ApExit(3);
        return;
    }
    sLocked = 0;
    if (sFought && step[0] == -5)
    {
        sStep++;
        sFought = FALSE;
        return;
    }
    sFought = FALSE;
    if (sStep >= ARRAY_COUNT(sWay))
        ApExit(0);
    if (++sWait == 1)
    {
        if (step[0] != -3) // the map may have changed already
            sMap = map;
        {
            RtcCalcLocalTime();
            ApLog("step", 7, v);
        }
    }
    switch (step[0])
    {
    case -1:
        gMain.heldKeys = sWait == 20 ? step[2] : 0;
        gMain.newKeys = gMain.heldKeys;
        if (sWait > 40)
            break;
        return;
    case -2:
        if (sWait == 40)
        {
            ApDumpScreen(sStep);
            break;
        }
        return;
    case -3:
        gMain.heldKeys = step[2];
        if (map != sMap)
            break;
        if (sWait > 600)
        {
            ApLog("nowarp", 5, v);
            ApDumpScreen(sStep);
            ApExit(2);
        }
        return;
    case -4:
    {
        u32 i, n = 30;
        ZeroPlayerPartyMons();
        ScriptGiveMon(SPECIES_KROOKODILE, 60, ITEM_NONE);
        i = MOVE_SURF;
        SetMonData(&gPlayerParty[0], MON_DATA_MOVE3, &i);
        SetMonData(&gPlayerParty[0], MON_DATA_PP3, &n);
        i = MOVE_THOUSAND_ARROWS; // hits everybody
        SetMonData(&gPlayerParty[0], MON_DATA_MOVE1, &i);
        SetMonData(&gPlayerParty[0], MON_DATA_PP1, &n);
        i = MOVE_WATERFALL;
        SetMonData(&gPlayerParty[0], MON_DATA_MOVE2, &i);
        SetMonData(&gPlayerParty[0], MON_DATA_PP2, &n);
        for (i = 0; i < NUM_BADGES; i++)
            FlagSet(gBadgeFlags[i]);
        FlagSet(FLAG_SYS_POKEMON_GET);
        VarSet(VAR_CORALIA_ROUTES, 2);
#ifdef AP_GROVE
        VarSet(VAR_CORALIA_LAB, 3);
#endif
#ifdef AP_ALTAR
        VarSet(VAR_CORALIA_TRIAL, 2);
        for (i = FLAG_TRIAL_DEW; i <= FLAG_TRIAL_NETTLE; i++)
            FlagSet(i);
        FlagSet(FLAG_TRIAL_ROOT);
#endif
        break;
    }
    case -6:
        if (sWait == 1)
        {
            SetWarpDestination(step[1] >> 8, step[1] & 0xFF, WARP_ID_NONE, step[2] >> 8, step[2] & 0xFF);
            DoWarp();
            sStep++;
            sWait = 0;
        }
        return;
    case -7:
        RtcInitLocalTimeOffset(step[1], 0);
        break;
    case -8:
        if (sWait < step[2])
            return;
        break;
    case -9: // as if the game had been saved on the isle before it grew
        VarSet(VAR_CORALIA_ROUTES, 0);
        gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_CORALIA_ISLE);
        gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_CORALIA_ISLE);
        gSaveBlock1Ptr->pos.x = 52;
        gSaveBlock1Ptr->pos.y = 50;
        SetMainCallback2(CB2_ContinueSavedGame);
        break;
    case -10:
        v[0] = step[2];
        v[1] = CheckBagHasItem(step[2], 1);
        ApLog("has", 2, v);
        if (!v[1])
            ApExit(5);
        break;
    case -11:
        if (step[2])
            FlagSet(FLAG_HIDE_CORALIA_ISLE_PARENTS);
        VarSet(VAR_CORALIA_STATE, 3);
        SetMainCallback2(CB2_WhiteOut);
        break;
    case -5:
    case -15:
    case -22:
    {
        s32 tx = step[1], ty = step[2];
        static EWRAM_DATA u8 sFrom[64][64] = {0}, sTodo[64 * 64][2] = {0};
        static const s8 sDirs[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
        static const u16 sKeys[4] = {DPAD_UP, DPAD_DOWN, DPAD_LEFT, DPAD_RIGHT}; // from the end back to the player
        u32 i, first = 0, last = 1;

        if (step[0] == -22)
        {
            static const u8 sLamps[4][2] = {{5, 9}, {8, 6}, {11, 9}, {8, 10}};
            u32 lamp = (VarGet(VAR_TEMP_2) >> (2 * VarGet(VAR_TEMP_4))) & 3;
            if (VarGet(VAR_CORALIA_TOWER) >= 8)
                break;
            tx = sLamps[lamp][0], ty = sLamps[lamp][1];
            if (x == tx && y == ty)
            {
                sPathKey = 0;
                if (sWait % 60 < 8)
                    gMain.heldKeys = gMain.newKeys = lamp == 3 ? DPAD_DOWN : DPAD_UP;
                else if (sWait % 60 == 30)
                    gMain.heldKeys = gMain.newKeys = A_BUTTON;
                return;
            }
        }
        if (step[0] == -5) // to a visible wild POKéMON, not always the same: one may be out of reach
        {
            u32 k;

            if (sWait == 600)
                ApDumpScreen(sStep);
            if (sWait > 30000)
                ApExit(4);
            for (k = 0; k < OBJECT_EVENTS_COUNT; k++)
            {
                i = (k + sWait / 320 * 5) % OBJECT_EVENTS_COUNT;
                if (gObjectEvents[i].active && IsOverworldWildEncounter(&gObjectEvents[i], OWE_ANY))
                    break;
            }
            tx = gObjectEvents[i].currentCoords.x - MAP_OFFSET, ty = gObjectEvents[i].currentCoords.y - MAP_OFFSET;
            if (k == OBJECT_EVENTS_COUNT || (x == tx && y == ty) || tx < 0 || ty < 0 || tx >= 64 || ty >= 64) // up and down
            {
                gMain.heldKeys = (const u16[]){DPAD_UP, DPAD_LEFT, DPAD_DOWN, DPAD_RIGHT}[sWait / 80 % 4];
                return;
            }
        }
        if (x == tx && y == ty)
            break;
        if (sWait % 4 != 1) // hold the last key
        {
            gMain.heldKeys = sPathKey;
            return;
        }
        memset(sFrom, 0, sizeof(sFrom));
        sTodo[0][0] = tx, sTodo[0][1] = ty;
        sFrom[ty][tx] = 5;
        while (first < last && sFrom[y][x] == 0)
        {
            s32 a = sTodo[first][0], b = sTodo[first][1];
            first++;
            for (i = 0; i < 4; i++)
            {
                s32 c = a + sDirs[i][0], d = b + sDirs[i][1];
                if (c < 0 || d < 0 || c >= 64 || d >= 64 || c >= gMapHeader.mapLayout->width || d >= gMapHeader.mapLayout->height || sFrom[d][c] != 0)
                    continue;
                if ((c != x || d != y) && (MapGridGetCollisionAt(c + MAP_OFFSET, d + MAP_OFFSET) || MetatileBehavior_IsSurfableWaterOrUnderwater(MapGridGetMetatileBehaviorAt(c + MAP_OFFSET, d + MAP_OFFSET)) || ApSomeoneAt(c + MAP_OFFSET, d + MAP_OFFSET)))
                    continue;
                sFrom[d][c] = i + 1;
                sTodo[last][0] = c, sTodo[last][1] = d;
                last++;
            }
        }
        if (sFrom[y][x] == 0)
        {
            sPathKey = 0;
            if (sWait < 300 || step[0] == -5)
                return;
            ApLog("noway", 5, v);
            break;
        }
        sPathKey = gMain.heldKeys = sKeys[sFrom[y][x] - 1];
        if (sWait > 6000 && step[0] != -5)
        {
            ApLog("stuck", 5, v);
            ApDumpScreen(sStep);
            ApExit(2);
        }
        return;
    }
    case -21:
        gMain.heldKeys = sWait < 14 ? step[2] : 0;
        if (sWait < 160)
            return;
        break;
    case -24:
        if (sWait == 1)
        {
            sStep++;
            sWait = 0;
            CleanupOverworldWindowsAndTilemaps();
            SetMainCallback2(CB2_OpenFlyMap);
        }
        return;
    case -26:
        FlagClear(FLAG_TOURMALINE_ETERNIA_ONLY);
        SaveObjectEvents();
        gSaveBlock1Ptr->location.mapGroup = step[1];
        gSaveBlock1Ptr->location.mapNum = step[2];
        gSaveBlock1Ptr->mapLayoutId = 700;
        gSaveBlock1Ptr->lastHealLocation.mapGroup = 75;
        gSaveBlock1Ptr->escapeWarp.mapGroup = 1;
        SetMainCallback1(NULL);
        SetMainCallback2(CB2_ContinueSavedGame);
        break;
    case -25:
        FlagSet(FLAG_SYS_POKEDEX_GET);
        EnableNationalPokedex();
        GetSetPokedexFlag(SpeciesToNationalPokedexNum(step[2]), FLAG_SET_SEEN);
        GetSetPokedexFlag(SpeciesToNationalPokedexNum(step[2]), FLAG_SET_CAUGHT);
        for (u32 i = FLAG_VISITED_LITTLEROOT_TOWN; i <= FLAG_VISITED_EVER_GRANDE_CITY; i++)
            FlagSet(i);
        break;
    case -23:
        if (sWait == 1)
        {
            sStep++;
            sWait = 0;
            SetCurrentDifficultyLevel(step[1]);
            HealPlayerParty();
            LockPlayerFieldControls();
            InitTrainerBattleParameter();
            TRAINER_BATTLE_PARAM.opponentA = step[2];
            gNoOfApproachingTrainers = 0;
            BattleSetup_StartTrainerBattle();
        }
        return;
    case -16:
        VarSet(step[2], step[1]);
        break;
    case -17:
        sAnswer = step[2];
        break;
    case -18:
    {
        u32 i, w[8] = {VarGet(VAR_CORALIA_TRIAL), FlagGet(FLAG_TRIAL_RESTARTED), 0, VarGet(VAR_CORALIA_ROUTES), FlagGet(FLAG_BADGE01_GET), FlagGet(FLAG_RECEIVED_TOTEM_EGG), gSaveBlock1Ptr->lastHealLocation.mapNum};

        for (i = FLAG_TRIAL_DEW; i <= FLAG_TRIAL_NETTLE; i++)
            w[2] += FlagGet(i);
        ApLog("state", 7, w);
        w[0] = VarGet(VAR_CORALIA_TOWER);
        w[1] = GetCurrentMapMusic();
        ApLog("light", 2, w);
        for (i = 0; i < PARTY_SIZE && GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) != SPECIES_NONE; i++)
        {
            u32 m[5] = {i, GetMonData(&gPlayerParty[i], MON_DATA_SPECIES), GetMonData(&gPlayerParty[i], MON_DATA_LEVEL), GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG), GetMonData(&gPlayerParty[i], MON_DATA_IS_SHINY)};
            ApLog("party", 5, m);
        }
        break;
    }
    case -19:
        for (u32 i = 0, n = 0; i < PARTY_SIZE; i++)
        {
            if (GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG))
                SetMonData(&gPlayerParty[i], MON_DATA_FRIENDSHIP, &n);
        }
        gSaveBlock1Ptr->daycare.stepCounter = 253;
        break;
    case -20:
        while (GetMonData(&gPlayerParty[PARTY_SIZE - 1], MON_DATA_SPECIES) == SPECIES_NONE)
            ScriptGiveMon(SPECIES_STARLY, 5, ITEM_NONE);
        break;
#if TOURMALINE_AUTOPILOT == 27
    case -12:
        ZeroPlayerPartyMons();
        ScriptGiveMon(SPECIES_KROOKODILE, 100, ITEM_NONE);
        ScriptGiveMon(SPECIES_STARAPTOR, 100, ITEM_NONE);
        break;
    case -13:
        if (sWait == 1)
        {
            StringCopy(gStringVar1, COMPOUND_STRING("ZIGZAGOON"));
            StringCopy(gStringVar2, COMPOUND_STRING("PIKACHU"));
            StringCopy(gStringVar3, COMPOUND_STRING("TRANK"));
            if (step[1] == 7)
                ShowPokenavFieldMessage(sApTexts[step[1]]);
            else
                ShowFieldMessage(sApTexts[step[1]]);
        }
        if (sWait % 80 == 79)
            ApDumpScreen(sStep * 1000 + sWait);
        if (sWait % 80 == 0)
            gMain.newKeys = A_BUTTON;
        if (!IsFieldMessageBoxHidden() || sWait < 80)
            return;
        if (step[1] != 7)
            HideFieldMessageBox();
        break;
    case -14:
        gSaveBlock2Ptr->optionsLanguage = 1;
        break;
#endif
    default:
        if (x == step[0] && y == step[1])
            break;
        gMain.heldKeys = B_BUTTON | (x < step[0] ? DPAD_RIGHT : x > step[0] ? DPAD_LEFT : y < step[1] ? DPAD_DOWN : DPAD_UP);
        if (x != sOldX || y != sOldY)
            sTimer = 0;
        else if (++sTimer > 2000)
        {
            ApLog("stuck", 5, v);
            ApDumpScreen(sStep);
            ApExit(2);
        }
        sOldX = x;
        sOldY = y;
        return;
    }
    sStep++;
    sWait = 0;
    sTimer = 0;
}
#endif

#if TOURMALINE_AUTOPILOT == 28
// The parties of the rivals for every starter and difficulty: difficulty, starter of the player, trainer,
// slot, species, level, moves, and 1 if the name of the Pokemon is the one of its species. See teams.py.
#include "difficulty.h"
#include "constants/difficulty.h"
#include "constants/vars.h"
#ifndef AP_LEVEL
#define AP_LEVEL 5
#endif
#ifndef AP_LAB
#define AP_LAB 3 // 0: a game that began before there was a laboratory
#endif
static void ApTeams(void)
{
    struct Pokemon *party = gParties[B_TRAINER_OPPONENT_A];
    u32 diff, starter, trainer, i, j;

    ZeroPlayerPartyMons();
    ScriptGiveMon(SPECIES_FERNAWN, AP_LEVEL, ITEM_NONE);
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    for (diff = DIFFICULTY_NORMAL; diff <= DIFFICULTY_EXTREME; diff++)
    {
        SetCurrentDifficultyLevel(diff);
        for (starter = 0; starter < 3; starter++)
        {
            VarSet(VAR_STARTER_MON, starter);
            VarSet(VAR_CORALIA_LAB, AP_LAB);
            for (trainer = 1; trainer < TRAINERS_COUNT; trainer++)
            {
#ifdef AP_BOSSES // everyone who has a team of their own for HARD
                if (GetTrainerData(DIFFICULTY_HARD, trainer)->party == NULL || starter != 0)
                    continue;
#else
                if (GetTrainerClassFromId(trainer) != TRAINER_CLASS_RIVAL)
                    continue;
#endif
                CreateNPCTrainerParty(party, trainer);
                for (i = 0; i < PARTY_SIZE; i++)
                {
                    u32 v[11] = {diff, starter, trainer, i};
                    u8 name[32];

                    v[4] = GetMonData(&party[i], MON_DATA_SPECIES);
                    if (v[4] == SPECIES_NONE)
                        break;
                    v[5] = GetMonData(&party[i], MON_DATA_LEVEL);
                    for (j = 0; j < MAX_MON_MOVES; j++)
                        v[6 + j] = GetMonData(&party[i], MON_DATA_MOVE1 + j);
                    GetMonData(&party[i], MON_DATA_NICKNAME, name);
                    v[10] = !StringCompare(name, GetSpeciesName(v[4]));
                    ApLog("team", 11, v);
                }
            }
        }
    }
    ApExit(0);
}
#endif

void Autopilot_Frame(void)
{
    u32 v[4];

    sFrame++;
    gApLastMain = sFrame;
#ifdef AP_SPRITES // sprites with a broken animation
    for (u32 i = 0; i < MAX_SPRITES; i++)
    {
        struct Sprite *s = &gSprites[i];
        if (s->inUse && ((u32)s->anims < 0x08000000 || (u32)s->anims[s->animNum] < 0x08000000 || (u32)s->callback < 0x02000000 || ((u32)s->callback & 1) == 0 || s->anims[s->animNum][s->animCmdIndex + 1].type < -3
         || s->anims[s->animNum][s->animCmdIndex].type < -3))
        {
            u32 w[8] = {i, (u32)s->anims, s->animNum, s->animCmdIndex, (u32)s->callback, s->template ? (u32)s->template->callback : 0, s->data[0], sFrame};
            ApLog("sprite", 8, w);
        }
    }
#endif
    { // how much of the stack has been in use
        static u32 sLeast; // free bytes
        u32 *p = (u32 *)0x03006E80, n = 0, here = (u32)&n;

        if (sFrame == 1)
        {
            for (u32 *q = p; (u32)q < here - 64; q++)
                *q = 0x5AFE5AFE;
        }
        else if (sFrame % 16 == 0)
        {
            while (p[n] == 0x5AFE5AFE)
                n++;
            if (sLeast == 0 || n * 4 < sLeast)
            {
                v[0] = sLeast = n * 4;
                v[1] = sFrame;
                ApLog("stack", 2, v);
            }
        }
    }
    switch (sState)
    {
    case AP_BOOT:
        if (sFrame == 90) // the save blocks are set up by then
        {
            ResetTasks();
            SetVBlankCallback(NULL);
#if TOURMALINE_AUTOPILOT == 8 || TOURMALINE_AUTOPILOT == 10 || TOURMALINE_AUTOPILOT == 11 || TOURMALINE_AUTOPILOT == 12 || TOURMALINE_AUTOPILOT == 13 || TOURMALINE_AUTOPILOT == 16 || TOURMALINE_AUTOPILOT == 31
            // the player's own save (pokeemerald.sav next to the ROM): continue it
            {
                u32 sec;
                for (sec = 0; sec < 32; sec++)
                    ProgramFlashSector(sec, (u8 *)&sApSave[sec * 4096]);
            }
            v[0] = LoadGameSave(SAVE_NORMAL);
            v[1] = gSaveFileStatus;
            ApLog("loadsave", 2, v);
            SetMainCallback2(CB2_ContinueSavedGame);
#elif TOURMALINE_AUTOPILOT == 14 || TOURMALINE_AUTOPILOT == 15
            gSaveBlock2Ptr->optionsLanguage = (TOURMALINE_AUTOPILOT == 15); // 0 = German, 1 = English
            Autopilot_StartProfessorScene();
#elif TOURMALINE_AUTOPILOT == 29 || TOURMALINE_AUTOPILOT == 30
            gSaveBlock2Ptr->optionsLanguage = (TOURMALINE_AUTOPILOT == 30); // 0 = German, 1 = English
            SetMainCallback2(CB2_InitTitleScreen);
#elif TOURMALINE_AUTOPILOT == 24
#ifdef AP_OLD_SAVE // a new game although there is a save (autopilot.sav)
            {
                u32 sec;
                for (sec = 0; sec < 32; sec++)
                    ProgramFlashSector(sec, (u8 *)&sApSave[sec * 4096]);
            }
            v[0] = LoadGameSave(SAVE_NORMAL);
            v[1] = GetMonData(&gPlayerParty[0], MON_DATA_SPECIES);
            v[2] = GetCurrentDifficultyLevel();
            ApLog("oldsave", 3, v);
            SetCurrentDifficultyLevel(DIFFICULTY_NORMAL); // it stays in a new game: the professor asks for it
#endif
            gSaveBlock2Ptr->optionsLanguage = 0;
            StringCopy(gSaveBlock2Ptr->playerName, COMPOUND_STRING("Mia"));
#ifdef AP_GIRL
            gSaveBlock2Ptr->playerGender = FEMALE;
#endif
            SetMainCallback2(CB2_Tourmaline_Nightmare);
#else
            SetMainCallback2(CB2_NewGame);
#endif
            sState = (TOURMALINE_AUTOPILOT == 29 || TOURMALINE_AUTOPILOT == 30) ? AP_TITLE : TOURMALINE_AUTOPILOT == 24 ? AP_START : (TOURMALINE_AUTOPILOT == 14 || TOURMALINE_AUTOPILOT == 15) ? AP_PROF : AP_WAIT_OW;
            sTimer = 0;
        }
        break;
#if TOURMALINE_AUTOPILOT == 24 || TOURMALINE_AUTOPILOT == 26 || TOURMALINE_AUTOPILOT == 27
    case AP_START:
#ifdef AP_DREAM // only the nightmare, a picture every AP_DREAM frames
        if (gMain.callback2 != CB2_Tourmaline_Nightmare && sTimer > 100 && gMain.callback2 == CB2_Overworld)
            ApExit(0);
        if (++sTimer % AP_DREAM == 0)
            ApDumpScreen(sTimer);
        if (sTimer % 40 == 0)
            gMain.newKeys = gMain.newAndRepeatedKeys = A_BUTTON;
        break;
#endif
        ApStartFrame();
        break;
#endif
#if TOURMALINE_AUTOPILOT == 14 || TOURMALINE_AUTOPILOT == 15
    case AP_PROF:
        ApProfFrame();
        break;
#endif
#if TOURMALINE_AUTOPILOT == 25
    case AP_MENUS:
        ApMenusFrame();
        break;
#endif
#if TOURMALINE_AUTOPILOT == 29 || TOURMALINE_AUTOPILOT == 30
    case AP_TITLE: // the title screen in German (29) and English (30)
        if (++sTimer % 200 == 0)
            ApDumpScreen(sTimer);
        if (sTimer == 1000)
            ApExit(0);
        break;
#endif
    case AP_WAIT_OW:
        if (gMain.callback2 == CB2_Overworld && !ArePlayerFieldControlsLocked())
            sTimer++;
        else
            sTimer = 0;
        if (sTimer == 30)
        {
            v[0] = sFrame;
            ApLog("overworld", 1, v);
#if TOURMALINE_AUTOPILOT == 26 || TOURMALINE_AUTOPILOT == 27
            sState = AP_START;
            sTimer = 0;
            break;
#endif
#if TOURMALINE_AUTOPILOT == 28
            ApTeams();
#endif
#if TOURMALINE_AUTOPILOT == 31 // where does this save stand?
            {
                u32 i, w[8] = {gSaveBlock1Ptr->location.mapGroup, gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->pos.x, gSaveBlock1Ptr->pos.y,
                               VarGet(VAR_CORALIA_STATE), VarGet(VAR_CORALIA_LAB), VarGet(VAR_CORALIA_ROUTES), VarGet(VAR_STARTER_MON)};
                u32 x[8] = {FlagGet(FLAG_SYS_POKEMON_GET), FlagGet(FLAG_ADVENTURE_STARTED), FlagGet(FLAG_SYS_POKEDEX_GET), FlagGet(FLAG_BADGE01_GET),
                            VarGet(VAR_LITTLEROOT_TOWN_STATE), VarGet(VAR_BIRCH_LAB_STATE), gSaveBlock2Ptr->playTimeHours, gSaveBlock2Ptr->playTimeMinutes};

                ApLog("place", 8, w);
                ApLog("story", 8, x);
                for (i = 0; i < PARTY_SIZE; i++)
                {
                    u32 m[3] = {i, GetMonData(&gPlayerParty[i], MON_DATA_SPECIES), GetMonData(&gPlayerParty[i], MON_DATA_LEVEL)};
                    ApLog("party", 3, m);
                }
                ApDumpScreen(1);
                ApExit(0);
            }
#endif
#if TOURMALINE_AUTOPILOT == 25
            sState = AP_MENUS;
            sTimer = 0;
            break;
#endif
#if TOURMALINE_AUTOPILOT == 8 || TOURMALINE_AUTOPILOT == 9 || TOURMALINE_AUTOPILOT == 10
            {
                u32 i;
                for (i = 0; i < PARTY_SIZE; i++)
                {
                    u32 w[3] = { i, GetMonData(&gPlayerParty[i], MON_DATA_SPECIES), GetMonData(&gPlayerParty[i], MON_DATA_LEVEL) };
                    ApLog("party", 3, w);
                }
            }
#ifdef AP_BATTLE_TEXT
            gSaveBlock2Ptr->optionsBattleText = AP_BATTLE_TEXT; // the option BATTLE TEXT to test
#endif
            CreateScriptedWildMon(SPECIES_HOUNDOUR, 3, ITEM_NONE);
            BattleSetup_StartScriptedWildBattle();
            sState = AP_RAID;
#elif TOURMALINE_AUTOPILOT == 13
            // the option menu, then a wild battle without any button presses
            // (for the mGBA window: the keys and screenshots come from a Lua script)
            gMain.savedCallback = CB2_ReturnToField;
            gMain.state = 0;
            SetMainCallback2(CB2_InitOptionMenu);
            sState = AP_OPTIONS;
            sMark = sFrame;
#elif TOURMALINE_AUTOPILOT == 12
            // a totem battle (TOTEM_GENGAR); the lead gets a lot of HP so that the totem calls for help
            {
                u32 hp = 900;
                HealPlayerParty();
                SetMonData(&gPlayerParty[0], MON_DATA_MAX_HP, &hp);
                SetMonData(&gPlayerParty[0], MON_DATA_HP, &hp);
                hp = MOVE_SURF; // hits both sides of the totem
                SetMonData(&gPlayerParty[0], MON_DATA_MOVE1, &hp);
                hp = 30;
                SetMonData(&gPlayerParty[0], MON_DATA_PP1, &hp);
                hp = 260;
                SetMonData(&gPlayerParty[0], MON_DATA_SPATK, &hp);
                SetMonData(&gPlayerParty[0], MON_DATA_SPEED, &hp);
                gSpecialVar_0x8004 = TOTEM_GENGAR;
                Tourmaline_StartTotemBattle();
            }
            sState = AP_RAID;
#elif TOURMALINE_AUTOPILOT == 16
            // Ho-Oh with Phoenix Ash and 1 HP: it faints and rises from the ashes (needs P_FAMILY_HO_OH TRUE)
            {
                u32 val = SPECIES_HO_OH;
                HealPlayerParty();
                SetMonData(&gPlayerParty[0], MON_DATA_SPECIES, &val);
                val = 200;
                SetMonData(&gPlayerParty[0], MON_DATA_MAX_HP, &val);
                val = 30;
                SetMonData(&gPlayerParty[0], MON_DATA_HP, &val);
                val = MOVE_CELEBRATE;
                SetMonData(&gPlayerParty[0], MON_DATA_MOVE1, &val);
                CreateScriptedWildMon(SPECIES_LAPRAS, 40, ITEM_NONE);
                val = MOVE_SURF;
                SetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_MOVE1, &val);
                SetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_MOVE2, &val);
                SetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_MOVE3, &val);
                SetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_MOVE4, &val);
                BattleSetup_StartScriptedWildBattle();
            }
            sState = AP_RAID;
#elif TOURMALINE_AUTOPILOT == 23
            sState = AP_ITEMS;
#elif TOURMALINE_AUTOPILOT == 22
            sState = AP_SHOW;
            sTimer = 0;
#elif TOURMALINE_AUTOPILOT == 21
            sState = AP_PLACES;
            sTimer = 0;
#elif TOURMALINE_AUTOPILOT == 11
            sState = AP_FUZZ;
            sTimer = 0;
            sWarps = 0;
#elif TOURMALINE_AUTOPILOT == 5
            sState = AP_DOOR;
            sTimer = 0;
            sMark = sFrame;
            sWarps = gSaveBlock1Ptr->location.mapNum | (gSaveBlock1Ptr->location.mapGroup << 8);
#elif TOURMALINE_AUTOPILOT == 17
            // a totem battle like in the game: the person in Littleroot Town, a normal party
#if defined(AP_BOSS) // one boss with a strong lead, pictures of its animations: a raid, or 100 + a totem
            {
                u32 val = 999;
                HealPlayerParty();
                SetMonData(&gPlayerParty[0], MON_DATA_MAX_HP, &val);
                SetMonData(&gPlayerParty[0], MON_DATA_HP, &val);
                SetMonData(&gPlayerParty[0], MON_DATA_ATK, &val);
                val = AP_ATK;
                SetMonData(&gPlayerParty[0], MON_DATA_SPATK, &val);
                val = 999;
                SetMonData(&gPlayerParty[0], MON_DATA_SPEED, &val);
                val = AP_MOVE;
                SetMonData(&gPlayerParty[0], MON_DATA_MOVE1, &val);
                val = 40;
                SetMonData(&gPlayerParty[0], MON_DATA_PP1, &val);
                gSpecialVar_0x8004 = AP_BOSS % 100;
                if (AP_BOSS >= 100)
                    Tourmaline_StartTotemBattle();
                else
                    Tourmaline_StartRaidBattle();
            }
            sState = AP_RAID;
#elif defined(AP_CALM)
            ScriptContext_SetupScript(Common_EventScript_Totem);
            sState = AP_RAID;
#else
            sState = AP_MONKEY;
            sTimer = 0;
#endif
#elif TOURMALINE_AUTOPILOT == 19
            sState = AP_ANIMS;
            sTimer = 0;
#elif TOURMALINE_AUTOPILOT == 18 || TOURMALINE_AUTOPILOT == 20
            sState = AP_MONKEY;
            sTimer = 0;
#elif TOURMALINE_AUTOPILOT != 2
            ScriptContext_SetupScript(Common_EventScript_Raid);
            sState = AP_RAID;
#else
            sState = AP_WARP;
            sTimer = 0;
#endif
        }
        break;
    case AP_RAID:
#if TOURMALINE_AUTOPILOT == 12 || TOURMALINE_AUTOPILOT == 16 || defined(AP_BOSS)
        ApAnimShots();
#endif
#if TOURMALINE_AUTOPILOT == 17 || TOURMALINE_AUTOPILOT == 18 || TOURMALINE_AUTOPILOT == 20
        // a picture every AP_SHOT_EVERY frames, and what everyone may use (Tera, Dynamax, ...)
        if (!IS_BOSS_SHOW && gMain.inBattle && sFrame % AP_SHOT_EVERY == 0 && sShots < 300)
        {
            ApDumpScreen(sFrame);
            sShots++;
        }
        if (gMain.inBattle && gMain.callback2 == BattleMainCB2 && sFrame % 60 == 0)
        {
            u32 w[12] = { gBattleTurnCounter, gBattleTypeFlags, Tourmaline_BattleAllowsTeraAndDynamax(),
                          gBattleStruct->gimmick.usableGimmick[0], gBattleStruct->gimmick.usableGimmick[1], gBattleStruct->gimmick.usableGimmick[2], gBattleStruct->gimmick.usableGimmick[3],
                          gAbsentBattlerFlags, gBattleMons[0].hp, gBattleMons[1].hp, gBattleMons[2].hp, gBattleMons[3].hp };
            ApLog("real", 12, w);
        }
#endif
#if TOURMALINE_AUTOPILOT == 12 || defined(AP_BOSS)
        gBattleMons[0].volatiles.disabledMove = MOVE_NONE; // Cursed Body: the A button only picks Surf
        // a level-up works out its HP anew: keep it alive
        if (gMain.inBattle && gBattleMons[0].hp != 0 && gBattleMons[0].hp < 500)
        {
            gBattleMons[0].hp = gBattleMons[0].maxHP = 900;
            SetMonData(&gPlayerParty[0], MON_DATA_MAX_HP, &gBattleMons[0].maxHP);
            SetMonData(&gPlayerParty[0], MON_DATA_HP, &gBattleMons[0].hp);
        }
#endif
#if TOURMALINE_AUTOPILOT == 16
        if (gMain.inBattle)
            gBattleMons[0].ability = ABILITY_PHOENIX_ASH;
        if (sFrame > 12000)
            ApExit(0);
#endif
#if TOURMALINE_AUTOPILOT == 10
        // no buttons for the first 30 seconds of the battle: does it reach the action menu by itself?
        if (gMain.inBattle && sMark == 0)
            sMark = sFrame;
        if (sMark == 0 || sFrame - sMark < 1800)
        {
            if (sFrame % 30 == 0)
            {
                u32 w[8] = { sFrame, (u32)gBattleMainFunc, (u32)gBattlerControllerFuncs[0], (u32)gBattlescriptCurrInstr, gBattleControllerExecFlags, gBattleCommunication[0],
                             Tourmaline_IsChoosingAction(), gSaveBlock2Ptr->optionsBattleText };
                ApLog("idle", 8, w);
            }
            break;
        }
#endif
        if (gMain.inBattle && gMain.callback2 != BattleMainCB2 && (sFrame % 40) == 20)
        {
            gMain.newKeys |= DPAD_DOWN; // pick the next Pokémon in the party menu
            gMain.newAndRepeatedKeys |= DPAD_DOWN;
        }
        else
        {
            PressA();
        }
        if (gMain.inBattle)
            sSeenBattle = TRUE;
        if (sFrame % 60 == 0)
            LogBattleState();
#if TOURMALINE_AUTOPILOT == 12
        if (gMain.inBattle && sFrame % 60 == 30)
        {
            u32 w[8] = { gBattleTurnCounter, gBattleMons[1].species, gBattleMons[1].hp, gBattleMons[3].species,
                         gBattleMons[3].hp, gAbsentBattlerFlags, gBattleMons[0].hp, GetBattleBGM() };
            ApLog("totem", 8, w);
            {
                u32 x[7] = { gBattlerFainted, gBattleMons[2].hp, gBattleMons[2].species, (u32)gBattlerControllerFuncs[0], (u32)gBattlerControllerFuncs[2], gBattlerAttacker, gBattlerTarget };
                ApLog("tdbg", 7, x);
            }
        }
#endif
        if (!sSeenBattle && gMain.callback2 == CB2_Overworld && !ArePlayerFieldControlsLocked() && !ScriptContext_IsEnabled() && sFrame > 600)
        {
            LogBattleState();
            ApExit(20); // the script ended without a battle
        }
        if (sSeenBattle && !gMain.inBattle && gMain.callback2 == CB2_Overworld && !ArePlayerFieldControlsLocked())
        {
            LogBattleState();
            ApExit(gBattleOutcome == B_OUTCOME_WON ? 0 : 10 + gBattleOutcome);
        }
        break;
#if TOURMALINE_AUTOPILOT == 11
    case AP_FUZZ:
        // many wild battles; in battle n the buttons follow pattern n during the intro.
        // n < 60: one A press n*3 frames after the battle starts; then hold A, hold B, mash A, mash B
        {
            u32 n = sWarps;
            u32 t = sFrame - sMark;
            if (sTimer == 0)
            {
                if (gMain.callback2 == CB2_Overworld && !ArePlayerFieldControlsLocked())
                {
                    HealPlayerParty();
                    CreateScriptedWildMon(SPECIES_HOUNDOUR, 3, ITEM_NONE);
                    BattleSetup_StartScriptedWildBattle();
                    sTimer = 1;
                    sMark = sFrame;
                }
            }
            else if (sTimer == 1)
            {
                // the intro, up to the action menu
                u32 keys = 0;
                if (n < 60)
                    keys = (t == 20 + n * 3) ? A_BUTTON : 0;
                else if (n == 60)
                    keys = A_BUTTON | 0x8000;
                else if (n == 61)
                    keys = B_BUTTON | 0x8000;
                else if (n == 62)
                    keys = (t % 2) ? A_BUTTON : 0;
                else
                    keys = (t % 2) ? B_BUTTON : 0;
                if (keys & 0x8000)
                {
                    gMain.heldKeys |= keys & 0x7FFF;
                    if (t % 8 == 0)
                        gMain.newKeys |= keys & 0x7FFF;
                    gMain.newAndRepeatedKeys |= keys & 0x7FFF;
                }
                else if (keys)
                {
                    gMain.newKeys |= keys;
                    gMain.newAndRepeatedKeys |= keys;
                    gMain.heldKeys |= keys;
                }
                if (gMain.inBattle && Tourmaline_IsChoosingAction() && t > 60 && !(keys & 0x8000))
                {
                    u32 w[2] = { n, t };
                    ApLog("menu", 2, w);
                    sTimer = 2;
                }
                else if (gMain.inBattle && Tourmaline_IsChoosingAction() && t > 1200)
                {
                    u32 w[2] = { n, t };
                    ApLog("menu", 2, w);
                    sTimer = 2;
                }
                else if (!gMain.inBattle && t > 300)
                {
                    u32 w[2] = { n, t };
                    ApLog("ended", 2, w);
                    sTimer = 2;
                }
                else if (t > 3000)
                {
                    u32 w[7] = { n, t, (u32)gMain.callback2, (u32)gBattleMainFunc, (u32)gBattlerControllerFuncs[0], (u32)gBattlescriptCurrInstr, gBattleControllerExecFlags };
                    ApLog("STUCK", 7, w);
                    {
                        struct BattleHealthboxInfo *hb = &gBattleSpritesDataPtr->healthBoxesData[0];
                        struct BattleHealthboxInfo *hb2 = &gBattleSpritesDataPtr->healthBoxesData[2];
                        u32 x[10] = { hb->ballAnimActive | (hb->triedShinyMonAnim << 1) | (hb->healthboxSlideInStarted << 2) | (hb->waitForCry << 3) | (hb->bgmRestored << 4) | (hb->finishedShinyMonAnim << 5),
                                      hb2->ballAnimActive | (hb2->triedShinyMonAnim << 1) | (hb2->waitForCry << 3),
                                      IsCryPlayingOrClearCrySongs(), (u32)gSprites[gBattleControllerData[0]].callback,
                                      (u32)gSprites[gBattlerSpriteIds[0]].callback, gBattleTypeFlags,
                                      GetMonData(&gPlayerParty[0], MON_DATA_IS_SHINY), GetMonData(&gPlayerParty[0], MON_DATA_HELD_ITEM),
                                      gSaveBlock2Ptr->optionsBattleSceneOff, gBattleSpritesDataPtr->animationData->introAnimActive };
                        ApLog("STUCKDBG", 10, x);
                    }
                    ApExit(30);
                }
            }
            else
            {
                if (gMain.inBattle)
                    PressA();
                if (!gMain.inBattle && gMain.callback2 == CB2_Overworld)
                {
                    if (sFrame % 120 == 0)
                    {
                        // a scripted battle without a script leaves the controls locked
                        UnlockPlayerFieldControls();
                    }
                    if (ArePlayerFieldControlsLocked())
                        break;
                    sTimer = 0;
                    if (++sWarps == 64)
                        ApExit(0);
                }
                else if (t > 9000)
                {
                    u32 w[6] = { n, t, (u32)gMain.callback2, (u32)gBattleMainFunc, (u32)gBattlerControllerFuncs[0], (u32)gBattlescriptCurrInstr };
                    ApLog("STUCK2", 6, w);
                    ApExit(31);
                }
            }
        }
        break;
#endif
    case AP_OPTIONS:
        if (gMain.callback2 == CB2_Overworld && !ArePlayerFieldControlsLocked() && sFrame > sMark + 60)
        {
            v[0] = gSaveBlock2Ptr->optionsBattleText;
            ApLog("options", 1, v);
            CreateScriptedWildMon(SPECIES_HOUNDOUR, 3, ITEM_NONE);
            BattleSetup_StartScriptedWildBattle();
            sState = AP_DONE;
        }
        break;
    case AP_DOOR:
        // walks into the Pokémon Center of Oldale Town and out again
        {
            u32 map = gSaveBlock1Ptr->location.mapNum | (gSaveBlock1Ptr->location.mapGroup << 8);
            u32 key = (sTimer == 0) ? DPAD_UP : DPAD_DOWN;

            gMain.heldKeys |= key;
            gMain.newKeys |= (sFrame % 2) ? key : 0;
            gMain.newAndRepeatedKeys |= key;
            if (map != sWarps && gMain.callback2 == CB2_Overworld && !ArePlayerFieldControlsLocked())
            {
                v[0] = sTimer;
                v[1] = sFrame - sMark;
                v[2] = map;
                ApLog("door", 3, v);
                sWarps = map;
                sMark = sFrame;
                if (++sTimer == 2)
                    ApExit(0);
            }
        }
        break;
#if TOURMALINE_AUTOPILOT == 19
    case AP_ANIMS:
        // the animation of every move, by the player's and by the opponent's Pokémon; see anims.sh.
        // The seed is: first move + number of moves << 16; bit 31 = double battle, bit 30 = second turn
    {
        static EWRAM_DATA u32 sMove = 0, sSide = 0, sBefore = 0;
        u32 seed = gTourmalineApSeed[1], i, count = 0;

        if (sTimer == 0)
        {
            if (gMain.callback2 == CB2_Overworld && !ArePlayerFieldControlsLocked())
            {
                sTimer = 1;
                sMove = seed & 0xFFFF;
                InitTrainerBattleParameter();
                TRAINER_BATTLE_PARAM.opponentA = TRAINER_ISLE_LEONIE;
                if (seed >> 31)
                {
                    TRAINER_BATTLE_PARAM.opponentB = TRAINER_ISLE_LUIS;
                    gNoOfApproachingTrainers = 2;
                }
                BattleSetup_StartTrainerBattle();
            }
            break;
        }
#ifdef AP_BEAT
        if (sFrame % 30 == 0)
        {
            u32 w[6] = { sFrame, (u32)gMain.callback2, (u32)gBattleMainFunc, gBattleTypeFlags, sTimer, sMove };
            ApLog("beat", 6, w);
        }
#endif
        if (sTimer == 1)
        {
            if (gMain.callback2 == BattleMainCB2 && gChosenActionByBattler[0] == B_ACTION_NONE && gBattleCommunication[0] == 2 && gBattleTurnCounter == 0 && gBattlerControllerFuncs[0] != NULL)
                sTimer = 2;
            else if (sFrame % 20 == 0)
                gMain.newKeys |= A_BUTTON;
            sMark = sFrame;
            if (sFrame > 9000)
            {
                u32 w[7] = { (u32)gMain.callback2, (u32)gBattleMainFunc, gBattleTypeFlags, gChosenActionByBattler[0], gBattleCommunication[0], (u32)gBattlerControllerFuncs[0], gBattleTurnCounter };
                ApLog("nobattle", 7, w);
                ApDumpScreen(1);
                ApExit(97);
            }
            break;
        }
        if (sTimer == 2)
        {
            // the open action menu makes the player's Pokémon bob up and down, over and over; in a real
            // turn it is closed (Dig waits for the Pokémon to be back at height 0)
            for (i = 0; i < gBattlersCount; i++)
            {
                gBattlerControllerFuncs[i] = BattleControllerDummy;
                EndBounceEffect(i, BOUNCE_MON);
                EndBounceEffect(i, BOUNCE_HEALTHBOX);
            }
            if (sFrame - sMark < 60)
                break;
            for (i = 0; i < MAX_SPRITES; i++)
                count += gSprites[i].inUse;
            for (i = 0; i < 32; i++) // affine matrices that nobody gives back
                count += ((gOamMatrixAllocBitmap >> i) & 1) << 8;
            for (i = 0; i < 16; i++) // sprite palettes
                count += (GetSpritePaletteTagByPaletteNum(i) != 0xFFFF) << 16;
            for (i = 0; i < NUM_TASKS; i++)
                count += gTasks[i].isActive << 24;
            if (gTmFxFailed != 0)
            {
                u32 w[3] = { sMove, sSide, gTmFxFailed };
                ApLog("fxfail", 3, w);
                gTmFxFailed = 0;
            }
            if (sBefore != 0 && count != sBefore)
            {
                u32 w[4] = { sMove, sSide, sBefore, count };
                ApLog("animleak", 4, w);
            }
            // colours that stay on the screen after the animation (a fade that never came back)
            {
                u32 tint = 0;

                // only the arena (BG 0-7) and the Pokémon (OBJ 0-7); the rest is loaded anew each time
                for (i = 0; i < PLTT_BUFFER_SIZE; i++)
                {
                    if ((i & 15) != 0 && (i / 16) % 16 < 8 && gPlttBufferFaded[i] != gPlttBufferUnfaded[i])
                        tint |= 1u << (i / 16);
                }
                if (sBefore != 0 && tint != 0)
                {
                    u32 w[3] = { sMove, sSide, tint };
                    ApLog("animtint", 3, w);
                }
                if (tint != 0)
                {
                    CpuCopy16(gPlttBufferUnfaded, gPlttBufferFaded, PLTT_SIZE);
                }
            }
            if (sBefore != 0 && ++sSide == ((seed >> 30) & 1 ? 4 : 2))
            {
                sSide = 0;
                sMove++;
            }
            sBefore = count;
            if (sMove >= MOVES_COUNT_ALL || sMove >= (seed & 0xFFFF) + ((seed >> 16) & 0x3FFF))
                ApExit(0);
            else
            {
                enum BattlerId atk = (seed >> 30) & 1 ? sSide / 2 : sSide, def;
                enum MoveTarget target = GetMoveTarget(sMove);

                if (target == TARGET_USER || target == TARGET_USER_AND_ALLY || target == TARGET_FIELD || target == TARGET_ALL_BATTLERS)
                    def = atk;
                else if (target == TARGET_ALLY || target == TARGET_USER_OR_ALLY)
                    def = (seed >> 31) ? GetPartnerBattler(atk) : atk;
                else
                    def = atk ^ 1;
                gBattlerAttacker = gBattleAnimAttacker = atk;
                gBattlerTarget = gBattleAnimTarget = def;
                gAnimMoveTurn = (seed >> 30) & 1 ? sSide & 1 : 0; // both turns, one after the other
                gAnimMovePower = GetMovePower(sMove);
                gAnimMoveDmg = 30;
                LaunchBattleAnimation(ANIM_TYPE_MOVE, sMove);
                sMark = sFrame;
                sTimer = 3;
            }
            break;
        }
#ifdef AP_ANIM_SHOTS
        if ((sFrame - sMark) % AP_ANIM_SHOTS == AP_ANIM_SHOTS / 2 && (sFrame - sMark) < 256 && gAnimScriptActive)
            ApDumpScreen((sMove << 12) | (sSide << 8) | (sFrame - sMark));
#endif
        gAnimScriptCallback();
        if (!gAnimScriptActive)
        {
            sMark = sFrame - 50;
            sTimer = 2;
        }
        else if (sFrame - sMark > 1800)
        {
            u32 w[5] = { sMove, sSide, gAnimVisualTaskCount, gAnimSoundTaskCount, (u32)Tourmaline_DebugAnimPtr() };
            ApLog("animhang", 5, w);
            for (i = 0; i < MAX_SPRITES; i++)
            {
                if (gSprites[i].inUse)
                {
                    u32 v[7] = { i, (u32)gSprites[i].callback, gSprites[i].x, gSprites[i].y, (u16)gSprites[i].data[0], (u16)gSprites[i].data[1], (u16)gSprites[i].data[2] };
                    ApLog("spr", 7, v);
                }
            }
            for (i = 0; i < NUM_TASKS; i++)
            {
                if (gTasks[i].isActive)
                {
                    u32 v[7] = { i, (u32)gTasks[i].func, (u16)gTasks[i].data[0], (u16)gTasks[i].data[1], (u16)gTasks[i].data[2], (u16)gTasks[i].data[3], (u16)gTasks[i].data[4] };
                    ApLog("task", 7, v);
                }
            }
            ApDumpScreen(sMove);
            ApExit(98);
        }
        break;
    }
#endif
#if TOURMALINE_AUTOPILOT == 17 || TOURMALINE_AUTOPILOT == 18 || TOURMALINE_AUTOPILOT == 20
    case AP_MONKEY:
        // battle after battle with random buttons: 17 = totem, 18 = trainers. "AP hang" = nothing has moved
        // on for two minutes. "AP power" = someone may use Tera (5) or Dynamax (4) or has used it.
        if (sTimer == 0)
        {
            if (gMain.callback2 == CB2_Overworld && !ArePlayerFieldControlsLocked())
            {
                if (sWarps == 0)
                    SeedRng(gTourmalineApSeed[1]);
                HealPlayerParty();
                gBattleOutcome = 0;
                if (sWarps & 1) // every other battle with a strong party, so that some are won
                {
                    u32 k, stat = 700;
                    for (k = 0; k < gPlayerPartyCount; k++)
                    {
                        SetMonData(&gPlayerParty[k], MON_DATA_ATK, &stat);
                        SetMonData(&gPlayerParty[k], MON_DATA_SPATK, &stat);
                        SetMonData(&gPlayerParty[k], MON_DATA_DEF, &stat);
                        SetMonData(&gPlayerParty[k], MON_DATA_SPDEF, &stat);
                    }
                }
                sTimer = 1;
                sMark = sFrame;
#if TOURMALINE_AUTOPILOT == 17
                gSpecialVar_0x8004 = (gTourmalineApSeed[1] + sWarps) % TOTEM_COUNT;
                Tourmaline_StartTotemBattle();
#elif TOURMALINE_AUTOPILOT == 20 // raids and wild battles in turns
                if (sWarps & 2)
                {
                    CreateScriptedWildMon(1 + Random() % 900, 30, ITEM_NONE);
                    BattleSetup_StartScriptedWildBattle();
                }
                else
                {
                    gSpecialVar_0x8004 = (gTourmalineApSeed[1] + sWarps / 4) % RAID_COUNT;
                    Tourmaline_StartRaidBattle();
                }
#else
                InitTrainerBattleParameter();
                TRAINER_BATTLE_PARAM.opponentA = 1 + (gTourmalineApSeed[1] * 97 + sWarps * 7) % (TRAINERS_COUNT - 1);
                if (sWarps % 5 == 4) // every fifth one is a rival
                {
                    u32 id = TRAINER_BATTLE_PARAM.opponentA;
                    while (GetTrainerClassFromId(id) != TRAINER_CLASS_RIVAL)
                        id = 1 + id % (TRAINERS_COUNT - 1);
                    TRAINER_BATTLE_PARAM.opponentA = id;
                }
                while (GetTrainerStructFromId(TRAINER_BATTLE_PARAM.opponentA)->partySize == 0) // numbers without a trainer
                    TRAINER_BATTLE_PARAM.opponentA = 1 + TRAINER_BATTLE_PARAM.opponentA % (TRAINERS_COUNT - 1);
                BattleSetup_StartTrainerBattle();
#endif
            }
        }
        else if (gMain.inBattle)
        {
            static EWRAM_DATA u32 sTurn = 0, sHp = 0;
            u32 r, hp = gBattleMons[0].hp + gBattleMons[1].hp * 1000 + gBattleMons[3].hp * 77 + gBattlerPartyIndexes[0] * 100000;

            sSeenBattle = TRUE;
            if (gBattleTurnCounter != sTurn || hp != sHp)
            {
                sTurn = gBattleTurnCounter;
                sHp = hp;
                sMark = sFrame;
            }
            if (sFrame % 7 == 0)
            {
                u16 key;
                r = Random() % 100;
                key = r < 62 ? A_BUTTON : r < 70 ? B_BUTTON : r < 78 ? DPAD_DOWN : r < 85 ? DPAD_UP : r < 91 ? DPAD_LEFT : r < 97 ? DPAD_RIGHT : START_BUTTON;
                // lost in the menus for too long: back to the battle, FIGHT, first usable move
                if (sFrame - sMark > 1200)
                {
                    if (gMain.callback2 != BattleMainCB2)
                    {
                        r = Random() % 100;
                        key = r < 45 ? A_BUTTON : r < 65 ? DPAD_DOWN : r < 75 ? DPAD_UP : r < 85 ? DPAD_RIGHT : r < 88 ? DPAD_LEFT : B_BUTTON;
                    }
                    else
                    {
                        gActionSelectionCursor[0] = gActionSelectionCursor[2] = 0;
                        gMoveSelectionCursor[2] = (sFrame >> 9) % MAX_MON_MOVES;
                        gMoveSelectionCursor[0] = (sFrame >> 9) % MAX_MON_MOVES;
                        key = (sFrame / 7) % 24 ? A_BUTTON : B_BUTTON;
                    }
                }
                gMain.newKeys |= key;
                gMain.newAndRepeatedKeys |= key;
                gMain.heldKeys |= key;
            }
            if (gMain.callback2 == BattleMainCB2 && gBattleStruct != NULL && gBattleOutcome == 0 && sFrame % 30 == 0)
            {
                u32 b;
                for (b = 0; b < gBattlersCount; b++)
                {
                    enum Gimmick use = gBattleStruct->gimmick.usableGimmick[b], act = GetActiveGimmick(b);
                    if (use == GIMMICK_TERA || use == GIMMICK_DYNAMAX || act == GIMMICK_TERA || act == GIMMICK_DYNAMAX)
                    {
                        u32 w[6] = { TRAINER_BATTLE_PARAM.opponentA, GetTrainerClassFromId(TRAINER_BATTLE_PARAM.opponentA), b, use, act, gBattleTypeFlags };
                        ApLog("power", 6, w);
                    }
                }
#if TOURMALINE_AUTOPILOT == 17
                if (!(gAbsentBattlerFlags & 4) && gBattleTurnCounter > 0)
                {
                    u32 v[3] = { gBattleTurnCounter, (u32)gBattleMainFunc, gAbsentBattlerFlags };
                    ApLog("ghost", 3, v);
                }
#endif
            }
#ifdef AP_SHOTS_BATTLE
            if (sWarps == AP_SHOTS_BATTLE && sFrame % 100 == 0 && sFrame - sMark < 2500)
            {
                u32 w[4] = { sFrame, gBattleTurnCounter, gBattlerPartyIndexes[0], gBattleMons[3].species };
                ApLog("look", 4, w);
                ApDumpScreen(sFrame);
            }
#endif
            if (sFrame - sMark > 17900 && sFrame % 60 == 0)
            {
                u32 w[7] = { (u32)gMain.callback2, (u32)gBattlerControllerFuncs[0], gBattleCommunication[0], gBattleCommunication[2], gChosenActionByBattler[0], gBattleControllerExecFlags, sFrame };
                ApLog("wait", 7, w);
                ApDumpScreen(sFrame);
            }
            if (sFrame - sMark > 18000)
            {
                LogBattleState();
                ApDumpScreen(sWarps);
                {
                    u32 i, w[7];
                    for (i = 0; i < MAX_BATTLERS_COUNT; i++)
                        w[i] = (u32)gBattlerControllerFuncs[i];
                    ApLog("funcs", 4, w);
                    for (i = 0; i < MAX_BATTLERS_COUNT; i++)
                    {
                        u32 v[7] = { i, gBattlerSpriteIds[i], gHealthboxSpriteIds[i], gBattleSpritesDataPtr->healthBoxesData[i].ballAnimActive, gBattleSpritesDataPtr->healthBoxesData[i].healthboxSlideInStarted, gBattleSpritesDataPtr->healthBoxesData[i].specialAnimActive, gBattleSpritesDataPtr->healthBoxesData[i].triedShinyMonAnim };
                        ApLog("box", 7, v);
                    }
                    for (i = 0; i < MAX_SPRITES; i++)
                    {
                        if (gSprites[i].inUse)
                        {
                            u32 v[7] = { i, (u32)gSprites[i].callback, gSprites[i].oam.tileNum, gSprites[i].invisible, (u16)gSprites[i].x | (gSprites[i].y << 16), (u16)gSprites[i].data[0], gSprites[i].template->tileTag };
                            ApLog("spr", 7, v);
                        }
                    }
                    for (i = 0; i < 0x38; i++)
                    {
                        u32 v[5] = { i, gApDestroyed[i][0], gApDestroyed[i][1], gApDestroyed[i][2], gMain.vblankCounter1 };
                        ApLog("dead", 5, v);
                    }
                    {
                        u32 v[7] = { (u32)gAnimScriptCallback, gAnimScriptActive, gAnimVisualTaskCount, gAnimSoundTaskCount, (u32)Tourmaline_DebugAnimPtr(), IsSEPlaying(), gPaletteFade.active };
                        ApLog("anim", 7, v);
                    }
                    for (i = 0; i < NUM_TASKS; i++)
                    {
                        if (gTasks[i].isActive)
                        {
                            u32 v[4] = { i, (u32)gTasks[i].func, (u16)gTasks[i].data[0], (u16)gTasks[i].data[1] };
                            ApLog("task", 4, v);
                        }
                    }
                }
                ApLog("hang", 0, NULL);
                ApExit(98);
            }
        }
        else if (sSeenBattle && gMain.callback2 == CB2_Overworld)
        {
            u32 w[5] = { sWarps, gBattleOutcome, gBattleTurnCounter, TRAINER_BATTLE_PARAM.opponentA, sFrame };
            ApLog("battle", 5, w);
            gBattleTurnCounter = 0; // else the "ghost" check sees the old one in the next intro
            sSeenBattle = FALSE;
            sTimer = 0;
            UnlockPlayerFieldControls();
            ScriptContext_Init();
            if (++sWarps == AP_BATTLES)
                ApExit(0);
        }
        else if (sFrame % 7 == 0) // texts after a defeat
        {
            gMain.newKeys |= A_BUTTON;
        }
        break;
#endif
#if TOURMALINE_AUTOPILOT == 23
    case AP_ITEMS:
        ApItemsFrame();
        break;
#endif
#if TOURMALINE_AUTOPILOT == 22
    case AP_SHOW:
        ApShowFrame();
        break;
#endif
#if TOURMALINE_AUTOPILOT == 21
    case AP_PLACES:
        ApPlacesFrame();
        break;
#endif
    case AP_WARP:
        // warps back and forth between CORALIA ISLE and MOSSGROVE, measuring each map change
        if (sTimer == 0)
        {
            if (sWarps & 1)
                SetWarpDestination(MAP_GROUP(MAP_CORALIA_ISLE), MAP_NUM(MAP_CORALIA_ISLE), WARP_ID_NONE, 18, 14);
            else
                SetWarpDestination(MAP_GROUP(MAP_MOSSGROVE), MAP_NUM(MAP_MOSSGROVE), WARP_ID_NONE, 24, 18);
            DoWarp();
            sMark = sFrame;
            sTimer = 1;
        }
        else if (gMain.callback2 == CB2_Overworld && !ArePlayerFieldControlsLocked() && sFrame > sMark + 2)
        {
            v[0] = sWarps;
            v[1] = sFrame - sMark;
            ApLog("warp", 2, v);
            sWarps++;
            sTimer = 0;
            if (sWarps == 4)
                ApExit(0);
        }
        break;
    }
    if (sFrame > 60 * 60 * (TOURMALINE_AUTOPILOT == 11 ? 200 : TOURMALINE_AUTOPILOT >= 17 && TOURMALINE_AUTOPILOT <= 27 ? 900 : 8))
    {
        LogBattleState();
        ApExit(99);
    }
}

// overworld.c, CB2_NewGame: a party and a start in Littleroot Town instead of the truck
void Autopilot_NewGame(void)
{
    if (TOURMALINE_AUTOPILOT == 24) // the real beginning
        return;
    gSaveBlock2Ptr->optionsLanguage = 0;
    FlagSet(FLAG_BADGE08_GET);
    StringCopy(gSaveBlock2Ptr->playerName, COMPOUND_STRING("Test"));
#if TOURMALINE_AUTOPILOT == 1 || TOURMALINE_AUTOPILOT == 2 || TOURMALINE_AUTOPILOT == 5
    ScriptGiveMon(SPECIES_MEWTWO, 60, ITEM_NONE);
#elif TOURMALINE_AUTOPILOT == 4 || TOURMALINE_AUTOPILOT == 6 || TOURMALINE_AUTOPILOT == 7 || TOURMALINE_AUTOPILOT == 9
    ScriptGiveMon(SPECIES_FERNAWN, 5, ITEM_NONE);
#if TOURMALINE_AUTOPILOT == 7
    ScriptGiveMon(SPECIES_WURMPLE, 5, ITEM_NONE);
#endif
#if TOURMALINE_AUTOPILOT == 6
    gSaveBlock2Ptr->optionsBattleSceneOff = TRUE; // battle animations off
    gSaveBlock2Ptr->optionsTextSpeed = OPTIONS_TEXT_SPEED_FAST;
#endif
#endif
#if TOURMALINE_AUTOPILOT == 21
    {
        u32 i, val = 999;

#ifndef AP_BADGES
#define AP_BADGES NUM_BADGES
        FlagSet(FLAG_TOURMALINE_ALL_RAIDS);
#endif
#ifndef AP_HOUR
#define AP_HOUR 21
#endif
        for (i = 0; i < NUM_BADGES; i++)
            FlagClear(gBadgeFlags[i]);
        for (i = 0; i < AP_BADGES; i++)
            FlagSet(gBadgeFlags[i]);
        FlagSet(FLAG_SYS_POKEMON_GET);
        VarSet(VAR_CORALIA_ROUTES, 2);
        VarSet(VAR_CORALIA_TRIAL, 4);
        RtcInitLocalTimeOffset(AP_HOUR, 0);
        ScriptGiveMon(SPECIES_KROOKODILE, 60, ITEM_NONE);
        SetMonData(&gPlayerParty[0], MON_DATA_MAX_HP, &val);
        SetMonData(&gPlayerParty[0], MON_DATA_HP, &val);
        SetMonData(&gPlayerParty[0], MON_DATA_SPATK, &val);
        SetMonData(&gPlayerParty[0], MON_DATA_SPEED, &val);
#ifndef AP_MOVE
#define AP_MOVE MOVE_DARK_PULSE
#endif
        val = AP_MOVE;
        SetMonData(&gPlayerParty[0], MON_DATA_MOVE1, &val);
        val = 40;
        SetMonData(&gPlayerParty[0], MON_DATA_PP1, &val);
    }
#endif
#if (TOURMALINE_AUTOPILOT >= 17 && TOURMALINE_AUTOPILOT <= 20) || TOURMALINE_AUTOPILOT >= 22
    ScriptGiveMon(SPECIES_KROOKODILE, 36, ITEM_NONE);
    ScriptGiveMon(SPECIES_STARAPTOR, 34, ITEM_NONE);
    ScriptGiveMon(SPECIES_HOUNDOOM, 34, ITEM_NONE);
    ScriptGiveMon(SPECIES_MANECTRIC, 33, ITEM_NONE);
    AddBagItem(ITEM_MEGA_RING, 1);
    AddBagItem(ITEM_TERA_ORB, 1);
    AddBagItem(ITEM_DYNAMAX_BAND, 1);
    AddBagItem(ITEM_HYPER_POTION, 99);
    AddBagItem(ITEM_REVIVE, 99);
    AddBagItem(ITEM_FULL_HEAL, 99);
    AddBagItem(ITEM_X_ATTACK, 99);
    AddBagItem(ITEM_POKE_BALL, 99);
#endif
    SetWarpDestination(MAP_GROUP(MAP_CORALIA_ISLE), MAP_NUM(MAP_CORALIA_ISLE), WARP_ID_NONE, 18, 14);
    WarpIntoMap();
}
#endif // TOURMALINE_AUTOPILOT

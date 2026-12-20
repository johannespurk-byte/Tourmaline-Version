#!/usr/bin/env python3
"""Make the Tourmaline intro longer (src/tourmaline_intro.c), to match the 56-bar intro theme.

Run once from the repository root: python3 dev_scripts/tourmaline/patch_intro_long.py
- every scene of the old 46-bar intro moves to its bar in the new theme
- new scenes: the golden age (bars 9-12), Eternatus' wrath on the land (23-24),
  the heroes leaving at dawn (47-50)
- new story texts in English and German
"""
import re
import sys

PATH = 'src/tourmaline_intro.c'
s = open(PATH, encoding='utf-8').read()
if 'T_WRATH' in s:
    sys.exit('tourmaline_intro.c is already patched')


def rep(old, new, count=1):
    global s
    n = s.count(old)
    if n != count:
        sys.exit(f'expected {count} match(es), found {n}: {old[:70]!r}')
    s = s.replace(old, new)


def new_bar(b):
    if b <= 8:
        return b
    if b <= 18:
        return b + 4
    if b <= 40:
        return b + 6
    return b + 10


# ------------------------------------------------------------------ move every scene to its new bar
s = re.sub(r'\bBAR\((\d+)\)', lambda m: 'BAR(%d)' % new_bar(int(m.group(1))), s)
s = re.sub(r'\bBEAT\((\d+),', lambda m: 'BEAT(%d,' % new_bar(int(m.group(1))), s)

rep('''    Everything is timed to the intro theme (MUS_INTRO, 120 BPM: one bar = 120 frames, one beat = 30 frames);
    the bar numbers below are the same as in dev_scripts/tourmaline/make_music.py.
      bars 1-4    night sky, a star falls
      bars 5-8    it becomes the TOURMALINE (crystal theme)
      bars 9-18   a shadow wakes: the sky turns red, Eternatus rises, the Darkest Day
      bars 19-20  Zacian and Zamazenta arrive
      bars 21-29  the battle
      bars 30-34  the heroes falter, the crystal answers, they take their Crowned forms
      bars 35-36  the final strike
      bars 37-46  epilogue: Eternatus sleeps, the crystal breaks, ages pass, the shadow stirs''',
    '''    Everything is timed to the intro theme (MUS_INTRO, 120 BPM: one bar = 120 frames, one beat = 30 frames);
    the bar numbers below are the same as in dev_scripts/tourmaline/make_music.py.
      bars 1-4    night sky, a star falls
      bars 5-8    it becomes the TOURMALINE (crystal theme)
      bars 9-12   the golden age: the sky glows, motes of light rise from the land
      bars 13-22  a shadow wakes: the sky turns red, Eternatus rises, the Darkest Day
      bars 23-24  Eternatus' wrath rains down on the land
      bars 25-26  Zacian and Zamazenta arrive
      bars 27-35  the battle
      bars 36-40  the heroes falter, the crystal answers, they take their Crowned forms
      bars 41-42  the final strike
      bars 43-46  epilogue: Eternatus sleeps, the crystal breaks
      bars 47-50  the heroes leave at dawn
      bars 51-56  ages pass, the shadow stirs''')

rep('''#define T_GEM_APPEARS   BAR(5)
''', '''#define T_GEM_APPEARS   BAR(5)
#define T_GOLDEN        BAR(9)
#define T_GOLDEN_END    BAR(13)
''')
rep('''#define T_ZACIAN        BAR(25)
''', '''#define T_WRATH         BAR(23)
#define T_WRATH_END     BAR(25)
#define T_ZACIAN        BAR(25)
''')
rep('''#define T_NIGHT         BAR(51)
''', '''#define T_LEAVE         BAR(47)
#define T_LEAVE_WALK    BAR(49)
#define T_LEAVE_END     BAR(51)
#define T_NIGHT         BAR(51)
''')

# ------------------------------------------------------------------ story text
a = s.index('static const struct StoryText sStory[] =')
b = s.index('};\n', a) + 3
STORY = [
    ('BEAT(2, 1)', 'BEAT(4, 3)', 'WIN_BOTTOM', "Long ago, on a silent night,", "a star fell from the heavens.",
     "Vor langer Zeit, in stiller Nacht,", "fiel ein Stern vom Himmel."),
    ('BEAT(5, 1)', 'BEAT(7, 0)', 'WIN_BOTTOM', "It came to rest as a crystal", "that shone in two colors…",
     "Er wurde zu einem Kristall,", "der in zwei Farben strahlte…"),
    ('BEAT(7, 1)', 'BEAT(9, 0)', 'WIN_BOTTOM', "…the TOURMALINE,", "the beating heart of our land.",
     "…dem TURMALIN,", "dem schlagenden Herzen des Landes."),
    ('BEAT(9, 1)', 'BEAT(11, 0)', 'WIN_TOP', "Its light gave life to the land.", "Forests grew and rivers sang.",
     "Sein Licht schenkte dem Land Leben.", "Wälder wuchsen, Flüsse sangen."),
    ('BEAT(11, 1)', 'BEAT(13, 0)', 'WIN_TOP', "People and POKéMON lived", "side by side in peace.",
     "Menschen und POKéMON lebten", "Seite an Seite in Frieden."),
    ('BEAT(13, 1)', 'BEAT(15, 0)', 'WIN_BOTTOM', "But deep beneath the earth,", "a shadow had awoken.",
     "Doch tief unter der Erde", "war ein Schatten erwacht."),
    ('BEAT(16, 2)', 'BEAT(18, 1)', 'WIN_TOP', "ETERNATUS, born of darkness,", "hungered for the crystal's light.",
     "ENDYNALOS, Kind der Finsternis,", "gierte nach dem Licht des Kristalls."),
    ('BEAT(20, 0)', 'BEAT(21, 3)', 'WIN_TOP', "The sky burned red.", "The Darkest Day had begun.",
     "Der Himmel brannte rot.", "Der Dunkelste Tag begann."),
    ('BEAT(22, 1)', 'BEAT(24, 0)', 'WIN_TOP', "Its wrath fell upon the land,", "and all hope seemed lost…",
     "Sein Zorn traf das ganze Land,", "und alle Hoffnung schien verloren…"),
    ('BEAT(24, 1)', 'BEAT(25, 0)', 'WIN_TOP', "Then two heroes rose", "against the darkness!",
     "Da erhoben sich zwei Helden", "gegen die Finsternis!"),
    ('BEAT(25, 1)', 'BEAT(26, 0)', 'WIN_TOP', "ZACIAN,", "the hero of the sword…",
     "ZACIAN,", "der Held des Schwertes…"),
    ('BEAT(26, 1)', 'BEAT(27, 0)', 'WIN_TOP', "…and ZAMAZENTA,", "the hero of the shield!",
     "…und ZAMAZENTA,", "der Held des Schildes!"),
    ('BEAT(30, 2)', 'BEAT(32, 1)', 'WIN_TOP', "Sword and shield struck as one,", "but the darkness would not yield.",
     "Schwert und Schild schlugen zu,", "doch die Finsternis wich nicht."),
    ('BEAT(36, 0)', 'BEAT(37, 1)', 'WIN_TOP', "ETERNATUS struck back.", "The heroes began to falter…",
     "ENDYNALOS schlug zurück.", "Die Helden begannen zu wanken…"),
    ('BEAT(37, 2)', 'BEAT(39, 1)', 'WIN_TOP', "…until the TOURMALINE", "answered their courage!",
     "…bis der TURMALIN", "ihrem Mut antwortete!"),
    ('BEAT(43, 2)', 'BEAT(45, 1)', 'WIN_TOP', "ETERNATUS fell into", "a deep, deep sleep.",
     "ENDYNALOS fiel in einen", "tiefen, tiefen Schlaf."),
    ('BEAT(45, 2)', 'BEAT(47, 0)', 'WIN_TOP', "But the TOURMALINE broke in two,", "and its halves were lost.",
     "Doch der TURMALIN zerbrach,", "seine Hälften gingen verloren."),
    ('BEAT(47, 1)', 'BEAT(49, 0)', 'WIN_TOP', "The heroes left without a word", "to watch over the land from afar.",
     "Die Helden zogen still davon,", "um von fern über das Land zu wachen."),
    ('BEAT(49, 1)', 'BEAT(51, 0)', 'WIN_TOP', "Where the halves had fallen,", "people built a new home.",
     "Wo die Hälften gefallen waren,", "bauten Menschen eine neue Heimat."),
    ('BEAT(51, 1)', 'BEAT(53, 0)', 'WIN_TOP', "Ages have passed since then.", "Now the shadow stirs again…",
     "Seither sind Zeitalter vergangen.", "Nun regt sich der Schatten erneut…"),
    ('BEAT(53, 2)', 'BEAT(55, 2)', 'WIN_BOTTOM', "…and a new legend is waiting", "for its hero: you.",
     "…und eine neue Legende", "wartet auf ihren Helden: dich."),
]
lines = ['static const struct StoryText sStory[] =\n{\n']
for start, end, win, e1, e2, d1, d2 in STORY:
    lines.append(f'    {{{start}, {end}, {win}, COMPOUND_STRING("{e1}"), COMPOUND_STRING("{e2}"),\n'
                 f'     COMPOUND_STRING("{d1}"), COMPOUND_STRING("{d2}")}},\n')
lines.append('};\n')
s = s[:a] + ''.join(lines) + s[b:]

# ------------------------------------------------------------------ the halves are gone before the heroes leave
rep('''    {BAR(44), 100, 76},
    {BAR(51), -24, 150},''', '''    {BAR(44), 100, 76},
    {T_LEAVE, -24, 150},''')
rep('''    {BAR(44), 140, 76},
    {BAR(51), 264, 150},''', '''    {BAR(44), 140, 76},
    {T_LEAVE, 264, 150},''')

# ------------------------------------------------------------------ the heroes leave at dawn
rep('''// the two halves of the broken crystal drift apart in the epilogue''',
    '''// at dawn the heroes look out over the land, then turn and walk away
static const struct Key sZacianLeaveKeys[] =
{
    {T_LEAVE, ZACIAN_X + 24, HERO_Y},
    {T_LEAVE_WALK, ZACIAN_X + 24, HERO_Y},
    {T_LEAVE_END, -64, HERO_Y + 6},
    KEY_END,
};

static const struct Key sZamazentaLeaveKeys[] =
{
    {T_LEAVE, ZAMAZENTA_X - 24, HERO_Y},
    {T_LEAVE_WALK, ZAMAZENTA_X - 24, HERO_Y},
    {T_LEAVE_END, 304, HERO_Y + 6},
    KEY_END,
};

// the two halves of the broken crystal drift apart in the epilogue''')

rep('''static void UpdateHeroes(u32 t)
{
    bool32 crowned = (t >= T_SHATTER);
    bool32 shown = (t >= T_ZACIAN && t < T_DAWN);
    s16 x, y;
    u32 i;

    for (i = 0; i < HERO_COUNT; i++)
    {
        struct Sprite *sprite = &gSprites[sIntro.heroSprite[i]];
        bool32 isCrowned = (i >= HERO_ZACIAN_CROWNED);
        GetKeyPos((i == HERO_ZACIAN || i == HERO_ZACIAN_CROWNED) ? sZacianKeys : sZamazentaKeys, t, &x, &y);
        sprite->x = x;
        sprite->y = y;
        sprite->invisible = !shown || (isCrowned != crowned);
    }
}''', '''static void UpdateHeroes(u32 t)
{
    bool32 leaving = (t >= T_LEAVE);
    bool32 crowned = (t >= T_SHATTER && !leaving);
    bool32 shown = (t >= T_ZACIAN && t < T_DAWN) || (leaving && t < T_LEAVE_END);
    s16 x, y;
    u32 i;

    for (i = 0; i < HERO_COUNT; i++)
    {
        struct Sprite *sprite = &gSprites[sIntro.heroSprite[i]];
        bool32 isCrowned = (i >= HERO_ZACIAN_CROWNED);
        bool32 isZacian = (i == HERO_ZACIAN || i == HERO_ZACIAN_CROWNED);
        if (leaving)
            GetKeyPos(isZacian ? sZacianLeaveKeys : sZamazentaLeaveKeys, t, &x, &y);
        else
            GetKeyPos(isZacian ? sZacianKeys : sZamazentaKeys, t, &x, &y);
        sprite->x = x;
        sprite->y = y;
        sprite->invisible = !shown || (isCrowned != crowned);
        // they face each other in battle and turn away from each other when they leave
        sprite->hFlip = isZacian != (leaving && t >= T_LEAVE_WALK);
        // a gentle bob while they walk
        if (leaving && t >= T_LEAVE_WALK)
            sprite->y2 = -(s16)((t / 8) % 2);
        else
            sprite->y2 = 0;
    }
}''')

# ------------------------------------------------------------------ the golden age: a warm sky
rep('''static u16 SkyColor(u32 timer, u32 i)
{
    if (timer >= T_DAWN)
        return LerpColor(sSkyDawn_Pal[i], sSkyNight_Pal[i], Progress(timer, T_NIGHT, T_NIGHT_END));
    return LerpColor(sSkyNight_Pal[i], sSkyRed_Pal[i], Progress(timer, T_SKY_RED, T_SKY_RED_END));
}''', '''static u16 SkyColor(u32 timer, u32 i)
{
    if (timer >= T_DAWN)
        return LerpColor(sSkyDawn_Pal[i], sSkyNight_Pal[i], Progress(timer, T_NIGHT, T_NIGHT_END));
    if (timer < T_SKY_RED)
    {
        // the golden age: the night sky warms up to dawn and darkens again when the shadow wakes
        s32 warm = min(Progress(timer, T_GOLDEN, T_GOLDEN + 90), 256 - Progress(timer, T_GOLDEN_END - 60, T_GOLDEN_END));
        return LerpColor(sSkyNight_Pal[i], sSkyDawn_Pal[i], warm);
    }
    return LerpColor(sSkyNight_Pal[i], sSkyRed_Pal[i], Progress(timer, T_SKY_RED, T_SKY_RED_END));
}''')

# Eternatus glows while its wrath rains down
rep('''    return (t >= BEAT(27, 0) && t < BEAT(28, 2))''',
    '''    return (t >= T_WRATH && t < T_WRATH_END) || (t >= BEAT(27, 0) && t < BEAT(28, 2))''')

# rising motes of light
rep('''static void SpriteCB_Sparkle(struct Sprite *sprite)
{''', '''static void CreateRisingMote(void)
{
    u8 spriteId = CreateSprite(&sSpriteTemplate_Sparkle, Random() % DISPLAY_WIDTH, 96 + (Random() % 64), 1);
    if (spriteId != MAX_SPRITES)
        gSprites[spriteId].sDriftY = -2;
}

static void SpriteCB_Sparkle(struct Sprite *sprite)
{''')

# energy balls that hit the ground
rep('''static void FireOrb(s16 targetX, s16 targetY)
{''', '''static void FireOrbAt(s16 targetX, s16 targetY, u8 duration)
{
    u8 spriteId = CreateSprite(&sSpriteTemplate_Orb, CORE_X, CORE_Y, 1);
    if (spriteId != MAX_SPRITES)
    {
        struct Sprite *sprite = &gSprites[spriteId];
        sprite->sStartX = CORE_X;
        sprite->sStartY = CORE_Y;
        sprite->sTargetX = targetX;
        sprite->sTargetY = targetY;
        sprite->sDuration = duration;
    }
}

static void FireOrb(s16 targetX, s16 targetY)
{''')

# ------------------------------------------------------------------ the new scenes
rep('''    UpdateCrystal(t);
''', '''    UpdateCrystal(t);

    // --- the golden age: motes of light rise from the land
    if (t >= T_GOLDEN && t < T_GOLDEN_END - 30 && (t % 3) == 0)
        CreateRisingMote();
''')
rep('''    // --- the heroes
''', '''    // --- Eternatus' wrath: energy rains down on the land
    if (t == T_WRATH)
        PlayCry_NormalNoDucking(SPECIES_ETERNATUS, 0, CRY_VOLUME, CRY_PRIORITY_NORMAL);
    if (t >= T_WRATH && t < T_WRATH_END - 24 && (t % 4) == 0)
        FireOrbAt(Random() % DISPLAY_WIDTH, 128 + (Random() % 28), 16 + (Random() % 10));
    if (t >= T_WRATH && t < T_WRATH_END && (t % 30) == 0)
        Flash(9, RGB(31, 6, 10), 16);
    if (t >= T_WRATH && t < T_WRATH_END && (t % 7) == 0)
        CreateImpact(Random() % DISPLAY_WIDTH, 132 + (Random() % 24));

    // --- the heroes
''')
rep('''    UpdateHalves(t);
''', '''    UpdateHalves(t);
    if (t == T_LEAVE)
    {
        u32 i;
        for (i = 0; i < 16; i++)
            CreateSparkle(ZACIAN_X + 24 - 24 + (Random() % 49), HERO_Y - 24 + (Random() % 49));
        for (i = 0; i < 16; i++)
            CreateSparkle(ZAMAZENTA_X - 24 - 24 + (Random() % 49), HERO_Y - 24 + (Random() % 49));
    }
''')

open(PATH, 'w', encoding='utf-8').write(s)
print('tourmaline_intro.c patched')

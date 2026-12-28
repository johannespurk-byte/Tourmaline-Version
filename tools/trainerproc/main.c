/* trainerprpc
 * Parses teams in the competitive format (as used by Showdown) and
 * converts them into the internal team format. */

/* To add a new member to 'TrainerMon':
 * 1. Add the same member to 'Pokemon'.
 * 2. Parse that member in 'parse_trainer', probably in the 'parse_attribute' loop.
 * 3. Format that member in 'fprint_trainers'. */
#include <assert.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define MAX_TRAINER_AI_FLAGS 64
#define MAX_TRAINER_ITEMS 4
#define PARTY_SIZE 255
#define MAX_MON_MOVES 4
#define MAX_MON_TAGS 32
#define STARTING_STATUS_COUNT 64
#define MAX_TRAINER_TEXTS 16
#define MAX_EVENT_EFFECTS 8
#define MAX_MON_PHASES 4
#define MAX_RANDOM_CHOICES 8
#define MAX_TRAINER_REWARDS 6

struct String
{
    const unsigned char *string;
    int string_n;
};

struct Stats
{
    int hp, attack, defense, special_attack, special_defense, speed;
};

enum Gender
{
    GENDER_ANY,
    GENDER_MALE,
    GENDER_FEMALE,
};

enum BattleType
{
    BATTLE_TYPE_SINGLE,
    BATTLE_TYPE_DOUBLE,
};

enum MultiParty
{
    MULTI_PARTY_FULL,
    MULTI_PARTY_HALF,
};

// TODO: Support Hidden Power.
// Tourmaline: what happens at the start, when a Pokemon enters the battle or in a phase
struct Event
{
    struct String effects[MAX_EVENT_EFFECTS];
    int effect_values[MAX_EVENT_EFFECTS];
    int effects_n;
    int effects_line;

    struct String text;
    int text_line;

    // only phases
    int hp;
    int hp_line;

    int boosts[7];
    int boosts_line;

    struct String ability;
    int ability_line;

    struct String music;
    int music_line;

    struct String moves[MAX_MON_MOVES];
    int moves_n;
    int moves_line;
};

struct Pokemon
{
    struct String nickname;
    struct String species;
    enum Gender gender;
    struct String item;
    int header_line;

    struct Stats evs;
    int evs_line;

    struct Stats ivs;
    int ivs_line;

    struct String ability;
    int ability_line;

    int level;
    int level_line;

    struct String ball;
    int ball_line;

    int friendship;
    int friendship_line;

    struct String nature;
    int nature_line;

    bool shiny;
    int shiny_line;

    int dynamax_level;
    int dynamax_level_line;

    bool gigantamax_factor;
    bool gigantamax_factor_line;

    struct String tera_type;
    int tera_type_line;

    struct String moves[MAX_MON_MOVES];
    int moves_n;
    int move1_line;

    struct String tags[MAX_MON_TAGS];
    int tags_n;
    int tags_line;

    // Tourmaline
    struct String pre_status;
    int pre_status_line;

    int pre_hp;
    int pre_hp_line;

    int stat_boosts[7]; // Atk, Def, Spe, SpA, SpD, Acc, Eva
    int stat_boosts_line;

    bool boost_once;
    int boost_once_line;

    struct String boost_text;
    int boost_text_line;

    struct String types[2];
    int types_n;
    int types_line;

    int max_hp;
    int max_hp_line;

    struct Event entry;

    bool entry_once;
    int entry_once_line;

    bool last_stand;
    int last_stand_line;

    struct String last_stand_text;
    int last_stand_text_line;

    struct Event phases[MAX_MON_PHASES];
    int phases_n;

    struct Event every;
    int every_turns;
    int every_turns_line;

    struct Event legacy;

    int damage_cap;
    int damage_cap_line;

    struct String immune[2];
    int immune_n;
    int immune_line;

    struct String random_items[MAX_RANDOM_CHOICES];
    int random_items_n;
    int random_items_line;

    struct String more_moves[MAX_RANDOM_CHOICES];
    int more_moves_n;
    int more_moves_line;

    bool evolve;
    int evolve_line;
};

// Tourmaline: "Text ...:" of a trainer
struct TrainerText
{
    const char *slide;
    struct String text;
    int line;
};

struct Trainer
{
    struct String id;
    int id_line;

    struct String ai_flags[MAX_TRAINER_AI_FLAGS];
    int ai_flags_n;
    int ai_flags_line;

    struct String items[MAX_TRAINER_ITEMS];
    int items_n;
    int items_line;

    struct String class;
    int class_line;

    struct String encounter_music;
    int encounter_music_line;

    struct String gender;
    int gender_line;

    struct String pic;
    int pic_line;

    struct String name;
    int name_line;

    enum BattleType battle_type;
    int battle_type_line;

    struct Pokemon pokemon[PARTY_SIZE];
    int pokemon_n;

    struct String mugshot;
    int mugshot_line;

    struct String battle_music;
    int battle_music_line;

    bool bag_use;
    int bag_use_line;

    struct String starting_status[STARTING_STATUS_COUNT];
    int starting_status_n;
    int starting_status_line;

    struct String difficulty;
    int difficulty_line;

    int party_size;
    int party_size_line;

    struct String pool_rules;
    int pool_rules_line;

    struct String pool_pick_functions;
    int pool_pick_functions_line;

    struct String pool_prune;
    int pool_prune_line;

    struct String copy_pool;
    int copy_pool_line;

    struct String macro;
    int macro_line;

    enum MultiParty multi_team;
    int multi_team_line;

    // Tourmaline
    struct String environment;
    int environment_line;

    int money;
    int money_line;

    bool level_scaling;
    int level_scaling_line;

    struct TrainerText texts[MAX_TRAINER_TEXTS];
    int texts_n;

    struct Event start;

    struct String rewards[MAX_TRAINER_REWARDS];
    int reward_counts[MAX_TRAINER_REWARDS];
    int rewards_n;
    int rewards_line;

    int exp;
    int exp_line;

    int match_level;
    int match_level_line;

    bool heal_before;
    int heal_before_line;

    bool heal_after;
    int heal_after_line;

    struct Event every;
    int every_turns;
    int every_turns_line;

    struct Event final;

    struct String victory_music;
    int victory_music_line;

    struct String win_flag;
    int win_flag_line;

    struct String lead;
    int lead_line;

    int badge_level;
    int badge_level_line;

    int team_boosts[7];
    int team_boosts_line;
};

static bool is_empty_string(struct String s)
{
    return s.string_n == 0;
}

static bool is_literal_string(struct String s1, const char *s2)
{
    for (int i = 0;; i++)
    {
        if (i == s1.string_n && s2[i] == '\0')
            return true;
        else if (i == s1.string_n || s2[i] == '\0')
            return false;
        else if (s1.string[i] != s2[i])
            return false;
    }
}

static bool __attribute__((unused)) starts_with(struct String s, const char *prefix)
{
    int n = strlen(prefix);
    return strncmp((const char *)s.string, prefix, n) == 0;
}

static bool ends_with(struct String s, const char *suffix)
{
    int n = strlen(suffix);
    if (n > s.string_n)
    {
        return false;
    }
    else
    {
        for (int i = 0; i < n; i++)
        {
            if (s.string[s.string_n - i - 1] != suffix[n - i - 1])
                return false;
        }
        return true;
    }
}

static struct String literal_string(const char *s)
{
    return (struct String) {
        .string = (const unsigned char *)s,
        .string_n = strlen(s),
    };
}

struct Source
{
    const char *path;
    const unsigned char *buffer;
    int buffer_n;
};

struct SourceLocation
{
    int line;
    int column;
};

struct Token
{
    const struct Source *source;
    struct SourceLocation location;
    int begin;
    int end;
};

static bool is_empty_token(const struct Token *t)
{
    return t->begin == t->end;
}

// TODO: Make case-insensitive?
static bool is_literal_token(const struct Token *t, const char *s)
{
    int i = t->begin;
    for (;;)
    {
        if (*s == '\0' && i == t->end)
            return true;
        else if (*s == '\0' || i == t->end)
            return false;
        else if (*s != t->source->buffer[i])
            return false;
        i++;
        s++;
    }
}

struct Parser
{
    struct Source *source;
    struct SourceLocation location;
    int offset;
    struct SourceLocation error_location;
    const char *error;
    bool fatal_error;
};

struct Parsed
{
    const struct Source *source;

    struct Trainer *trainers;
    int trainers_n;

    struct Stats default_ivs;
    int default_ivs_line;
    bool default_ivs_off;

    int default_level;
    int default_level_line;
    bool default_level_off;
};

static bool set_parse_error(struct Parser *p, struct SourceLocation location, const char *error)
{
    p->error = error;
    p->error_location = location;
    return false;
}

__attribute__((warn_unused_result))
static bool peek_char(struct Parser *p, unsigned char *c)
{
    assert(p && c);
    if (p->offset == p->source->buffer_n)
        return false;
    *c = p->source->buffer[p->offset];
    return true;
}

__attribute__((warn_unused_result))
static bool pop_char(struct Parser *p, unsigned char *c)
{
    assert(p && c);
    if (p->offset == p->source->buffer_n)
        return false;
    *c = p->source->buffer[p->offset++];
    if (*c == '\n')
    {
        p->location.line++;
        p->location.column = 1;
    }
    else
    {
        p->location.column++;
    }
    return true;
}

static void skip_whitespace(struct Parser *p)
{
    assert(p);
    unsigned char c;
    for (;;)
    {
        if (!peek_char(p, &c))
            break;
        if (c != ' ' && c != '\t')
            break;
        if (!pop_char(p, &c))
            assert(false);
    }
}

static void skip_line(struct Parser *p)
{
    assert(p);
    unsigned char c;
    for (;;)
    {
        if (!pop_char(p, &c))
            break;
        if (c == '\n')
            break;
    }
}

__attribute__((warn_unused_result))
static bool match_eof(struct Parser *p)
{
    return p->offset == p->source->buffer_n;
}

__attribute__((warn_unused_result))
static bool match_exact(struct Parser *p, const char *s)
{
    assert(p && s);
    struct Parser p_ = *p;
    unsigned char c;

    for (; *s != '\0'; s++)
    {
        if (!pop_char(&p_, &c))
            return false;
        if (*s != c)
            return false;
    }

    *p = p_;
    return true;
}

static void match_until_eol(struct Parser *p, struct Token *t)
{
    assert(p && t);
    unsigned char c;

    skip_whitespace(p);

    t->source = p->source;
    t->location = p->location;
    t->begin = p->offset;
    t->end = p->offset;

    for (;;)
    {
        if (!peek_char(p, &c))
            break;
        if (c == '\n')
            break;
        if (!pop_char(p, &c))
            assert(false);
        if (c != ' ' && c != '\t')
            t->end = p->offset;
    }
}

__attribute__((warn_unused_result))
static bool match_eol(struct Parser *p)
{
    struct Parser p_ = *p;
    unsigned char c;

    skip_whitespace(&p_);
    for (;;)
    {
        if (!pop_char(&p_, &c))
            return false;

        if (c == '\n')
            break;
        else
            return false;
    }

    *p = p_;
    return true;
}

__attribute__((warn_unused_result))
static bool match_int(struct Parser *p, int *i)
{
    assert(p && i);
    struct Parser p_ = *p;
    unsigned char c;

    *i = 0;
    for (;;)
    {
        if (!peek_char(&p_, &c))
            break;
        if (!('0' <= c && c <= '9'))
            break;
        *i = *i * 10 + (c - '0');
        if (!pop_char(&p_, &c))
            assert(false);
    }

    if (p->offset == p_.offset)
        return false;

    *p = p_;
    return true;
}

__attribute__((warn_unused_result))
static bool match_empty_line(struct Parser *p)
{
    struct Parser p_ = *p;
    if (match_exact(&p_, "# ")) {
        int line;
        if (match_int(&p_, &line)) {
            struct Token t;
            match_until_eol(&p_, &t);
            p_.location.line = line - 1;
            *p = p_;
        }
    }

    return match_eol(p);
}

__attribute__((warn_unused_result))
static bool match_identifier(struct Parser *p, struct Token *t)
{
    assert(p && t);
    struct Parser p_ = *p;
    unsigned char c;

    t->source = p->source;
    t->location = p->location;
    t->begin = p->offset;

    for (;;)
    {
        if (!peek_char(&p_, &c))
            break;

        if (('A' <= c && c <= 'Z') || ('a' <= c && c <= 'z') || ('0' <= c && c <= '9') || c == '_'|| c == '\'')
            ;
        else
            break;

        if (!pop_char(&p_, &c))
            assert(false);
    }

    t->end = p_.offset;
    if (t->begin == t->end)
        return false;

    *p = p_;
    return true;
}

__attribute__((warn_unused_result))
static bool match_human_identifier(struct Parser *p, struct Token *t)
{
    assert(p && t);
    struct Parser p_ = *p, q = *p;
    unsigned char c;

    t->source = p->source;
    t->location = p->location;
    t->begin = p->offset;
    t->end = p->offset;

    for (;;)
    {
        if (!peek_char(&p_, &c))
            break;

        if (('A' <= c && c <= 'Z') || ('a' <= c && c <= 'z') || c == '_' || c == '-' || c == ' ' || c == '\'')
            ;
        else if (p_.offset > t->begin && ('0' <= c && c <= '9'))
            ;
        else
            break;

        if (!pop_char(&p_, &c))
            assert(false);

        if (c != ' ')
            q = p_;
    }

    t->end = q.offset;
    if (t->begin == t->end)
        return false;

    *p = q;
    return true;
}

// Like 'match_human_identifier' but parses ':', for 'Type: Null', among
// other exceptions.
__attribute__((warn_unused_result))
static bool match_species_identifier(struct Parser *p, struct Token *t)
{
    assert(p && t);
    struct Parser p_ = *p, q = *p;
    unsigned char c;

    t->source = p->source;
    t->location = p->location;
    t->begin = p->offset;
    t->end = p->offset;

    for (;;)
    {
        if (!peek_char(&p_, &c))
            break;

        if (('A' <= c && c <= 'Z') || ('a' <= c && c <= 'z') || ('0' <= c && c <= '9') || c == '_' || c == '-' || c == ' ' || c == ':' || c == '.' || c == '\'' || c >= 0x80)
            ;
        else
            break;

        if (!pop_char(&p_, &c))
            assert(false);

        if (c != ' ')
            q = p_;
    }

    t->end = q.offset;
    if (t->begin == t->end)
        return false;

    *p = q;
    return true;
}

// Like 'match_human_identifier' but parses '10,000,000 Volt Thunderbolt'
// among other exceptions.
__attribute__((warn_unused_result))
static bool match_move_identifier(struct Parser *p, struct Token *t)
{
    assert(p && t);
    struct Parser p_ = *p, q = *p;
    unsigned char c;

    t->source = p->source;
    t->location = p->location;
    t->begin = p->offset;
    t->end = p->offset;

    for (;;)
    {
        if (!peek_char(&p_, &c))
            break;

        if (('A' <= c && c <= 'Z') || ('a' <= c && c <= 'z') || ('0' <= c && c <= '9') || c == '_' || c == '-' || c == ' ' || c == ',' || c == '\'')
            ;
        else
            break;

        if (!pop_char(&p_, &c))
            assert(false);

        if (c != ' ')
            q = p_;
    }

    t->end = q.offset;
    if (t->begin == t->end)
        return false;

    *p = q;
    return true;
}

static bool show_parse_error(struct Parser *p)
{
    // Print error message.
    int n = fprintf(stderr, "%s:%d: ", p->source->path, p->error_location.line);
    fprintf(stderr, "error: %s\n", p->error);

    struct Parser p_ = {
        .source = p->source,
        .location = { .line = 1, .column = 1 },
        .offset = 0,
    };

    for (;;) {
        if (p->error_location.line == p_.location.line)
            break;
        if (!match_empty_line(&p_))
            skip_line(&p_);
        if (match_eof(&p_))
            assert(false);
    }

    int begin = p_.offset;
    int end;
    for (end = begin; end < p->source->buffer_n; end++)
    {
        if (p->source->buffer[end] == '\n')
            break;
    }

    // Print the source line.
    fprintf(stderr, "%s:%d: %.*s\n", p->source->path, p->error_location.line, end - begin, &p->source->buffer[begin]);

    // Print caret pointing at the column.
    fprintf(stderr, "%*s", n, "");
    for (int column = 1; column < p->error_location.column && begin + column < end; column++)
    {
        unsigned char c = p->source->buffer[begin + column];
        fputc(c == '\t' ? c : ' ', stderr);
    }
    fprintf(stderr, "^\n");

    p->error = NULL;
    p->fatal_error = true;

    return false;
}

static bool set_show_parse_error(struct Parser *p, struct SourceLocation location, const char *error)
{
    set_parse_error(p, location, error);
    return show_parse_error(p);
}

__attribute__((warn_unused_result))
static bool parse_section(struct Parser *p, struct Token *section)
{
    assert(p && section);
    struct Parser p_ = *p;

    if (!match_exact(&p_, "==="))
        return false;

    skip_whitespace(&p_);
    if (!match_identifier(&p_, section))
        return set_parse_error(p, p_.location, "expected identifier");

    skip_whitespace(&p_);
    if (!match_exact(&p_, "==="))
        return set_parse_error(p, p_.location, "expected '==='");

    skip_whitespace(&p_);
    if (!match_eol(&p_))
        return set_parse_error(p, p_.location, "unexpected character in section");

    *p = p_;
    return true;
}

__attribute__((warn_unused_result))
static bool parse_pokemon_header(struct Parser *p, struct Token *nickname, struct Token *species, struct Token *gender, struct Token *item)
{
    assert(p && nickname && species && gender && item);
    struct Parser p_ = *p;
    struct Token first = {}, second = {}, third = {};

    if (!match_species_identifier(&p_, &first))
        return false;

    skip_whitespace(&p_);
    if (match_exact(&p_, "("))
    {
        if (!match_species_identifier(&p_, &second))
            return set_parse_error(p, p_.location, "expected species or gender");
        if (!match_exact(&p_, ")"))
            return set_parse_error(p, p_.location, "expected ')'");

        skip_whitespace(&p_);
        if (match_exact(&p_, "("))
        {
            if (!match_human_identifier(&p_, &third))
                return set_parse_error(p, p_.location, "expected gender");
            if (!match_exact(&p_, ")"))
                return set_parse_error(p, p_.location, "expected ')'");

            *nickname = first;
            *species = second;
            *gender = third;
        }
        else
        {
            if (second.begin + 1 == second.end) // Single letter.
            {
                *nickname = (struct Token) {};
                *species = first;
                *gender = second;
            }
            else
            {
                *nickname = first;
                *species = second;
                *gender = (struct Token) {};
            }
        }
    }
    else
    {
        *nickname = (struct Token) {};
        *species = first;
        *gender = (struct Token) {};
    }

    skip_whitespace(&p_);
    if (match_exact(&p_, "@"))
    {
        skip_whitespace(&p_);
        if (!match_human_identifier(&p_, item))
            return set_parse_error(p, p_.location, "expected item");
    }
    else
    {
        *item = (struct Token) {};
    }

    skip_whitespace(&p_);
    if (!match_eol(&p_))
        return set_parse_error(p, p_.location, "unexpected character in Pokemon header");

    *p = p_;
    return true;
}

__attribute__((warn_unused_result))
static bool parse_pokemon_nature(struct Parser *p, struct Token *nature)
{
    assert(p && nature);
    struct Parser p_ = *p;

    if (!match_identifier(&p_, nature))
        return false;

    skip_whitespace(&p_);
    if (!match_exact(&p_, "Nature"))
        return false;

    skip_whitespace(&p_);
    if (!match_eol(&p_))
        return set_parse_error(p, p_.location, "unexpected character in nature");

    *p = p_;
    return true;
}

__attribute__((warn_unused_result))
static bool parse_attribute(struct Parser *p, struct Token *key, struct Token *value)
{
    assert(p && key && value);

    if (parse_pokemon_nature(p, value))
    {
        static const struct Source nature_source = { .path=NULL, .buffer=(unsigned char *)"Nature", .buffer_n=6 };
        key->source = &nature_source;
        key->location = p->location;
        key->begin = 0;
        key->end = nature_source.buffer_n;
        return true;
    }

    struct Parser p_ = *p;

    if (!match_human_identifier(&p_, key))
        return false;

    skip_whitespace(&p_);
    if (match_exact(&p_, ":"))
    {
        skip_whitespace(&p_);
        match_until_eol(&p_, value);
        if (!match_eol(&p_))
            return set_parse_error(p, p_.location, "unexpected character in attribute");
    }
    else
    {
        return set_parse_error(p, p_.location, "expected ':' or 'Nature'");
    }

    *p = p_;
    return true;
}

__attribute__((warn_unused_result))
static bool parse_pokemon_move(struct Parser *p, struct Token *move)
{
    assert(p && move);
    struct Parser p_ = *p;

    if (!match_exact(&p_, "-"))
        return false;
    skip_whitespace(&p_);
    if (!match_move_identifier(&p_, move))
        return set_parse_error(p, p_.location, "expected move");
    skip_whitespace(&p_);
    if (!match_eol(&p_))
        return set_parse_error(p, p_.location, "unexpected character in move");

    *p = p_;
    return true;
}

static struct String token_string(const struct Token *t)
{
    if (t->source)
    {
        return (struct String) {
            .string = &t->source->buffer[t->begin],
            .string_n = t->end - t->begin,
        };
    }
    else
    {
        return (struct String) {
            .string = NULL,
            .string_n = 0,
        };
    }
}

static bool token_gender(struct Parser *p, const struct Token *t, enum Gender *g)
{
    if (is_literal_token(t, "M") || is_literal_token(t, "Male"))
    {
        *g = GENDER_MALE;
        return true;
    }
    else if (is_literal_token(t, "F") || is_literal_token(t, "Female"))
    {
        *g = GENDER_FEMALE;
        return true;
    }
    else
    {
        return set_parse_error(p, t->location, "invalid gender");
    }
}

static bool token_battle_type(struct Parser *p, const struct Token *t, enum BattleType *g)
{
    if (is_literal_token(t, "Single") || is_literal_token(t, "Singles"))
    {
        *g = BATTLE_TYPE_SINGLE;
        return true;
    }
    else if (is_literal_token(t, "Double") || is_literal_token(t, "Doubles"))
    {
        *g = BATTLE_TYPE_DOUBLE;
        return true;
    }
    else
    {
        return set_parse_error(p, t->location, "invalid battle type");
    }
}

static bool token_multi_team_type(struct Parser *p, const struct Token *t, enum MultiParty *g)
{
    if (is_literal_token(t, "Full"))
    {
        *g = MULTI_PARTY_FULL;
        return true;
    }
    else if (is_literal_token(t, "Half"))
    {
        *g = MULTI_PARTY_HALF;
        return true;
    }
    else
    {
        return set_parse_error(p, t->location, "invalid multi party type");
    }
}

static bool token_stats(struct Parser *p, const struct Token *t, struct Stats *stats, bool require_all)
{
    struct Source source = {
        .path = p->source->path,
        .buffer = p->source->buffer,
        .buffer_n = t->end,
    };
    struct Parser p_ = {
        .source = &source,
        .location = t->location,
        .offset = t->begin,
    };
    bool has_hp = false, has_atk = false, has_def = false, has_spa = false, has_spd = false, has_spe = false;
    for (;;)
    {
        int value;
        skip_whitespace(&p_);
        if (!match_int(&p_, &value))
            return set_parse_error(p, p_.location, "expected integer");

        struct Token stat;
        skip_whitespace(&p_);
        struct SourceLocation stat_location = p_.location;
        if (!match_identifier(&p_, &stat))
            return set_parse_error(p, p_.location, "expected 'HP', 'Atk', 'Def', 'SpA', 'SpD', or 'Spe'");
        if (is_literal_token(&stat, "HP"))
        {
            stats->hp = value;
            has_hp = true;
        }
        else if (is_literal_token(&stat, "Atk"))
        {
            stats->attack = value;
            has_atk = true;
        }
        else if (is_literal_token(&stat, "Def"))
        {
            stats->defense = value;
            has_def = true;
        }
        else if (is_literal_token(&stat, "SpA"))
        {
            stats->special_attack = value;
            has_spa = true;
        }
        else if (is_literal_token(&stat, "SpD"))
        {
            stats->special_defense = value;
            has_spd = true;
        }
        else if (is_literal_token(&stat, "Spe"))
        {
            stats->speed = value;
            has_spe = true;
        }
        else
        {
            return set_parse_error(p, stat_location, "expected 'HP', 'Atk', 'Def', 'SpA', 'SpD', or 'Spe'");
        }

        skip_whitespace(&p_);
        if (match_eof(&p_))
            break;
        else if (!match_exact(&p_, "/"))
            return set_parse_error(p, p_.location, "expected '/' or newline");
    }
    if (require_all && !(has_hp && has_atk && has_def && has_spa && has_spd && has_spe))
        return set_parse_error(p, p_.location, "expected all of 'HP', 'Atk', 'Def', 'SpA', 'SpD', and 'Spe'");
    return true;
}

// '/'-separated strings.
static bool token_human_identifiers(struct Parser *p, const struct Token *t, struct String *ids, int *ids_n, int max_ids_n)
{
    struct Source source = {
        .path = p->source->path,
        .buffer = p->source->buffer,
        .buffer_n = t->end,
    };
    struct Parser p_ = {
        .source = &source,
        .location = t->location,
        .offset = t->begin,
    };
    int n = 0;
    for (;;)
    {
        skip_whitespace(&p_);
        if (n == max_ids_n)
            return set_parse_error(p, p_.location, "too many entries");
        struct Token id;
        if (!match_human_identifier(&p_, &id))
            return set_parse_error(p, p_.location, "expected identifier");
        ids[n++] = token_string(&id);
        skip_whitespace(&p_);
        if (match_eof(&p_))
            break;
        else if (!match_exact(&p_, "/"))
            return set_parse_error(p, p_.location, "expected '/' or newline");
    }
    *ids_n = n;
    return true;
}

// Tourmaline: '+2 Atk / +1 Spe / -1 Def'
static bool token_stat_boosts(struct Parser *p, const struct Token *t, int *boosts)
{
    static const char *const names[7] = { "Atk", "Def", "Spe", "SpA", "SpD", "Acc", "Eva" };
    struct Source source = {
        .path = p->source->path,
        .buffer = p->source->buffer,
        .buffer_n = t->end,
    };
    struct Parser p_ = {
        .source = &source,
        .location = t->location,
        .offset = t->begin,
    };
    for (;;)
    {
        int value, stat;
        bool negative = false;
        struct Token name;

        skip_whitespace(&p_);
        if (match_exact(&p_, "-"))
            negative = true;
        else if (match_exact(&p_, "+"))
            ;
        if (!match_int(&p_, &value) || value < 1 || value > 6)
            return set_parse_error(p, p_.location, "expected a number of stages from -6 to +6");
        skip_whitespace(&p_);
        struct SourceLocation stat_location = p_.location;
        if (!match_identifier(&p_, &name))
            return set_parse_error(p, stat_location, "expected 'Atk', 'Def', 'Spe', 'SpA', 'SpD', 'Acc' or 'Eva'");
        if (is_literal_token(&name, "All"))
        {
            for (stat = 0; stat < 5; stat++)
                boosts[stat] = negative ? -value : value;
        }
        else
        {
            for (stat = 0; stat < 7; stat++)
            {
                if (is_literal_token(&name, names[stat]))
                    break;
            }
            if (stat == 7)
                return set_parse_error(p, stat_location, "expected 'Atk', 'Def', 'Spe', 'SpA', 'SpD', 'Acc', 'Eva' or 'All'");
            boosts[stat] = negative ? -value : value;
        }
        skip_whitespace(&p_);
        if (match_eof(&p_))
            return true;
        if (!match_exact(&p_, "/"))
            return set_parse_error(p, p_.location, "expected '/' or newline");
    }
}

// Tourmaline: the effects of a battle, see 'enum TrainerEffect' in include/data.h
enum EffectKind { EFFECT_TURNS, EFFECT_PLAIN, EFFECT_SPIKES, EFFECT_TOXIC, EFFECT_PERCENT };

static const struct { const char *name; enum EffectKind kind; } battle_effects[] =
{
    { "Rain", EFFECT_TURNS },
    { "Sun", EFFECT_TURNS },
    { "Sandstorm", EFFECT_TURNS },
    { "Hail", EFFECT_TURNS },
    { "Snow", EFFECT_TURNS },
    { "Fog", EFFECT_TURNS },
    { "Thunderstorm", EFFECT_TURNS },
    { "Aurora", EFFECT_TURNS },
    { "Eclipse", EFFECT_TURNS },
    { "Grassy Terrain", EFFECT_TURNS },
    { "Misty Terrain", EFFECT_TURNS },
    { "Electric Terrain", EFFECT_TURNS },
    { "Psychic Terrain", EFFECT_TURNS },
    { "Toxic Terrain", EFFECT_TURNS },
    { "Magma Terrain", EFFECT_TURNS },
    { "Trick Room", EFFECT_TURNS },
    { "Wonder Room", EFFECT_TURNS },
    { "Magic Room", EFFECT_TURNS },
    { "Reflect", EFFECT_TURNS },
    { "Light Screen", EFFECT_TURNS },
    { "Aurora Veil", EFFECT_TURNS },
    { "Tailwind", EFFECT_TURNS },
    { "Safeguard", EFFECT_TURNS },
    { "Mist", EFFECT_TURNS },
    { "Stealth Rock", EFFECT_PLAIN },
    { "Spikes", EFFECT_SPIKES },
    { "Toxic Spikes", EFFECT_TOXIC },
    { "Sticky Web", EFFECT_PLAIN },
    { "Clear Hazards", EFFECT_PLAIN },
    { "Haze", EFFECT_PLAIN },
    { "Heal", EFFECT_PERCENT },
    { "Heal Team", EFFECT_PERCENT },
    { "Cure", EFFECT_PLAIN },
    { "Focus Energy", EFFECT_PLAIN },
    { "Aqua Ring", EFFECT_PLAIN },
};

// The next part of a '/'-separated list, without the spaces around it. *offset starts at t->begin.
static bool next_list_part(const struct Token *t, int *offset, struct Token *part)
{
    if (*offset > t->end)
        return false;
    *part = *t;
    part->begin = *offset;
    part->end = *offset;
    while (part->end < t->end && t->source->buffer[part->end] != '/')
        part->end++;
    *offset = part->end + 1;
    while (part->begin < part->end && t->source->buffer[part->begin] == ' ')
        part->begin++;
    while (part->end > part->begin && t->source->buffer[part->end - 1] == ' ')
        part->end--;
    part->location.column += part->begin - t->begin;
    return true;
}

// Cuts the last word off a token. false = there is only one word
static bool split_last_word(struct Token *t, struct Token *word)
{
    int i = t->end;
    while (i > t->begin && t->source->buffer[i - 1] != ' ')
        i--;
    if (i == t->begin)
        return false;
    *word = *t;
    word->begin = i;
    word->location.column += i - t->begin;
    while (i > t->begin && t->source->buffer[i - 1] == ' ')
        i--;
    t->end = i;
    return true;
}

static bool is_number_token(const struct Token *t)
{
    for (int i = t->begin; i < t->end; i++)
    {
        if (t->source->buffer[i] < '0' || t->source->buffer[i] > '9')
            return false;
    }
    return t->end > t->begin && t->end - t->begin < 6;
}

static bool token_starts_with(const struct Token *t, const char *s)
{
    int n = strlen(s);
    return t->end - t->begin >= n && !strncmp((const char *)&t->source->buffer[t->begin], s, n);
}

static bool token_int(struct Parser *p, const struct Token *t, int *i);

// 'Rain 5 / Stealth Rock / Heal 25'
static bool token_effects(struct Parser *p, const struct Token *t, struct Event *event)
{
    int offset = t->begin;
    struct Token part, word;

    while (next_list_part(t, &offset, &part))
    {
        int value = 0, i;
        const int n = sizeof(battle_effects) / sizeof(battle_effects[0]);
        struct Token name = part;

        if (split_last_word(&name, &word) && (is_number_token(&word) || is_literal_token(&word, "Always")))
        {
            if (is_literal_token(&word, "Always"))
                value = 255;
            else if (!token_int(p, &word, &value))
                return false;
            else if (value == 0)
                return set_parse_error(p, word.location, "the number must be at least 1");
        }
        else
        {
            name = part;
        }
        for (i = 0; i < n; i++)
        {
            if (is_literal_token(&name, battle_effects[i].name))
                break;
        }
        if (i == n)
            return set_parse_error(p, part.location, "unknown effect, expected 'Rain', 'Sun', 'Sandstorm', 'Hail', 'Snow', 'Fog', 'Thunderstorm', 'Aurora', 'Eclipse', 'Grassy Terrain', 'Misty Terrain', 'Electric Terrain', 'Psychic Terrain', 'Toxic Terrain', 'Magma Terrain', 'Trick Room', 'Wonder Room', 'Magic Room', 'Reflect', 'Light Screen', 'Aurora Veil', 'Tailwind', 'Safeguard', 'Mist', 'Stealth Rock', 'Spikes', 'Toxic Spikes', 'Sticky Web', 'Clear Hazards', 'Haze', 'Heal', 'Heal Team', 'Cure', 'Focus Energy' or 'Aqua Ring'");
        switch (battle_effects[i].kind)
        {
        case EFFECT_TURNS:
            if (value > 100 && value != 255)
                return set_parse_error(p, word.location, "expected 1 to 100 turns or 'Always'");
            break;
        case EFFECT_PLAIN:
            if (value != 0)
                return set_parse_error(p, word.location, "this effect takes no number");
            break;
        case EFFECT_SPIKES:
            if (value > 3)
                return set_parse_error(p, word.location, "expected 1 to 3 layers");
            break;
        case EFFECT_TOXIC:
            if (value > 2)
                return set_parse_error(p, word.location, "expected 1 or 2 layers");
            break;
        case EFFECT_PERCENT:
            if (value < 1 || value > 100)
                return set_parse_error(p, part.location, "expected a percentage, for example 'Heal 25'");
            break;
        }
        if (event->effects_n == MAX_EVENT_EFFECTS)
            return set_parse_error(p, part.location, "too many effects, at most 8");
        event->effects[event->effects_n] = token_string(&name);
        event->effect_values[event->effects_n++] = value;
    }
    return true;
}

// 'Nugget / Rare Candy x3'
static bool token_rewards(struct Parser *p, const struct Token *t, struct Trainer *trainer)
{
    int offset = t->begin;
    struct Token part, word;

    while (next_list_part(t, &offset, &part))
    {
        struct Token name = part;
        int count = 1;

        if (split_last_word(&name, &word) && t->source->buffer[word.begin] == 'x')
        {
            word.begin++;
            if (!is_number_token(&word) || !token_int(p, &word, &count) || count < 1 || count > 99)
                return set_parse_error(p, word.location, "expected 'x1' to 'x99'");
        }
        else
        {
            name = part;
        }
        if (is_empty_token(&name))
            return set_parse_error(p, part.location, "expected an item");
        if (trainer->rewards_n == MAX_TRAINER_REWARDS)
            return set_parse_error(p, part.location, "too many rewards, at most 6");
        trainer->rewards[trainer->rewards_n] = token_string(&name);
        trainer->reward_counts[trainer->rewards_n++] = count;
    }
    return true;
}

// Tourmaline: the texts a trainer can say in battle, see 'enum TrainerSlideType'
static const struct { const char *key; const char *slide; } trainer_texts[] =
{
    { "Text Start", "BEFORE_FIRST_TURN" },
    { "Text First Critical Hit", "ATTACKER_LANDS_FIRST_CRITICAL_HIT" },
    { "Text First Super Effective Hit", "ATTACKER_LANDS_FIRST_SUPER_EFFECTIVE_HIT" },
    { "Text First Knock Out", "ATTACKER_FAINTS_FIRST_MON" },
    { "Text Takes Critical Hit", "DEFENDER_TAKES_FIRST_CRITICAL_HIT" },
    { "Text Takes Super Effective Hit", "DEFENDER_TAKES_FIRST_SUPER_EFFECTIVE_HIT" },
    { "Text First Loss", "DEFENDER_LOSES_FIRST_MON" },
    { "Text Last Pokemon", "SELF_LAST_SWITCHIN" },
    { "Text Last Half HP", "SELF_LAST_HALF_HP" },
    { "Text Last Low HP", "SELF_LAST_LOW_HP" },
    { "Text Mega", "SELF_MEGA_EVOLUTION" },
    { "Text Z Move", "SELF_Z_MOVE" },
    { "Text Dynamax", "SELF_DYNAMAX" },
    { "Text Tera", "SELF_TERA" },
    { "Text Player Last Pokemon", "OPPONENT_LAST_SWITCHIN" },
    { "Text Player Last Low HP", "OPPONENT_LAST_LOW_HP" },
};

static const char *trainer_text_slide(const struct Token *key)
{
    for (int i = 0; i < (int)(sizeof(trainer_texts) / sizeof(trainer_texts[0])); i++)
    {
        if (is_literal_token(key, trainer_texts[i].key))
            return trainer_texts[i].slide;
    }
    return NULL;
}

// Tourmaline: 'English | German'
static bool token_text(struct Parser *p, const struct Token *t, struct String *text)
{
    for (int i = t->begin; i < t->end; i++)
    {
        unsigned char c = t->source->buffer[i];
        if (c == '"' || c == '$')
            return set_parse_error(p, t->location, "'\"' and '$' are not possible in a text");
    }
    *text = token_string(t);
    return true;
}

static bool token_int(struct Parser *p, const struct Token *t, int *i)
{
    char *end;
    long l = strtol((const char *)&t->source->buffer[t->begin], &end, 10);
    if ((unsigned char *)end != &t->source->buffer[t->end])
        return set_parse_error(p, t->location, "invalid integer");
    if (!(INT_MIN <= l && l <= INT_MAX))
        return set_parse_error(p, t->location, "integer too large");
    *i = l;
    return true;
}

static bool token_bool(struct Parser *p, const struct Token *t, bool *b)
{
    if (is_literal_token(t, "Yes") || is_literal_token(t, "True"))
    {
        *b = true;
        return true;
    }
    else if (is_literal_token(t, "No") || is_literal_token(t, "False"))
    {
        *b = false;
        return true;
    }
    else
    {
        return set_parse_error(p, t->location, "invalid boolean");
    }
}

static bool parse_pragma(struct Parser *p, struct Parsed *parsed)
{
    assert(p && parsed);
    struct Parser p_ = *p;

    if (!match_exact(&p_, "#pragma"))
        return false;

    // TODO: Require _a_ space between #pragma and trainerproc.
    struct Token id;
    skip_whitespace(&p_);
    if (!match_identifier(&p_, &id))
        return set_show_parse_error(p, p_.location, "expected 'trainerproc'");
    if (!is_literal_token(&id, "trainerproc"))
        return set_show_parse_error(p, id.location, "expected 'trainerproc'");

    skip_whitespace(&p_);
    if (!match_identifier(&p_, &id))
    {
        return set_show_parse_error(p, p_.location, "expected identifier");
    }
    else if (is_literal_token(&id, "ivs"))
    {
        if (parsed->default_ivs_line)
            return set_show_parse_error(p, p_.location, "duplicate #pragma trainerproc ivs");
        parsed->default_ivs_line = p_.location.line;
        skip_whitespace(&p_);
        struct Token t;
        match_until_eol(&p_, &t);
        if (is_literal_token(&t, "explicit"))
            parsed->default_ivs_off = true;
        else if (!token_stats(p, &t, &parsed->default_ivs, true))
            return show_parse_error(p);
    }
    else if (is_literal_token(&id, "level"))
    {
        if (parsed->default_level_line)
            return set_show_parse_error(p, p_.location, "duplicate #pragma trainerproc level");
        parsed->default_level_line = p_.location.line;
        skip_whitespace(&p_);
        struct Token t;
        match_until_eol(&p_, &t);
        if (is_literal_token(&t, "explicit"))
            parsed->default_level_off = true;
        else if (!token_int(p, &t, &parsed->default_level))
            return show_parse_error(p);
    }
    else
    {
        return set_show_parse_error(p, id.location, "unknown pragma");
    }

    if (!match_eol(&p_))
        return set_show_parse_error(p, p_.location, "expected newline");

    *p = p_;
    return true;
}

// Species that are selected based on the explicit gender.
// e.g. 'Nidoran (M)' becomes 'Nidoran-M'.
static const struct {
    const char *species;
    const char *male_species;
    const char *female_species;
} gendered_species[] = {
    { "Basculegion", "Basculegion-M", "Basculegion-F" },
    { "Indeedee", "Indeedee-M", "Indeedee-F" },
    { "Oinkologne", "Oinkologne-M", "Oinkologne-F" },
    { "Meowstic", "Meowstic-M", "Meowstic-F" },
    { "Nidoran", "Nidoran-M", "Nidoran-F" },
    { NULL, NULL, NULL }
};

// Items that are selected based on the explicit form.
// e.g. 'Arceus-Fire' becomes 'Arceus @ Flame Plate'.
static const struct {
    const char *form;
    const char *species;
    const char *item;
} itemed_species[] = {
    { "Arceus-Bug", "Arceus", "Insect Plate" },
    { "Arceus-Dark", "Arceus", "Dread Plate" },
    { "Arceus-Dragon", "Arceus", "Draco Plate" },
    { "Arceus-Electric", "Arceus", "Zap Plate" },
    { "Arceus-Fairy", "Arceus", "Pixie Plate" },
    { "Arceus-Fighting", "Arceus", "Fist Plate" },
    { "Arceus-Fire", "Arceus", "Flame Plate" },
    { "Arceus-Flying", "Arceus", "Sky Plate" },
    { "Arceus-Ghost", "Arceus", "Spooky Plate" },
    { "Arceus-Grass", "Arceus", "Meadow Plate" },
    { "Arceus-Ground", "Arceus", "Earth Plate" },
    { "Arceus-Ice", "Arceus", "Icicle Plate" },
    { "Arceus-Poison", "Arceus", "Toxic Plate" },
    { "Arceus-Psychic", "Arceus", "Mind Plate" },
    { "Arceus-Rock", "Arceus", "Stone Plate" },
    { "Arceus-Steel", "Arceus", "Iron Plate" },
    { "Arceus-Water", "Arceus", "Splash Plate" },
    { "Genesect-Burn", "Genesect", "Burn Drive" },
    { "Genesect-Chill", "Genesect", "Chill Drive" },
    { "Genesect-Douse", "Genesect", "Douse Drive" },
    { "Genesect-Shock", "Genesect", "Shock Drive" },
    { "Ogerpon-Cornerstone", "Ogerpon", "Cornerstone Mask" },
    { "Ogerpon-Hearthflame", "Ogerpon", "Hearthflame Mask" },
    { "Ogerpon-Wellspring", "Ogerpon", "Wellspring Mask" },
    { "Silvally-Bug", "Silvally", "Bug Memory" },
    { "Silvally-Dark", "Silvally", "Dark Memory" },
    { "Silvally-Dragon", "Silvally", "Dragon Memory" },
    { "Silvally-Electric", "Silvally", "Electric Memory" },
    { "Silvally-Fairy", "Silvally", "Fairy Memory" },
    { "Silvally-Fighting", "Silvally", "Fighting Memory" },
    { "Silvally-Fire", "Silvally", "Fire Memory" },
    { "Silvally-Flying", "Silvally", "Flying Memory" },
    { "Silvally-Ghost", "Silvally", "Ghost Memory" },
    { "Silvally-Grass", "Silvally", "Grass Memory" },
    { "Silvally-Ground", "Silvally", "Ground Memory" },
    { "Silvally-Ice", "Silvally", "Ice Memory" },
    { "Silvally-Poison", "Silvally", "Poison Memory" },
    { "Silvally-Psychic", "Silvally", "Psychic Memory" },
    { "Silvally-Rock", "Silvally", "Rock Memory" },
    { "Silvally-Steel", "Silvally", "Steel Memory" },
    { "Silvally-Water", "Silvally", "Water Memory" },
    { NULL, NULL, NULL }
};

// Tourmaline: "<prefix> Effects/Boosts/Text/Ability/Music/Moves"; false = key is something else
static bool parse_event_key(struct Parser *p, struct Token *key, struct Token *value, const char *prefix, struct Event *event, bool *any_error)
{
    static const char *const fields[] = { "Effects", "Boosts", "Text", "Ability", "Music", "Moves" };
    char name[40];
    int *lines[] = { &event->effects_line, &event->boosts_line, &event->text_line, &event->ability_line, &event->music_line, &event->moves_line };
    bool ok = true;

    for (int i = 0; i < 6; i++)
    {
        snprintf(name, sizeof(name), "%s %s", prefix, fields[i]);
        if (!is_literal_token(key, name))
            continue;
        if (*lines[i])
            *any_error = !set_show_parse_error(p, key->location, "this field is there twice");
        *lines[i] = value->location.line;
        switch (i)
        {
        case 0: ok = token_effects(p, value, event); break;
        case 1: ok = token_stat_boosts(p, value, event->boosts); break;
        case 2: ok = token_text(p, value, &event->text); break;
        case 3: event->ability = token_string(value); break;
        case 4: event->music = token_string(value); break;
        case 5: ok = token_human_identifiers(p, value, event->moves, &event->moves_n, MAX_MON_MOVES); break;
        }
        if (!ok)
            *any_error = !show_parse_error(p);
        return true;
    }
    return false;
}

// Tourmaline: a number from min to max, with or without a % behind it
static void parse_number(struct Parser *p, struct Token *key, struct Token *value, int *line, int *number, int min, int max, bool *any_error)
{
    static char message[80];

    if (*line)
        *any_error = !set_show_parse_error(p, key->location, "this field is there twice");
    *line = value->location.line;
    if (value->end > value->begin && value->source->buffer[value->end - 1] == '%')
        value->end--;
    if (!token_int(p, value, number))
    {
        *any_error = !show_parse_error(p);
    }
    else if (*number < min || *number > max)
    {
        snprintf(message, sizeof(message), "this number must be from %d to %d", min, max);
        *any_error = !set_show_parse_error(p, value->location, message);
    }
}

static bool parse_trainer(struct Parser *p, const struct Parsed *parsed, struct Trainer *trainer)
{
    bool any_error = false;
    *trainer = (struct Trainer) {};

    while (match_empty_line(p)) {}
    struct Token id;
    struct Token nickname, species, gender, item;
    if (!parse_section(p, &id))
    {
        if (!p->error)
            set_parse_error(p, p->location, "expected '==='");
        show_parse_error(p);
        return false;
    }
    trainer->id = token_string(&id);
    trainer->id_line = id.location.line;

    // Parse trainer attributes.
    struct Token key, value;
    while (parse_attribute(p, &key, &value))
    {
        if (is_literal_token(&key, "AI"))
        {
            if (trainer->ai_flags_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'AI'");
            trainer->ai_flags_line = value.location.line;
            if (!token_human_identifiers(p, &value, trainer->ai_flags, &trainer->ai_flags_n, MAX_TRAINER_AI_FLAGS))
                any_error = !show_parse_error(p);
        }
        else if (is_literal_token(&key, "Items"))
        {
            if (trainer->items_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'Items'");
            trainer->items_line = value.location.line;
            if (!token_human_identifiers(p, &value, trainer->items, &trainer->items_n, MAX_TRAINER_ITEMS))
                any_error = !show_parse_error(p);
        }
        else if (is_literal_token(&key, "Class"))
        {
            if (trainer->class_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'Class'");
            trainer->class_line = value.location.line;
            trainer->class = token_string(&value);
        }
        else if (is_literal_token(&key, "Music"))
        {
            if (trainer->encounter_music_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'Music'");
            trainer->encounter_music_line = value.location.line;
            trainer->encounter_music = token_string(&value);
        }
        else if (is_literal_token(&key, "Gender"))
        {
            if (trainer->gender_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'Gender'");
            trainer->gender_line = value.location.line;
            trainer->gender = token_string(&value);
        }
        else if (is_literal_token(&key, "Pic"))
        {
            if (trainer->pic_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'Pic'");
            trainer->pic_line = value.location.line;
            trainer->pic = token_string(&value);
        }
        else if (is_literal_token(&key, "Name"))
        {
            if (trainer->name_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'Name'");
            trainer->name_line = value.location.line;
            trainer->name = token_string(&value);
        }
        else if (is_literal_token(&key, "Double Battle"))
        {
            if (trainer->battle_type_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'Double Battle' or 'Battle Type'");
            trainer->battle_type_line = value.location.line;
            bool is_double_battle;
            if (!token_bool(p, &value, &is_double_battle))
                any_error = !show_parse_error(p);
            trainer->battle_type = is_double_battle ? BATTLE_TYPE_DOUBLE : BATTLE_TYPE_SINGLE;
        }
        else if (is_literal_token(&key, "Battle Type"))
        {
            if (trainer->battle_type_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'Double Battle' or 'Battle Type'");
            trainer->battle_type_line = value.location.line;
            if (!token_battle_type(p, &value, &trainer->battle_type))
                any_error = !show_parse_error(p);
        }
        else if (is_literal_token(&key, "Bag Use"))
        {
            if (trainer->bag_use_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'Bag Use'");
            trainer->bag_use_line = value.location.line;
            if (!token_bool(p, &value, &trainer->bag_use))
                any_error = !show_parse_error(p);
        }
        else if (is_literal_token(&key, "Battle Music"))
        {
            if (trainer->battle_music_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'Battle Music'");
            trainer->battle_music_line = value.location.line;
            trainer->battle_music = token_string(&value);
        }
        else if (is_literal_token(&key, "Mugshot"))
        {
            if (trainer->mugshot_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'Mugshot'");
            trainer->mugshot_line = value.location.line;
            trainer->mugshot = token_string(&value);
        }
        else if (is_literal_token(&key, "Starting Status"))
        {
            if (trainer->starting_status_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'Starting Status'");
            trainer->starting_status_line = value.location.line;
            if (!token_human_identifiers(p, &value, trainer->starting_status, &trainer->starting_status_n, STARTING_STATUS_COUNT))
                any_error = !show_parse_error(p);
        }
        else if (is_literal_token(&key, "Difficulty"))
        {
            if (trainer->difficulty_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'Difficulty'");
            trainer->difficulty_line = value.location.line;
            trainer->difficulty = token_string(&value);
        }
        else if (is_literal_token(&key, "Party Size"))
        {
            if (trainer->party_size_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'Party Size'");
            trainer->party_size_line = value.location.line;
            if (!token_int(p, &value, &trainer->party_size))
                any_error = !show_parse_error(p);
        }
        else if (is_literal_token(&key, "Pool Rules"))
        {
            if (trainer->pool_rules_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'Pool Rules'");
            trainer->pool_rules_line = value.location.line;
            trainer->pool_rules = token_string(&value);
        }
        else if (is_literal_token(&key, "Pool Pick Functions"))
        {
            if (trainer->pool_pick_functions_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'Pool Pick Function'");
            trainer->pool_pick_functions_line = value.location.line;
            trainer->pool_pick_functions = token_string(&value);
        }
        else if (is_literal_token(&key, "Pool Prune"))
        {
            if (trainer->pool_prune_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'Pool Prune'");
            trainer->pool_prune_line = value.location.line;
            trainer->pool_prune = token_string(&value);
        }
        else if (is_literal_token(&key, "Copy Pool"))
        {
            if (trainer->copy_pool_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'Copy Pool'");
            trainer->copy_pool_line = value.location.line;
            trainer->copy_pool = token_string(&value);
        }
        else if (is_literal_token(&key, "Macro"))
        {
            if (trainer->macro_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'Macro'");
            trainer->macro_line = value.location.line;
            trainer->macro = token_string(&value);
        }
        else if (is_literal_token(&key, "Multi Party"))
        {
            if (trainer->multi_team_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'Multi Party'");
            trainer->multi_team_line = value.location.line;
            if (!token_multi_team_type(p, &value, &trainer->multi_team))
                any_error = !show_parse_error(p);
        }
        else if (is_literal_token(&key, "Environment") || is_literal_token(&key, "Battle BG"))
        {
            if (trainer->environment_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'Environment'");
            trainer->environment_line = value.location.line;
            trainer->environment = token_string(&value);
        }
        else if (is_literal_token(&key, "Money"))
        {
            if (trainer->money_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'Money'");
            trainer->money_line = value.location.line;
            if (!token_int(p, &value, &trainer->money))
                any_error = !show_parse_error(p);
            else if (trainer->money < 1 || trainer->money > 65535)
                any_error = !set_show_parse_error(p, value.location, "'Money' must be from 1 to 65535");
        }
        else if (is_literal_token(&key, "Level Scaling"))
        {
            if (trainer->level_scaling_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'Level Scaling'");
            trainer->level_scaling_line = value.location.line;
            if (!token_bool(p, &value, &trainer->level_scaling))
                any_error = !show_parse_error(p);
        }
        else if (parse_event_key(p, &key, &value, "Start", &trainer->start, &any_error)
              || parse_event_key(p, &key, &value, "Every", &trainer->every, &any_error)
              || parse_event_key(p, &key, &value, "Final", &trainer->final, &any_error))
        {
        }
        else if (is_literal_token(&key, "Every Turns"))
        {
            parse_number(p, &key, &value, &trainer->every_turns_line, &trainer->every_turns, 1, 50, &any_error);
        }
        else if (is_literal_token(&key, "Badge Level"))
        {
            parse_number(p, &key, &value, &trainer->badge_level_line, &trainer->badge_level, -10, 20, &any_error);
        }
        else if (is_literal_token(&key, "Victory Music"))
        {
            trainer->victory_music_line = value.location.line;
            trainer->victory_music = token_string(&value);
        }
        else if (is_literal_token(&key, "Win Flag"))
        {
            trainer->win_flag_line = value.location.line;
            trainer->win_flag = token_string(&value);
        }
        else if (is_literal_token(&key, "Lead"))
        {
            trainer->lead_line = value.location.line;
            trainer->lead = token_string(&value);
        }
        else if (is_literal_token(&key, "Team Boosts"))
        {
            trainer->team_boosts_line = value.location.line;
            if (!token_stat_boosts(p, &value, trainer->team_boosts))
                any_error = !show_parse_error(p);
        }
        else if (is_literal_token(&key, "Reward"))
        {
            if (trainer->rewards_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'Reward'");
            trainer->rewards_line = value.location.line;
            if (!token_rewards(p, &value, trainer))
                any_error = !show_parse_error(p);
        }
        else if (is_literal_token(&key, "Exp"))
        {
            if (trainer->exp_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'Exp'");
            trainer->exp_line = value.location.line;
            if (value.end > value.begin && value.source->buffer[value.end - 1] == '%')
                value.end--;
            if (!token_int(p, &value, &trainer->exp))
                any_error = !show_parse_error(p);
            else if (trainer->exp < 1 || trainer->exp > 1000)
                any_error = !set_show_parse_error(p, value.location, "'Exp' must be from 1 to 1000 percent");
        }
        else if (is_literal_token(&key, "Match Level"))
        {
            if (trainer->match_level_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'Match Level'");
            trainer->match_level_line = value.location.line;
            if (!token_int(p, &value, &trainer->match_level))
                any_error = !show_parse_error(p);
            else if (trainer->match_level < -50 || trainer->match_level > 50)
                any_error = !set_show_parse_error(p, value.location, "'Match Level' must be from -50 to +50");
        }
        else if (is_literal_token(&key, "Heal Before"))
        {
            if (trainer->heal_before_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'Heal Before'");
            trainer->heal_before_line = value.location.line;
            if (!token_bool(p, &value, &trainer->heal_before))
                any_error = !show_parse_error(p);
        }
        else if (is_literal_token(&key, "Heal After"))
        {
            if (trainer->heal_after_line)
                any_error = !set_show_parse_error(p, key.location, "duplicate 'Heal After'");
            trainer->heal_after_line = value.location.line;
            if (!token_bool(p, &value, &trainer->heal_after))
                any_error = !show_parse_error(p);
        }
        else if (trainer_text_slide(&key))
        {
            const char *slide = trainer_text_slide(&key);
            for (int i = 0; i < trainer->texts_n; i++)
            {
                if (trainer->texts[i].slide == slide)
                    any_error = !set_show_parse_error(p, key.location, "duplicate text");
            }
            if (trainer->texts_n < MAX_TRAINER_TEXTS)
            {
                struct TrainerText *text = &trainer->texts[trainer->texts_n++];
                text->slide = slide;
                text->line = value.location.line;
                if (!token_text(p, &value, &text->text))
                    any_error = !show_parse_error(p);
            }
        }
        else
        {
            any_error = !set_show_parse_error(p, key.location, "expected one of 'Name', 'Class', 'Pic', 'Back Pic', 'Gender', 'Music', 'Battle Music', 'Items', 'Battle Type', 'Difficulty', 'Bag Use', 'Party Size', 'Multi Party', 'Pool Rules', 'Pool Pick Functions', 'Pool Prune', 'Environment', 'Money', 'Level Scaling', 'Match Level', 'Start ...', 'Every Turns', 'Every ...', 'Final ...', 'Lead', 'Badge Level', 'Team Boosts', 'Victory Music', 'Win Flag', 'Reward', 'Exp', 'Heal Before', 'Heal After', 'Text ...' or 'AI'");
        }
    }
    if (!trainer->pic_line && !trainer->macro_line)
        any_error = !set_show_parse_error(p, p->location, "expected 'Pic' before Pokemon");
    if (!trainer->name_line && !trainer->macro_line)
        any_error = !set_show_parse_error(p, p->location, "expected 'Name' before Pokemon");
    if (!match_empty_line(p))
    {
        set_show_parse_error(p, p->location, "expected empty line");

        // Continue if the line is the start of a new Pokemon.
        struct Parser p_ = *p;
        if (!parse_pokemon_header(&p_, &nickname, &species, &gender, &item))
            return false;
    }

    for (int i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *pokemon = &trainer->pokemon[i];

        // Parse first line.
        while (match_empty_line(p)) {}
        if (!parse_pokemon_header(p, &nickname, &species, &gender, &item))
        {
            if (i > 0 || ends_with(trainer->id, "_NONE") || !is_empty_string(trainer->copy_pool))
                break;
            if (!p->error)
                set_parse_error(p, p->location, "expected nickname or species");
            show_parse_error(p);

            // TODO: Continue if a Pokemon starts before the next section.
            // This is difficult to do, because 'Type: Null' is the name
            // of a species, and so 'X: Y' is being parsed as a Pokemon
            // header.
            return false;
        }
        trainer->pokemon_n++;

        if (!is_empty_string(trainer->copy_pool))
        {
            set_show_parse_error(p, p->location, "trainer is set to copy mons from other trainer, but defines their own party");
        }


        pokemon->nickname = token_string(&nickname);
        pokemon->species = token_string(&species);
        if (is_empty_token(&gender))
            pokemon->gender = GENDER_ANY;
        else if (!token_gender(p, &gender, &pokemon->gender))
            any_error = !show_parse_error(p);
        pokemon->item = token_string(&item);
        pokemon->header_line = species.location.line;

        for (int i = 0; gendered_species[i].species; i++)
        {
            if (is_literal_string(pokemon->species, gendered_species[i].species))
            {
                switch (pokemon->gender)
                {
                case GENDER_ANY:
                    break;
                case GENDER_MALE:
                    pokemon->species = literal_string(gendered_species[i].male_species);
                    break;
                case GENDER_FEMALE:
                    pokemon->species = literal_string(gendered_species[i].female_species);
                    break;
                }
                pokemon->gender = GENDER_ANY;
                break;
            }
        }

        for (int i = 0; itemed_species[i].species; i++)
        {
            if (is_literal_string(pokemon->species, itemed_species[i].form)
             && is_empty_string(pokemon->item))
            {
                pokemon->species = literal_string(itemed_species[i].species);
                pokemon->item = literal_string(itemed_species[i].item);
            }
        }

        // Parse Pokemon attributes.
        struct Event *phase = NULL; // Tourmaline: the one that 'Phase ...' belongs to
        while (parse_attribute(p, &key, &value))
        {
            if (is_literal_token(&key, "EVs"))
            {
                if (pokemon->evs_line)
                    any_error = !set_show_parse_error(p, key.location, "duplicate 'EVs'");
                pokemon->evs_line = value.location.line;
                if (!token_stats(p, &value, &pokemon->evs, false))
                    any_error = !show_parse_error(p);
            }
            else if (is_literal_token(&key, "IVs"))
            {
                if (pokemon->ivs_line)
                    any_error = !set_show_parse_error(p, key.location, "duplicate 'IVs'");
                pokemon->ivs_line = value.location.line;
                pokemon->ivs = parsed->default_ivs;
                if (!token_stats(p, &value, &pokemon->ivs, parsed->default_ivs_off))
                    any_error = !show_parse_error(p);
            }
            else if (is_literal_token(&key, "Ability"))
            {
                if (pokemon->ability_line)
                    any_error = !set_show_parse_error(p, key.location, "duplicate 'Ability'");
                pokemon->ability_line = value.location.line;
                pokemon->ability = token_string(&value);
            }
            else if (is_literal_token(&key, "Level"))
            {
                if (pokemon->level_line)
                    any_error = !set_show_parse_error(p, key.location, "duplicate 'Level'");
                pokemon->level_line = value.location.line;
                if (!token_int(p, &value, &pokemon->level))
                    any_error = !show_parse_error(p);
            }
            else if (is_literal_token(&key, "Ball"))
            {
                if (pokemon->ball_line)
                    any_error = !set_show_parse_error(p, key.location, "duplicate 'Ball'");
                pokemon->ball_line = value.location.line;
                pokemon->ball = token_string(&value);
            }
            else if (is_literal_token(&key, "Happiness"))
            {
                if (pokemon->friendship_line)
                    any_error = !set_show_parse_error(p, key.location, "duplicate 'Happiness'");
                pokemon->friendship_line = value.location.line;
                if (!token_int(p, &value, &pokemon->friendship))
                    any_error = !show_parse_error(p);
            }
            else if (is_literal_token(&key, "Nature"))
            {
                if (pokemon->nature_line)
                    any_error = !set_show_parse_error(p, value.location, "duplicate 'Nature'");
                pokemon->nature_line = value.location.line;
                pokemon->nature = token_string(&value);
            }
            else if (is_literal_token(&key, "Shiny"))
            {
                if (pokemon->shiny_line)
                    any_error = !set_show_parse_error(p, key.location, "duplicate 'Shiny'");
                pokemon->shiny_line = value.location.line;
                if (!token_bool(p, &value, &pokemon->shiny))
                    any_error = !show_parse_error(p);
            }
            else if (is_literal_token(&key, "Dynamax Level"))
            {
                if (pokemon->dynamax_level_line)
                    any_error = !set_show_parse_error(p, key.location, "duplicate 'Dynamax Level'");
                pokemon->dynamax_level_line = value.location.line;
                if (!token_int(p, &value, &pokemon->dynamax_level))
                    any_error = !show_parse_error(p);
            }
            else if (is_literal_token(&key, "Gigantamax"))
            {
                if (pokemon->gigantamax_factor_line)
                    any_error = !set_show_parse_error(p, key.location, "duplicate 'Gigantamax'");
                pokemon->gigantamax_factor_line = value.location.line;
                if (!token_bool(p, &value, &pokemon->gigantamax_factor))
                    any_error = !show_parse_error(p);
            }
            else if (is_literal_token(&key, "Tera Type"))
            {
                if (pokemon->tera_type_line)
                    any_error = !set_show_parse_error(p, key.location, "duplicate 'Tera Type'");
                pokemon->tera_type_line = value.location.line;
                pokemon->tera_type = token_string(&value);
            }
            else if (is_literal_token(&key, "Tags"))
            {
                if (pokemon->tags_line)
                    any_error = !set_show_parse_error(p, key.location, "duplicate 'Tags'");
                pokemon->tags_line = value.location.line;
                if (!token_human_identifiers(p, &value, pokemon->tags, &pokemon->tags_n, MAX_MON_TAGS))
                    any_error = !show_parse_error(p);
            }
            else if (is_literal_token(&key, "Pre Status"))
            {
                if (pokemon->pre_status_line)
                    any_error = !set_show_parse_error(p, key.location, "duplicate 'Pre Status'");
                pokemon->pre_status_line = value.location.line;
                pokemon->pre_status = token_string(&value);
            }
            else if (is_literal_token(&key, "Pre HP"))
            {
                if (pokemon->pre_hp_line)
                    any_error = !set_show_parse_error(p, key.location, "duplicate 'Pre HP'");
                pokemon->pre_hp_line = value.location.line;
                if (value.end > value.begin && value.source->buffer[value.end - 1] == '%')
                    value.end--;
                if (!token_int(p, &value, &pokemon->pre_hp))
                    any_error = !show_parse_error(p);
                else if (pokemon->pre_hp < 1 || pokemon->pre_hp > 100)
                    any_error = !set_show_parse_error(p, value.location, "'Pre HP' must be from 1 to 100 percent");
            }
            else if (is_literal_token(&key, "Stat Boosts"))
            {
                if (pokemon->stat_boosts_line)
                    any_error = !set_show_parse_error(p, key.location, "duplicate 'Stat Boosts'");
                pokemon->stat_boosts_line = value.location.line;
                if (!token_stat_boosts(p, &value, pokemon->stat_boosts))
                    any_error = !show_parse_error(p);
            }
            else if (is_literal_token(&key, "Boost Once"))
            {
                if (pokemon->boost_once_line)
                    any_error = !set_show_parse_error(p, key.location, "duplicate 'Boost Once'");
                pokemon->boost_once_line = value.location.line;
                if (!token_bool(p, &value, &pokemon->boost_once))
                    any_error = !show_parse_error(p);
            }
            else if (is_literal_token(&key, "Boost Text"))
            {
                if (pokemon->boost_text_line)
                    any_error = !set_show_parse_error(p, key.location, "duplicate 'Boost Text'");
                pokemon->boost_text_line = value.location.line;
                if (!token_text(p, &value, &pokemon->boost_text))
                    any_error = !show_parse_error(p);
            }
            else if (is_literal_token(&key, "Types"))
            {
                if (pokemon->types_line)
                    any_error = !set_show_parse_error(p, key.location, "duplicate 'Types'");
                pokemon->types_line = value.location.line;
                if (!token_human_identifiers(p, &value, pokemon->types, &pokemon->types_n, 2))
                    any_error = !show_parse_error(p);
            }
            else if (is_literal_token(&key, "Max HP"))
            {
                if (pokemon->max_hp_line)
                    any_error = !set_show_parse_error(p, key.location, "duplicate 'Max HP'");
                pokemon->max_hp_line = value.location.line;
                if (value.end > value.begin && value.source->buffer[value.end - 1] == '%')
                    value.end--;
                if (!token_int(p, &value, &pokemon->max_hp))
                    any_error = !show_parse_error(p);
                else if (pokemon->max_hp < 10 || pokemon->max_hp > 1000)
                    any_error = !set_show_parse_error(p, value.location, "'Max HP' must be from 10 to 1000 percent");
            }
            else if (parse_event_key(p, &key, &value, "Entry", &pokemon->entry, &any_error)
                  || parse_event_key(p, &key, &value, "Every", &pokemon->every, &any_error)
                  || parse_event_key(p, &key, &value, "Legacy", &pokemon->legacy, &any_error))
            {
            }
            else if (is_literal_token(&key, "Every Turns"))
            {
                parse_number(p, &key, &value, &pokemon->every_turns_line, &pokemon->every_turns, 1, 50, &any_error);
            }
            else if (is_literal_token(&key, "Damage Cap"))
            {
                parse_number(p, &key, &value, &pokemon->damage_cap_line, &pokemon->damage_cap, 1, 99, &any_error);
            }
            else if (is_literal_token(&key, "Immune"))
            {
                pokemon->immune_line = value.location.line;
                if (!token_human_identifiers(p, &value, pokemon->immune, &pokemon->immune_n, 2))
                    any_error = !show_parse_error(p);
            }
            else if (is_literal_token(&key, "Random Item"))
            {
                pokemon->random_items_line = value.location.line;
                if (!token_human_identifiers(p, &value, pokemon->random_items, &pokemon->random_items_n, MAX_RANDOM_CHOICES))
                    any_error = !show_parse_error(p);
            }
            else if (is_literal_token(&key, "More Moves"))
            {
                pokemon->more_moves_line = value.location.line;
                if (!token_human_identifiers(p, &value, pokemon->more_moves, &pokemon->more_moves_n, MAX_RANDOM_CHOICES))
                    any_error = !show_parse_error(p);
            }
            else if (is_literal_token(&key, "Evolve"))
            {
                pokemon->evolve_line = value.location.line;
                if (!token_bool(p, &value, &pokemon->evolve))
                    any_error = !show_parse_error(p);
            }
            else if (is_literal_token(&key, "Entry Once"))
            {
                if (pokemon->entry_once_line)
                    any_error = !set_show_parse_error(p, key.location, "duplicate 'Entry Once'");
                pokemon->entry_once_line = value.location.line;
                if (!token_bool(p, &value, &pokemon->entry_once))
                    any_error = !show_parse_error(p);
            }
            else if (is_literal_token(&key, "Last Stand"))
            {
                if (pokemon->last_stand_line)
                    any_error = !set_show_parse_error(p, key.location, "duplicate 'Last Stand'");
                pokemon->last_stand_line = value.location.line;
                if (!token_bool(p, &value, &pokemon->last_stand))
                    any_error = !show_parse_error(p);
            }
            else if (is_literal_token(&key, "Last Stand Text"))
            {
                if (pokemon->last_stand_text_line)
                    any_error = !set_show_parse_error(p, key.location, "duplicate 'Last Stand Text'");
                pokemon->last_stand_text_line = value.location.line;
                if (!token_text(p, &value, &pokemon->last_stand_text))
                    any_error = !show_parse_error(p);
            }
            else if (is_literal_token(&key, "Phase HP"))
            {
                int hp = 0;
                if (value.end > value.begin && value.source->buffer[value.end - 1] == '%')
                    value.end--;
                if (pokemon->phases_n == MAX_MON_PHASES)
                    any_error = !set_show_parse_error(p, key.location, "a Pokemon can have at most 4 phases");
                else if (!token_int(p, &value, &hp))
                    any_error = !show_parse_error(p);
                else if (hp < 1 || hp > 99)
                    any_error = !set_show_parse_error(p, value.location, "'Phase HP' must be from 1 to 99 percent");
                else if (phase && hp >= phase->hp)
                    any_error = !set_show_parse_error(p, value.location, "'Phase HP' must be lower than in the phase before");
                else
                {
                    phase = &pokemon->phases[pokemon->phases_n++];
                    phase->hp = hp;
                    phase->hp_line = value.location.line;
                }
            }
            else if (phase && parse_event_key(p, &key, &value, "Phase", phase, &any_error))
            {
            }
            else if (!phase && token_starts_with(&key, "Phase "))
            {
                any_error = !set_show_parse_error(p, key.location, "expected 'Phase HP' first: it begins a phase");
            }
            else
            {
                any_error = !set_show_parse_error(p, key.location, "expected one of 'EVs', 'IVs', 'Ability', 'Level', 'Ball', 'Happiness', 'Nature', 'Shiny', 'Dynamax Level', 'Gigantamax', 'Tera Type', 'Tags', 'Pre Status', 'Pre HP', 'Stat Boosts', 'Boost Once', 'Boost Text', 'Types', 'Max HP', 'Entry ...', 'Entry Once', 'Every Turns', 'Every ...', 'Legacy ...', 'Damage Cap', 'Immune', 'Random Item', 'More Moves', 'Evolve', 'Last Stand', 'Last Stand Text', 'Phase HP' or 'Phase ...'");
            }
        }

        if (!pokemon->level_line)
        {
            if (!parsed->default_level_off)
            {
                pokemon->level = parsed->default_level;
                pokemon->level_line = p->location.line;
            }
            else
            {
                any_error = !set_show_parse_error(p, p->location, "expected 'Level' before moves");
            }
        }
        if (!pokemon->ivs_line)
        {
            if (!parsed->default_ivs_off)
            {
                pokemon->ivs = parsed->default_ivs;
                pokemon->ivs_line = p->location.line;
            }
            else
            {
                any_error = !set_show_parse_error(p, p->location, "expected 'IVs' before moves");
            }
        }

        // Parse moves.
        for (int j = 0; j < MAX_MON_MOVES; j++)
        {
            struct Token move;
            if (!parse_pokemon_move(p, &move))
            {
                struct Parser p_ = *p;
                if (match_eof(&p_) || match_empty_line(&p_))
                    break;
            }
            else
            {
                if (pokemon->moves_n == 0)
                    pokemon->move1_line = move.location.line;
                pokemon->moves[pokemon->moves_n] = token_string(&move);
                pokemon->moves_n++;
            }
        }

        if (match_eof(p))
            break;
        if (!match_empty_line(p))
        {
            set_show_parse_error(p, p->location, "expected empty line");

            // Continue if the line is the start of a new Pokemon.
            struct Parser p_ = *p;
            if (!parse_pokemon_header(&p_, &nickname, &species, &gender, &item))
                return false;
        }
    }

    if (trainer->party_size_line && trainer->party_size > trainer->pokemon_n && is_empty_string(trainer->copy_pool))
    {
        set_show_parse_error(p, p->location, "partySize larger than supplied pool");
    }

    return !any_error;
}

static void parse(struct Parser *p, struct Parsed *parsed)
{
    parsed->source = p->source;
    int trainers_c = 256;
    parsed->trainers = malloc(sizeof(*parsed->trainers) * trainers_c);
    parsed->trainers_n = 0;
    assert(parsed->trainers);
    for (;;)
    {
        while (match_empty_line(p)) {}
        if (!parse_pragma(p, parsed))
            break;
    }
    for (;;)
    {
        if (parsed->trainers_n == trainers_c)
        {
            trainers_c *= 2;
            struct Trainer *trainers_ = realloc(parsed->trainers, sizeof(*parsed->trainers) * trainers_c);
            assert(trainers_);
            parsed->trainers = trainers_;
        }
        struct Trainer *trainer = &parsed->trainers[parsed->trainers_n];
        while (match_empty_line(p)) {}
        if (match_eof(p))
            break;
        if (!parse_trainer(p, parsed, trainer))
        {
            struct Token t;
            // Skip to the next trainer.
            for (;;)
            {
                struct Parser p_ = *p;
                if (match_eof(&p_) || parse_section(&p_, &t))
                    break;
                skip_line(p);
            }
        }
        else
        {
            parsed->trainers_n++;
        }
    }
}

static void fprint_string(FILE *f, struct String s)
{
    fprintf(f, "%.*s", s.string_n, s.string);
}

static void fprint_bool(FILE *f, bool b)
{
    fprintf(f, b ? "TRUE" : "FALSE");
}

static void fprint_stats(FILE *f, const char *macro, struct Stats stats)
{
    fprintf(f, "%s(%d, %d, %d, %d, %d, %d)", macro, stats.hp, stats.attack, stats.defense, stats.speed, stats.special_attack, stats.special_defense);
}

static bool is_constant(struct String s, const char *prefix)
{
    for (int i = 0;; i++)
    {
        if (i == s.string_n)
            return false;
        else if (prefix[i] == '\0')
            return s.string[i] == '_';
        else if (prefix[i] != s.string[i])
            return false;
    }
}

static void fprint_constant(FILE *f, const char *prefix, struct String s)
{
    if (!is_constant(s, prefix)) fprintf(f, "%s_", prefix);
    if (s.string_n > 0)
    {
        for (int i = 0; i < s.string_n; i++)
        {
            unsigned char c = s.string[i];
            if (('A' <= c && c <= 'Z') || ('0' <= c && c <= '9'))
                fputc(c, f);
            else if ('a' <= c && c <= 'z')
                fputc(c - 'a' + 'A', f);
            else if (c == '\'')
                ;
            else
                fputc('_', f);
        }
    }
    else
    {
        fprintf(f, "NONE");
    }
}

static void fprint_symbol(FILE *f, struct String s)
{
    if (s.string_n > 0)
    {
        bool upper = false;
        for (int i = 0; i < s.string_n; i++)
        {
            unsigned char c = s.string[i];
            if ('A' <= c && c <= 'Z')
            {
                if (upper)
                {
                    fputc(c, f);
                    upper = false;
                    continue;
                }
                fputc(c + 'a' - 'A', f);
            }
            else if (('a' <= c && c <= 'z') || ('0' <= c && c <= '9'))
                fputc(c, f);
            else if (c == '\'')
                ;
            else
                upper = true;
        }
    }
    else
    {
        fprintf(f, "NONE");
    }
}

// This is a really stupid helper for 'fprint_species'.
static bool is_utf8_character(struct String s, int *i, const unsigned char *utf8)
{
    for (int j = *i;; j++, utf8++)
    {
        if (*utf8 == '\0')
        {
            *i = j - 1; // '- 1' because of the '++' in 'fprint_species'.
            return true;
        }
        else if (j == s.string_n || s.string[j] != *utf8)
        {
            return false;
        }
    }
}

static void fprint_species(FILE *f, const char *prefix, struct String s)
{
    if (!is_constant(s, prefix)) fprintf(f, "%s_", prefix);

    if (s.string_n == 0)
    {
        fprintf(f, "NONE");
    }
    else
    {
        bool underscore = false;
        static const unsigned char *male = (unsigned char *)u8"♂";
        static const unsigned char *female = (unsigned char *)u8"♀";
        static const unsigned char *e_diacritic = (unsigned char *)u8"é";
        static const unsigned char *right_single_quotation_mark = (unsigned char *)u8"’";
        for (int i = 0; i < s.string_n; i++)
        {
            unsigned char c = s.string[i];
            if (('A' <= c && c <= 'Z') || ('0' <= c && c <= '9'))
            {
                if (underscore)
                    fputc('_', f);
                underscore = false;
                fputc(c, f);
            }
            else if ('a' <= c && c <= 'z')
            {
                if (underscore)
                    fputc('_', f);
                underscore = false;
                fputc(c - 'a' + 'A', f);
            }
            else if (c == '\'' || c == '%' || is_utf8_character(s, &i, right_single_quotation_mark))
            {
                // Do nothing.
            }
            else if (is_utf8_character(s, &i, male))
            {
                underscore = false;
                fprintf(f, "_M");
            }
            else if (is_utf8_character(s, &i, female))
            {
                underscore = false;
                fprintf(f, "_F");
            }
            else if (is_utf8_character(s, &i, e_diacritic))
            {
                if (underscore)
                    fputc('_', f);
                underscore = false;
                fputc('E', f);
            }
            else
            {
                underscore = true;
            }
        }
    }
}

// Tourmaline: "LINNEA: Hello!" -> "{TM_NAME}LINNEA: Hello!", so that the name stands in the name box
static void fprint_speech(FILE *f, struct String s)
{
    int i = 0;
    while (i < s.string_n && ((s.string[i] >= 'A' && s.string[i] <= 'Z') || s.string[i] == '.' || s.string[i] == ' ' || s.string[i] == '?' || (s.string[i] & 0x80)))
        i++;
    if (i >= 2 && i < 24 && i + 1 < s.string_n && s.string[i] == ':' && s.string[i + 1] == ' ')
        fprintf(f, "{TM_NAME}");
    fprint_string(f, s);
}

// Tourmaline: 'English | German' -> COMPOUND_STRING("{TM_DE}English$German")
static void fprint_text(FILE *f, struct String s)
{
    int bar = -1;
    for (int i = 0; i < s.string_n; i++)
    {
        if (s.string[i] == '|')
            bar = i;
    }
    if (bar < 0)
    {
        fprintf(f, "COMPOUND_STRING(\"");
        fprint_speech(f, s);
    }
    else
    {
        struct String en = { s.string, bar };
        struct String de = { s.string + bar + 1, s.string_n - bar - 1 };
        while (en.string_n > 0 && en.string[en.string_n - 1] == ' ')
            en.string_n--;
        while (de.string_n > 0 && de.string[0] == ' ')
        {
            de.string++;
            de.string_n--;
        }
        fprintf(f, "COMPOUND_STRING(\"{TM_DE}");
        fprint_speech(f, en);
        fprintf(f, "$");
        fprint_speech(f, de);
    }
    fprintf(f, "\")");
}

// "Gladion" -> MUS_TM_VS_GLADION, "MUS_VS_WILD" stays as it is
static void fprint_music(FILE *f, struct String s)
{
    fprint_constant(f, is_constant(s, "MUS") ? "MUS" : "MUS_TM_VS", s);
}

// Tourmaline: struct TrainerEvent, without a comma behind it
static void fprint_event(FILE *f, const struct Event *event)
{
    fprintf(f, "{\n");
    if (event->hp_line)
        fprintf(f, "#line %d\n                .belowHp = %d,\n", event->hp_line, event->hp);
    if (event->effects_n > 0)
    {
        fprintf(f, "#line %d\n                .effectCount = %d, .effects = (const struct TrainerEffectSetting[]) { ", event->effects_line, event->effects_n);
        for (int i = 0; i < event->effects_n; i++)
        {
            fprintf(f, "{ ");
            fprint_constant(f, "TRAINER_EFFECT", event->effects[i]);
            fprintf(f, ", %d }, ", event->effect_values[i]);
        }
        fprintf(f, "},\n");
    }
    if (event->boosts_line)
    {
        fprintf(f, "#line %d\n                .stages = { ", event->boosts_line);
        for (int i = 0; i < 7; i++)
            fprintf(f, "%d, ", event->boosts[i]);
        fprintf(f, "},\n");
    }
    if (event->text_line)
    {
        fprintf(f, "#line %d\n                .text = ", event->text_line);
        fprint_text(f, event->text);
        fprintf(f, ",\n");
    }
    if (event->ability_line)
    {
        fprintf(f, "#line %d\n                .ability = ", event->ability_line);
        fprint_constant(f, "ABILITY", event->ability);
        fprintf(f, ",\n");
    }
    if (event->music_line)
    {
        fprintf(f, "#line %d\n                .music = ", event->music_line);
        fprint_music(f, event->music);
        fprintf(f, ",\n");
    }
    if (event->moves_n > 0)
    {
        fprintf(f, "#line %d\n                .moves = { ", event->moves_line);
        for (int i = 0; i < event->moves_n; i++)
        {
            fprint_constant(f, "MOVE", event->moves[i]);
            fprintf(f, ", ");
        }
        fprintf(f, "},\n");
    }
    fprintf(f, "                }");
}

static bool has_event(const struct Event *event)
{
    return event->effects_n > 0 || event->text_line || event->boosts_line || event->ability_line || event->music_line || event->moves_n > 0;
}

static void fprint_named_event(FILE *f, const char *name, const struct Event *event)
{
    if (!has_event(event))
        return;
    fprintf(f, "                .%s = &(const struct TrainerEvent) ", name);
    fprint_event(f, event);
    fprintf(f, ",\n");
}

static void fprint_list(FILE *f, int line, const char *count, const char *field, const char *type, const char *prefix, const struct String *list, int n)
{
    if (n == 0)
        return;
    fprintf(f, "#line %d\n                .%s = %d, .%s = (const enum %s[]) { ", line, count, n, field, type);
    for (int i = 0; i < n; i++)
    {
        fprint_constant(f, prefix, list[i]);
        fprintf(f, ", ");
    }
    fprintf(f, "},\n");
}

static void fprint_trainer_extra(FILE *f, const struct Trainer *trainer)
{
    if (!has_event(&trainer->start) && !trainer->rewards_n && !trainer->exp_line && !trainer->match_level_line
     && !trainer->heal_before && !trainer->heal_after && !has_event(&trainer->every) && !has_event(&trainer->final)
     && !trainer->victory_music_line && !trainer->win_flag_line && !trainer->lead_line && !trainer->badge_level_line
     && !trainer->team_boosts_line)
        return;
    fprintf(f, "        .extra = &(const struct TrainerExtra)\n        {\n");
    if (has_event(&trainer->start))
    {
        fprintf(f, "            .start = &(const struct TrainerEvent) ");
        fprint_event(f, &trainer->start);
        fprintf(f, ",\n");
    }
    if (trainer->rewards_n > 0)
    {
        fprintf(f, "#line %d\n            .rewardCount = %d, .rewards = (const struct TrainerReward[]) { ", trainer->rewards_line, trainer->rewards_n);
        for (int i = 0; i < trainer->rewards_n; i++)
        {
            fprintf(f, "{ ");
            fprint_constant(f, "ITEM", trainer->rewards[i]);
            fprintf(f, ", %d }, ", trainer->reward_counts[i]);
        }
        fprintf(f, "},\n");
    }
    if (trainer->exp_line)
        fprintf(f, "            .exp = %d,\n", trainer->exp);
    if (trainer->match_level_line)
        fprintf(f, "            .matchLevel = TRUE, .levelOffset = %d,\n", trainer->match_level);
    if (trainer->heal_before)
        fprintf(f, "            .healBefore = TRUE,\n");
    if (trainer->heal_after)
        fprintf(f, "            .healAfter = TRUE,\n");
    fprint_named_event(f, "every", &trainer->every);
    fprint_named_event(f, "final", &trainer->final);
    if (has_event(&trainer->every))
        fprintf(f, "            .everyTurns = %d,\n", trainer->every_turns_line ? trainer->every_turns : 3);
    if (trainer->badge_level_line)
        fprintf(f, "            .badgeLevels = %d,\n", trainer->badge_level);
    if (trainer->victory_music_line)
    {
        fprintf(f, "#line %d\n            .victoryMusic = ", trainer->victory_music_line);
        fprint_constant(f, is_constant(trainer->victory_music, "MUS") ? "MUS" : "MUS_TM_VICTORY", trainer->victory_music);
        fprintf(f, ",\n");
    }
    if (trainer->win_flag_line)
    {
        fprintf(f, "#line %d\n            .winFlag = ", trainer->win_flag_line);
        fprint_constant(f, "FLAG", trainer->win_flag);
        fprintf(f, ",\n");
    }
    if (trainer->lead_line)
    {
        fprintf(f, "#line %d\n            .lead = ", trainer->lead_line);
        fprint_constant(f, "TRAINER_LEAD", trainer->lead);
        fprintf(f, ",\n");
    }
    if (trainer->team_boosts_line)
    {
        fprintf(f, "            .teamBoosts = { ");
        for (int i = 0; i < 7; i++)
            fprintf(f, "%d, ", trainer->team_boosts[i]);
        fprintf(f, "},\n");
    }
    fprintf(f, "        },\n");
}

static void fprint_pokemon_extra(FILE *f, const struct Pokemon *pokemon)
{
    if (!has_event(&pokemon->entry) && !pokemon->phases_n && !pokemon->last_stand && !pokemon->types_n && !pokemon->max_hp_line
     && !has_event(&pokemon->every) && !has_event(&pokemon->legacy) && !pokemon->damage_cap_line && !pokemon->immune_n
     && !pokemon->random_items_n && !pokemon->more_moves_n && !pokemon->evolve_line)
        return;
    fprintf(f, "            .extra = &(const struct TrainerMonExtra)\n            {\n");
    if (pokemon->types_n > 0)
    {
        fprintf(f, "#line %d\n                .types = { ", pokemon->types_line);
        for (int i = 0; i < 2; i++)
        {
            fprint_constant(f, "TYPE", pokemon->types[i < pokemon->types_n ? i : 0]);
            fprintf(f, ", ");
        }
        fprintf(f, "},\n");
    }
    if (pokemon->max_hp_line)
        fprintf(f, "                .maxHp = %d,\n", pokemon->max_hp);
    if (has_event(&pokemon->entry))
    {
        fprintf(f, "                .entry = &(const struct TrainerEvent) ");
        fprint_event(f, &pokemon->entry);
        fprintf(f, ",\n");
    }
    fprint_named_event(f, "every", &pokemon->every);
    fprint_named_event(f, "legacy", &pokemon->legacy);
    if (has_event(&pokemon->every))
        fprintf(f, "                .everyTurns = %d,\n", pokemon->every_turns_line ? pokemon->every_turns : 3);
    if (pokemon->damage_cap_line)
        fprintf(f, "                .damageCap = %d,\n", pokemon->damage_cap);
    if (pokemon->immune_n > 0)
    {
        fprintf(f, "#line %d\n                .immune = 0", pokemon->immune_line);
        for (int i = 0; i < pokemon->immune_n; i++)
        {
            fprintf(f, " | ");
            fprint_constant(f, "BOSS_IMMUNE", pokemon->immune[i]);
        }
        fprintf(f, ",\n");
    }
    fprint_list(f, pokemon->random_items_line, "itemCount", "items", "Item", "ITEM", pokemon->random_items, pokemon->random_items_n);
    fprint_list(f, pokemon->more_moves_line, "moveCount", "moves", "Move", "MOVE", pokemon->more_moves, pokemon->more_moves_n);
    if (pokemon->evolve_line && !pokemon->evolve)
        fprintf(f, "                .noEvolve = TRUE,\n");
    if (pokemon->entry_once)
        fprintf(f, "                .entryOnce = TRUE,\n");
    if (pokemon->last_stand)
    {
        fprintf(f, "                .lastStand = TRUE,\n");
        if (pokemon->last_stand_text_line)
        {
            fprintf(f, "#line %d\n                .lastStandText = ", pokemon->last_stand_text_line);
            fprint_text(f, pokemon->last_stand_text);
            fprintf(f, ",\n");
        }
    }
    if (pokemon->phases_n > 0)
    {
        fprintf(f, "                .phaseCount = %d, .phases = (const struct TrainerEvent[])\n                {\n", pokemon->phases_n);
        for (int i = 0; i < pokemon->phases_n; i++)
        {
            fprintf(f, "                ");
            fprint_event(f, &pokemon->phases[i]);
            fprintf(f, ",\n");
        }
        fprintf(f, "                },\n");
    }
    fprintf(f, "            },\n");
}

static void fprint_trainers(const char *output_path, FILE *f, struct Parsed *parsed)
{
    fprintf(f, "//\n");
    fprintf(f, "// DO NOT MODIFY THIS FILE! It is auto-generated from %s\n", parsed->source->path);
    fprintf(f, "//\n");
    fprintf(f, "// If you want to modify this file see expansion PR #7154\n");
    fprintf(f, "//\n");
    fprintf(f, "\n");

    fprintf(f, "#line 1 \"%s\"\n", parsed->source->path);
    fprintf(f, "\n");

    for (int i = 0; i < parsed->trainers_n; i++)
    {
        struct Trainer *trainer = &parsed->trainers[i];
        fprintf(f, "#line %d\n", trainer->id_line);
        if (is_empty_string(trainer->difficulty))
            trainer->difficulty = literal_string("Normal");
        else
            fprintf(f, "#line %d\n", trainer->difficulty_line);
        fprint_constant(f, "    [DIFFICULTY",trainer->difficulty);
        fprintf(f, "]");

        fprintf(f, "[");
        fprint_string(f, trainer->id);
        fprintf(f, "] =\n");
        fprintf(f, "    {\n");

        if (!is_empty_string(trainer->name))
        {
            fprintf(f, "#line %d\n", trainer->name_line);
            fprintf(f, "        .trainerName = _(\"");
            fprint_string(f, trainer->name);
            fprintf(f, "\"),\n");
        }

        if (!is_empty_string(trainer->class))
        {
            fprintf(f, "#line %d\n", trainer->class_line);
            fprintf(f, "        .trainerClass = ");
            fprint_constant(f, "TRAINER_CLASS", trainer->class);
            fprintf(f, ",\n");
        }

        if (!is_empty_string(trainer->pic))
        {
            fprintf(f, "#line %d\n", trainer->pic_line);
            fprintf(f, "        .trainerPic = ");
            fprint_constant(f, "TRAINER_PIC", trainer->pic);
            fprintf(f, ",\n");
        }

        if (!is_empty_string(trainer->gender))
        {
            fprintf(f, "#line %d\n", trainer->gender_line);
            fprintf(f, "        .gender = ");
            fprint_constant(f, "TRAINER_GENDER", trainer->gender);
            fprintf(f, ",\n");
        }

        if (!is_empty_string(trainer->encounter_music))
        {
            fprintf(f, "#line %d\n", trainer->encounter_music_line);
            fprintf(f, "        .encounterMusic = ");
            fprint_constant(f, "TRAINER_ENCOUNTER_MUSIC", trainer->encounter_music);
            fprintf(f, ",\n");
        }

        if (trainer->items_n > 0)
        {
            fprintf(f, "#line %d\n", trainer->items_line);
            fprintf(f, "        .items = { ");
            for (int i = 0; i < trainer->items_n; i++)
            {
                if (i > 0)
                    fprintf(f, ", ");
                fprint_constant(f, "ITEM", trainer->items[i]);
            }
            fprintf(f, " },\n");
        }

        if (trainer->battle_type_line)
        {
            fprintf(f, "#line %d\n", trainer->battle_type_line);
            fprintf(f, "        .battleType = ");
            if (trainer->battle_type == BATTLE_TYPE_DOUBLE)
                fprintf(f, "TRAINER_BATTLE_TYPE_DOUBLES,\n");
            else
                fprintf(f, "TRAINER_BATTLE_TYPE_SINGLES,\n");
        }

        if (trainer->ai_flags_n > 0)
        {
            fprintf(f, "#line %d\n", trainer->ai_flags_line);
            fprintf(f, "        .aiFlags = ");
            for (int i = 0; i < trainer->ai_flags_n; i++)
            {
                if (i > 0)
                    fprintf(f, " | ");
                fprint_constant(f, "AI_FLAG", trainer->ai_flags[i]);
            }
            fprintf(f, ",\n");
        }

        if (trainer->bag_use_line && !trainer->bag_use)
        {
            fprintf(f, "#line %d\n", trainer->bag_use_line);
            fprintf(f, "        .noBag = TRUE,\n");
        }

        if (!is_empty_string(trainer->battle_music))
        {
            fprintf(f, "#line %d\n", trainer->battle_music_line);
            fprintf(f, "        .battleMusic = ");
            fprint_music(f, trainer->battle_music);
            fprintf(f, ",\n");
        }

        if (!is_empty_string(trainer->environment))
        {
            fprintf(f, "#line %d\n", trainer->environment_line);
            fprintf(f, "        .environment = 1 + ");
            fprint_constant(f, "BATTLE_ENVIRONMENT", trainer->environment);
            fprintf(f, ",\n");
        }

        if (trainer->money_line)
        {
            fprintf(f, "#line %d\n", trainer->money_line);
            fprintf(f, "        .money = %d,\n", trainer->money);
        }

        if (trainer->level_scaling_line && !trainer->level_scaling)
        {
            fprintf(f, "#line %d\n", trainer->level_scaling_line);
            fprintf(f, "        .noLevelScaling = TRUE,\n");
        }

        fprint_trainer_extra(f, trainer);

        if (trainer->texts_n > 0)
        {
            fprintf(f, "        .texts = (const struct TrainerText[])\n        {\n");
            for (int i = 0; i < trainer->texts_n; i++)
            {
                fprintf(f, "#line %d\n", trainer->texts[i].line);
                fprintf(f, "            { TRAINER_SLIDE_%s, ", trainer->texts[i].slide);
                fprint_text(f, trainer->texts[i].text);
                fprintf(f, " },\n");
            }
            fprintf(f, "            { TRAINER_SLIDE_NONE, NULL },\n        },\n");
        }

        if (!is_empty_string(trainer->mugshot))
        {
            fprintf(f, "#line %d\n", trainer->mugshot_line);
            fprintf(f, "        .mugshotColor = ");
            fprint_constant(f, "MUGSHOT_COLOR", trainer->mugshot);
            fprintf(f, ",\n");
        }

        if (trainer->starting_status_n > 0)
        {
            fprintf(f, "#line %d\n", trainer->starting_status_line);
            fprintf(f, "        .startingStatus = { ");
            for (int i = 0; i < trainer->starting_status_n; i++)
            {
                fprintf(f, ".");
                fprint_symbol(f, trainer->starting_status[i]);
                fprintf(f, " = TRUE, ");
            }
            fprintf(f, "},\n");
        }

        if (!is_empty_string(trainer->pool_rules))
        {
            fprintf(f, "#line %d\n", trainer->pool_rules_line);
            fprintf(f, "        .poolRuleIndex = ");
            fprint_constant(f, "POOL_RULESET", trainer->pool_rules);
            fprintf(f, ",\n");
        }

        if (!is_empty_string(trainer->pool_pick_functions))
        {
            fprintf(f, "#line %d\n", trainer->pool_pick_functions_line);
            fprintf(f, "        .poolPickIndex = ");
            fprint_constant(f, "POOL_PICK", trainer->pool_pick_functions);
            fprintf(f, ",\n");
        }

        if (!is_empty_string(trainer->pool_prune))
        {
            fprintf(f, "#line %d\n", trainer->pool_prune_line);
            fprintf(f, "        .poolPruneIndex = ");
            fprint_constant(f, "POOL_PRUNE", trainer->pool_prune);
            fprintf(f, ",\n");
        }

        if (!is_empty_string(trainer->copy_pool))
        {
            fprintf(f, "#line %d\n", trainer->copy_pool_line);
            fprintf(f, "        .overrideTrainer = ");
            fprint_string(f, trainer->copy_pool);
            fprintf(f, ",\n");
        }

        if (trainer->multi_team_line)
        {
            fprintf(f, "#line %d\n", trainer->multi_team_line);
            fprintf(f, "        .multiTeamSize = ");
            if (trainer->multi_team == MULTI_PARTY_HALF)
                fprintf(f, "MULTI_TEAM_SIZE_HALF,\n");
            else
                fprintf(f, "MULTI_TEAM_SIZE_FULL,\n");
        }
        else // default to full parties
        {
            fprintf(f, "#line %d\n", trainer->multi_team_line);
            fprintf(f, "        .multiTeamSize = MULTI_TEAM_SIZE_FULL,\n");
        }

        if (trainer->macro_line)
        {
            fprintf(f, "#line %d\n", trainer->macro_line);
            fprintf(f, "        ");
            fprint_string(f, trainer->macro);
            fprintf(f, "\n");
        }

        if (trainer->party_size_line)
        {
            fprintf(f, "#line %d\n", trainer->party_size_line);
            fprintf(f, "        .partySize = %d,\n", trainer->party_size);
            if (is_empty_string(trainer->copy_pool))
            {
                fprintf(f, "        .poolSize = %d,\n", trainer->pokemon_n);
                fprintf(f, "        .party = (const struct TrainerMon[])\n");
                fprintf(f, "        {\n");
            }
        }
        else if (is_empty_string(trainer->copy_pool))
        {
            fprintf(f, "        .partySize = %d,\n", trainer->pokemon_n);
            fprintf(f, "        .party = (const struct TrainerMon[])\n");
            fprintf(f, "        {\n");
        }

        for (int j = 0; j < trainer->pokemon_n && is_empty_string(trainer->copy_pool); j++)
        {
            struct Pokemon *pokemon = &trainer->pokemon[j];
            fprintf(f, "            {\n");

            if (!is_empty_string(pokemon->nickname))
            {
                fprintf(f, "#line %d\n", pokemon->header_line);
                fprintf(f, "            .nickname = COMPOUND_STRING(\"");
                fprint_string(f, pokemon->nickname);
                fprintf(f, "\"),\n");
            }

            fprintf(f, "#line %d\n", pokemon->header_line);
            fprintf(f, "            .species = ");
            fprint_species(f, "SPECIES", pokemon->species);
            fprintf(f, ",\n");

            switch (pokemon->gender)
            {
                case GENDER_ANY:
                    fprintf(f, "            .gender = TRAINER_MON_RANDOM_GENDER,\n");
                    break;
                case GENDER_MALE:
                    fprintf(f, "#line %d\n", pokemon->header_line);
                    fprintf(f, "            .gender = TRAINER_MON_MALE,\n");
                    break;
                case GENDER_FEMALE:
                    fprintf(f, "#line %d\n", pokemon->header_line);
                    fprintf(f, "            .gender = TRAINER_MON_FEMALE,\n");
                    break;
            }

            if (!is_empty_string(pokemon->item))
            {
                fprintf(f, "#line %d\n", pokemon->header_line);
                fprintf(f, "            .heldItem = ");
                fprint_constant(f, "ITEM", pokemon->item);
                fprintf(f, ",\n");
            }

            if (pokemon->evs_line)
            {
                fprintf(f, "#line %d\n", pokemon->evs_line);
                fprintf(f, "            .ev = ");
                fprint_stats(f, "TRAINER_PARTY_EVS", pokemon->evs);
                fprintf(f, ",\n");
            }

            if (pokemon->ivs_line)
            {
                fprintf(f, "#line %d\n", pokemon->ivs_line);
                fprintf(f, "            .iv = ");
                fprint_stats(f, "TRAINER_PARTY_IVS", pokemon->ivs);
                fprintf(f, ",\n");
            }

            if (pokemon->ability_line)
            {
                fprintf(f, "#line %d\n", pokemon->ability_line);
                fprintf(f, "            .ability = ");
                fprint_constant(f, "ABILITY", pokemon->ability);
                fprintf(f, ",\n");
            }

            if (pokemon->level_line)
            {
                fprintf(f, "#line %d\n", pokemon->level_line);
                fprintf(f, "            .lvl = %d,\n", pokemon->level);
            }

            if (pokemon->ball_line)
            {
                fprintf(f, "#line %d\n", pokemon->ball_line);
                fprintf(f, "            .ball = ");
                fprint_constant(f, "BALL", pokemon->ball);
                fprintf(f, ",\n");
            }
            else
            {
                fprintf(f, "            .ball = POKEBALL_COUNT,\n");
            }

            if (pokemon->friendship_line)
            {
                fprintf(f, "#line %d\n", pokemon->friendship_line);
                fprintf(f, "            .friendship = %d,\n", pokemon->friendship);
            }

            if (pokemon->nature_line)
            {
                fprintf(f, "#line %d\n", pokemon->nature_line);
                fprintf(f, "            .nature = ");
                fprint_constant(f, "NATURE", pokemon->nature);
                fprintf(f, ",\n");
            }
            else
            {
                fprintf(f, "            .nature = NATURE_HARDY,\n");
            }

            if (pokemon->shiny_line)
            {
                fprintf(f, "#line %d\n", pokemon->shiny_line);
                fprintf(f, "            .isShiny = ");
                fprint_bool(f, pokemon->shiny);
                fprintf(f, ",\n");
            }

            if (pokemon->dynamax_level_line)
            {
                fprintf(f, "#line %d\n", pokemon->dynamax_level_line);
                fprintf(f, "            .dynamaxLevel = %d,\n", pokemon->dynamax_level);
            }
            else
            {
                fprintf(f, "            .dynamaxLevel = MAX_DYNAMAX_LEVEL,\n");
            }

            if (pokemon->gigantamax_factor_line)
            {
                fprintf(f, "#line %d\n", pokemon->gigantamax_factor_line);
                fprintf(f, "            .gigantamaxFactor = ");
                fprint_bool(f, pokemon->gigantamax_factor);
                fprintf(f, ",\n");
            }

            if (pokemon->dynamax_level_line || pokemon->gigantamax_factor_line)
            {
                fprintf(f, "            .shouldUseDynamax = TRUE,\n");
            }
            else if (pokemon->tera_type_line)
            {
                fprintf(f, "#line %d\n", pokemon->tera_type_line);
                fprintf(f, "            .teraType = ");
                fprint_constant(f, "TYPE", pokemon->tera_type);
                fprintf(f, ",\n");
            }

            if (pokemon->tags_line)
            {
                fprintf(f, "#line %d\n", pokemon->tags_line);
                fprintf(f, "            .tags = ");
                for (int i = 0; i < pokemon->tags_n; i++)
                {
                    if (i > 0)
                        fprintf(f, " | ");
                    fprint_constant(f, "MON_POOL_TAG", pokemon->tags[i]);
                }
                fprintf(f, ",\n");
            }

            if (!is_empty_string(pokemon->pre_status))
            {
                fprintf(f, "#line %d\n", pokemon->pre_status_line);
                fprintf(f, "            .preStatus = ");
                fprint_constant(f, "PRE_STATUS", pokemon->pre_status);
                fprintf(f, ",\n");
            }

            if (pokemon->pre_hp_line)
            {
                fprintf(f, "#line %d\n", pokemon->pre_hp_line);
                fprintf(f, "            .preHp = %d,\n", pokemon->pre_hp);
            }

            if (pokemon->stat_boosts_line)
            {
                fprintf(f, "#line %d\n", pokemon->stat_boosts_line);
                fprintf(f, "            .boosts = &(const struct TrainerMonBoosts) { .stages = { ");
                for (int i = 0; i < 7; i++)
                    fprintf(f, "%d, ", pokemon->stat_boosts[i]);
                fprintf(f, "}, .once = %s", pokemon->boost_once ? "TRUE" : "FALSE");
                if (pokemon->boost_text_line)
                {
                    fprintf(f, ", .text = ");
                    fprint_text(f, pokemon->boost_text);
                }
                fprintf(f, " },\n");
            }

            fprint_pokemon_extra(f, pokemon);

            if (pokemon->moves_n > 0)
            {
                fprintf(f, "            .moves = {\n");
                fprintf(f, "#line %d\n", pokemon->move1_line);
                for (int k = 0; k < pokemon->moves_n; k++)
                {
                    fprintf(f, "                ");
                    fprint_constant(f, "MOVE", pokemon->moves[k]);
                    fprintf(f, ",\n");
                }
                fprintf(f, "            },\n");
            }

            fprintf(f, "            },\n");
        }
        if (is_empty_string(trainer->copy_pool))
            fprintf(f, "        },\n");
        fprintf(f, "    },\n");
    }
}

static void usage(FILE *file, char *argv0)
{
    fprintf(file, "Usage: %s -o <output> <source>\n", argv0);
}

int main(int argc, char *argv[])
{
    int status = 1;
    FILE *source_file = NULL;
    FILE *output_file = NULL;
    unsigned char *source_buffer = NULL;
    struct Parsed parsed = {
        .default_ivs = { 31, 31, 31, 31, 31, 31 },
        .default_level = 100,
    };

    const char *source_path = NULL;
    const char *output_path = NULL;
    const char *real_source_path = NULL;

    int opt;
    while ((opt = getopt(argc, argv, "i:o:")) != -1)
    {
        switch (opt)
        {
        case 'i':
            real_source_path = optarg;
            break;
        case 'o':
            output_path = optarg;
            break;
        default:
            fprintf(stderr, "unknown option '%c'\n", opt);
            usage(stderr, argv[0]);
            goto exit;
        }
    }

    if (!output_path)
    {
        usage(stderr, argv[0]);
        goto exit;
    }

    if (optind != argc - 1)
    {
        usage(stderr, argv[0]);
        goto exit;
    }
    source_path = argv[optind++];

    int source_buffer_n;
    if (strcmp(source_path, "-") == 0)
    {
        source_file = stdin;
        source_path = "<stdin>";

        int source_buffer_c = 4096;
        source_buffer_n = 0;
        for (;;)
        {
            if (!(source_buffer = realloc(source_buffer, source_buffer_c)))
            {
                fprintf(stderr, "could not allocate %d bytes\n", source_buffer_c);
                goto exit;
            }

            source_buffer_n += fread(&source_buffer[source_buffer_n], 1, source_buffer_c - source_buffer_n, source_file);
            if (source_buffer_n < source_buffer_c)
                break;

            source_buffer_c += source_buffer_n / 2; // 1.5x growth rate.
        }
    }
    else
    {
        source_file = fopen(source_path, "r");
        if (source_file == NULL)
        {
            fprintf(stderr, "could not open '%s' for reading\n", source_path);
            goto exit;
        }

        fseek(source_file, 0, SEEK_END);
        long source_buffer_n_ = ftell(source_file);
        if (source_buffer_n_ > INT_MAX)
        {
            fprintf(stderr, "could not read '%s': too big\n", source_path);
            goto exit;
        }

        source_buffer_n = source_buffer_n_;

        if (!(source_buffer = malloc(source_buffer_n)))
        {
            fprintf(stderr, "could not allocate %d bytes\n", source_buffer_n);
            goto exit;
        }
        rewind(source_file);
        if (fread(source_buffer, 1, source_buffer_n, source_file) < source_buffer_n)
        {
            fprintf(stderr, "could not read '%s'\n", source_path);
            goto exit;
        }
    }

    struct Source source = {
        .path = real_source_path ? real_source_path : source_path,
        .buffer = source_buffer,
        .buffer_n = source_buffer_n,
    };
    struct Parser parser = {
        .source = &source,
        .location = { .line = 1, .column = 1 },
        .offset = 0,
    };
    parse(&parser, &parsed);
    if (parser.fatal_error)
    {
        goto exit;
    }

    if (strcmp(output_path, "-") == 0)
    {
        source_file = stdout;
        output_path = "<stdout>";
    }
    else
    {
        output_file = fopen(output_path, "w");
        if (output_file == NULL)
        {
            fprintf(stderr, "could not open '%s' for writing\n", output_path);
            goto exit;
        }
    }
    fprint_trainers(output_path, output_file, &parsed);

    status = 0;

exit:
    if (output_file) fclose(output_file);
    if (parsed.trainers) free(parsed.trainers);
    if (source_buffer) free(source_buffer);
    if (source_file) fclose(source_file);
    return status;
}

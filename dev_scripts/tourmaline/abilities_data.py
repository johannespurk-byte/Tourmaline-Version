# Tourmaline: the new abilities and the reworked old ones.
# A(const, English name, German name, English description, German description, AI rating, effects)
# Effects are tuples (kind, a, b, c, d) with C tokens; see include/tourmaline_abilities.h.

NEW = []
REWORK = {}


def A(c, en, de, desc, desc_de, ai, *fx):
    assert len(en) <= 16, en
    NEW.append(dict(const=c, en=en, de=de, desc=desc, desc_de=desc_de, ai=ai, fx=list(fx)))


def R(c, desc, desc_de, *fx, en=None, de=None, ai=None):
    REWORK[c] = dict(desc=desc, desc_de=desc_de, fx=list(fx), en=en, de=de, ai=ai)


T = lambda t: 'TYPE_' + t
S = {'atk': 'STAT_ATK', 'def': 'STAT_DEF', 'spe': 'STAT_SPEED', 'spa': 'STAT_SPATK', 'spd': 'STAT_SPDEF',
     'acc': 'STAT_ACC', 'eva': 'STAT_EVASION'}

TYPE_DE = {'NORMAL': 'Normal', 'FIRE': 'Feuer', 'WATER': 'Wasser', 'GRASS': 'Pflanzen', 'ELECTRIC': 'Elektro',
           'ICE': 'Eis', 'FIGHTING': 'Kampf', 'POISON': 'Gift', 'GROUND': 'Boden', 'FLYING': 'Flug',
           'PSYCHIC': 'Psycho', 'BUG': 'Käfer', 'ROCK': 'Gestein', 'GHOST': 'Geist', 'DRAGON': 'Drachen',
           'DARK': 'Unlicht', 'STEEL': 'Stahl', 'FAIRY': 'Feen', 'SOUND': 'Sound'}
TYPE_EN = {k: k.capitalize() for k in TYPE_DE}
STAT_DE = {'atk': 'Angriff', 'def': 'Verteidigung', 'spe': 'Initiative', 'spa': 'Sp.-Angriff',
           'spd': 'Sp.-Verteidigung', 'acc': 'Genauigkeit', 'eva': 'Fluchtwert'}
STAT_EN = {'atk': 'Attack', 'def': 'Defense', 'spe': 'Speed', 'spa': 'Sp. Atk', 'spd': 'Sp. Def',
           'acc': 'accuracy', 'eva': 'evasion'}

# ---------------------------------------------------------------- entry: lower the foes' stats
for c, en, de, st, st2 in (
        ('MIND_MENACE', 'Mind Menace', 'Geistbedroher', 'spa', None),
        ('CHILLING_GAZE', 'Chilling Gaze', 'Kälteblick', 'spe', None),
        ('CRUSHING_GLARE', 'Crushing Glare', 'Brechblick', 'def', None),
        ('HEX_GLARE', 'Hex Glare', 'Fluchblick', 'spd', None),
        ('DAZZLE_GLOW', 'Dazzle Glow', 'Blendschein', 'acc', None),
        ('DREAD_AURA', 'Dread Aura', 'Grauensaura', 'atk', 'spa')):
    if st2:
        A(c, en, de, 'Lowers foes\' Atk and Sp. Atk.', 'Senkt Angriff und Sp.-Angriff der Gegner beim Eintreten.', 9,
          ('TMA_ENTRY_LOWER', S[st], S[st2]))
    else:
        A(c, en, de, 'Lowers the foes\' %s.' % STAT_EN[st], 'Senkt beim Eintreten %s der Gegner.' % ('die ' + STAT_DE[st] if st in ('def', 'spd', 'spe', 'acc') else 'den ' + STAT_DE[st]), 7,
          ('TMA_ENTRY_LOWER', S[st], '0'))

# ---------------------------------------------------------------- entry: raise own stat
for c, en, de, st in (('ARCANE_SPARK', 'Arcane Spark', 'Arkanfunke', 'spa'),
                      ('WARD_SPIRIT', 'Ward Spirit', 'Schutzgeist', 'spd'),
                      ('SPRINT_START', 'Sprint Start', 'Startsprint', 'spe')):
    A(c, en, de, 'Ups %s on entry.' % STAT_EN[st], 'Erhöht beim Eintreten %s.' % ('die ' + STAT_DE[st] if st in ('spd', 'spe') else 'den ' + STAT_DE[st]), 6,
      ('TMA_ENTRY_RAISE', S[st], '1'))

# ---------------------------------------------------------------- type power x1.5
for c, en, de, t in (('PURE_FORCE', 'Pure Force', 'Urkraft', 'NORMAL'),
                     ('KINDLING', 'Kindling', 'Glutherz', 'FIRE'),
                     ('TIDAL_HEART', 'Tidal Heart', 'Gezeitenherz', 'WATER'),
                     ('VERDANT_HEART', 'Verdant Heart', 'Grünherz', 'GRASS'),
                     ('FROST_HEART', 'Frost Heart', 'Frostherz', 'ICE'),
                     ('MARTIAL_SPIRIT', 'Martial Spirit', 'Kampfgeist', 'FIGHTING'),
                     ('VENOM_GLAND', 'Venom Gland', 'Giftdrüse', 'POISON'),
                     ('BEDROCK_POWER', 'Bedrock Power', 'Bodenkraft', 'GROUND'),
                     ('SKY_LORD', 'Sky Lord', 'Himmelsherr', 'FLYING'),
                     ('PSI_FOCUS', 'Psi Focus', 'Psi-Fokus', 'PSYCHIC'),
                     ('HIVE_MIND', 'Hive Mind', 'Schwarmgeist', 'BUG'),
                     ('SPECTRAL_HEART', 'Spectral Heart', 'Geisterherz', 'GHOST'),
                     ('SHADOW_HEART', 'Shadow Heart', 'Schattenherz', 'DARK'),
                     ('FAE_HEART', 'Fae Heart', 'Feenherz', 'FAIRY'),
                     ('RESONANCE', 'Resonance', 'Resonanz', 'SOUND')):
    A(c, en, de, 'Powers up %s moves.' % TYPE_EN[t], 'Stärkt %s-Attacken um 50 %%.' % TYPE_DE[t], 7,
      ('TMA_TYPE_POWER', T(t), '150'))

# ---------------------------------------------------------------- pinch (like Blaze)
for c, en, de, t in (('LAST_STAND', 'Last Stand', 'Letzter Halt', 'NORMAL'),
                     ('OVERCHARGE', 'Overcharge', 'Überladung', 'ELECTRIC'),
                     ('PERMAFROST', 'Permafrost', 'Permafrost', 'ICE'),
                     ('IRON_WILL', 'Iron Will', 'Eiserner Wille', 'FIGHTING'),
                     ('TOXIC_RAGE', 'Toxic Rage', 'Giftzorn', 'POISON'),
                     ('LANDSLIDE', 'Landslide', 'Erdrutsch', 'GROUND'),
                     ('UPDRAFT', 'Updraft', 'Aufwind', 'FLYING'),
                     ('MIND_SURGE', 'Mind Surge', 'Geistesflut', 'PSYCHIC'),
                     ('BEDROCK', 'Bedrock', 'Grundfels', 'ROCK'),
                     ('PHANTOM_RAGE', 'Phantom Rage', 'Phantomzorn', 'GHOST'),
                     ('WYRM_FURY', 'Wyrm Fury', 'Drachenzorn', 'DRAGON'),
                     ('NIGHT_FURY', 'Night Fury', 'Nachtzorn', 'DARK'),
                     ('FORGE_HEART', 'Forge Heart', 'Schmiedeherz', 'STEEL'),
                     ('FAE_FURY', 'Fae Fury', 'Feenzorn', 'FAIRY'),
                     ('CRESCENDO', 'Crescendo', 'Crescendo', 'SOUND')):
    A(c, en, de, '%s moves up, more in a pinch.' % TYPE_EN[t],
      '%s-Attacken +30 %%, unter halben KP +80 %%.' % TYPE_DE[t], 6, ('TMA_PINCH', T(t)))

# ---------------------------------------------------------------- -ate
for c, en, de, t in (('PYROLATE', 'Pyrolate', 'Feuerhaut', 'FIRE'),
                     ('HYDROLATE', 'Hydrolate', 'Wasserhaut', 'WATER'),
                     ('FLORALATE', 'Floralate', 'Blatthaut', 'GRASS'),
                     ('BRAWLIZE', 'Brawlize', 'Kampfhaut', 'FIGHTING'),
                     ('TOXILATE', 'Toxilate', 'Gifthaut', 'POISON'),
                     ('TERRALATE', 'Terralate', 'Erdhaut', 'GROUND'),
                     ('PSYCHILATE', 'Psychilate', 'Psychohaut', 'PSYCHIC'),
                     ('INSECTIZE', 'Insectize', 'Käferhaut', 'BUG'),
                     ('PETRILATE', 'Petrilate', 'Steinhaut', 'ROCK'),
                     ('SPECTRATE', 'Spectrate', 'Geisterhaut', 'GHOST'),
                     ('UMBRATE', 'Umbrate', 'Schattenhaut', 'DARK'),
                     ('METALLIZE', 'Metallize', 'Stahlhaut', 'STEEL'),
                     ('SONATE', 'Sonate', 'Klanghaut', 'SOUND')):
    A(c, en, de, 'Normal moves become %s.' % TYPE_EN[t],
      'Normal-Attacken werden zu %s-Attacken (+20 %%).' % TYPE_DE[t], 8, ('TMA_ATE', T(t)))

# ---------------------------------------------------------------- absorb and heal
for c, en, de, t in (('EMBER_EATER', 'Ember Eater', 'Glutschlucker', 'FIRE'),
                     ('ICE_EATER', 'Ice Eater', 'Eisschlucker', 'ICE'),
                     ('VENOM_EATER', 'Venom Eater', 'Giftschlucker', 'POISON'),
                     ('MIND_EATER', 'Mind Eater', 'Geistschlucker', 'PSYCHIC'),
                     ('BUG_EATER', 'Bug Eater', 'Käferfresser', 'BUG'),
                     ('ROCK_EATER', 'Rock Eater', 'Steinfresser', 'ROCK'),
                     ('SOUL_EATER', 'Soul Eater', 'Seelenfresser', 'GHOST'),
                     ('SHADOW_EATER', 'Shadow Eater', 'Schattenfresser', 'DARK'),
                     ('FAE_EATER', 'Fae Eater', 'Feenfresser', 'FAIRY'),
                     ('ECHO_EATER', 'Echo Eater', 'Echoschlucker', 'SOUND'),
                     ('DRAGON_EATER', 'Dragon Eater', 'Drachenfresser', 'DRAGON'),
                     ('METAL_EATER', 'Metal Eater', 'Metallfresser', 'STEEL')):
    A(c, en, de, 'Heals if hit by %s moves.' % TYPE_EN[t],
      '%s-Attacken heilen statt zu schaden.' % TYPE_DE[t], 7, ('TMA_ABSORB_HEAL', T(t)))

# ---------------------------------------------------------------- absorb and raise
for c, en, de, t, st in (('FIRE_CATCHER', 'Fire Catcher', 'Feuerfänger', 'FIRE', 'spa'),
                         ('ICE_CATCHER', 'Ice Catcher', 'Eisfänger', 'ICE', 'spd'),
                         ('COUNTERFORCE', 'Counterforce', 'Gegenkraft', 'FIGHTING', 'atk'),
                         ('VENOM_SIPHON', 'Venom Siphon', 'Giftsauger', 'POISON', 'spa'),
                         ('WIND_CATCHER', 'Wind Catcher', 'Windfänger', 'FLYING', 'spe'),
                         ('MIND_SHIELD', 'Mind Shield', 'Geistschild', 'PSYCHIC', 'spd'),
                         ('ROCK_CATCHER', 'Rock Catcher', 'Steinfänger', 'ROCK', 'def'),
                         ('LEAF_CATCHER', 'Leaf Catcher', 'Blattfänger', 'GRASS', 'spa')):
    A(c, en, de, '%s moves up its %s.' % (TYPE_EN[t], STAT_EN[st]),
      '%s-Attacken wirkungslos, erhöhen %s.' % (TYPE_DE[t], STAT_DE[st]), 7,
      ('TMA_ABSORB_STAT', T(t), S[st], '1'))

# ---------------------------------------------------------------- contact: status on the attacker
for c, en, de, eff, ch, n_en, n_de in (
        ('RINGING_BODY', 'Ringing Body', 'Dröhnkörper', 'MOVE_EFFECT_DAZE', 30, 'daze', 'benommen machen'),
        ('FROST_BODY', 'Frost Body', 'Frostkörper', 'MOVE_EFFECT_FROSTBITE', 30, 'frostbite', 'Erfrierungen geben'),
        ('DROWSY_FUR', 'Drowsy Fur', 'Schlummerfell', 'MOVE_EFFECT_SLEEP', 20, 'sleep', 'einschläfern'),
        ('DIZZY_BODY', 'Dizzy Body', 'Wirrkörper', 'MOVE_EFFECT_CONFUSION', 30, 'confuse', 'verwirren'),
        ('TOXIN_SPINES', 'Toxin Spines', 'Toxinstachel', 'MOVE_EFFECT_TOXIC', 30, 'badly poison', 'schwer vergiften')):
    A(c, en, de, 'Contact may %s.' % n_en, 'Kontakt kann den Angreifer %s.' % n_de, 5,
      ('TMA_CONTACT_STATUS', eff, str(ch)))
for c, en, de, st in (('STICKY_SLIME', 'Sticky Slime', 'Klebschleim', 'atk'),
                      ('CORROSIVE_SKIN', 'Corrosive Skin', 'Ätzhaut', 'def'),
                      ('MUDDLE_FUR', 'Muddle Fur', 'Wirrfell', 'spa')):
    A(c, en, de, 'Contact lowers %s.' % STAT_EN[st],
      'Kontakt senkt %s des Angreifers.' % ('die ' + STAT_DE[st] if st == 'def' else 'den ' + STAT_DE[st]), 5,
      ('TMA_CONTACT_DROP', S[st]))

# ---------------------------------------------------------------- own hits: status
for c, en, de, eff, ch, flag, d_en, d_de in (
        ('EMBER_TOUCH', 'Ember Touch', 'Glutgriff', 'MOVE_EFFECT_BURN', 30, 'TMF_CONTACT', 'Contact may burn.', 'Kontakt-Attacken können verbrennen.'),
        ('SHOCK_TOUCH', 'Shock Touch', 'Schockgriff', 'MOVE_EFFECT_PARALYSIS', 30, 'TMF_CONTACT', 'Contact may paralyze.', 'Kontakt-Attacken können paralysieren.'),
        ('FROST_TOUCH', 'Frost Touch', 'Frostgriff', 'MOVE_EFFECT_FROSTBITE', 30, 'TMF_CONTACT', 'Contact may frostbite.', 'Kontakt-Attacken können Erfrierungen geben.'),
        ('DAZE_TOUCH', 'Daze Touch', 'Dröhngriff', 'MOVE_EFFECT_DAZE', 30, 'TMF_CONTACT', 'Contact may daze.', 'Kontakt-Attacken können benommen machen.'),
        ('LULL_TOUCH', 'Lull Touch', 'Schlafgriff', 'MOVE_EFFECT_SLEEP', 15, 'TMF_CONTACT', 'Contact may cause sleep.', 'Kontakt-Attacken können einschläfern.'),
        ('DIZZY_TOUCH', 'Dizzy Touch', 'Wirrgriff', 'MOVE_EFFECT_CONFUSION', 30, 'TMF_CONTACT', 'Contact may confuse.', 'Kontakt-Attacken können verwirren.'),
        ('DEAFENING', 'Deafening', 'Ohrenbetäuber', 'MOVE_EFFECT_DAZE', 30, 'TMF_SOUND', 'Sound moves may daze.', 'Sound-Attacken können benommen machen.'),
        ('VENOM_JAWS', 'Venom Jaws', 'Giftkiefer', 'MOVE_EFFECT_POISON', 50, 'TMF_BITE', 'Bites may poison.', 'Biss-Attacken können vergiften.'),
        ('SEARING_BLADE', 'Searing Blade', 'Glutklinge', 'MOVE_EFFECT_BURN', 30, 'TMF_SLICE', 'Slashes may burn.', 'Schneide-Attacken können verbrennen.'),
        ('THUNDER_FIST', 'Thunder Fist', 'Donnerhand', 'MOVE_EFFECT_PARALYSIS', 30, 'TMF_PUNCH', 'Punches may paralyze.', 'Schlag-Attacken können paralysieren.'),
        ('VENOM_TIP', 'Venom Tip', 'Giftspitze', 'MOVE_EFFECT_POISON', 40, 'TMF_STAB', 'Stabs may poison.', 'Stich-Attacken können vergiften.')):
    A(c, en, de, d_en, d_de, 6, ('TMA_HIT_STATUS', eff, str(ch), flag))

# ---------------------------------------------------------------- when hit: raise a stat
for c, en, de, cond, st, n, d, d_en, d_de in (
        ('RESILIENCE', 'Resilience', 'Widerstand', 'TMH_ANY', 'spd', 1, '0', 'Hits up its Sp. Def.', 'Treffer erhöhen die Sp.-Verteidigung.'),
        ('GRUDGE_FURY', 'Grudge Fury', 'Grollwut', 'TMH_PHYSICAL', 'atk', 1, '0', 'Physical hits up Attack.', 'Physische Treffer erhöhen den Angriff.'),
        ('SPELL_ECHO', 'Spell Echo', 'Zauberecho', 'TMH_SPECIAL', 'spa', 1, '0', 'Special hits up Sp. Atk.', 'Spezielle Treffer erhöhen den Sp.-Angriff.'),
        ('FLIGHT_REFLEX', 'Flight Reflex', 'Fluchtreflex', 'TMH_ANY', 'spe', 1, '0', 'Hits up its Speed.', 'Treffer erhöhen die Initiative.'),
        ('COMEBACK', 'Comeback', 'Comeback', 'TMH_SUPER_EFFECTIVE', 'atk', 1, 'STAT_SPATK', 'Super hits up Atk & Sp. Atk.', 'Sehr effektive Treffer erhöhen Angriff und Sp.-Angriff.'),
        ('HAUNTED', 'Haunted', 'Spukgeist', 'TMH_TYPE', 'spa', 1, 'TYPE_GHOST', 'Ghost hits up Sp. Atk.', 'Geist-Treffer erhöhen den Sp.-Angriff.'),
        ('IRON_HIDE', 'Iron Hide', 'Eisenhaut', 'TMH_TYPE', 'def', 2, 'TYPE_FIGHTING', 'Fighting hits up Defense.', 'Kampf-Treffer erhöhen die Verteidigung stark.'),
        ('FAE_SPITE', 'Fae Spite', 'Feentrotz', 'TMH_TYPE', 'atk', 1, 'TYPE_FAIRY', 'Fairy hits up Attack.', 'Feen-Treffer erhöhen den Angriff.'),
        ('HOT_FOOT', 'Hot Foot', 'Heißfuß', 'TMH_TYPE', 'spe', 1, 'TYPE_FIRE', 'Fire hits up Speed.', 'Feuer-Treffer erhöhen die Initiative.'),
        ('FROST_ARMOR', 'Frost Armor', 'Frostpanzer', 'TMH_TYPE', 'def', 1, 'TYPE_ICE', 'Ice hits up Defense.', 'Eis-Treffer erhöhen die Verteidigung.'),
        ('CONDUCTOR', 'Conductor', 'Leiter', 'TMH_TYPE', 'spa', 1, 'TYPE_ELECTRIC', 'Electric hits up Sp. Atk.', 'Elektro-Treffer erhöhen den Sp.-Angriff.'),
        ('SLIPSTREAM', 'Slipstream', 'Strömung', 'TMH_TYPE', 'spe', 1, 'TYPE_WATER', 'Water hits up Speed.', 'Wasser-Treffer erhöhen die Initiative.'),
        ('ANTIBODIES', 'Antibodies', 'Abwehrkraft', 'TMH_TYPE', 'spd', 1, 'TYPE_POISON', 'Poison hits up Sp. Def.', 'Gift-Treffer erhöhen die Sp.-Verteidigung.'),
        ('RUBBLE_ARMOR', 'Rubble Armor', 'Geröllpanzer', 'TMH_TYPE', 'def', 1, 'TYPE_ROCK', 'Rock hits up Defense.', 'Gestein-Treffer erhöhen die Verteidigung.')):
    A(c, en, de, d_en, d_de, 6, ('TMA_HIT_RAISE', cond, S[st], str(n), d))

# ---------------------------------------------------------------- KO: raise a stat
for c, en, de, st in (('MOMENTUM', 'Momentum', 'Schwung', 'spe'),
                      ('CONQUEROR', 'Conqueror', 'Eroberer', 'def'),
                      ('COMPOSURE', 'Composure', 'Gelassenheit', 'spd')):
    A(c, en, de, 'KOs raise its %s.' % STAT_EN[st],
      'Besiegt es ein Ziel, steigt %s.' % ('die ' + STAT_DE[st]), 7, ('TMA_KO_RAISE', S[st]))

# ---------------------------------------------------------------- end of turn: raise a stat
for c, en, de, st, cond, w_en, w_de in (
        ('SAND_FORTRESS', 'Sand Fortress', 'Sandfestung', 'def', 'TMC_SAND', 'sand', 'Sandsturm'),
        ('SNOW_MANTLE', 'Snow Mantle', 'Schneemantel', 'spd', 'TMC_SNOW', 'snow', 'Schnee'),
        ('SOLAR_CHARGE', 'Solar Charge', 'Solarladung', 'spa', 'TMC_SUN', 'sun', 'Sonne'),
        ('STORM_RAGE', 'Storm Rage', 'Sturmzorn', 'atk', 'TMC_RAIN', 'rain', 'Regen')):
    A(c, en, de, 'Ups %s each turn in %s.' % (STAT_EN[st], w_en),
      'Bei %s steigt jede Runde %s.' % (w_de, 'die ' + STAT_DE[st] if st in ('def', 'spd') else 'der ' + STAT_DE[st]), 7,
      ('TMA_ENDTURN_RAISE', S[st], cond))
A('INNER_CALM', 'Inner Calm', 'Innere Ruhe', 'Ups Sp. Def every turn.', 'Erhöht jede Runde die Sp.-Verteidigung.', 8,
  ('TMA_ENDTURN_RAISE', 'STAT_SPDEF', 'TMC_ALWAYS'))

# ---------------------------------------------------------------- end of turn: heal
for c, en, de, cond, div, d_en, d_de in (
        ('SUN_BATHER', 'Sun Bather', 'Sonnenbad', 'TMC_SUN', 16, 'Heals a little in sun.', 'Heilt bei Sonne jede Runde etwas KP.'),
        ('SAND_BATHER', 'Sand Bather', 'Sandbad', 'TMC_SAND', 16, 'Heals a little in sand.', 'Heilt im Sandsturm jede Runde etwas KP.'),
        ('REGROWTH', 'Regrowth', 'Nachwuchs', 'TMC_ALWAYS', 16, 'Heals a little each turn.', 'Heilt jede Runde etwas KP.'),
        ('STUBBORN', 'Stubborn', 'Sturkopf', 'TMC_STATUSED', 8, 'Heals while statused.', 'Heilt mit Statusproblem jede Runde KP.'),
        ('MIST_BLOOM', 'Mist Bloom', 'Nebelblüte', 'TMC_M_TERRAIN', 8, 'Heals on Misty Terrain.', 'Heilt auf Nebelfeld jede Runde KP.'),
        ('SECOND_WIND', 'Second Wind', 'Zweite Luft', 'TMC_LOW_HP', 8, 'Heals when below half HP.', 'Heilt unter halben KP jede Runde KP.')):
    A(c, en, de, d_en, d_de, 6, ('TMA_ENDTURN_HEAL', cond, str(div)))

# ---------------------------------------------------------------- priority at full HP
for c, en, de, mode, what, d_en, d_de in (
        ('LIVE_WIRE', 'Live Wire', 'Hochspannung', '0', 'TYPE_ELECTRIC', 'Electric', 'Elektro'),
        ('RIPTIDE', 'Riptide', 'Sog', '0', 'TYPE_WATER', 'Water', 'Wasser'),
        ('SKITTER', 'Skitter', 'Krabbler', '0', 'TYPE_BUG', 'Bug', 'Käfer'),
        ('FIRST_STRIKE', 'First Strike', 'Erstschlag', '0', 'TYPE_FIGHTING', 'Fighting', 'Kampf'),
        ('COLD_SNAP', 'Cold Snap', 'Kälteeinbruch', '0', 'TYPE_ICE', 'Ice', 'Eis'),
        ('OVERTURE', 'Overture', 'Ouvertüre', '1', 'TMF_SOUND', 'Sound', 'Sound'),
        ('FAE_STEP', 'Fae Step', 'Feenschritt', '0', 'TYPE_FAIRY', 'Fairy', 'Feen'),
        ('PHANTOM_STEP', 'Phantom Step', 'Phantomschritt', '0', 'TYPE_GHOST', 'Ghost', 'Geist')):
    A(c, en, de, '%s moves first at full HP.' % d_en,
      'Bei vollen KP: %s-Attacken mit Vorrang.' % d_de, 8, ('TMA_PRIORITY', mode, what, 'TMC_FULL_HP'))

# ---------------------------------------------------------------- stat multipliers
for c, en, de, st, pct, cond, d_en, d_de in (
        ('FIERY_WILL', 'Fiery Will', 'Feuerwille', 'spa', 150, 'TMC_STATUSED', 'Sp. Atk up if statused.', 'Mit Statusproblem: Sp.-Angriff +50 %.'),
        ('SAND_ARMOR', 'Sand Armor', 'Sandpanzer', 'def', 150, 'TMC_SAND', 'Defense up in sand.', 'Im Sandsturm: Verteidigung +50 %.'),
        ('RAIN_VEIL', 'Rain Veil', 'Regenschleier', 'spd', 150, 'TMC_RAIN', 'Sp. Def up in rain.', 'Bei Regen: Sp.-Verteidigung +50 %.'),
        ('STORM_MIND', 'Storm Mind', 'Sturmgeist', 'spa', 150, 'TMC_RAIN', 'Sp. Atk up in rain.', 'Bei Regen: Sp.-Angriff +50 %.'),
        ('SUN_STRENGTH', 'Sun Strength', 'Sonnenstärke', 'atk', 150, 'TMC_SUN', 'Attack up in sun.', 'Bei Sonne: Angriff +50 %.'),
        ('FROST_FURY', 'Frost Fury', 'Frostwut', 'atk', 150, 'TMC_SNOW', 'Attack up in snow.', 'Bei Schnee: Angriff +50 %.'),
        ('SAND_SAGE', 'Sand Sage', 'Sandweiser', 'spa', 150, 'TMC_SAND', 'Sp. Atk up in sand.', 'Im Sandsturm: Sp.-Angriff +50 %.'),
        ('MIND_RUSH', 'Mind Rush', 'Geistesblitz', 'spe', 200, 'TMC_P_TERRAIN', 'Speed up on Psychic field.', 'Auf Psychofeld: Initiative verdoppelt.'),
        ('MIST_DANCER', 'Mist Dancer', 'Nebeltänzer', 'spe', 200, 'TMC_M_TERRAIN', 'Speed up on Misty field.', 'Auf Nebelfeld: Initiative verdoppelt.'),
        ('MEADOW_RUSH', 'Meadow Rush', 'Wiesenläufer', 'spe', 200, 'TMC_G_TERRAIN', 'Speed up on Grassy field.', 'Auf Grasfeld: Initiative verdoppelt.'),
        ('FULL_VIGOR', 'Full Vigor', 'Vollkraft', 'atk', 130, 'TMC_FULL_HP', 'Attack up at full HP.', 'Bei vollen KP: Angriff +30 %.'),
        ('CLEAR_MIND', 'Clear Mind', 'Klarer Geist', 'spa', 130, 'TMC_FULL_HP', 'Sp. Atk up at full HP.', 'Bei vollen KP: Sp.-Angriff +30 %.'),
        ('LAST_BASTION', 'Last Bastion', 'Bollwerk', 'def', 150, 'TMC_LOW_HP', 'Defense up in a pinch.', 'Unter halben KP: Verteidigung +50 %.'),
        ('LAST_WARD', 'Last Ward', 'Letzte Wehr', 'spd', 150, 'TMC_LOW_HP', 'Sp. Def up in a pinch.', 'Unter halben KP: Sp.-Verteidigung +50 %.'),
        ('ESCAPE_ARTIST', 'Escape Artist', 'Ausbrecher', 'spe', 150, 'TMC_LOW_HP', 'Speed up in a pinch.', 'Unter halben KP: Initiative +50 %.'),
        ('RAGE_MODE', 'Rage Mode', 'Raserei', 'atk', 150, 'TMC_LOW_HP', 'Attack up in a pinch.', 'Unter halben KP: Angriff +50 %.'),
        ('DESPERATION', 'Desperation', 'Verzweiflung', 'spa', 150, 'TMC_LOW_HP', 'Sp. Atk up in a pinch.', 'Unter halben KP: Sp.-Angriff +50 %.'),
        ('IRON_MIND', 'Iron Mind', 'Eisengeist', 'spd', 150, 'TMC_STATUSED', 'Sp. Def up if statused.', 'Mit Statusproblem: Sp.-Verteidigung +50 %.'),
        ('WEATHER_RIDER', 'Weather Rider', 'Wetterreiter', 'spe', 150, 'TMC_ANY_WEATHER', 'Speed up in any weather.', 'Bei jedem Wetter: Initiative +50 %.'),
        ('FIELD_LORD', 'Field Lord', 'Feldherr', 'atk', 130, 'TMC_ANY_TERRAIN', 'Attack up on any field.', 'Auf jedem Feld: Angriff +30 %.'),
        ('THICK_HIDE', 'Thick Hide', 'Dickfell', 'spd', 130, 'TMC_ALWAYS', 'Raises Sp. Def.', 'Erhöht die Sp.-Verteidigung um 30 %.'),
        ('STURDY_SHELL', 'Sturdy Shell', 'Panzerschale', 'def', 130, 'TMC_ALWAYS', 'Raises Defense.', 'Erhöht die Verteidigung um 30 %.'),
        ('FLEET_FOOT', 'Fleet Foot', 'Flinkfuß', 'spe', 130, 'TMC_ALWAYS', 'Raises Speed.', 'Erhöht die Initiative um 30 %.')):
    A(c, en, de, d_en, d_de, 7, ('TMA_STAT_MULT', S[st], str(pct), cond))
A('MYSTIC_AURA', 'Mystic Aura', 'Mystikaura', 'Ups Sp. Atk and Sp. Def.', 'Sp.-Angriff und Sp.-Verteidigung +20 %.', 7,
  ('TMA_STAT_MULT', 'STAT_SPATK', '120', 'TMC_ALWAYS'), ('TMA_STAT_MULT', 'STAT_SPDEF', '120', 'TMC_ALWAYS'))
A('BRAWN', 'Brawn', 'Muskelkraft', 'Ups Attack and Defense.', 'Angriff und Verteidigung +20 %.', 7,
  ('TMA_STAT_MULT', 'STAT_ATK', '120', 'TMC_ALWAYS'), ('TMA_STAT_MULT', 'STAT_DEF', '120', 'TMC_ALWAYS'))

# ---------------------------------------------------------------- type resistances
for c, en, de, t1, t2 in (('ROCK_HIDE', 'Rock Hide', 'Felsfell', 'FIGHTING', 'ROCK'),
                          ('GROUNDING', 'Grounding', 'Erdung', 'ELECTRIC', None),
                          ('SWAMP_HIDE', 'Swamp Hide', 'Sumpfhaut', 'WATER', 'GRASS'),
                          ('ANTIDOTE', 'Antidote', 'Gegengift', 'POISON', None),
                          ('MIND_WARD', 'Mind Ward', 'Geistwehr', 'PSYCHIC', 'GHOST'),
                          ('HOLY_LIGHT', 'Holy Light', 'Heiliges Licht', 'DARK', 'GHOST'),
                          ('MYTHIC_HIDE', 'Mythic Hide', 'Mythenhaut', 'DRAGON', 'FAIRY'),
                          ('WINTER_COAT', 'Winter Coat', 'Winterfell', 'ICE', None),
                          ('HARD_SHELL', 'Hard Shell', 'Hartschale', 'BUG', 'FLYING'),
                          ('SHOCK_ABSORBER', 'Shock Absorber', 'Stoßdämpfer', 'GROUND', None),
                          ('EARMUFFS', 'Earmuffs', 'Ohrenschützer', 'SOUND', None),
                          ('STEAM_HIDE', 'Steam Hide', 'Dampfhaut', 'FIRE', 'WATER')):
    if t2:
        A(c, en, de, 'Halves %s and %s damage.' % (TYPE_EN[t1], TYPE_EN[t2]),
          'Halbiert Schaden von %s- und %s-Attacken.' % (TYPE_DE[t1], TYPE_DE[t2]), 6,
          ('TMA_TYPE_RESIST', T(t1), T(t2), '50'))
    else:
        A(c, en, de, 'Halves %s damage.' % TYPE_EN[t1], 'Halbiert Schaden von %s-Attacken.' % TYPE_DE[t1], 6,
          ('TMA_TYPE_RESIST', T(t1), 'TYPE_NONE', '50'))
A('TOUGH_HIDE', 'Tough Hide', 'Zähe Haut', 'Takes less physical damage.', 'Physischer Schaden -25 %.', 7, ('TMA_CAT_RESIST', '0', '75'))
A('MYSTIC_WARD', 'Mystic Ward', 'Mystikschild', 'Takes less special damage.', 'Spezieller Schaden -25 %.', 7, ('TMA_CAT_RESIST', '1', '75'))
A('WEAK_SPOT', 'Weak Spot', 'Schwachpunkt', 'Super hits deal more.', 'Sehr effektive Treffer +25 % Schaden.', 7, ('TMA_SE_BOOST', '125'))

# ---------------------------------------------------------------- move groups
for c, en, de, flag, pct, d_en, d_de in (
        ('CANNONEER', 'Cannoneer', 'Kanonier', 'TMF_BALL', 150, 'Ups ball and bomb moves.', 'Stärkt Ball- und Bomben-Attacken um 50 %.'),
        ('DANCE_FEVER', 'Dance Fever', 'Tanzfieber', 'TMF_DANCE', 150, 'Ups dance moves.', 'Stärkt Tanz-Attacken um 50 %.'),
        ('GALE_FORCE', 'Gale Force', 'Sturmkraft', 'TMF_WIND', 150, 'Ups wind moves.', 'Stärkt Wind-Attacken um 50 %.'),
        ('LONG_RANGE', 'Long Range', 'Fernkämpfer', 'TMF_NONCONTACT', 130, 'Ups non-contact moves.', 'Stärkt Attacken ohne Kontakt um 30 %.'),
        ('BARRAGE', 'Barrage', 'Trommelfeuer', 'TMF_MULTI', 130, 'Ups multi-hit moves.', 'Stärkt Serien-Attacken um 30 %.'),
        ('AMBUSHER', 'Ambusher', 'Überfall', 'TMF_PRIORITY', 150, 'Ups priority moves.', 'Stärkt Erstschlag-Attacken um 50 %.'),
        ('ARCANE_POWER', 'Arcane Power', 'Arkane Macht', 'TMF_SPECIAL', 120, 'Ups special moves.', 'Stärkt spezielle Attacken um 20 %.'),
        ('BRUTE_FORCE', 'Brute Force', 'Rohe Gewalt', 'TMF_PHYSICAL', 120, 'Ups physical moves.', 'Stärkt physische Attacken um 20 %.')):
    A(c, en, de, d_en, d_de, 7, ('TMA_FLAG_POWER', flag, str(pct)))

# ---------------------------------------------------------------- status immunities
for c, en, de, mask, d_en, d_de in (
        ('THERMAL_SKIN', 'Thermal Skin', 'Thermohaut', 'TMS_BURN | TMS_FROST', 'Blocks burns and frostbite.', 'Schützt vor Verbrennung und Erfrierung.'),
        ('STEADY_NERVES', 'Steady Nerves', 'Starke Nerven', 'TMS_PARA | TMS_DAZE', 'Blocks paralysis and daze.', 'Schützt vor Paralyse und Benommenheit.'),
        ('CLEAN_BLOOD', 'Clean Blood', 'Reines Blut', 'TMS_POISON | TMS_SLEEP', 'Blocks poison and sleep.', 'Schützt vor Vergiftung und Schlaf.'),
        ('PURE_SPIRIT', 'Pure Spirit', 'Reiner Geist', 'TMS_ALL', 'Blocks all status problems.', 'Schützt vor allen Statusproblemen.'),
        ('DEEP_CALM', 'Deep Calm', 'Tiefe Ruhe', 'TMS_DAZE | TMS_SLEEP', 'Blocks daze and sleep.', 'Schützt vor Benommenheit und Schlaf.')):
    A(c, en, de, d_en, d_de, 5, ('TMA_STATUS_IMMUNE', mask))

# ---------------------------------------------------------------- reworked old abilities
R('HONEY_GATHER', 'Heals HP every turn.', 'Nascht Honig: heilt jede Runde KP und sammelt Honig.',
  ('TMA_ENDTURN_HEAL', 'TMC_ALWAYS', '12'), ('TMA_STAT_MULT', 'STAT_SPDEF', '120', 'TMC_ALWAYS'), ai=6)
R('RUN_AWAY', 'Faster when in a pinch.', 'Flucht klappt immer. Unter halben KP: Initiative +50 %.',
  ('TMA_STAT_MULT', 'STAT_SPEED', '150', 'TMC_LOW_HP'), ai=4)
R('ILLUMINATE', 'Lowers foes\' accuracy.', 'Blendet beim Eintreten: senkt die Genauigkeit der Gegner.',
  ('TMA_ENTRY_LOWER', 'STAT_ACC', '0'), ai=5)
R('BALL_FETCH', 'Ups ball and bomb moves.', 'Stärkt Ball- und Bomben-Attacken und holt Bälle zurück.',
  ('TMA_FLAG_POWER', 'TMF_BALL', '150'), ai=5)
R('STENCH', 'Ups Poison moves.', 'Kann Ziele zurückschrecken lassen. Gift-Attacken +30 %.',
  ('TMA_TYPE_POWER', 'TYPE_POISON', '130'), ai=4)
R('KLUTZ', 'No item, but stronger.', 'Kann keine Items nutzen, dafür Angriff und Sp.-Angriff +30 %.',
  ('TMA_STAT_MULT', 'STAT_ATK', '130', 'TMC_ALWAYS'), ('TMA_STAT_MULT', 'STAT_SPATK', '130', 'TMC_ALWAYS'), ai=5)
R('DEFEATIST', 'Speed doubles in a pinch.', 'Unter halben KP: Initiative verdoppelt.',
  ('TMA_STAT_MULT', 'STAT_SPEED', '200', 'TMC_LOW_HP'), ai=5)
R('FOREWARN', 'Sp. Atk up at full HP.', 'Warnt vor Attacken. Bei vollen KP: Sp.-Angriff +30 %.',
  ('TMA_STAT_MULT', 'STAT_SPATK', '130', 'TMC_FULL_HP'), ai=5)
R('ANTICIPATION', 'Raises Sp. Def.', 'Spürt Gefahren. Sp.-Verteidigung +30 %.',
  ('TMA_STAT_MULT', 'STAT_SPDEF', '130', 'TMC_ALWAYS'), ai=5)
R('HEAVY_METAL', 'Heavy and tougher.', 'Verdoppelt das Gewicht. Verteidigung +30 %.',
  ('TMA_STAT_MULT', 'STAT_DEF', '130', 'TMC_ALWAYS'), ai=5)
R('LIGHT_METAL', 'Light and faster.', 'Halbiert das Gewicht. Initiative +30 %.',
  ('TMA_STAT_MULT', 'STAT_SPEED', '130', 'TMC_ALWAYS'), ai=5)
R('HEALER', 'Heals itself each turn.', 'Heilt jede Runde KP und kann Partner kurieren.',
  ('TMA_ENDTURN_HEAL', 'TMC_ALWAYS', '16'), ai=5)
R('LEAF_GUARD', 'Heals and guards in sun.', 'Bei Sonne: kein Statusproblem und KP-Heilung.',
  ('TMA_ENDTURN_HEAL', 'TMC_SUN', '8'), ai=5)
R('BIG_PECKS', 'Ups Flying moves.', 'Verteidigung kann nicht sinken. Flug-Attacken +30 %.',
  ('TMA_TYPE_POWER', 'TYPE_FLYING', '130'), ai=5)
R('TANGLED_FEET', 'Faster when confused.', 'Verwirrt: Fluchtwert und Initiative +50 %.',
  ('TMA_STAT_MULT', 'STAT_SPEED', '150', 'TMC_CONFUSED'), ai=4)
R('STALL', 'Moves last, but tougher.', 'Handelt zuletzt, dafür Vert. und Sp.-Vert. +30 %.',
  ('TMA_STAT_MULT', 'STAT_DEF', '130', 'TMC_ALWAYS'), ('TMA_STAT_MULT', 'STAT_SPDEF', '130', 'TMC_ALWAYS'), ai=4)
R('PLUS', 'Raises Sp. Atk.', 'Sp.-Angriff +30 %, mit Plus/Minus-Partner noch mehr.',
  ('TMA_STAT_MULT', 'STAT_SPATK', '130', 'TMC_ALWAYS'), ai=5)
R('MINUS', 'Raises Sp. Def.', 'Sp.-Verteidigung +30 %, mit Partner Sp.-Angriff +50 %.',
  ('TMA_STAT_MULT', 'STAT_SPDEF', '130', 'TMC_ALWAYS'), ai=5)
R('DAMP', 'Halves Fire damage.', 'Verhindert Explosionen. Halbiert Feuer-Schaden.',
  ('TMA_TYPE_RESIST', 'TYPE_FIRE', 'TYPE_NONE', '50'), ai=5)
R('MAGMA_ARMOR', 'Halves Ice and Water.', 'Kein Einfrieren. Halbiert Eis- und Wasser-Schaden.',
  ('TMA_TYPE_RESIST', 'TYPE_ICE', 'TYPE_WATER', '50'), ai=5)
R('BATTLE_ARMOR', 'No crits, more Defense.', 'Keine Volltreffer. Verteidigung +20 %.',
  ('TMA_STAT_MULT', 'STAT_DEF', '120', 'TMC_ALWAYS'), ai=5)
R('SHELL_ARMOR', 'No crits, more Sp. Def.', 'Keine Volltreffer. Sp.-Verteidigung +20 %.',
  ('TMA_STAT_MULT', 'STAT_SPDEF', '120', 'TMC_ALWAYS'), ai=5)
R('SUCTION_CUPS', 'Can\'t be forced out.', 'Kann nicht ausgewechselt werden. Verteidigung +20 %.',
  ('TMA_STAT_MULT', 'STAT_DEF', '120', 'TMC_ALWAYS'), ai=4)
R('RIVALRY', 'Stronger vs same gender.', 'Gegen gleiches Geschlecht +25 %, sonst kein Nachteil.')
# Pinch abilities: x1.3 always, x1.8 at or below half HP (handled in C)
R('BLAZE', 'Fire up, more in a pinch.', 'Feuer-Attacken +30 %, unter halben KP +80 %.')
R('TORRENT', 'Water up, more in a pinch.', 'Wasser-Attacken +30 %, unter halben KP +80 %.')
R('OVERGROW', 'Grass up, more in a pinch.', 'Pflanzen-Attacken +30 %, unter halben KP +80 %.')
R('SWARM', 'Bug up, more in a pinch.', 'Käfer-Attacken +30 %, unter halben KP +80 %.')
R('SLOW_START', 'Atk and Speed up early.', 'Fünf Runden lang Angriff und Initiative +50 %.',
  en='Quick Start', de='Schnellstart', ai=7)
R('TRUANT', 'Loafs every second turn.', 'Faulenzt jede zweite Runde, kann dann aber Tagedieb nutzen.')

if __name__ == '__main__':
    print(len(NEW), 'new abilities,', len(REWORK), 'reworked')

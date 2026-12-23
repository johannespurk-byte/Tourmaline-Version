# Tourmaline: the new moves (replace the 80 of new_moves_data.py). Used by rework_new_moves.py.
#
# M(const, English name, German name, type, category P/S/X (X = status), power, accuracy, pp, animation,
#   (English description line 1, line 2), German description, theme moves, **options)
#
# options
#   flags   'contact punch bite slice wind pulse ball sound stab dance'
#   fx      list of secondary effects: ('burn', 30), ('para', n), ('poison', n), ('toxic', n), ('conf', n),
#           ('sleep', n), ('frost', n), ('flinch', n), ('daze', n), ('drop', stat, chance), ('up', stat, chance),
#           ('selfdrop', {stat: stages}), ('trap',), ('throat',)
#   eff     special effect: 'escape', 'press', 'psyshock', 'sucker', 'spin', 'drag', 'revenge', 'facade', 'hp',
#           'beak', 'smack', ('status', STATUS1 mask name), ('se', type), ('dual', type)
#   drain, recoil (percent), crit (1 or 'always'), strikes, multi, prio, spread ('both' foes)
#   status moves: stat=('self'|'foe', {stat: stages}), inflict='DAZE', heal=2, base='MOVE_X' (copy that
#           move's effect), spread
#   lvl     level-up level (default: from power)
#   any     a Sound move that Pokémon of other types can learn too (through their theme moves)

MOVES = []


def M(c, en, de, t, cat, power, acc, pp, anim, desc, desc_de, theme, **opt):
    MOVES.append(dict(const=c, en=en, de=de, type=t, cat=cat, power=power, acc=acc, pp=pp, anim=anim,
                      desc=desc, desc_de=desc_de, theme=theme.split(), opt=opt))


# ================================================================ NORMAL
M('BRACE_SLAM', 'Brace Slam', 'Stemmschlag', 'NORMAL', 'P', 70, 100, 15, 'BodySlam',
  ('Slams into the foe and', 'raises the user\'s Defense.'),
  'Rammt das Ziel und erhöht dabei die Verteidigung des Anwenders.',
  'BODY_SLAM HEADBUTT TAKE_DOWN DEFENSE_CURL', flags='contact', fx=[('up', 'defense', 100)])
M('RAPID_JAB', 'Rapid Jab', 'Blitzstoß', 'NORMAL', 'P', 40, 100, 30, 'MachPunch',
  ('A lightning-fast jab that', 'always strikes first.'),
  'Ein blitzschneller Stoß. Erstschlag garantiert.',
  'QUICK_ATTACK FURY_ATTACK HORN_ATTACK', flags='contact stab', prio=1)
M('COMEBACK_BLOW', 'Comeback Blow', 'Konterhieb', 'NORMAL', 'P', 60, 100, 10, 'Revenge',
  ('Doubles in power if the', 'user was hit this turn.'),
  'Doppelt so stark, wenn der Anwender in dieser Runde getroffen wurde.',
  'COUNTER BIDE REVENGE ENDURE', flags='contact', eff='revenge', prio=-4)
M('LUCKY_SWIPE', 'Lucky Swipe', 'Glückshieb', 'NORMAL', 'P', 70, 100, 20, 'Slash',
  ('A lucky swipe. Critical', 'hits land more easily.'),
  'Ein Glückstreffer mit erhöhter Volltrefferquote.',
  'SLASH FURY_SWIPES SCRATCH PAY_DAY', flags='contact slice', crit=1)
M('HEAVY_TACKLE', 'Heavy Tackle', 'Wuchtrempler', 'NORMAL', 'P', 100, 95, 10, 'TakeDown',
  ('A full-body tackle that', 'also hurts the user.'),
  'Ein wuchtiger Rempler, der auch dem Anwender etwas schadet.',
  'TAKE_DOWN DOUBLE_EDGE BODY_SLAM', flags='contact', recoil=25)
M('FLASH_BEAM', 'Flash Beam', 'Blendstrahl', 'NORMAL', 'S', 80, 100, 10, 'SignalBeam',
  ('A blinding beam. It may', 'lower the foe\'s accuracy.'),
  'Ein greller Strahl. Senkt eventuell die Genauigkeit des Ziels.',
  'SWIFT HYPER_BEAM TRI_ATTACK FLASH', fx=[('drop', 'accuracy', 20)])
M('HIT_AND_RUN', 'Hit and Run', 'Schlagflucht', 'NORMAL', 'P', 60, 100, 20, 'UTurn',
  ('Hits the foe, then the', 'user switches out.'),
  'Trifft das Ziel, danach wechselt der Anwender aus.',
  'QUICK_ATTACK FAKE_OUT U_TURN BATON_PASS', flags='contact', eff='escape')
M('TAIL_LASH', 'Tail Lash', 'Schweifpeitsche', 'NORMAL', 'P', 65, 100, 20, 'Slam',
  ('Lashes with the tail. May', 'lower the foe\'s Defense.'),
  'Peitscht mit dem Schweif. Senkt evtl. die Verteidigung.',
  'TAIL_WHIP SLAM IRON_TAIL', flags='contact', fx=[('drop', 'defense', 50)])

# ================================================================ FIGHTING
M('NERVE_STRIKE', 'Nerve Strike', 'Nervenstich', 'FIGHTING', 'P', 70, 100, 15, 'ForcePalm',
  ('Jabs a nerve point. It', 'may paralyze the foe.'),
  'Trifft einen Nervenpunkt. Kann das Ziel paralysieren.',
  'FORCE_PALM KARATE_CHOP ARM_THRUST', flags='contact stab', fx=[('para', 30)])
M('GUARD_BREAKER', 'Guard Breaker', 'Deckungsbrecher', 'FIGHTING', 'P', 70, 100, 15, 'BrickBreak',
  ('A punch that breaks the', 'foe\'s guard. Lowers Def.'),
  'Ein Schlag, der die Deckung bricht. Senkt die Verteidigung.',
  'BRICK_BREAK KARATE_CHOP CROSS_CHOP ROCK_SMASH', flags='contact punch', fx=[('drop', 'defense', 100)])
M('SPINNING_HEEL', 'Spinning Heel', 'Drehferse', 'FIGHTING', 'P', 85, 95, 10, 'RollingKick',
  ('A spinning heel kick that', 'may make the foe flinch.'),
  'Ein Drehtritt mit der Ferse. Das Ziel schreckt evtl. zurück.',
  'ROLLING_KICK LOW_KICK DOUBLE_KICK JUMP_KICK', flags='contact', fx=[('flinch', 20)])
M('KI_BURST', 'Ki Burst', 'Ki-Explosion', 'FIGHTING', 'S', 120, 100, 5, 'FocusBlast',
  ('Unleashes all inner power.', 'Lowers the user\'s Sp. Atk.'),
  'Entfesselt die ganze innere Kraft. Senkt den eigenen Spezial-Angriff.',
  'AURA_SPHERE FOCUS_BLAST VACUUM_WAVE', fx=[('selfdrop', {'spAtk': 1})])
M('SWEEP_KICK', 'Sweep Kick', 'Fegetritt', 'FIGHTING', 'P', 60, 100, 20, 'LowSweep',
  ('Sweeps the foes\' legs and', 'lowers their Speed.'),
  'Fegt beiden Gegnern die Beine weg und senkt ihre Initiative.',
  'LOW_SWEEP LOW_KICK ROLLING_KICK', flags='contact', spread='both', fx=[('drop', 'speed', 100)])
M('COUNTER_JAB', 'Counter Jab', 'Konterstoß', 'FIGHTING', 'P', 70, 100, 5, 'MachPunch',
  ('Strikes first, but only', 'if the foe will attack.'),
  'Schlägt zuerst zu, aber nur, wenn das Ziel angreifen will.',
  'MACH_PUNCH COUNTER VACUUM_WAVE DETECT', flags='contact punch', eff='sucker', prio=1)
M('GRAPPLE_LOCK', 'Grapple Lock', 'Ringergriff', 'FIGHTING', 'P', 75, 100, 15, 'Submission',
  ('Grapples the foe so it', 'can\'t flee or switch.'),
  'Umklammert das Ziel, sodass es weder fliehen noch wechseln kann.',
  'SUBMISSION SEISMIC_TOSS VITAL_THROW CIRCLE_THROW', flags='contact', fx=[('trap',)])
M('FOOTWORK', 'Footwork', 'Beinarbeit', 'FIGHTING', 'X', 0, 0, 20, 'BulkUp',
  ('Quick footwork that raises', 'Attack and Speed.'),
  'Schnelle Beinarbeit erhöht Angriff und Initiative.',
  'BULK_UP DETECT AGILITY', stat=('self', {'attack': 1, 'speed': 1}), flags='dance', lvl=32)

# ================================================================ FLYING
M('TALON_DIVE', 'Talon Dive', 'Krallensturz', 'FLYING', 'P', 85, 95, 15, 'BraveBird',
  ('Dives with sharp talons.', 'Critical hits land easily.'),
  'Stürzt mit scharfen Krallen herab. Hohe Volltrefferquote.',
  'AERIAL_ACE BRAVE_BIRD WING_ATTACK SKY_ATTACK', flags='contact slice', crit=1)
M('GALE_LASH', 'Gale Lash', 'Böenpeitsche', 'FLYING', 'S', 75, 95, 15, 'Hurricane',
  ('Whips both foes with gales.', 'May lower their Speed.'),
  'Peitscht beide Gegner mit Böen. Senkt evtl. ihre Initiative.',
  'GUST AIR_CUTTER HURRICANE TAILWIND', flags='wind', spread='both', fx=[('drop', 'speed', 20)])
M('SWOOP', 'Swoop', 'Herabstoßen', 'FLYING', 'P', 60, 100, 20, 'Acrobatics',
  ('Swoops down at the foe,', 'then switches out.'),
  'Stößt auf das Ziel herab und wechselt danach aus.',
  'ACROBATICS U_TURN WING_ATTACK', flags='contact', eff='escape')
M('BEAK_SPEAR', 'Beak Spear', 'Schnabelspeer', 'FLYING', 'P', 90, 100, 10, 'DrillPeck',
  ('Spears the foe with the', 'beak. May lower Defense.'),
  'Spießt das Ziel mit dem Schnabel auf. Senkt evtl. die Verteidigung.',
  'DRILL_PECK PECK PLUCK FURY_ATTACK', flags='contact stab', fx=[('drop', 'defense', 20)])
M('FEATHER_VOLLEY', 'Feather Volley', 'Federsalve', 'FLYING', 'P', 25, 100, 20, 'DualWingbeat',
  ('Fires sharp feathers two', 'to five times in a row.'),
  'Feuert zwei- bis fünfmal hintereinander scharfe Federn ab.',
  'WING_ATTACK FEATHER_DANCE DUAL_WINGBEAT', multi=True)
M('DOWNBURST', 'Downburst', 'Fallbö', 'FLYING', 'S', 75, 100, 15, 'Twister',
  ('A crushing downdraft that', 'grounds flying foes.'),
  'Eine wuchtige Fallbö, die fliegende Ziele zu Boden drückt.',
  'GUST TWISTER HURRICANE DEFOG', flags='wind', eff='smack')
M('SOAR', 'Soar', 'Aufsteigen', 'FLYING', 'X', 0, 0, 20, 'Tailwind',
  ('Rises high on the wind to', 'raise Speed and evasion.'),
  'Steigt hoch in die Luft. Erhöht Initiative und Fluchtwert.',
  'TAILWIND AGILITY ROOST', stat=('self', {'speed': 1, 'evasion': 1}), lvl=30)

# ================================================================ POISON
M('VENOM_LANCE', 'Venom Lance', 'Giftlanze', 'POISON', 'P', 90, 100, 10, 'PoisonJab',
  ('A poisonous thrust. It', 'may badly poison the foe.'),
  'Ein giftiger Stoß. Kann das Ziel schwer vergiften.',
  'POISON_JAB POISON_STING TWINEEDLE', flags='contact stab', fx=[('toxic', 20)])
M('CORRODE', 'Corrode', 'Zersetzen', 'POISON', 'S', 70, 100, 15, 'AcidSpray',
  ('An acid that eats metal.', 'Super effective on Steel.'),
  'Eine Säure, die selbst Metall zerfrisst. Sehr effektiv gegen Stahl.',
  'ACID ACID_SPRAY SLUDGE ACID_ARMOR', eff=('se', 'STEEL'))
M('MIASMA', 'Miasma', 'Miasma', 'POISON', 'S', 60, 100, 15, 'Smog',
  ('A toxic cloud that may', 'poison both foes.'),
  'Eine giftige Wolke, die beide Gegner vergiften kann.',
  'SMOG POISON_GAS CLEAR_SMOG', spread='both', fx=[('poison', 30)])
M('VENOM_DRAIN', 'Venom Drain', 'Giftsauger', 'POISON', 'S', 70, 100, 10, 'Venoshock',
  ('Drains the foe with venom.', 'Restores the user\'s HP.'),
  'Saugt das Ziel mit Gift aus und füllt die eigenen KP auf.',
  'VENOSHOCK ABSORB LEECH_LIFE MEGA_DRAIN', drain=50)
M('SLUDGE_SLAM', 'Sludge Slam', 'Schlammhammer', 'POISON', 'P', 95, 90, 10, 'GunkShot',
  ('Slams the foe with sludge.', 'It may poison the foe.'),
  'Schmettert Schlamm auf das Ziel. Kann es vergiften.',
  'GUNK_SHOT POISON_TAIL SLUDGE', flags='contact', fx=[('poison', 30)])
M('STING_BARRAGE', 'Sting Barrage', 'Stachelhagel', 'POISON', 'P', 20, 100, 20, 'PinMissile',
  ('Fires stingers 2-5 times.', 'They may poison the foe.'),
  'Feuert zwei- bis fünfmal Stacheln ab. Diese können vergiften.',
  'TWINEEDLE PIN_MISSILE POISON_STING', flags='stab', multi=True, fx=[('poison', 10)])
M('TOXIC_FUMES', 'Toxic Fumes', 'Giftschwaden', 'POISON', 'X', 0, 90, 15, 'PoisonGas',
  ('Fumes that lower both foes\'', 'Attack and Sp. Atk.'),
  'Giftige Schwaden senken Angriff und Spezial-Angriff beider Gegner.',
  'POISON_GAS SMOG TOXIC', stat=('foe', {'attack': 1, 'spAtk': 1}), spread='both', lvl=28)
M('PLAGUE_BITE', 'Plague Bite', 'Seuchenbiss', 'POISON', 'P', 65, 100, 10, 'PoisonFang',
  ('Doubles in power if the', 'foe has a status problem.'),
  'Doppelt so stark, wenn das Ziel eine Statusveränderung hat.',
  'POISON_FANG BITE CRUNCH', flags='contact bite', eff=('status', 'STATUS1_ANY'))

# ================================================================ GROUND
M('TREMOR_STOMP', 'Tremor Stomp', 'Bebenstampfer', 'GROUND', 'P', 75, 100, 15, 'Bulldoze',
  ('A stomp that shakes the', 'ground. Foe may flinch.'),
  'Ein Stampfer, der den Boden beben lässt. Ziel schreckt evtl. zurück.',
  'STOMP BULLDOZE STOMPING_TANTRUM MAGNITUDE', flags='contact', fx=[('flinch', 30)])
M('DUST_DEVIL', 'Dust Devil', 'Sandhose', 'GROUND', 'S', 75, 95, 15, 'SandTomb',
  ('A whirl of sand. It may', 'lower foes\' accuracy.'),
  'Ein Sandwirbel. Senkt evtl. die Genauigkeit beider Gegner.',
  'SAND_ATTACK SAND_TOMB SANDSTORM', flags='wind', spread='both', fx=[('drop', 'accuracy', 30)])
M('QUICKSAND', 'Quicksand', 'Treibsand', 'GROUND', 'S', 70, 100, 15, 'MudShot',
  ('Sinks the foe in sand so', 'it can\'t flee or switch.'),
  'Lässt das Ziel im Sand versinken. Es kann nicht fliehen oder wechseln.',
  'MUD_SHOT MUD_SLAP SAND_TOMB', fx=[('trap',)])
M('TUNNEL_STRIKE', 'Tunnel Strike', 'Tunnelhieb', 'GROUND', 'P', 60, 100, 20, 'Dig',
  ('Strikes from a tunnel and', 'switches out afterwards.'),
  'Greift aus einem Tunnel an und wechselt danach aus.',
  'DIG MUD_SLAP U_TURN', flags='contact', eff='escape')
M('BEDROCK_PRESS', 'Bedrock Press', 'Felsgrundpresse', 'GROUND', 'P', 80, 100, 10, 'BodyPress',
  ('Presses down with its bulk.', 'Uses Defense, not Attack.'),
  'Drückt mit seinem Gewicht. Nutzt Verteidigung statt Angriff.',
  'IRON_DEFENSE BODY_PRESS HARDEN BULLDOZE', flags='contact', eff='press')
M('EARTH_SPIKE', 'Earth Spike', 'Erdstachel', 'GROUND', 'P', 85, 95, 10, 'DrillRun',
  ('Spikes burst from the earth.', 'Critical hits land easily.'),
  'Stacheln schießen aus der Erde. Hohe Volltrefferquote.',
  'DRILL_RUN HORN_ATTACK SPIKES HORN_DRILL', flags='stab', crit=1)
M('GEO_PULSE', 'Geo Pulse', 'Geopuls', 'GROUND', 'S', 80, 100, 15, 'EarthPower',
  ('A pulse from the earth. It', 'may lower Sp. Def.'),
  'Ein Puls aus der Erde. Senkt evtl. die Spezial-Verteidigung.',
  'EARTH_POWER MUD_BOMB MUD_SHOT', flags='pulse', fx=[('drop', 'spDef', 10)])
M('MUD_ARMOR', 'Mud Armor', 'Schlammpanzer', 'GROUND', 'X', 0, 0, 20, 'MudSport',
  ('Coats itself in hard mud', 'to sharply raise Defense.'),
  'Hüllt sich in harten Schlamm. Erhöht die Verteidigung stark.',
  'MUD_SPORT HARDEN DEFENSE_CURL', stat=('self', {'defense': 2}), lvl=24)

# ================================================================ ROCK
M('BOULDER_TOSS', 'Boulder Toss', 'Brockenwurf', 'ROCK', 'P', 95, 90, 10, 'RockSlide',
  ('Hurls a huge boulder at', 'the foe.'),
  'Schleudert einen riesigen Felsbrocken auf das Ziel.',
  'ROCK_THROW ROCK_SLIDE STONE_EDGE ROCK_TOMB', flags='ball')
M('CRYSTAL_LANCE', 'Crystal Lance', 'Kristalllanze', 'ROCK', 'P', 80, 100, 15, 'StoneEdge',
  ('Pierces with a crystal.', 'Critical hits land easily.'),
  'Durchbohrt das Ziel mit einem Kristall. Hohe Volltrefferquote.',
  'POWER_GEM STONE_EDGE ROCK_POLISH', flags='contact stab', crit=1)
M('GEM_FLASH', 'Gem Flash', 'Juwelblitz', 'ROCK', 'S', 75, 100, 15, 'PowerGem',
  ('Gems flash brightly. It may', 'lower the foe\'s accuracy.'),
  'Juwelen blitzen grell auf. Senkt evtl. die Genauigkeit.',
  'POWER_GEM ANCIENT_POWER', fx=[('drop', 'accuracy', 20)])
M('CLIFF_CHARGE', 'Cliff Charge', 'Klippensturm', 'ROCK', 'P', 120, 100, 5, 'HeadSmash',
  ('A reckless rock-hard charge', 'that also hurts the user.'),
  'Ein steinharter Sturmangriff, der auch dem Anwender schadet.',
  'HEAD_SMASH TAKE_DOWN ROCK_WRECKER', flags='contact', recoil=33)
M('FOSSIL_FANG', 'Fossil Fang', 'Fossilbiss', 'ROCK', 'P', 80, 100, 15, 'Crunch',
  ('Bites with ancient fangs.', 'The foe may flinch.'),
  'Beißt mit uralten Fängen zu. Das Ziel schreckt evtl. zurück.',
  'BITE CRUNCH ANCIENT_POWER ROCK_TOMB', flags='contact bite', fx=[('flinch', 20)])
M('GEODE_BURST', 'Geode Burst', 'Geodenbruch', 'ROCK', 'S', 90, 100, 10, 'DiamondStorm',
  ('A geode bursts open. It', 'may lower Sp. Def.'),
  'Eine Geode platzt auf. Senkt evtl. die Spezial-Verteidigung.',
  'POWER_GEM METEOR_BEAM ANCIENT_POWER', fx=[('drop', 'spDef', 20)])
M('CORNERSTONE', 'Cornerstone', 'Grundstein', 'ROCK', 'X', 0, 0, 20, 'RockPolish',
  ('Stands firm as stone to', 'raise Attack and Defense.'),
  'Steht fest wie ein Fels. Erhöht Angriff und Verteidigung.',
  'ROCK_POLISH HARDEN STEALTH_ROCK', stat=('self', {'attack': 1, 'defense': 1}), lvl=30)
M('ROLLING_BOULDER', 'Rolling Boulder', 'Rollfels', 'ROCK', 'P', 60, 100, 20, 'Rollout',
  ('Rolls over the foe. Clears', 'hazards and ups Speed.'),
  'Rollt über das Ziel, räumt Fallen weg und erhöht die Initiative.',
  'ROLLOUT RAPID_SPIN DEFENSE_CURL', flags='contact', eff='spin', fx=[('up', 'speed', 100)])

# ================================================================ BUG
M('STINGER_LANCE', 'Stinger Lance', 'Stachellanze', 'BUG', 'P', 90, 100, 10, 'FellStinger',
  ('Pierces with a huge sting.', 'It may poison the foe.'),
  'Durchbohrt das Ziel mit einem riesigen Stachel. Kann vergiften.',
  'FELL_STINGER TWINEEDLE MEGAHORN PIN_MISSILE', flags='contact stab', fx=[('poison', 10)])
M('SILK_SNARE', 'Silk Snare', 'Seidenfalle', 'BUG', 'S', 65, 100, 15, 'StringShot',
  ('Sticky silk that lowers', 'the foe\'s Speed.'),
  'Klebrige Seide senkt die Initiative des Ziels.',
  'STRING_SHOT STICKY_WEB ELECTROWEB', fx=[('drop', 'speed', 100)])
M('MANDIBLE_CRUSH', 'Mandible Crush', 'Kieferzange', 'BUG', 'P', 85, 100, 10, 'ViseGrip',
  ('Crushes with mandibles. It', 'may lower Defense.'),
  'Zerquetscht das Ziel mit Kieferzangen. Senkt evtl. die Verteidigung.',
  'X_SCISSOR BUG_BITE VISE_GRIP', flags='contact bite', fx=[('drop', 'defense', 20)])
M('POLLEN_BURST', 'Pollen Burst', 'Pollenstoß', 'BUG', 'S', 80, 100, 15, 'PollenPuff',
  ('A burst of pollen hits both', 'foes. May confuse them.'),
  'Ein Pollenstoß trifft beide Gegner. Kann sie verwirren.',
  'POLLEN_PUFF SILVER_WIND STRUGGLE_BUG', spread='both', fx=[('conf', 10)])
M('CHITIN_BASH', 'Chitin Bash', 'Chitinramme', 'BUG', 'P', 80, 100, 10, 'Steamroller',
  ('Rams with a hard shell.', 'Uses Defense, not Attack.'),
  'Rammt mit dem harten Panzer. Nutzt Verteidigung statt Angriff.',
  'STEAMROLLER HARDEN DEFEND_ORDER', flags='contact', eff='press')
M('MOLTING_STRIKE', 'Molting Strike', 'Häutungshieb', 'BUG', 'P', 70, 100, 15, 'XScissor',
  ('Sheds its skin to strike.', 'Raises the user\'s Speed.'),
  'Streift die Haut ab und schlägt zu. Erhöht die Initiative.',
  'X_SCISSOR U_TURN FURY_CUTTER', flags='contact slice', fx=[('up', 'speed', 100)])
M('SPIDER_DROP', 'Spider Drop', 'Spinnensturz', 'BUG', 'P', 70, 100, 5, 'Lunge',
  ('Drops on the foe first, but', 'only if it will attack.'),
  'Lässt sich zuerst auf das Ziel fallen, aber nur, wenn es angreifen will.',
  'LUNGE STICKY_WEB SUCKER_PUNCH', flags='contact', eff='sucker', prio=1)
M('COCOON', 'Cocoon', 'Kokon', 'BUG', 'X', 0, 0, 20, 'DefendOrder',
  ('Wraps itself in a cocoon', 'to raise Def. and Sp. Def.'),
  'Hüllt sich in einen Kokon. Erhöht Verteidigung und Spezial-Verteidigung.',
  'HARDEN STRING_SHOT DEFEND_ORDER', stat=('self', {'defense': 1, 'spDef': 1}), lvl=22)

# ================================================================ GHOST
M('SPIRIT_LANCE', 'Spirit Lance', 'Geisterlanze', 'GHOST', 'P', 80, 100, 15, 'SpiritShackle',
  ('A ghostly lance pierces', 'the foe. It may flinch.'),
  'Eine Geisterlanze durchbohrt das Ziel. Es schreckt evtl. zurück.',
  'SPIRIT_SHACKLE SHADOW_SNEAK SHADOW_CLAW', flags='stab', fx=[('flinch', 20)])
M('GRAVE_CHILL', 'Grave Chill', 'Grabeskälte', 'GHOST', 'S', 75, 100, 15, 'OminousWind',
  ('A cold from the grave. It', 'may freeze the foe.'),
  'Eine Kälte aus dem Grab. Kann das Ziel einfrieren.',
  'OMINOUS_WIND SHADOW_BALL ICY_WIND', fx=[('frost', 10)])
M('SOUL_SIPHON', 'Soul Siphon', 'Seelensog', 'GHOST', 'S', 75, 100, 10, 'Hex',
  ('Siphons the foe\'s soul to', 'restore the user\'s HP.'),
  'Saugt die Seele des Ziels aus und füllt die eigenen KP auf.',
  'HEX ASTONISH SHADOW_BALL', drain=50)
M('FADE_STRIKE', 'Fade Strike', 'Schwindhieb', 'GHOST', 'P', 60, 100, 20, 'ShadowSneak',
  ('Strikes and fades away to', 'switch out.'),
  'Schlägt zu, verblasst und wechselt danach aus.',
  'SHADOW_SNEAK ASTONISH LICK', flags='contact', eff='escape')
M('DEATH_GRIP', 'Death Grip', 'Todesgriff', 'GHOST', 'P', 85, 100, 10, 'ShadowClaw',
  ('An icy grip that keeps the', 'foe from fleeing.'),
  'Ein eisiger Griff, der das Ziel nicht entkommen lässt.',
  'SHADOW_CLAW MEAN_LOOK SPITE', flags='contact', fx=[('trap',)])
M('ECTOPLASM', 'Ectoplasm', 'Ektoplasma', 'GHOST', 'S', 80, 100, 15, 'ShadowBall',
  ('Slimy ectoplasm that may', 'lower the foe\'s Speed.'),
  'Schleimiges Ektoplasma. Senkt evtl. die Initiative des Ziels.',
  'SHADOW_BALL NIGHT_SHADE LICK', fx=[('drop', 'speed', 30)])
M('HOLLOW_RUSH', 'Hollow Rush', 'Leerstoß', 'GHOST', 'P', 100, 95, 10, 'PhantomForce',
  ('A rush from the void that', 'also hurts the user.'),
  'Ein Ansturm aus dem Nichts, der auch dem Anwender schadet.',
  'PHANTOM_FORCE SHADOW_CLAW SHADOW_PUNCH', flags='contact', recoil=25)
M('SEANCE', 'Seance', 'Séance', 'GHOST', 'X', 0, 0, 20, 'Spite',
  ('Calls on spirits to raise', 'Sp. Atk and evasion.'),
  'Ruft Geister herbei. Erhöht Spezial-Angriff und Fluchtwert.',
  'NIGHT_SHADE CURSE CONFUSE_RAY', stat=('self', {'spAtk': 1, 'evasion': 1}), lvl=30)

# ================================================================ STEEL
M('RAPIER_THRUST', 'Rapier Thrust', 'Degenstoß', 'STEEL', 'P', 80, 100, 15, 'SmartStrike',
  ('A precise rapier thrust.', 'Critical hits land easily.'),
  'Ein präziser Degenstoß mit hoher Volltrefferquote.',
  'SMART_STRIKE METAL_CLAW IRON_HEAD', flags='contact stab', crit=1)
M('GEAR_SPIN', 'Gear Spin', 'Zahnradwirbel', 'STEEL', 'P', 60, 100, 20, 'GearGrind',
  ('Spinning gears clear away', 'hazards and raise Speed.'),
  'Wirbelnde Zahnräder räumen Fallen weg und erhöhen die Initiative.',
  'GEAR_GRIND RAPID_SPIN SHIFT_GEAR', flags='contact', eff='spin', fx=[('up', 'speed', 100)])
M('MAGNET_RAY', 'Magnet Ray', 'Magnetstrahl', 'STEEL', 'S', 80, 100, 15, 'FlashCannon',
  ('A magnetic ray. Super', 'effective on Steel types.'),
  'Ein magnetischer Strahl. Sehr effektiv gegen Stahl-Pokémon.',
  'MAGNET_BOMB FLASH_CANNON MAGNET_RISE', eff=('se', 'STEEL'))
M('ANVIL_DROP', 'Anvil Drop', 'Ambosswurf', 'STEEL', 'P', 110, 85, 10, 'HeavySlam',
  ('Drops a heavy anvil on', 'the foe.'),
  'Lässt einen schweren Amboss auf das Ziel fallen.',
  'HEAVY_SLAM IRON_HEAD AUTOTOMIZE METEOR_MASH')
M('CHROME_FLASH', 'Chrome Flash', 'Chromglanz', 'STEEL', 'S', 75, 100, 15, 'MirrorShot',
  ('A chrome flash. It may', 'raise the user\'s Sp. Def.'),
  'Ein Chromblitz. Erhöht evtl. die eigene Spezial-Verteidigung.',
  'MIRROR_SHOT FLASH_CANNON', fx=[('up', 'spDef', 50)])
M('BLADE_WALTZ', 'Blade Waltz', 'Klingenwalzer', 'STEEL', 'P', 45, 100, 15, 'SacredSword',
  ('Slashes twice in a dance', 'of blades.'),
  'Schlägt in einem Klingentanz zweimal zu.',
  'SACRED_SWORD METAL_CLAW SWORDS_DANCE', flags='contact slice dance', strikes=2)
M('BULWARK_SLAM', 'Bulwark Slam', 'Bollwerkramme', 'STEEL', 'P', 80, 100, 10, 'HeavySlam',
  ('Rams like a wall of iron.', 'Uses Defense, not Attack.'),
  'Rammt wie eine Eisenmauer. Nutzt Verteidigung statt Angriff.',
  'IRON_DEFENSE BODY_PRESS HEAVY_SLAM', flags='contact', eff='press')
M('PLATING', 'Plating', 'Panzerung', 'STEEL', 'X', 0, 0, 20, 'IronDefense',
  ('Plates itself in steel to', 'raise Def. and Sp. Def.'),
  'Panzert sich mit Stahl. Erhöht Verteidigung und Spezial-Verteidigung.',
  'IRON_DEFENSE METAL_SOUND HARDEN', stat=('self', {'defense': 1, 'spDef': 1}), lvl=28)

# ================================================================ FIRE
M('FLAME_LANCE', 'Flame Lance', 'Flammenlanze', 'FIRE', 'P', 85, 100, 10, 'FlameWheel',
  ('A blazing lance. It may', 'burn the foe.'),
  'Eine lodernde Lanze. Kann das Ziel verbrennen.',
  'FLAME_WHEEL FIRE_FANG FLAME_CHARGE', flags='contact stab', fx=[('burn', 20)])
M('ASH_CLOUD', 'Ash Cloud', 'Aschewolke', 'FIRE', 'S', 60, 100, 15, 'HeatWave',
  ('Hot ash hits both foes and', 'may lower their accuracy.'),
  'Heiße Asche trifft beide Gegner. Senkt evtl. ihre Genauigkeit.',
  'HEAT_WAVE SMOKESCREEN EMBER', spread='both', fx=[('drop', 'accuracy', 50)])
M('SEARING_GRIP', 'Searing Grip', 'Glutgriff', 'FIRE', 'P', 80, 100, 15, 'FirePunch',
  ('A searing grip that keeps', 'the foe from fleeing.'),
  'Ein glühender Griff, der das Ziel nicht entkommen lässt.',
  'FIRE_PUNCH FIRE_SPIN FIRE_FANG', flags='contact', fx=[('trap',), ('burn', 10)])
M('FLARE_DASH', 'Flare Dash', 'Flammensprint', 'FIRE', 'P', 60, 100, 20, 'FlameCharge',
  ('Dashes through the foe in', 'flames, then switches out.'),
  'Rast in Flammen durch das Ziel und wechselt danach aus.',
  'FLAME_CHARGE U_TURN FLAME_WHEEL', flags='contact', eff='escape')
M('KINDLE', 'Kindle', 'Anfachen', 'FIRE', 'S', 65, 100, 10, 'Flamethrower',
  ('Fans the flames. Doubles', 'on a burned foe.'),
  'Facht die Flammen an. Doppelt so stark gegen verbrannte Ziele.',
  'EMBER WILL_O_WISP FLAMETHROWER', eff=('status', 'STATUS1_BURN'))
M('STEAM_BLAST', 'Steam Blast', 'Dampfstoß', 'FIRE', 'S', 80, 100, 15, 'Scald',
  ('Boiling steam. Super', 'effective on Water types.'),
  'Kochend heißer Dampf. Sehr effektiv gegen Wasser-Pokémon.',
  'SCALD FLAMETHROWER EMBER', eff=('se', 'WATER'))
M('STOKE', 'Stoke', 'Schüren', 'FIRE', 'X', 0, 0, 20, 'SunnyDay',
  ('Stokes its inner fire to', 'raise Attack and Sp. Atk.'),
  'Schürt sein inneres Feuer. Erhöht Angriff und Spezial-Angriff.',
  'SUNNY_DAY WILL_O_WISP FLAME_CHARGE', stat=('self', {'attack': 1, 'spAtk': 1}), lvl=28)

# ================================================================ WATER
M('RIPTIDE', 'Riptide', 'Sog', 'WATER', 'P', 75, 100, 10, 'Whirlpool',
  ('A riptide that drags the', 'foe out of battle.'),
  'Ein Sog, der das Ziel aus dem Kampf zieht.',
  'WHIRLPOOL DIVE WATERFALL', flags='contact', eff='drag', prio=-6)
M('TIDAL_LANCE', 'Tidal Lance', 'Gezeitenlanze', 'WATER', 'P', 85, 100, 10, 'RazorShell',
  ('A lance of water. Critical', 'hits land easily.'),
  'Eine Lanze aus Wasser mit hoher Volltrefferquote.',
  'RAZOR_SHELL AQUA_JET LIQUIDATION', flags='contact stab', crit=1)
M('GEYSER', 'Geyser', 'Geysir', 'WATER', 'S', 95, 90, 10, 'WaterSpout',
  ('A geyser erupts under the', 'foe with great force.'),
  'Ein Geysir bricht mit großer Kraft unter dem Ziel hervor.',
  'HYDRO_PUMP WATER_SPOUT SURF')
M('UNDERTOW', 'Undertow', 'Unterströmung', 'WATER', 'S', 70, 100, 15, 'Surf',
  ('An undertow that keeps the', 'foe from fleeing.'),
  'Eine Unterströmung, die das Ziel nicht entkommen lässt.',
  'WHIRLPOOL DIVE CLAMP', fx=[('trap',)])
M('SHARK_RUSH', 'Shark Rush', 'Haiangriff', 'WATER', 'P', 85, 100, 10, 'Liquidation',
  ('Bites like a shark. Critical', 'hits land easily.'),
  'Beißt zu wie ein Hai. Hohe Volltrefferquote.',
  'CRUNCH AQUA_JET BITE', flags='contact bite', crit=1)
M('BUBBLE_BURST', 'Bubble Burst', 'Blasenknall', 'WATER', 'S', 60, 100, 20, 'BubbleBeam',
  ('Bursting bubbles lower', 'the foe\'s Speed.'),
  'Platzende Blasen senken die Initiative des Ziels.',
  'BUBBLE BUBBLE_BEAM WATER_GUN', flags='ball', fx=[('drop', 'speed', 100)])
M('TIDEPOOL', 'Tidepool', 'Gezeitenbecken', 'WATER', 'X', 0, 0, 5, 'AquaRing',
  ('Rests in a tidepool to', 'restore half its max HP.'),
  'Ruht in einem Gezeitenbecken und füllt die Hälfte seiner KP auf.',
  'AQUA_RING RAIN_DANCE LIFE_DEW', heal=2, lvl=34)

# ================================================================ GRASS
M('THORN_LANCE', 'Thorn Lance', 'Dornenlanze', 'GRASS', 'P', 85, 100, 10, 'NeedleArm',
  ('A thorny thrust. It may', 'poison the foe.'),
  'Ein dorniger Stoß. Kann das Ziel vergiften.',
  'NEEDLE_ARM PIN_MISSILE SPIKY_SHIELD', flags='contact stab', fx=[('poison', 20)])
M('VINE_SNARE', 'Vine Snare', 'Rankenschlinge', 'GRASS', 'P', 70, 100, 15, 'VineWhip',
  ('Vines snare the foe so it', 'can\'t flee or switch.'),
  'Ranken umschlingen das Ziel. Es kann nicht fliehen oder wechseln.',
  'VINE_WHIP POWER_WHIP WRAP', flags='contact', fx=[('trap',)])
M('SPORE_CLOUD', 'Spore Cloud', 'Sporenwolke', 'GRASS', 'S', 60, 100, 15, 'Spore',
  ('Spores hit both foes. They', 'may fall asleep.'),
  'Sporen treffen beide Gegner. Sie schlafen evtl. ein.',
  'SPORE STUN_SPORE SLEEP_POWDER', spread='both', fx=[('sleep', 10)])
M('ROOT_CRUSH', 'Root Crush', 'Wurzelquetsche', 'GRASS', 'P', 110, 100, 10, 'WoodHammer',
  ('Crushes with huge roots.', 'Lowers the user\'s Speed.'),
  'Zerquetscht mit riesigen Wurzeln. Senkt die eigene Initiative.',
  'WOOD_HAMMER INGRAIN SEED_BOMB', flags='contact', fx=[('selfdrop', {'speed': 1})])
M('PETAL_GALE', 'Petal Gale', 'Blütenbö', 'GRASS', 'S', 80, 100, 15, 'PetalBlizzard',
  ('A gale of petals strikes', 'both foes.'),
  'Eine Bö aus Blütenblättern trifft beide Gegner.',
  'PETAL_DANCE PETAL_BLIZZARD MAGICAL_LEAF', flags='wind', spread='both')
M('BRIAR_WHIP', 'Briar Whip', 'Dornenpeitsche', 'GRASS', 'P', 75, 100, 15, 'PowerWhip',
  ('Whips with briars. It may', 'lower the foe\'s Defense.'),
  'Peitscht mit Dornenranken. Senkt evtl. die Verteidigung.',
  'POWER_WHIP VINE_WHIP', flags='contact', fx=[('drop', 'defense', 30)])
M('LEAF_DASH', 'Leaf Dash', 'Blattsprint', 'GRASS', 'P', 60, 100, 20, 'LeafBlade',
  ('Dashes past in a flurry of', 'leaves, then switches out.'),
  'Rast in einem Blätterwirbel vorbei und wechselt danach aus.',
  'LEAF_BLADE RAZOR_LEAF U_TURN', flags='contact', eff='escape')
M('SPRING_BLOOM', 'Spring Bloom', 'Frühlingsblüte', 'GRASS', 'X', 0, 0, 20, 'Growth',
  ('Blooms like spring to raise', 'Sp. Atk and Sp. Def.'),
  'Blüht auf wie im Frühling. Erhöht Spezial-Angriff und -Verteidigung.',
  'GROWTH SYNTHESIS', stat=('self', {'spAtk': 1, 'spDef': 1}), lvl=30)

# ================================================================ ELECTRIC
M('ARC_LANCE', 'Arc Lance', 'Bogenlanze', 'ELECTRIC', 'P', 85, 100, 10, 'Spark',
  ('A lance of electric arcs.', 'It may paralyze the foe.'),
  'Eine Lanze aus Lichtbögen. Kann das Ziel paralysieren.',
  'SPARK WILD_CHARGE THUNDER_FANG', flags='contact stab', fx=[('para', 20)])
M('STATIC_FIELD', 'Static Field', 'Statikfeld', 'ELECTRIC', 'S', 60, 100, 15, 'Discharge',
  ('Static hits both foes. It', 'may paralyze them.'),
  'Statische Ladung trifft beide Gegner. Kann sie paralysieren.',
  'DISCHARGE THUNDER_SHOCK THUNDER_WAVE', spread='both', fx=[('para', 30)])
M('SHORT_CIRCUIT', 'Short Circuit', 'Kurzschluss', 'ELECTRIC', 'S', 65, 100, 10, 'ShockWave',
  ('Shorts out the foe. Doubles', 'on a paralyzed foe.'),
  'Schließt das Ziel kurz. Doppelt so stark gegen paralysierte Ziele.',
  'THUNDER_WAVE NUZZLE THUNDER_SHOCK', eff=('status', 'STATUS1_PARALYSIS'))
M('OVERLOAD', 'Overload', 'Überlastung', 'ELECTRIC', 'S', 120, 100, 5, 'ZapCannon',
  ('An overloaded blast that', 'also hurts the user.'),
  'Eine überladene Entladung, die auch dem Anwender schadet.',
  'ZAP_CANNON THUNDER ELECTRO_BALL', recoil=33)
M('ION_BEAM', 'Ion Beam', 'Ionenstrahl', 'ELECTRIC', 'S', 85, 100, 10, 'ChargeBeam',
  ('A beam of ions. It may', 'lower Sp. Def.'),
  'Ein Strahl aus Ionen. Senkt evtl. die Spezial-Verteidigung.',
  'CHARGE_BEAM THUNDERBOLT', fx=[('drop', 'spDef', 10)])
M('THUNDER_KICK', 'Thunder Kick', 'Donnertritt', 'ELECTRIC', 'P', 80, 100, 15, 'ThunderousKick',
  ('A charged kick. The foe', 'may flinch.'),
  'Ein aufgeladener Tritt. Das Ziel schreckt evtl. zurück.',
  'THUNDER_PUNCH DOUBLE_KICK LOW_KICK', flags='contact', fx=[('flinch', 20)])
M('CHAIN_LIGHTNING', 'Chain Lightning', 'Kettenblitz', 'ELECTRIC', 'S', 25, 100, 20, 'ThunderShock',
  ('Lightning chains 2-5 times', 'into the foe.'),
  'Ein Blitz springt zwei- bis fünfmal auf das Ziel über.',
  'THUNDER_SHOCK SPARK DISCHARGE', multi=True)
M('OVERCHARGE', 'Overcharge', 'Überladen', 'ELECTRIC', 'X', 0, 0, 20, 'Charge',
  ('Overcharges its body to', 'raise Sp. Atk and Speed.'),
  'Lädt den Körper über. Erhöht Spezial-Angriff und Initiative.',
  'CHARGE MAGNET_RISE THUNDER_WAVE', stat=('self', {'spAtk': 1, 'speed': 1}), lvl=32)

# ================================================================ PSYCHIC
M('MIND_SPEAR', 'Mind Spear', 'Geistspeer', 'PSYCHIC', 'S', 80, 100, 15, 'PsychoCut',
  ('A spear of pure thought.', 'Critical hits land easily.'),
  'Ein Speer aus reiner Gedankenkraft. Hohe Volltrefferquote.',
  'PSYCHO_CUT PSYCHIC CONFUSION', flags='stab', crit=1)
M('THOUGHT_WAVE', 'Thought Wave', 'Gedankenwelle', 'PSYCHIC', 'S', 70, 100, 15, 'Psywave',
  ('A wave of thought hits', 'both foes. May confuse.'),
  'Eine Gedankenwelle trifft beide Gegner. Kann verwirren.',
  'PSYBEAM PSYWAVE CONFUSION', flags='pulse', spread='both', fx=[('conf', 10)])
M('PSI_FIST', 'Psi Fist', 'Psi-Faust', 'PSYCHIC', 'P', 75, 100, 15, 'ZenHeadbutt',
  ('A punch charged with psi.', 'It may confuse the foe.'),
  'Ein Schlag voller Psi-Energie. Kann das Ziel verwirren.',
  'ZEN_HEADBUTT MEDITATE CONFUSION', flags='contact punch', fx=[('conf', 20)])
M('BLINK_STRIKE', 'Blink Strike', 'Blinkhieb', 'PSYCHIC', 'P', 60, 100, 20, 'Teleport',
  ('Strikes, then blinks away', 'to switch out.'),
  'Schlägt zu, teleportiert sich weg und wechselt aus.',
  'TELEPORT PSYCHO_CUT U_TURN', flags='contact', eff='escape')
M('MIND_SHATTER', 'Mind Shatter', 'Geistsplitter', 'PSYCHIC', 'S', 65, 100, 10, 'Extrasensory',
  ('Doubles in power if the', 'foe has a status problem.'),
  'Doppelt so stark, wenn das Ziel eine Statusveränderung hat.',
  'HYPNOSIS PSYCHIC EXTRASENSORY', eff=('status', 'STATUS1_ANY'))
M('PSI_SLAM', 'Psi Slam', 'Telekinesestoß', 'PSYCHIC', 'P', 85, 100, 10, 'Psychic',
  ('Slams the foe down with', 'telekinesis. Grounds it.'),
  'Schmettert das Ziel mit Telekinese zu Boden. Holt Flieger herunter.',
  'PSYCHIC TELEKINESIS GRAVITY', eff='smack')
M('PRISM_RAY', 'Prism Ray', 'Prismenstrahl', 'PSYCHIC', 'S', 75, 100, 15, 'LusterPurge',
  ('A prismatic ray. It may', 'lower Sp. Def.'),
  'Ein Prismenstrahl. Senkt evtl. die Spezial-Verteidigung.',
  'LUSTER_PURGE MIST_BALL PSYBEAM', fx=[('drop', 'spDef', 30)])
M('CLAIRVOYANCE', 'Clairvoyance', 'Hellsehen', 'PSYCHIC', 'X', 0, 0, 20, 'MiracleEye',
  ('Foresees attacks to raise', 'Sp. Def and Speed.'),
  'Sieht Angriffe voraus. Erhöht Spezial-Verteidigung und Initiative.',
  'CALM_MIND MEDITATE FUTURE_SIGHT', stat=('self', {'spDef': 1, 'speed': 1}), lvl=30)

# ================================================================ ICE
M('FROST_LANCE', 'Frost Lance', 'Frostlanze', 'ICE', 'P', 85, 100, 10, 'IcicleSpear',
  ('An icy lance. It may', 'freeze the foe.'),
  'Eine eisige Lanze. Kann das Ziel einfrieren.',
  'ICICLE_SPEAR ICE_SHARD ICICLE_CRASH', flags='contact stab', fx=[('frost', 10)])
M('SNOW_SQUALL', 'Snow Squall', 'Schneebö', 'ICE', 'S', 75, 95, 15, 'Blizzard',
  ('A squall hits both foes.', 'It may freeze them.'),
  'Eine Schneebö trifft beide Gegner. Kann sie einfrieren.',
  'BLIZZARD ICY_WIND POWDER_SNOW', flags='wind', spread='both', fx=[('frost', 10)])
M('COLD_SNAP', 'Cold Snap', 'Kälteeinbruch', 'ICE', 'S', 70, 100, 15, 'IcyWind',
  ('A sudden cold that lowers', 'the foe\'s Speed.'),
  'Ein plötzlicher Kälteeinbruch senkt die Initiative des Ziels.',
  'ICY_WIND POWDER_SNOW MIST', fx=[('drop', 'speed', 100)])
M('GLACIER_SLAM', 'Glacier Slam', 'Gletscherwucht', 'ICE', 'P', 120, 100, 5, 'IceHammer',
  ('Slams with glacial weight.', 'It also hurts the user.'),
  'Schlägt mit dem Gewicht eines Gletschers zu. Schadet auch dem Anwender.',
  'ICE_HAMMER ICE_PUNCH AVALANCHE', flags='contact', recoil=33)
M('ICE_SKATE', 'Ice Skate', 'Eislauf', 'ICE', 'P', 60, 100, 20, 'TripleAxel',
  ('Skates past the foe, then', 'switches out.'),
  'Gleitet am Ziel vorbei und wechselt danach aus.',
  'ICE_SHARD TRIPLE_AXEL ICE_SPINNER', flags='contact', eff='escape')
M('SNOWBALL', 'Snowball', 'Schneeball', 'ICE', 'P', 25, 100, 20, 'IceBall',
  ('Throws snowballs two to', 'five times in a row.'),
  'Wirft zwei- bis fünfmal hintereinander Schneebälle.',
  'ICE_BALL POWDER_SNOW ICICLE_SPEAR', flags='ball', multi=True)
M('GLACIAL_PULSE', 'Glacial Pulse', 'Gletscherpuls', 'ICE', 'S', 80, 100, 15, 'AuroraBeam',
  ('A pulse of glacial cold.', 'It may freeze the foe.'),
  'Ein Puls eisiger Kälte. Kann das Ziel einfrieren.',
  'AURORA_BEAM ICE_BEAM', flags='pulse', fx=[('frost', 10)])
M('HIBERNATE', 'Hibernate', 'Winterschlaf', 'ICE', 'X', 0, 0, 5, 'Mist',
  ('Rests in the cold to', 'restore half its max HP.'),
  'Ruht in der Kälte und füllt die Hälfte seiner KP auf.',
  'MIST REST AURORA_VEIL', heal=2, lvl=34)

# ================================================================ DRAGON
M('DRAGON_LANCE', 'Dragon Lance', 'Drachenlanze', 'DRAGON', 'P', 90, 100, 10, 'DragonDarts',
  ('A draconic lance. Critical', 'hits land easily.'),
  'Eine Drachenlanze mit hoher Volltrefferquote.',
  'DRAGON_DARTS DRAGON_CLAW DRAGON_TAIL', flags='contact stab', crit=1)
M('WYVERN_GALE', 'Wyvern Gale', 'Wyvernsturm', 'DRAGON', 'S', 80, 100, 15, 'Twister',
  ('A draconic gale strikes', 'both foes.'),
  'Ein Drachensturm trifft beide Gegner.',
  'TWISTER DRAGON_BREATH', flags='wind', spread='both')
M('WYRM_BITE', 'Wyrm Bite', 'Lindwurmbiss', 'DRAGON', 'P', 85, 100, 15, 'Crunch',
  ('A fierce dragon bite. The', 'foe may flinch.'),
  'Ein wilder Drachenbiss. Das Ziel schreckt evtl. zurück.',
  'CRUNCH DRAGON_CLAW BITE', flags='contact bite', fx=[('flinch', 20)])
M('DRAKE_DIVE', 'Drake Dive', 'Drachensturz', 'DRAGON', 'P', 100, 95, 10, 'DragonRush',
  ('Dives at the foe. It also', 'hurts the user.'),
  'Stürzt sich auf das Ziel und schadet dabei auch sich selbst.',
  'DRAGON_RUSH OUTRAGE', flags='contact', recoil=25)
M('RIFT_PULSE', 'Rift Pulse', 'Rissimpuls', 'DRAGON', 'S', 80, 100, 10, 'DragonPulse',
  ('A pulse from a rift. Hits', 'the foe\'s Defense.'),
  'Ein Puls aus einem Riss. Berechnet Schaden über die Verteidigung.',
  'DRAGON_PULSE DRACO_METEOR', flags='pulse', eff='psyshock')
M('DRAGON_DASH', 'Dragon Dash', 'Drachensprint', 'DRAGON', 'P', 60, 100, 20, 'DragonTail',
  ('Dashes through the foe,', 'then switches out.'),
  'Rast durch das Ziel hindurch und wechselt danach aus.',
  'DRAGON_TAIL DRAGON_CLAW U_TURN', flags='contact', eff='escape')
M('PRIMAL_BREATH', 'Primal Breath', 'Urodem', 'DRAGON', 'S', 60, 100, 20, 'DragonBreath',
  ('A primal breath hits both', 'foes. May paralyze.'),
  'Ein urzeitlicher Atem trifft beide Gegner. Kann paralysieren.',
  'DRAGON_BREATH DRAGON_RAGE', spread='both', fx=[('para', 20)])
M('DRAGON_PRIDE', 'Dragon Pride', 'Drachenstolz', 'DRAGON', 'X', 0, 0, 20, 'DragonDance',
  ('Pride of a dragon. Raises', 'Attack and Sp. Atk.'),
  'Der Stolz eines Drachen. Erhöht Angriff und Spezial-Angriff.',
  'DRAGON_DANCE DRAGON_RAGE', stat=('self', {'attack': 1, 'spAtk': 1}), lvl=32)

# ================================================================ DARK
M('SHIV', 'Shiv', 'Messerstich', 'DARK', 'P', 40, 100, 30, 'SuckerPunch',
  ('A sneaky stab that always', 'strikes first.'),
  'Ein hinterhältiger Stich, der immer zuerst trifft.',
  'SUCKER_PUNCH QUICK_ATTACK NIGHT_SLASH', flags='contact stab', prio=1)
M('BACK_STAB', 'Back Stab', 'Rückenstich', 'DARK', 'P', 70, 100, 10, 'NightSlash',
  ('Doubles in power if the', 'user moves first.'),
  'Doppelt so stark, wenn der Anwender vor dem Ziel angreift.',
  'NIGHT_SLASH PURSUIT FEINT_ATTACK', flags='contact stab', eff='beak')
M('EXTORTION', 'Extortion', 'Erpressung', 'DARK', 'S', 65, 100, 10, 'DarkPulse',
  ('Doubles in power if the', 'foe has a status problem.'),
  'Doppelt so stark, wenn das Ziel eine Statusveränderung hat.',
  'DARK_PULSE SNARL TORMENT', eff=('status', 'STATUS1_ANY'))
M('SMOKE_BOMB', 'Smoke Bomb', 'Rauchbombe', 'DARK', 'S', 60, 100, 20, 'Smokescreen',
  ('Throws a smoke bomb, then', 'switches out.'),
  'Wirft eine Rauchbombe und wechselt danach aus.',
  'SMOKESCREEN PARTING_SHOT U_TURN', eff='escape')
M('REND', 'Rend', 'Zerfetzen', 'DARK', 'P', 85, 100, 10, 'CrushClaw',
  ('Rends the foe. It may', 'lower the foe\'s Defense.'),
  'Zerfetzt das Ziel. Senkt evtl. dessen Verteidigung.',
  'CRUSH_CLAW SLASH NIGHT_SLASH', flags='contact slice', fx=[('drop', 'defense', 20)])
M('NIGHTFALL', 'Nightfall', 'Nachteinbruch', 'DARK', 'S', 100, 90, 10, 'NightDaze',
  ('Darkness falls upon the', 'foe with great force.'),
  'Dunkelheit bricht mit großer Kraft über das Ziel herein.',
  'NIGHT_DAZE DARK_PULSE')
M('LURK', 'Lurk', 'Lauern', 'DARK', 'X', 0, 0, 20, 'NastyPlot',
  ('Lurks in the dark to raise', 'Attack and Speed.'),
  'Lauert im Dunkeln. Erhöht Angriff und Initiative.',
  'NASTY_PLOT HONE_CLAWS SUCKER_PUNCH', stat=('self', {'attack': 1, 'speed': 1}), lvl=32)

# ================================================================ FAIRY
M('PIXIE_PIERCE', 'Pixie Pierce', 'Feenstich', 'FAIRY', 'P', 80, 100, 15, 'SpiritBreak',
  ('A piercing fairy jab. May', 'lower the foe\'s Attack.'),
  'Ein spitzer Feenstich. Senkt evtl. den Angriff des Ziels.',
  'PLAY_ROUGH SPIRIT_BREAK FAIRY_WIND', flags='contact stab', fx=[('drop', 'attack', 30)])
M('GLIMMER', 'Glimmer', 'Schimmer', 'FAIRY', 'S', 60, 100, 10, 'DazzlingGleam',
  ('A glimmer drains both foes', 'to restore the user\'s HP.'),
  'Ein Schimmer saugt beide Gegner aus und füllt die eigenen KP auf.',
  'DAZZLING_GLEAM DRAINING_KISS FAIRY_WIND', spread='both', drain=50)
M('CHARM_STRIKE', 'Charm Strike', 'Charmeschlag', 'FAIRY', 'P', 70, 100, 15, 'PlayRough',
  ('A charming blow that lowers', 'the foe\'s Attack.'),
  'Ein bezaubernder Schlag. Senkt den Angriff des Ziels.',
  'CHARM PLAY_ROUGH BABY_DOLL_EYES', flags='contact', fx=[('drop', 'attack', 100)])
M('STARFALL', 'Starfall', 'Sternenfall', 'FAIRY', 'S', 85, 100, 10, 'Swift',
  ('Stars fall on the foe. It', 'may lower Sp. Def.'),
  'Sterne regnen auf das Ziel. Senkt evtl. die Spezial-Verteidigung.',
  'MOONBLAST SWIFT COSMIC_POWER', fx=[('drop', 'spDef', 20)])
M('SUGAR_RUSH', 'Sugar Rush', 'Zuckerrausch', 'FAIRY', 'P', 60, 100, 20, 'PlayRough',
  ('A sugar-fuelled hit, then', 'the user switches out.'),
  'Ein Treffer im Zuckerrausch, danach wechselt der Anwender aus.',
  'PLAY_ROUGH CHARM U_TURN', flags='contact', eff='escape')
M('PURIFY_PULSE', 'Purify Pulse', 'Läuterpuls', 'FAIRY', 'S', 75, 100, 15, 'Moonblast',
  ('A purifying pulse. Super', 'effective on Poison types.'),
  'Ein läuternder Puls. Sehr effektiv gegen Gift-Pokémon.',
  'MOONBLAST DAZZLING_GLEAM MISTY_TERRAIN', flags='pulse', eff=('se', 'POISON'))
M('FAE_FANG', 'Fae Fang', 'Feenbiss', 'FAIRY', 'P', 75, 100, 15, 'PsychicFangs',
  ('A bewitching bite. It may', 'confuse the foe.'),
  'Ein verzaubernder Biss. Kann das Ziel verwirren.',
  'PLAY_ROUGH BITE CHARM', flags='contact bite', fx=[('conf', 20)])
M('BLESSING', 'Blessing', 'Segen', 'FAIRY', 'X', 0, 0, 20, 'Moonlight',
  ('A blessing that raises', 'Sp. Atk and Sp. Def.'),
  'Ein Segen erhöht Spezial-Angriff und Spezial-Verteidigung.',
  'MOONLIGHT WISH', stat=('self', {'spAtk': 1, 'spDef': 1}), lvl=30)

# ================================================================ SOUND
S_ALL = 'HYPER_VOICE UPROAR BOOMBURST ECHOED_VOICE ROUND BUG_BUZZ SPARKLING_ARIA OVERDRIVE CLANGING_SCALES ' \
        'CLANGOROUS_SOUL DRUM_BEATING PERISH_SONG CHATTER RELIC_SONG SING DISARMING_VOICE TORCH_SONG ' \
        'ALLURING_VOICE PSYCHIC_NOISE SNARL NOBLE_ROAR'
S_DRUM = 'DRUM_BEATING UPROAR BOOMBURST'
S_ROCK = 'OVERDRIVE BOOMBURST UPROAR CLANGING_SCALES'
S_VOICE = 'HYPER_VOICE ECHOED_VOICE ROUND UPROAR'
S_SONG = 'SING SPARKLING_ARIA RELIC_SONG ROUND PERISH_SONG'
S_METAL = 'CLANGING_SCALES CLANGOROUS_SOUL METAL_SOUND'
S_DARK = 'SNARL PERISH_SONG HYPER_VOICE'
S_BUG = 'BUG_BUZZ UPROAR CHATTER'

# ---------- physical
M('BEAT_DROP', 'Beat Drop', 'Beat-Drop', 'SOUND', 'P', 80, 100, 15, 'DrumBeating',
  ('Drops the beat on the foe.', 'It may flinch.'),
  'Lässt den Beat auf das Ziel krachen. Es schreckt evtl. zurück.',
  S_DRUM, flags='contact', fx=[('flinch', 20)], any=True)
M('DRUM_ROLL', 'Drum Roll', 'Trommelwirbel', 'SOUND', 'P', 20, 100, 20, 'DrumBeating',
  ('A drum roll that hits two', 'to five times in a row.'),
  'Ein Trommelwirbel, der zwei- bis fünfmal hintereinander trifft.',
  S_DRUM, multi=True, any=True)
M('BASS_SLAM', 'Bass Slam', 'Bassschlag', 'SOUND', 'P', 100, 90, 10, 'BodySlam',
  ('A booming slam. It may', 'leave the foe dazed.'),
  'Ein dröhnender Schlag. Das Ziel wird evtl. benommen.',
  S_DRUM, flags='contact', fx=[('daze', 20)])
M('RHYTHM_STRIKE', 'Rhythm Strike', 'Rhythmusschlag', 'SOUND', 'P', 65, 100, 20, 'DizzyPunch',
  ('Strikes to the rhythm. It', 'may leave the foe dazed.'),
  'Schlägt im Rhythmus zu. Das Ziel wird evtl. benommen.',
  S_VOICE, flags='contact', fx=[('daze', 30)], any=True)
M('TEMPO_DASH', 'Tempo Dash', 'Tempowechsel', 'SOUND', 'P', 60, 100, 20, 'UTurn',
  ('Changes the tempo: hits,', 'then switches out.'),
  'Wechselt das Tempo: trifft und wechselt danach aus.',
  S_ALL, flags='contact', eff='escape')
M('CYMBAL_CRASH', 'Cymbal Crash', 'Beckenschlag', 'SOUND', 'P', 90, 100, 10, 'ClangingScales',
  ('Crashes cymbals together.', 'May leave the foe dazed.'),
  'Schlägt Becken zusammen. Das Ziel wird evtl. benommen.',
  S_METAL, flags='sound', fx=[('daze', 30)], any=True)
M('SNARE_HIT', 'Snare Hit', 'Snare-Schlag', 'SOUND', 'P', 40, 100, 30, 'FakeOut',
  ('A snappy snare hit that', 'always strikes first.'),
  'Ein knackiger Snare-Schlag, der immer zuerst trifft.',
  S_DRUM, flags='contact', prio=1, any=True)
M('STOMP_BEAT', 'Stomp Beat', 'Stampfbeat', 'SOUND', 'P', 75, 100, 15, 'Stomp',
  ('Stomps a beat that hits', 'both foes. May flinch.'),
  'Stampft einen Beat, der beide Gegner trifft. Sie schrecken evtl. zurück.',
  S_DRUM, spread='both', fx=[('flinch', 10)])
M('ENCORE_KICK', 'Encore Kick', 'Zugabetritt', 'SOUND', 'P', 40, 100, 15, 'DoubleKick',
  ('Kicks twice, the second as', 'an encore.'),
  'Tritt zweimal zu, das zweite Mal als Zugabe.',
  S_ALL, flags='contact', strikes=2)
M('SONIC_PUNCH', 'Sonic Punch', 'Schallfaust', 'SOUND', 'P', 75, 100, 15, 'DynamicPunch',
  ('A punch at sonic speed. It', 'may leave the foe dazed.'),
  'Ein Schlag mit Schallgeschwindigkeit. Das Ziel wird evtl. benommen.',
  S_VOICE, flags='contact punch', fx=[('daze', 20)], any=True)
M('FEEDBACK', 'Feedback', 'Rückkopplung', 'SOUND', 'P', 60, 100, 10, 'Revenge',
  ('Doubles in power if the', 'user was hit this turn.'),
  'Doppelt so stark, wenn der Anwender in dieser Runde getroffen wurde.',
  S_ROCK, flags='contact', eff='revenge', prio=-4)
M('MOSH_PIT', 'Mosh Pit', 'Moshpit', 'SOUND', 'P', 110, 100, 10, 'Thrash',
  ('Wild moshing that also', 'hurts the user.'),
  'Wildes Moshen, das auch dem Anwender schadet.',
  S_ROCK, flags='contact', recoil=33)
M('AMP_SMASH', 'Amp Smash', 'Boxenwurf', 'SOUND', 'P', 80, 100, 10, 'HeavySlam',
  ('Smashes a heavy amp down.', 'Uses Defense, not Attack.'),
  'Schmettert eine schwere Box. Nutzt Verteidigung statt Angriff.',
  S_ROCK, eff='press')
M('FORTISSIMO', 'Fortissimo', 'Fortissimo', 'SOUND', 'P', 90, 100, 10, 'Outrage',
  ('A very loud blow. It may', 'raise the user\'s Attack.'),
  'Ein ohrenbetäubender Hieb. Erhöht evtl. den eigenen Angriff.',
  S_VOICE, flags='contact', fx=[('up', 'attack', 30)])
M('TUNING_FORK', 'Tuning Fork', 'Stimmgabel', 'SOUND', 'P', 75, 100, 15, 'PoisonJab',
  ('Jabs with a humming fork.', 'Critical hits land easily.'),
  'Sticht mit einer summenden Stimmgabel. Hohe Volltrefferquote.',
  S_METAL, flags='contact stab', crit=1, any=True)
M('BATON_STRIKE', 'Baton Strike', 'Taktstockhieb', 'SOUND', 'P', 60, 100, 10, 'Slam',
  ('Doubles in power if the', 'user moves first.'),
  'Doppelt so stark, wenn der Anwender vor dem Ziel angreift.',
  S_SONG, flags='contact stab', eff='beak')
M('METAL_RIFF', 'Metal Riff', 'Metal-Riff', 'SOUND', 'P', 90, 95, 10, 'IronTail',
  ('A heavy metal riff. The', 'foe may flinch.'),
  'Ein schweres Metal-Riff. Das Ziel schreckt evtl. zurück.',
  S_METAL, flags='contact', fx=[('flinch', 10)], any=True)
M('HEADBANG', 'Headbang', 'Headbanging', 'SOUND', 'P', 95, 90, 10, 'Headbutt',
  ('Headbangs into the foe.', 'It may flinch.'),
  'Rammt das Ziel beim Headbangen. Es schreckt evtl. zurück.',
  S_ROCK, flags='contact', fx=[('flinch', 20)])
M('BREAKDANCE', 'Breakdance', 'Breakdance', 'SOUND', 'P', 60, 100, 20, 'RapidSpin',
  ('Spins on the floor. Clears', 'hazards and ups Speed.'),
  'Dreht sich am Boden, räumt Fallen weg und erhöht die Initiative.',
  S_ALL, flags='contact dance', eff='spin', fx=[('up', 'speed', 100)])
M('STAGE_DIVE', 'Stage Dive', 'Stagedive', 'SOUND', 'P', 70, 100, 10, 'BodySlam',
  ('Dives onto the foe and', 'knocks it out of battle.'),
  'Springt auf das Ziel und wirft es aus dem Kampf.',
  S_ROCK, flags='contact', eff='drag', prio=-6)
M('SLAP_BASS', 'Slap Bass', 'Slap-Bass', 'SOUND', 'P', 70, 100, 15, 'DoubleSlap',
  ('Slaps like a bass string.', 'It may lower Defense.'),
  'Schlägt wie auf eine Basssaite. Senkt evtl. die Verteidigung.',
  S_VOICE, flags='contact', fx=[('drop', 'defense', 30)])
M('ECHO_FANG', 'Echo Fang', 'Echobiss', 'SOUND', 'P', 70, 100, 15, 'Bite',
  ('A resonating bite. It may', 'leave the foe dazed.'),
  'Ein nachhallender Biss. Das Ziel wird evtl. benommen.',
  S_DARK, flags='contact bite', fx=[('daze', 20)], any=True)
M('KETTLE_DRUM', 'Kettle Drum', 'Paukenschlag', 'SOUND', 'P', 120, 85, 5, 'GMaxDrumSolo',
  ('A thunderous kettle drum', 'strike.'),
  'Ein donnernder Paukenschlag von gewaltiger Wucht.',
  S_DRUM, any=True)
M('TAP_DANCE', 'Tap Dance', 'Steptanz', 'SOUND', 'P', 50, 100, 20, 'TeeterDance',
  ('Taps on the foe and raises', 'the user\'s Speed.'),
  'Steppt auf dem Ziel herum und erhöht die eigene Initiative.',
  S_SONG, flags='contact dance', fx=[('up', 'speed', 100)])
M('GONG_BASH', 'Gong Bash', 'Gongschlag', 'SOUND', 'P', 80, 100, 15, 'GyroBall',
  ('A ringing gong. Super', 'effective on Steel types.'),
  'Ein dröhnender Gong. Sehr effektiv gegen Stahl-Pokémon.',
  S_METAL, eff=('se', 'STEEL'))
M('ECHO_KICK', 'Echo Kick', 'Echotritt', 'SOUND', 'P', 85, 95, 15, 'LowKick',
  ('An echoing kick. It may', 'lower the foe\'s Speed.'),
  'Ein nachhallender Tritt. Senkt evtl. die Initiative des Ziels.',
  S_VOICE, flags='contact', fx=[('drop', 'speed', 30)])
M('ROCK_OUT', 'Rock Out', 'Abrocken', 'SOUND', 'P', 150, 100, 5, 'Thrash',
  ('Rocks out. The more HP', 'the user has, the stronger.'),
  'Rockt ab. Je mehr KP der Anwender hat, desto stärker.',
  S_ROCK, flags='contact', eff='hp')
M('DOWNBEAT', 'Downbeat', 'Downbeat', 'SOUND', 'P', 70, 100, 20, 'Facade',
  ('Doubles in power if the', 'user has a status problem.'),
  'Doppelt so stark, wenn der Anwender eine Statusveränderung hat.',
  S_ALL, flags='contact', eff='facade')
M('BELL_STRIKE', 'Bell Strike', 'Glockenhieb', 'SOUND', 'P', 80, 100, 15, 'HeavySlam',
  ('Strikes like a bell. It', 'may lower Defense.'),
  'Schlägt zu wie eine Glocke. Senkt evtl. die Verteidigung.',
  S_METAL, flags='contact', fx=[('drop', 'defense', 20)])
M('MIC_DROP', 'Mic Drop', 'Mic-Drop', 'SOUND', 'P', 130, 90, 5, 'Superpower',
  ('The ultimate mic drop.', 'Lowers the user\'s Attack.'),
  'Der ultimative Mic-Drop. Senkt danach den eigenen Angriff.',
  S_ROCK, flags='contact', fx=[('selfdrop', {'attack': 1})])

# ---------- special
M('SOUND_WAVE', 'Sound Wave', 'Klangwelle', 'SOUND', 'S', 60, 100, 25, 'HyperVoice',
  ('A wave of sound. It may', 'leave the foe dazed.'),
  'Eine Schallwelle. Das Ziel wird evtl. benommen.',
  S_VOICE, flags='sound pulse', fx=[('daze', 10)], any=True)
M('SHRIEK_BEAM', 'Shriek Beam', 'Kreischstrahl', 'SOUND', 'S', 80, 100, 15, 'BugBuzz',
  ('A beam of shrieking noise.', 'May leave the foe dazed.'),
  'Ein Strahl aus kreischendem Lärm. Das Ziel wird evtl. benommen.',
  S_BUG, flags='sound', fx=[('daze', 20)], any=True)
M('POWER_CHORD', 'Power Chord', 'Powerakkord', 'SOUND', 'S', 85, 100, 10, 'Overdrive',
  ('A crushing power chord.', 'Critical hits land easily.'),
  'Ein wuchtiger Powerakkord. Hohe Volltrefferquote.',
  S_ROCK, flags='sound', crit=1, any=True)
M('ECHO_HEX', 'Echo Hex', 'Echofluch', 'SOUND', 'S', 65, 100, 10, 'EchoedVoice',
  ('Doubles in power if the', 'foe is dazed.'),
  'Doppelt so stark, wenn das Ziel benommen ist.',
  S_ALL, flags='sound', eff=('status', 'STATUS1_DAZE'), any=True)
M('RESONANCE', 'Resonance', 'Resonanz', 'SOUND', 'S', 80, 100, 10, 'Psyshock',
  ('Vibrates the foe\'s body.', 'Hits its Defense.'),
  'Lässt den Körper des Ziels vibrieren. Berechnet Schaden über die Vert.',
  S_METAL, flags='sound', eff='psyshock', any=True)
M('STATIC_HUM', 'Static Hum', 'Statiksummen', 'SOUND', 'S', 70, 100, 15, 'Uproar',
  ('A buzzing static hum. It', 'may paralyze the foe.'),
  'Ein knisterndes Summen. Kann das Ziel paralysieren.',
  S_BUG, flags='sound', fx=[('para', 30)], any=True)
M('SIREN_SONG', 'Siren Song', 'Sirenengesang', 'SOUND', 'S', 80, 100, 15, 'Round',
  ('An alluring siren song. It', 'may confuse the foe.'),
  'Ein betörender Sirenengesang. Kann das Ziel verwirren.',
  S_SONG, flags='sound', fx=[('conf', 30)], any=True)
M('SONIC_BURST', 'Sonic Burst', 'Schallsalve', 'SOUND', 'S', 25, 100, 20, 'EchoedVoice',
  ('Bursts of sound hit two to', 'five times in a row.'),
  'Schallstöße treffen zwei- bis fünfmal hintereinander.',
  S_VOICE, flags='sound', multi=True)
M('BASS_BOOST', 'Bass Boost', 'Bass-Boost', 'SOUND', 'S', 60, 100, 15, 'Boomburst',
  ('Booming bass. It may raise', 'the user\'s Sp. Atk.'),
  'Wummernder Bass. Erhöht evtl. den eigenen Spezial-Angriff.',
  S_DRUM, flags='sound', fx=[('up', 'spAtk', 70)])
M('CRESCENDO', 'Crescendo', 'Crescendo', 'SOUND', 'S', 140, 100, 5, 'Boomburst',
  ('Swells to a roar. The more', 'HP the user has, the more.'),
  'Schwillt zum Donnern an. Je mehr KP der Anwender hat, desto stärker.',
  S_VOICE, flags='sound', eff='hp')
M('DEATH_METAL', 'Death Metal', 'Death-Metal', 'SOUND', 'S', 95, 100, 10, 'OminousWind',
  ('Sound and Dark at once. It', 'may make the foe flinch.'),
  'Schall und Unlicht zugleich. Das Ziel schreckt evtl. zurück.',
  S_DARK, flags='sound', eff=('dual', 'DARK'), fx=[('flinch', 10)], any=True)
M('BLUE_NOTE', 'Blue Note', 'Blue Note', 'SOUND', 'S', 75, 100, 15, 'SparklingAria',
  ('A melancholy note. It may', 'lower the foe\'s Sp. Atk.'),
  'Ein schwermütiger Ton. Senkt evtl. den Spezial-Angriff des Ziels.',
  S_SONG, flags='sound', fx=[('drop', 'spAtk', 30)], any=True)
M('ULTRASOUND', 'Ultrasound', 'Ultraschallstoß', 'SOUND', 'S', 70, 100, 15, 'Supersonic',
  ('Waves that shatter stone.', 'Super effective on Rock.'),
  'Wellen, die Stein zerspringen lassen. Sehr effektiv gegen Gestein.',
  S_BUG, flags='sound', eff=('se', 'ROCK'), any=True)
M('SOUND_SPEAR', 'Sound Spear', 'Klangspeer', 'SOUND', 'S', 80, 100, 15, 'HyperVoice',
  ('A spear of focused sound.', 'Critical hits land easily.'),
  'Ein Speer aus gebündeltem Schall. Hohe Volltrefferquote.',
  S_VOICE, flags='sound stab', crit=1)
M('CHORUS', 'Chorus', 'Chor', 'SOUND', 'S', 60, 100, 15, 'Round',
  ('A chorus hits both foes.', 'May leave them dazed.'),
  'Ein Chor trifft beide Gegner. Sie werden evtl. benommen.',
  S_SONG, flags='sound', spread='both', fx=[('daze', 10)], any=True)
M('ECHO_CHAMBER', 'Echo Chamber', 'Echokammer', 'SOUND', 'S', 75, 100, 15, 'EchoedVoice',
  ('Traps the foe in echoes so', 'it can\'t flee or switch.'),
  'Sperrt das Ziel in Echos ein. Es kann nicht fliehen oder wechseln.',
  S_VOICE, flags='sound', fx=[('trap',)])
M('WHITE_NOISE', 'White Noise', 'Rauschen', 'SOUND', 'S', 70, 100, 15, 'Uproar',
  ('Noise hits both foes and', 'may lower their accuracy.'),
  'Rauschen trifft beide Gegner. Senkt evtl. ihre Genauigkeit.',
  S_ALL, flags='sound', spread='both', fx=[('drop', 'accuracy', 30)])
M('AIR_HORN', 'Air Horn', 'Drucklufthorn', 'SOUND', 'S', 70, 100, 10, 'HyperVoice',
  ('A blaring horn that blows', 'the foe out of battle.'),
  'Ein schrilles Horn, das das Ziel aus dem Kampf bläst.',
  S_VOICE, flags='sound', eff='drag', prio=-6)
M('FADE_OUT', 'Fade Out', 'Ausklang', 'SOUND', 'S', 60, 100, 20, 'Round',
  ('Hits as the music fades,', 'then switches out.'),
  'Trifft, während die Musik ausklingt, und wechselt danach aus.',
  S_SONG, flags='sound', eff='escape', any=True)
M('DISTORTION', 'Distortion', 'Verzerrung', 'SOUND', 'S', 80, 100, 15, 'Overdrive',
  ('Distorted sound. It may', 'lower the foe\'s Sp. Def.'),
  'Verzerrter Klang. Senkt evtl. die Spezial-Verteidigung des Ziels.',
  S_ROCK, flags='sound', fx=[('drop', 'spDef', 20)], any=True)
M('BALLAD', 'Ballad', 'Ballade', 'SOUND', 'S', 70, 100, 10, 'RelicSong',
  ('A moving ballad drains the', 'foe to heal the user.'),
  'Eine ergreifende Ballade saugt das Ziel aus und heilt den Anwender.',
  S_SONG, flags='sound', drain=50, any=True)
M('REQUIEM', 'Requiem', 'Requiem', 'SOUND', 'S', 90, 100, 10, 'Hex',
  ('A requiem. It is Sound and', 'Ghost type at once.'),
  'Ein Requiem. Es ist zugleich vom Typ Schall und Geist.',
  'PERISH_SONG HEX SHADOW_BALL', flags='sound', eff=('dual', 'GHOST'), any=True)
M('ARIA', 'Aria', 'Arie', 'SOUND', 'S', 95, 100, 10, 'SparklingAria',
  ('A grand aria. It may raise', 'the user\'s Sp. Atk.'),
  'Eine große Arie. Erhöht evtl. den eigenen Spezial-Angriff.',
  S_SONG, flags='sound', fx=[('up', 'spAtk', 10)])
M('SUBWOOFER', 'Subwoofer', 'Subwoofer', 'SOUND', 'S', 80, 100, 15, 'EarthPower',
  ('Deep bass knocks flying', 'foes to the ground.'),
  'Tiefer Bass holt fliegende Ziele zu Boden.',
  S_DRUM, flags='sound', eff='smack')
M('TREBLE', 'Treble', 'Höhenklang', 'SOUND', 'S', 40, 100, 30, 'Supersonic',
  ('A piercing high note that', 'always strikes first.'),
  'Ein schriller hoher Ton, der immer zuerst trifft.',
  S_VOICE, flags='sound', prio=1, any=True)
M('HYMN', 'Hymn', 'Hymne', 'SOUND', 'S', 75, 100, 15, 'RelicSong',
  ('A sacred hymn. Super', 'effective on Ghost types.'),
  'Eine heilige Hymne. Sehr effektiv gegen Geist-Pokémon.',
  S_SONG, flags='sound', eff=('se', 'GHOST'), any=True)
M('BANSHEE_WAIL', 'Banshee Wail', 'Bansheeklage', 'SOUND', 'S', 85, 100, 10, 'EerieSpell',
  ('A wail from beyond. It may', 'leave the foe dazed.'),
  'Ein Klagen aus dem Jenseits. Das Ziel wird evtl. benommen.',
  'PERISH_SONG HEX OMINOUS_WIND HYPER_VOICE', flags='sound', fx=[('daze', 20)], any=True)
M('JAMMING', 'Jamming', 'Störfunk', 'SOUND', 'S', 60, 100, 15, 'Snarl',
  ('Jams the foe so it can\'t', 'use sound moves.'),
  'Stört das Ziel, sodass es keine Schall-Attacken einsetzen kann.',
  S_ALL, flags='sound', fx=[('throat',)], any=True)
M('LAMENT', 'Lament', 'Wehklage', 'SOUND', 'S', 75, 100, 15, 'AlluringVoice',
  ('A sad lament that may', 'lower the foe\'s Sp. Atk.'),
  'Eine traurige Wehklage. Senkt evtl. den Spezial-Angriff des Ziels.',
  S_SONG, flags='sound', fx=[('drop', 'spAtk', 50)])
M('BIG_FINALE', 'Big Finale', 'Großes Finale', 'SOUND', 'S', 130, 90, 5, 'Boomburst',
  ('A grand finale. Harshly', 'lowers the user\'s Sp. Atk.'),
  'Ein großes Finale. Senkt den eigenen Spezial-Angriff stark.',
  S_VOICE, flags='sound', fx=[('selfdrop', {'spAtk': 2})])

# ---------- status
M('EARWORM', 'Earworm', 'Ohrwurm', 'SOUND', 'X', 0, 90, 15, 'Sing',
  ('A catchy tune that leaves', 'the foe dazed.'),
  'Eine eingängige Melodie, die das Ziel benommen macht.',
  S_SONG, flags='sound', inflict='DAZE', lvl=12, any=True)
M('TINNITUS', 'Tinnitus', 'Tinnitus', 'SOUND', 'X', 0, 75, 15, 'Screech',
  ('A shrill ringing that dazes', 'both foes.'),
  'Ein schrilles Klingeln, das beide Gegner benommen macht.',
  S_BUG, flags='sound', inflict='DAZE', spread='both', lvl=30)
M('STATIC_NOISE', 'Static Noise', 'Störgeräusch', 'SOUND', 'X', 0, 100, 20, 'Uproar',
  ('Crackling noise lowers both', 'foes\' accuracy.'),
  'Knisterndes Rauschen senkt die Genauigkeit beider Gegner.',
  S_BUG, flags='sound', stat=('foe', {'accuracy': 1}), spread='both', lvl=16)
M('TUNE_UP', 'Tune Up', 'Einstimmen', 'SOUND', 'X', 0, 0, 20, 'RelicSong',
  ('Tunes its voice to raise', 'Sp. Atk and Sp. Def.'),
  'Stimmt die Stimme ein. Erhöht Spezial-Angriff und -Verteidigung.',
  S_SONG, flags='sound', stat=('self', {'spAtk': 1, 'spDef': 1}), lvl=28)
M('SOUNDCHECK', 'Soundcheck', 'Soundcheck', 'SOUND', 'X', 0, 0, 20, 'Chatter',
  ('Checks the sound to raise', 'Speed and accuracy.'),
  'Macht einen Soundcheck. Erhöht Initiative und Genauigkeit.',
  S_ALL, flags='sound', stat=('self', {'speed': 1, 'accuracy': 1}), lvl=20)
M('HYPE_UP', 'Hype Up', 'Anheizen', 'SOUND', 'X', 0, 0, 20, 'Howl',
  ('Hypes itself up to raise', 'Attack and Speed.'),
  'Heizt sich selbst an. Erhöht Angriff und Initiative.',
  S_ROCK, flags='sound', stat=('self', {'attack': 1, 'speed': 1}), lvl=32)
M('LULLABY', 'Lullaby', 'Wiegenlied', 'SOUND', 'X', 0, 0, 10, 'Sing',
  ('A lullaby that makes the', 'foe drowsy.'),
  'Ein Wiegenlied, das das Ziel schläfrig macht.',
  S_SONG, flags='sound', base='MOVE_YAWN', lvl=24, any=True)
M('HUSH', 'Hush', 'Psst', 'SOUND', 'X', 0, 100, 20, 'Confide',
  ('Hushes the foe so it can\'t', 'use its last move.'),
  'Bringt das Ziel zum Schweigen. Es kann seine letzte Attacke nicht nutzen.',
  S_ALL, flags='sound', base='MOVE_DISABLE', lvl=22)
M('HARMONY', 'Harmony', 'Harmonie', 'SOUND', 'X', 0, 0, 5, 'HealBell',
  ('Inner harmony restores', 'half the user\'s max HP.'),
  'Innere Harmonie füllt die Hälfte der eigenen KP auf.',
  S_SONG, flags='sound', heal=2, lvl=34, any=True)
M('DUET', 'Duet', 'Duett', 'SOUND', 'X', 0, 0, 20, 'Round',
  ('Sings a duet to power up', 'an ally\'s move.'),
  'Singt im Duett und verstärkt die Attacke eines Partners.',
  S_SONG, flags='sound', base='MOVE_HELPING_HAND', lvl=18)
M('MUTE', 'Mute', 'Stummschalten', 'SOUND', 'X', 0, 100, 20, 'Confide',
  ('Mutes the foe to sharply', 'lower its Sp. Atk.'),
  'Schaltet das Ziel stumm. Senkt dessen Spezial-Angriff stark.',
  S_ALL, flags='sound', stat=('foe', {'spAtk': 2}), lvl=26)
M('DEAFEN', 'Deafen', 'Betäuben', 'SOUND', 'X', 0, 100, 20, 'Screech',
  ('Deafens the foe to lower', 'Speed and accuracy.'),
  'Betäubt das Gehör des Ziels. Senkt Initiative und Genauigkeit.',
  S_ALL, flags='sound', stat=('foe', {'speed': 1, 'accuracy': 1}), lvl=24, any=True)
M('BATTLE_CRY', 'Battle Cry', 'Kampfschrei', 'SOUND', 'X', 0, 0, 20, 'NobleRoar',
  ('A battle cry that raises', 'Attack and Defense.'),
  'Ein Kampfschrei, der Angriff und Verteidigung erhöht.',
  S_ROCK, flags='sound', stat=('self', {'attack': 1, 'defense': 1}), lvl=28, any=True)
M('DRONE', 'Drone', 'Brummton', 'SOUND', 'X', 0, 100, 20, 'Uproar',
  ('A droning hum that lowers', 'Sp. Def and Speed.'),
  'Ein dumpfes Brummen senkt Spezial-Verteidigung und Initiative.',
  S_BUG, flags='sound', stat=('foe', {'spDef': 1, 'speed': 1}), lvl=20)
M('CACOPHONY', 'Cacophony', 'Kakophonie', 'SOUND', 'X', 0, 100, 20, 'Uproar',
  ('A horrible din that', 'confuses all around it.'),
  'Ein fürchterlicher Lärm, der alle in der Nähe verwirrt.',
  S_ALL, flags='sound', base='MOVE_TEETER_DANCE', lvl=30)
M('MIC_CHECK', 'Mic Check', 'Mikrocheck', 'SOUND', 'X', 0, 0, 20, 'Chatter',
  ('Checks the mic to sharply', 'raise Sp. Atk.'),
  'Prüft das Mikrofon. Erhöht den Spezial-Angriff stark.',
  S_VOICE, flags='sound', stat=('self', {'spAtk': 2}), lvl=32, any=True)
M('SILENT_NIGHT', 'Silent Night', 'Stille Nacht', 'SOUND', 'X', 0, 0, 30, 'Haze',
  ('A silent night that resets', 'all stat changes.'),
  'Eine stille Nacht, die alle Statusveränderungen zurücksetzt.',
  S_SONG, flags='sound', base='MOVE_HAZE', lvl=26)
M('OVERTURE', 'Overture', 'Ouvertüre', 'SOUND', 'X', 0, 0, 10, 'ClangorousSoul',
  ('An overture that raises', 'Sp. Atk, Speed, accuracy.'),
  'Eine Ouvertüre. Erhöht Spezial-Angriff, Initiative und Genauigkeit.',
  S_SONG, flags='sound', stat=('self', {'spAtk': 1, 'speed': 1, 'accuracy': 1}), lvl=40)
M('SOUND_SHIELD', 'Sound Shield', 'Schallschild', 'SOUND', 'X', 0, 0, 10, 'Protect',
  ('A shield of sound that', 'blocks all attacks.'),
  'Ein Schild aus Schall, das alle Angriffe abblockt.',
  S_ALL, flags='sound', base='MOVE_PROTECT', lvl=20)
M('WALL_OF_SOUND', 'Wall of Sound', 'Klangwand', 'SOUND', 'X', 0, 0, 20, 'LightScreen',
  ('A wall of sound weakens', 'special moves for 5 turns.'),
  'Eine Klangwand schwächt fünf Runden lang Spezial-Attacken.',
  S_ALL, flags='sound', base='MOVE_LIGHT_SCREEN', lvl=30)
M('REVERB', 'Reverb', 'Nachhall', 'SOUND', 'X', 0, 0, 20, 'MirrorCoat',
  ('Returns special damage to', 'the foe twice as hard.'),
  'Wirft Spezial-Schaden doppelt so stark auf den Gegner zurück.',
  S_VOICE, flags='sound', base='MOVE_MIRROR_COAT', lvl=36)
M('DISSONANCE', 'Dissonance', 'Dissonanz', 'SOUND', 'X', 0, 90, 20, 'MetalSound',
  ('Clashing notes lower both', 'foes\' Def. and Sp. Def.'),
  'Schiefe Töne senken Verteidigung und Spezial-Vert. beider Gegner.',
  S_METAL, flags='sound', stat=('foe', {'defense': 1, 'spDef': 1}), spread='both', lvl=30, any=True)
M('SERENADE', 'Serenade', 'Ständchen', 'SOUND', 'X', 0, 100, 15, 'Sing',
  ('A sweet serenade that', 'infatuates the foe.'),
  'Ein süßes Ständchen, das das Ziel betört.',
  S_SONG, flags='sound', base='MOVE_ATTRACT', lvl=22)
M('SOOTHING_TONE', 'Soothing Tone', 'Sanfter Klang', 'SOUND', 'X', 0, 0, 10, 'HealBell',
  ('Heals the team a little and', 'cures status problems.'),
  'Heilt das Team ein wenig und beseitigt Statusveränderungen.',
  S_SONG, flags='sound', base='MOVE_JUNGLE_HEALING', lvl=36, any=True)

assert len([m for m in MOVES if m['type'] != 'SOUND']) == 140, len([m for m in MOVES if m['type'] != 'SOUND'])
assert len([m for m in MOVES if m['type'] == 'SOUND']) == 84, len([m for m in MOVES if m['type'] == 'SOUND'])

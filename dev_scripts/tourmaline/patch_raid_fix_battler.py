# Tourmaline: every raid phase step acts on the boss again (an ability like Intimidate
# changes the scripting battler), and the barrier shards burst around the boss.
import re
p='src/battle_script_commands.c'
s=open(p).read()
n=0
def fix(m):
    global n; n+=1
    return m.group(0)+'\n    gBattleScripting.battler = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);'
s=re.sub(r'void BS_TourmalineRaid(?:Boosts|Moves|Shield|Weather|Terrain|Ability|TryMega|Heal)\(void\)\n\{\n    NATIVE_ARGS\(const u8 \*skipInstr\);', fix, s)
assert n==8, n
open(p,'w').write(s)
p='data/battle_anim_scripts.s'
s=open(p).read()
a=s.index('TourmalineRaidShield_Break:'); b=s.index('gBattleAnimGeneral_TourmalineRaidAura::')
old=s[a:b]
new='''TourmalineRaidShield_Break:
	monbg ANIM_ATTACKER
	setalpha 12, 8
	playsewithpan SE_M_BRICK_BREAK, SOUND_PAN_ATTACKER
	createvisualtask AnimTask_BlendBattleAnimPalExclude, 5, 5, 2, 0, 12, RGB_WHITEALPHA
	createvisualtask AnimTask_ShakeMon, 2, ANIM_ATTACKER, 5, 0, 12, 1
	create_basic_hitsplat_sprite ANIM_ATTACKER, 3, x=-16, y=-12, relative_to=ANIM_ATTACKER, animation=1
	delay 3
	create_basic_hitsplat_sprite ANIM_ATTACKER, 3, x=16, y=8, relative_to=ANIM_ATTACKER, animation=1
	delay 3
	playsewithpan SE_M_REFLECT, SOUND_PAN_ATTACKER
	create_basic_hitsplat_sprite ANIM_ATTACKER, 3, x=12, y=-16, relative_to=ANIM_ATTACKER, animation=1
	delay 3
	create_basic_hitsplat_sprite ANIM_ATTACKER, 3, x=-12, y=14, relative_to=ANIM_ATTACKER, animation=1
	waitforvisualfinish
	createvisualtask AnimTask_BlendBattleAnimPalExclude, 5, 5, 2, 12, 0, RGB_WHITEALPHA
	waitforvisualfinish
	clearmonbg ANIM_ATTACKER
	blendoff
	end

'''
s=s.replace(old,new)
open(p,'w').write(s)
print('ok')

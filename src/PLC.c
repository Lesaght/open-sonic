//Clownacy's implementation

#include "PLC.h"

#include "Nemesis.h"

#include "Backend/VDP.h"

#include <string.h>

//PLC constants
#define PLC_SPEED_1 9 //How many tiles are loaded per frame during a 'loading' state
#define PLC_SPEED_2 3 //How many tiles are loaded per frame while the game's running

//Level art
const uint8_t art_ghz1[] = {
	#include "Resource/Art/GHZ1.h"
	,0,
};
const uint8_t art_ghz2[] = {
	#include "Resource/Art/GHZ2.h"
	,0,
};
const uint8_t art_lz[] = {
	#include "Resource/Art/LZ.h"
	,0,
};
const uint8_t art_mz[] = {
	#include "Resource/Art/MZ.h"
	,0,
};
const uint8_t art_slz[] = {
	#include "Resource/Art/SLZ.h"
	,0,
};
const uint8_t art_syz[] = {
	#include "Resource/Art/SYZ.h"
	,0,
};
const uint8_t art_sbz[] = {
	#include "Resource/Art/SBZ.h"
	,0,
};

//Object art
static const uint8_t art_lamppost[] = {
	#include "Resource/Art/Lamppost.h"
	,0,
};
static const uint8_t art_hud[] = {
	#include "Resource/Art/HUD.h"
	,0,
};
static const uint8_t art_hud_life[] = {
	#include "Resource/Art/HUDLife.h"
	,0,
};
const uint8_t art_ring[] = {
	#include "Resource/Art/Ring.h"
	,0,
};
static const uint8_t art_points[] = {
	#include "Resource/Art/Points.h"
	,0,
};

static const uint8_t art_monitor[] = {
	#include "Resource/Art/Monitor.h"
	,0,
};
static const uint8_t art_shield[] = {
	#include "Resource/Art/Shield.h"
	,0,
};
static const uint8_t art_invincibility[] = {
	#include "Resource/Art/Invincibility.h"
	,0,
};

static const uint8_t art_explosion[] = {
	#include "Resource/Art/Explosion.h"
	,0,
};
static const uint8_t art_game_over[] = {
	#include "Resource/Art/GameOver.h"
	,0,
};
static const uint8_t art_ghz_stalk[] = {
	#include "Resource/Art/GHZStalk.h"
	,0,
};
static const uint8_t art_ghz_rock[] = {
	#include "Resource/Art/GHZRock.h"
	,0,
};
static const uint8_t art_crabmeat[] = {
	#include "Resource/Art/Crabmeat.h"
	,0,
};
static const uint8_t art_buzz_bomber[] = {
	#include "Resource/Art/BuzzBomber.h"
	,0,
};
static const uint8_t art_chopper[] = {
	#include "Resource/Art/Chopper.h"
	,0,
};
static const uint8_t art_newtron[] = {
	#include "Resource/Art/Newtron.h"
	,0,
};
static const uint8_t art_motobug[] = {
	#include "Resource/Art/Motobug.h"
	,0,
};
static const uint8_t art_spikes[] = {
	#include "Resource/Art/Spikes.h"
	,0,
};
static const uint8_t art_springh[] = {
	#include "Resource/Art/SpringH.h"
	,0,
};
static const uint8_t art_springv[] = {
	#include "Resource/Art/SpringV.h"
	,0,
};
static const uint8_t art_ghz_swing[] = {
	#include "Resource/Art/GHZSwing.h"
	,0,
};
static const uint8_t art_slz_swing[] = {
	#include "Resource/Art/SLZSwing.h"
	,0,
};
static const uint8_t art_ghz_bridge[] = {
	#include "Resource/Art/GHZBridge.h"
	,0,
};
static const uint8_t art_ghz_log[] = {
	#include "Resource/Art/GHZLog.h"
	,0,
};
static const uint8_t art_ghz_ball[] = {
	#include "Resource/Art/GHZBall.h"
	,0,
};
static const uint8_t art_ghz_wall1[] = {
	#include "Resource/Art/GHZWall1.h"
	,0,
};
static const uint8_t art_ghz_wall2[] = {
	#include "Resource/Art/GHZWall2.h"
	,0,
};

static const uint8_t art_boss_main[] = {
	#include "Resource/Art/Boss_BossMain.h"
	,0,
};
static const uint8_t art_boss_weapons[] = {
	#include "Resource/Art/Boss_BossWeapons.h"
	,0,
};
static const uint8_t art_prison_capsule[] = {
	#include "Resource/Art/Boss_PrisonCapsule.h"
	,0,
};
static const uint8_t art_boss_exhaust[] = {
	#include "Resource/Art/Boss_BossExhaust.h"
	,0,
};
static const uint8_t art_boss_final[] = {
	#include "Resource/Art/Boss_BossFinal.h"
	,0,
};
static const uint8_t art_fz_runner[] = {
	#include "Resource/Art/FZRunner.h"
	,0,
};
static const uint8_t art_fz_escape[] = {
	#include "Resource/Art/FZEscape.h"
	,0,
};

static const uint8_t art_plc_LZBlock1[] = {
	#include "Resource/Art/PLC_LZBlock1.h"
	,0,
};
static const uint8_t art_plc_LZBlock2[] = {
	#include "Resource/Art/PLC_LZBlock2.h"
	,0,
};
static const uint8_t art_plc_LZSplash[] = {
	#include "Resource/Art/PLC_LZSplash.h"
	,0,
};
static const uint8_t art_plc_LZWater[] = {
	#include "Resource/Art/PLC_LZWater.h"
	,0,
};
static const uint8_t art_plc_LZSpikeChain[] = {
	#include "Resource/Art/PLC_LZSpikeChain.h"
	,0,
};
static const uint8_t art_plc_LZFlapDoor[] = {
	#include "Resource/Art/PLC_LZFlapDoor.h"
	,0,
};
static const uint8_t art_plc_LZBubbles[] = {
	#include "Resource/Art/PLC_LZBubbles.h"
	,0,
};
static const uint8_t art_plc_LZBlock3[] = {
	#include "Resource/Art/PLC_LZBlock3.h"
	,0,
};
static const uint8_t art_plc_LZDoor1[] = {
	#include "Resource/Art/PLC_LZDoor1.h"
	,0,
};
static const uint8_t art_plc_LZHarpoon[] = {
	#include "Resource/Art/PLC_LZHarpoon.h"
	,0,
};
static const uint8_t art_plc_Burrobot[] = {
	#include "Resource/Art/PLC_Burrobot.h"
	,0,
};
static const uint8_t art_plc_LZPole[] = {
	#include "Resource/Art/PLC_LZPole.h"
	,0,
};
static const uint8_t art_plc_LZDoor2[] = {
	#include "Resource/Art/PLC_LZDoor2.h"
	,0,
};
static const uint8_t art_plc_LZWheel[] = {
	#include "Resource/Art/PLC_LZWheel.h"
	,0,
};
static const uint8_t art_plc_LZGargoyle[] = {
	#include "Resource/Art/PLC_LZGargoyle.h"
	,0,
};
static const uint8_t art_plc_LZPlatform[] = {
	#include "Resource/Art/PLC_LZPlatform.h"
	,0,
};
static const uint8_t art_plc_Orbinaut[] = {
	#include "Resource/Art/PLC_Orbinaut.h"
	,0,
};
static const uint8_t art_plc_Jaws[] = {
	#include "Resource/Art/PLC_Jaws.h"
	,0,
};
static const uint8_t art_plc_LZSwitch[] = {
	#include "Resource/Art/PLC_LZSwitch.h"
	,0,
};
static const uint8_t art_plc_LZCork[] = {
	#include "Resource/Art/PLC_LZCork.h"
	,0,
};
static const uint8_t art_plc_MZMetal[] = {
	#include "Resource/Art/PLC_MZMetal.h"
	,0,
};
static const uint8_t art_plc_MZFire[] = {
	#include "Resource/Art/PLC_MZFire.h"
	,0,
};
static const uint8_t art_plc_MZGlass[] = {
	#include "Resource/Art/PLC_MZGlass.h"
	,0,
};
static const uint8_t art_plc_MZLava[] = {
	#include "Resource/Art/PLC_MZLava.h"
	,0,
};
static const uint8_t art_plc_Buzz[] = {
	#include "Resource/Art/PLC_Buzz.h"
	,0,
};
static const uint8_t art_plc_Yadrin[] = {
	#include "Resource/Art/PLC_Yadrin.h"
	,0,
};
static const uint8_t art_plc_Basaran[] = {
	#include "Resource/Art/PLC_Basaran.h"
	,0,
};
static const uint8_t art_plc_Caterkiller[] = {
	#include "Resource/Art/PLC_Caterkiller.h"
	,0,
};
static const uint8_t art_plc_MZSwitch[] = {
	#include "Resource/Art/PLC_MZSwitch.h"
	,0,
};
static const uint8_t art_plc_MZBlock[] = {
	#include "Resource/Art/PLC_MZBlock.h"
	,0,
};
static const uint8_t art_plc_Bomb[] = {
	#include "Resource/Art/PLC_Bomb.h"
	,0,
};
static const uint8_t art_plc_SLZOrbinaut[] = {
	#include "Resource/Art/PLC_SLZOrbinaut.h"
	,0,
};
static const uint8_t art_plc_SLZFire[] = {
	#include "Resource/Art/PLC_SLZFire.h"
	,0,
};
static const uint8_t art_plc_SLZBlock[] = {
	#include "Resource/Art/PLC_SLZBlock.h"
	,0,
};
static const uint8_t art_plc_SLZWall[] = {
	#include "Resource/Art/PLC_SLZWall.h"
	,0,
};
static const uint8_t art_plc_SLZSeesaw[] = {
	#include "Resource/Art/PLC_SLZSeesaw.h"
	,0,
};
static const uint8_t art_plc_SLZFan[] = {
	#include "Resource/Art/PLC_SLZFan.h"
	,0,
};
static const uint8_t art_plc_SLZPylon[] = {
	#include "Resource/Art/PLC_SLZPylon.h"
	,0,
};
static const uint8_t art_plc_SLZCannon[] = {
	#include "Resource/Art/PLC_SLZCannon.h"
	,0,
};
static const uint8_t art_plc_SLZSpike[] = {
	#include "Resource/Art/PLC_SLZSpike.h"
	,0,
};
static const uint8_t art_plc_Crabmeat[] = {
	#include "Resource/Art/PLC_Crabmeat.h"
	,0,
};
static const uint8_t art_plc_Roller[] = {
	#include "Resource/Art/PLC_Roller.h"
	,0,
};
static const uint8_t art_plc_SYZBumper[] = {
	#include "Resource/Art/PLC_SYZBumper.h"
	,0,
};
static const uint8_t art_plc_SYZBigSpike[] = {
	#include "Resource/Art/PLC_SYZBigSpike.h"
	,0,
};
static const uint8_t art_plc_SYZSmallSpike[] = {
	#include "Resource/Art/PLC_SYZSmallSpike.h"
	,0,
};
static const uint8_t art_plc_SBZStomper[] = {
	#include "Resource/Art/PLC_SBZStomper.h"
	,0,
};
static const uint8_t art_plc_SBZDoor1[] = {
	#include "Resource/Art/PLC_SBZDoor1.h"
	,0,
};
static const uint8_t art_plc_SBZGirder[] = {
	#include "Resource/Art/PLC_SBZGirder.h"
	,0,
};
static const uint8_t art_plc_BallHog[] = {
	#include "Resource/Art/PLC_BallHog.h"
	,0,
};
static const uint8_t art_plc_SBZDisc[] = {
	#include "Resource/Art/PLC_SBZDisc.h"
	,0,
};
static const uint8_t art_plc_SBZJunction[] = {
	#include "Resource/Art/PLC_SBZJunction.h"
	,0,
};
static const uint8_t art_plc_SBZSpike[] = {
	#include "Resource/Art/PLC_SBZSpike.h"
	,0,
};
static const uint8_t art_plc_SBZCutter[] = {
	#include "Resource/Art/PLC_SBZCutter.h"
	,0,
};
static const uint8_t art_plc_SBZFlame[] = {
	#include "Resource/Art/PLC_SBZFlame.h"
	,0,
};
static const uint8_t art_plc_SBZFloor[] = {
	#include "Resource/Art/PLC_SBZFloor.h"
	,0,
};
static const uint8_t art_plc_SBZBlock[] = {
	#include "Resource/Art/PLC_SBZBlock.h"
	,0,
};
static const uint8_t art_plc_SBZSlideFloor[] = {
	#include "Resource/Art/PLC_SBZSlideFloor.h"
	,0,
};
static const uint8_t art_plc_SBZDoor2[] = {
	#include "Resource/Art/PLC_SBZDoor2.h"
	,0,
};
static const uint8_t art_plc_SBZElectric[] = {
	#include "Resource/Art/PLC_SBZElectric.h"
	,0,
};
static const uint8_t art_plc_SBZTrapdoor[] = {
	#include "Resource/Art/PLC_SBZTrapdoor.h"
	,0,
};
static const uint8_t art_plc_SBZSpinPlatform[] = {
	#include "Resource/Art/PLC_SBZSpinPlatform.h"
	,0,
};

static const uint8_t art_bumper[] = {
	#include "Resource/Art/Bumper.h"
	,0,
};

static const uint8_t art_signpost[] = {
	#include "Resource/Art/Signpost.h"
	,0,
};
static const uint8_t art_hidden_bonus[] = {
	#include "Resource/Art/HiddenBonus.h"
	,0,
};
static const uint8_t art_big_flash[] = {
	#include "Resource/Art/BigFlash.h"
	,0,
};

static const uint8_t art_ss_clouds[] = {
	#include "Resource/Art/SSClouds.h"
	,0,
};
static const uint8_t art_ss_back[] = {
	#include "Resource/Art/SSBack.h"
	,0,
};
static const uint8_t art_ss_wall[] = {
	#include "Resource/Art/SSWall.h"
	,0,
};
static const uint8_t art_ss_goal[] = {
	#include "Resource/Art/SSGoal.h"
	,0,
};
static const uint8_t art_ss_speed[] = {
	#include "Resource/Art/SSSpeed.h"
	,0,
};
static const uint8_t art_ss_rotate[] = {
	#include "Resource/Art/SSRotate.h"
	,0,
};
static const uint8_t art_ss_life[] = {
	#include "Resource/Art/SSLife.h"
	,0,
};
static const uint8_t art_ss_twinkle[] = {
	#include "Resource/Art/SSTwinkle.h"
	,0,
};
static const uint8_t art_ss_checker[] = {
	#include "Resource/Art/SSChecker.h"
	,0,
};
static const uint8_t art_ss_ghost[] = {
	#include "Resource/Art/SSGhost.h"
	,0,
};
static const uint8_t art_ss_warp[] = {
	#include "Resource/Art/SSWarp.h"
	,0,
};
static const uint8_t art_ss_glass[] = {
	#include "Resource/Art/SSGlass.h"
	,0,
};
static const uint8_t art_ss_emerald[] = {
	#include "Resource/Art/SSEmerald.h"
	,0,
};
static const uint8_t art_ss_zone1[] = {
	#include "Resource/Art/SSZone1.h"
	,0,
};
static const uint8_t art_ss_zone2[] = {
	#include "Resource/Art/SSZone2.h"
	,0,
};
static const uint8_t art_ss_zone3[] = {
	#include "Resource/Art/SSZone3.h"
	,0,
};
static const uint8_t art_ss_zone4[] = {
	#include "Resource/Art/SSZone4.h"
	,0,
};
static const uint8_t art_ss_zone5[] = {
	#include "Resource/Art/SSZone5.h"
	,0,
};
static const uint8_t art_ss_zone6[] = {
	#include "Resource/Art/SSZone6.h"
	,0,
};

static const uint8_t art_animal_Rabbit[] = {
	#include "Resource/Art/AnimalRabbit.h"
	,0,
};
static const uint8_t art_animal_Chicken[] = {
	#include "Resource/Art/AnimalChicken.h"
	,0,
};
static const uint8_t art_animal_Penguin[] = {
	#include "Resource/Art/AnimalPenguin.h"
	,0,
};
static const uint8_t art_animal_Seal[] = {
	#include "Resource/Art/AnimalSeal.h"
	,0,
};
static const uint8_t art_animal_Pig[] = {
	#include "Resource/Art/AnimalPig.h"
	,0,
};
static const uint8_t art_animal_Flicky[] = {
	#include "Resource/Art/AnimalFlicky.h"
	,0,
};
static const uint8_t art_animal_Squirrel[] = {
	#include "Resource/Art/AnimalSquirrel.h"
	,0,
};

//PLC lists
typedef struct
{
	size_t plcs;
	const PLC *plc;
} PLCList;

static const PLCList PLC_Main = {
	5,
	(const PLC[]){
		{art_lamppost, 0xF400},
		{art_hud,      0xD940},
		{art_hud_life, 0xFA80},
		{art_ring,     0xF640},
		{art_points,   0xF2E0},
	}
};

static const PLCList PLC_Main2 = {
	3,
	(const PLC[]){
		{art_monitor,       0xD000},
		{art_shield,        0xA820},
		{art_invincibility, 0xAB80},
	}
};

static const PLCList PLC_Explode = {
	1,
	(const PLC[]){
		{art_explosion, 0xB400},
	}
};

static const PLCList PLC_GameOver = {
	1,
	(const PLC[]){
		{art_game_over, 0xABC0},
	}
};

static const PLCList PLC_GHZ = {
	12,
	(const PLC[]){
		{art_ghz1, 0x0000},
		{art_ghz2, 0x39A0},
		{art_ghz_stalk, 0x6B00},
		{art_ghz_rock, 0x7A00},
		{art_crabmeat, 0x8000},
		{art_buzz_bomber, 0x8880},
		{art_chopper, 0x8F60},
		{art_newtron, 0x9360},
		{art_motobug, 0x9E00},
		{art_spikes, 0xA360},
		{art_springh, 0xA460},
		{art_springv, 0xA660},
	}
};

static const PLCList PLC_GHZ2 = {
	6,
	(const PLC[]){
		{art_ghz_swing, 0x7000},
		{art_ghz_bridge, 0x71C0},
		{art_ghz_log, 0x7300},
		{art_ghz_ball, 0x7540},
		{art_ghz_wall1, 0xA1E0},
		{art_ghz_wall2, 0x6980},
	}
};

static const PLCList PLC_LZ = {
	12,
	(const PLC[]){
		{art_lz, 0x0000},
		{art_plc_LZBlock1, 0x3C00},
		{art_plc_LZBlock2, 0x3E00},
		{art_plc_LZSplash, 0x4B20},
		{art_plc_LZWater, 0x6000},
		{art_plc_LZSpikeChain, 0x6200},
		{art_plc_LZFlapDoor, 0x6500},
		{art_plc_LZBubbles, 0x6900},
		{art_plc_LZBlock3, 0x7780},
		{art_plc_LZDoor1, 0x7880},
		{art_plc_LZHarpoon, 0x7980},
		{art_plc_Burrobot, 0x94C0},
	}
};

static const PLCList PLC_LZ2 = {
	12,
	(const PLC[]){
		{art_plc_LZPole, 0x7BC0},
		{art_plc_LZDoor2, 0x7CC0},
		{art_plc_LZWheel, 0x7EC0},
		{art_plc_LZGargoyle, 0x5D20},
		{art_plc_LZPlatform, 0x89E0},
		{art_plc_Orbinaut, 0x8CE0},
		{art_plc_Jaws, 0x90C0},
		{art_plc_LZSwitch, 0xA1E0},
		{art_plc_LZCork, 0xA000},
		{art_spikes, 0xA360},
		{art_springh, 0xA460},
		{art_springv, 0xA660},
	}
};

static const PLCList PLC_MZ = {
	10,
	(const PLC[]){
		{art_mz, 0x0000},
		{art_plc_MZMetal, 0x6000},
		{art_plc_MZFire, 0x68A0},
		{art_ghz_swing, 0x7000},
		{art_plc_MZGlass, 0x71C0},
		{art_plc_MZLava, 0x7500},
		{art_plc_Buzz, 0x8880},
		{art_plc_Yadrin, 0x8F60},
		{art_plc_Basaran, 0x9700},
		{art_plc_Caterkiller, 0x9FE0},
	}
};

static const PLCList PLC_MZ2 = {
	5,
	(const PLC[]){
		{art_plc_MZSwitch, 0xA260},
		{art_spikes, 0xA360},
		{art_springh, 0xA460},
		{art_springv, 0xA660},
		{art_plc_MZBlock, 0x5700},
	}
};

static const PLCList PLC_SLZ = {
	9,
	(const PLC[]){
		{art_slz, 0x0000},
		{art_plc_Bomb, 0x8000},
		{art_plc_SLZOrbinaut, 0x8520},
		{art_plc_SLZFire, 0x9000},
		{art_plc_SLZBlock, 0x9C00},
		{art_plc_SLZWall, 0xA260},
		{art_spikes, 0xA360},
		{art_springh, 0xA460},
		{art_springv, 0xA660},
	}
};

static const PLCList PLC_SLZ2 = {
	6,
	(const PLC[]){
		{art_plc_SLZSeesaw, 0x6E80},
		{art_plc_SLZFan, 0x7400},
		{art_plc_SLZPylon, 0x7980},
		{art_slz_swing, 0x7B80},
		{art_plc_SLZCannon, 0x9B00},
		{art_plc_SLZSpike, 0x9E00},
	}
};

static const PLCList PLC_SYZ = {
	5,
	(const PLC[]){
		{art_syz, 0x0000},
		{art_plc_Crabmeat, 0x8000},
		{art_plc_Buzz, 0x8880},
		{art_plc_Yadrin, 0x8F60},
		{art_plc_Roller, 0x9700},
	}
};

static const PLCList PLC_SYZ2 = {
	8,
	(const PLC[]){
		{art_plc_SYZBumper, 0x7000},
		{art_plc_SYZBigSpike, 0x72C0},
		{art_plc_SYZSmallSpike, 0x7740},
		{art_plc_Caterkiller, 0x9FE0},
		{art_plc_LZSwitch, 0xA1E0},
		{art_spikes, 0xA360},
		{art_springh, 0xA460},
		{art_springv, 0xA660},
	}
};

static const PLCList PLC_SBZ = {
	12,
	(const PLC[]){
		{art_sbz, 0x0000},
		{art_plc_SBZStomper, 0x5800},
		{art_plc_SBZDoor1, 0x5D00},
		{art_plc_SBZGirder, 0x5E00},
		{art_plc_BallHog, 0x6040},
		{art_plc_SBZDisc, 0x6880},
		{art_plc_SBZJunction, 0x6900},
		{art_plc_SBZSpike, 0x7220},
		{art_plc_SBZCutter, 0x76A0},
		{art_plc_SBZFlame, 0x7B20},
		{art_plc_SBZFloor, 0x7EA0},
		{art_plc_SBZBlock, 0x9860},
	}
};

static const PLCList PLC_SBZ2 = {
	13,
	(const PLC[]){
		{art_plc_Caterkiller, 0x5600},
		{art_plc_Bomb, 0x8000},
		{art_plc_Orbinaut, 0x8520},
		{art_plc_SBZSlideFloor, 0x8C00},
		{art_plc_SBZDoor2, 0x8DE0},
		{art_plc_SBZElectric, 0x8FC0},
		{art_plc_SBZTrapdoor, 0x9240},
		{art_plc_SBZFloor, 0x7F20},
		{art_plc_SBZSpinPlatform, 0x9BE0},
		{art_plc_LZSwitch, 0xA1E0},
		{art_spikes, 0xA360},
		{art_springh, 0xA460},
		{art_springv, 0xA660},
	}
};

static const PLCList PLC_Boss = {
	6,
	(const PLC[]){
		{art_boss_main, 0x8000},
		{art_boss_weapons, 0x8D80},
		{art_prison_capsule, 0x93A0},
		{art_plc_Bomb, 0xA300},
		{art_plc_SLZSpike, 0xA300},
		{art_boss_exhaust, 0xA540},
	}
};

static const uint8_t art_title_card[] = {
#include "Resource/Art/TitleCard.h"
};
static const uint8_t art_credit_text[] = {
#include "Resource/Art/CreditsFont.h"
};

static const PLCList PLC_TitleCard = {
	1, (const PLC[]){
		{art_title_card, 0xB000},
	}
};
static const uint8_t art_EndFlower[] = {
#include "Resource/Art/EndFlower.h"
};
static const uint8_t art_EndEm[] = {
#include "Resource/Art/EndEm.h"
};
static const uint8_t art_EndSonic[] = {
#include "Resource/Art/EndSonic.h"
};
static const uint8_t art_EndStH[] = {
#include "Resource/Art/EndStH.h"
};

static const PLCList PLC_Ending = {
	14, (const PLC[]){
		{art_ghz1, 0x0000},
		{art_ghz2, 0x39A0},
		{art_ghz_stalk, 0x6B00},
		{art_EndFlower, 0x7400},
		{art_EndEm, 0x78A0},
		{art_EndSonic, 0x7C20},
		{art_animal_Rabbit, 0xAA60},
		{art_animal_Chicken, 0xACA0},
		{art_animal_Penguin, 0xAE60},
		{art_animal_Seal, 0xB0A0},
		{art_animal_Pig, 0xB260},
		{art_animal_Flicky, 0xB4A0},
		{art_animal_Squirrel, 0xB660},
		{art_EndStH, 0xB8A0},
	}
};
static const uint8_t art_TryAgain[] = {
#include "Resource/Art/TryAgain.h"
};

static const PLCList PLC_TryAgain = {
	3, (const PLC[]){
		{art_EndEm, 0x78A0},
		{art_TryAgain, 0x7C20},
		{art_credit_text, 0xB400},
	}
};

static const PLCList PLC_EggmanSBZ2 = {
	3, (const PLC[]){
		{art_plc_SBZBlock, 0xA300},
		{art_fz_runner, 0x8000},
		{art_plc_LZSwitch, 0x9400},
	}
};

static const uint8_t art_ss_result_emeralds[] = {
#include "Resource/Art/SSResultEmerald.h"
};
static const uint8_t art_mini_sonic[] = {
#include "Resource/Art/MiniSonic.h"
};
static const PLCList PLC_SSResult = {
	2, (const PLC[]){
		{art_ss_result_emeralds, 0xA820},
		{art_mini_sonic, 0xAA20},
	}
};

static const PLCList PLC_FZBoss = {
	5,
	(const PLC[]){
		{art_fz_escape, 0x7400},
		{art_boss_final, 0x6000},
		{art_boss_main, 0x8000},
		{art_fz_runner, 0x8E00},
		{art_boss_exhaust, 0xA540},
	}
};

static const PLCList PLC_Signpost = {
	3,
	(const PLC[]){
		{art_signpost,     0xD000},
		{art_hidden_bonus, 0x96C0},
		{art_big_flash,    0x8C40},
	}
};

static const PLCList PLC_SpecialStage = {
	17,
	(const PLC[]){
		{art_ss_clouds,  0x0000},
		{art_ss_back,    0x0A20},
		{art_ss_wall,    0x2840},
		{art_bumper,     0x4760},
		{art_ss_goal,    0x4A20},
		{art_ss_speed,   0x4C60},
		{art_ss_rotate,  0x5E00},
		{art_ss_life,    0x6E00},
		{art_ss_twinkle, 0x7E00},
		{art_ss_checker, 0x8E00},
		{art_ss_ghost,   0x9E00},
		{art_ss_warp,    0xAE00},
		{art_ss_glass,   0xBE00},
		{art_ss_emerald, 0xEE00},
		{art_ss_zone1,   0xF2E0},
		{art_ss_zone2,   0xF400},
		{art_ss_zone3,   0xF520},
		//These last 3 are unused
		{art_ss_zone4,   0xF2E0},
		{art_ss_zone5,   0xF400},
		{art_ss_zone6,   0xF520},
	}
};

static const PLCList animals[6] = {
	{2, (const PLC[]){{art_animal_Rabbit, 0xB000}, {art_animal_Flicky, 0xB240}}},
	{2, (const PLC[]){{art_animal_Penguin, 0xB000}, {art_animal_Seal, 0xB240}}},
	{2, (const PLC[]){{art_animal_Squirrel, 0xB000}, {art_animal_Seal, 0xB240}}},
	{2, (const PLC[]){{art_animal_Pig, 0xB000}, {art_animal_Flicky, 0xB240}}},
	{2, (const PLC[]){{art_animal_Pig, 0xB000}, {art_animal_Chicken, 0xB240}}},
	{2, (const PLC[]){{art_animal_Rabbit, 0xB000}, {art_animal_Chicken, 0xB240}}},
};

//PLC list
static const PLCList *plcs[PlcId_Num] = {
	/* PlcId_Main        */ &PLC_Main,
	/* PlcId_Main2       */ &PLC_Main2,
	/* PlcId_Explode     */ &PLC_Explode,
	/* PlcId_GameOver    */ &PLC_GameOver,
	/* PlcId_GHZ         */ &PLC_GHZ,
	/* PlcId_GHZ2        */ &PLC_GHZ2,
	/* PlcId_LZ          */ &PLC_LZ,
	/* PlcId_LZ2         */ &PLC_LZ2,
	/* PlcId_MZ          */ &PLC_MZ,
	/* PlcId_MZ2         */ &PLC_MZ2,
	/* PlcId_SLZ         */ &PLC_SLZ,
	/* PlcId_SLZ2        */ &PLC_SLZ2,
	/* PlcId_SYZ         */ &PLC_SYZ,
	/* PlcId_SYZ2        */ &PLC_SYZ2,
	/* PlcId_SBZ         */ &PLC_SBZ,
	/* PlcId_SBZ2        */ &PLC_SBZ2,
	/* PlcId_TitleCard   */ &PLC_TitleCard,
	/* PlcId_Boss        */ &PLC_Boss,
	/* PlcId_Signpost    */ &PLC_Signpost,
	/* PlcId_Warp        */ NULL,
	/* PlcId_SpecialStage*/ &PLC_SpecialStage,
	/* PlcId_GHZAnimals  */ &animals[0],
	/* PlcId_LZAnimals   */ &animals[1],
	/* PlcId_MZAnimals   */ &animals[2],
	/* PlcId_SLZAnimals  */ &animals[3],
	/* PlcId_SYZAnimals  */ &animals[4],
	/* PlcId_SBZAnimals  */ &animals[5],
	/* PlcId_SSResult    */ &PLC_SSResult,
	/* PlcId_Ending      */ &PLC_Ending,
	/* PlcId_TryAgain    */ &PLC_TryAgain,
	/* PlcId_EggmanSBZ2  */ &PLC_EggmanSBZ2,
	/* PlcId_FZBoss      */ &PLC_FZBoss,
};

//PLC state
PLC plc_buffer[32];

static NemesisState plc_buffer_regs;
static uint16_t plc_buffer_reg18;
static uint16_t plc_buffer_reg1A;

//PLC interface
void AddPLC(PlcId plc)
{
	//Get PLC list to load
	const PLCList *list = plcs[plc];
	if (list == NULL)
		return;
	
	size_t used = 0;
	const size_t capacity = sizeof(plc_buffer) / sizeof(*plc_buffer);
	while (used < capacity && plc_buffer[used].art)
		used++;
	for (size_t i = 0; i < list->plcs; i++) {
		if (used == capacity) {
			RunPLC();
			ProcessDPLC();
			while (plc_buffer[capacity - 1].art) ProcessDPLC();
			used--;
		}
		plc_buffer[used++] = list->plc[i];
	}
}

void NewPLC(PlcId plc)
{
	//Get PLC list to load
	const PLCList *list = plcs[plc];
	if (list == NULL)
		return;
	
	//Clear previous PLCs
	ClearPLC();
	
	//Push PLCs to buffer
	for (size_t i = 0; i < list->plcs; i++)
		plc_buffer[i] = list->plc[i];
}

void ClearPLC()
{
	//Clear PLC buffer
	plc_buffer_reg18 = 0;
	memset(plc_buffer, 0, sizeof(plc_buffer));
}

void RunPLC()
{
	if (plc_buffer[0].art != NULL && plc_buffer_reg18 == 0)
	{
		plc_buffer_regs.source = plc_buffer[0].art;
		plc_buffer_regs.vram_mode = true;
		plc_buffer_regs.dictionary = nemesis_buffer;
		
		uint16_t header = (plc_buffer_regs.source[0] << 8) | plc_buffer_regs.source[1];
		
		plc_buffer_regs.source += 2;
		plc_buffer_regs.xor_mode = header & 0x8000;
		plc_buffer_reg18 = header & 0x7FFF;
		
		NemDecPrepare(&plc_buffer_regs);
		
		plc_buffer_regs.d0 = 0;
		plc_buffer_regs.d1 = 0;
		plc_buffer_regs.d2 = 0;
	}
}

static void ProcessDPLC_Main(size_t off)
{
	VDP_SeekVRAM(off);
	
	do
	{
		plc_buffer_regs.remaining = 8;
		
		//Inlined NemDec_WriteIter
		plc_buffer_regs.d3 = 8;
		plc_buffer_regs.d4 = 0;
		
		NemDecRun(&plc_buffer_regs);
		
		if (--plc_buffer_reg18 == 0)
		{
			//Pop one request off the buffer so that the next one can be filled
			for (size_t i = 0; i < sizeof(plc_buffer) / sizeof(*plc_buffer) - 1; i++)
				plc_buffer[i] = plc_buffer[i + 1];
			plc_buffer[sizeof(plc_buffer) / sizeof(*plc_buffer) - 1] = (PLC){0};
			return;
		}
	} while (--plc_buffer_reg1A != 0);
}

void ProcessDPLC()
{
	if (plc_buffer_reg18 != 0)
	{
		plc_buffer_reg1A = PLC_SPEED_1; //Process PLC_SPEED_1 tiles
		
		size_t off = plc_buffer[0].off;
		plc_buffer[0].off += PLC_SPEED_1 * 0x20;
		
		ProcessDPLC_Main(off);
	}
}

void ProcessDPLC2()
{
	if (plc_buffer_reg18 != 0)
	{
		plc_buffer_reg1A = PLC_SPEED_2; //Process PLC_SPEED_2 tiles
		
		size_t off = plc_buffer[0].off;
		plc_buffer[0].off += PLC_SPEED_2 * 0x20;
		
		ProcessDPLC_Main(off);
	}
}

void QuickPLC(PlcId plc)
{
	//Get PLC list to load and decompress immediately
	const PLCList *list = plcs[plc];
	if (list == NULL)
		return;
	for (size_t i = 0; i < list->plcs; i++)
	{
		VDP_SeekVRAM(list->plc[i].off);
		NemDec(list->plc[i].art);
	}
}

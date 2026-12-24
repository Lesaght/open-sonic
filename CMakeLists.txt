cmake_minimum_required(VERSION 3.12)

###########
# Options #
###########
set(BACKEND "SDL2" CACHE STRING "Which backend to use (SDL2)")
option(REV01 "Compile REV01 ROM" ON)
option(JAPANESE "Compile Japanese ROM" OFF)
option(FIX_BUGS "Fix bugs (completely screwed up code, not gameplay bugs)" OFF)
option(SPLASH "Enable the SSRG splash screen (for my own demo releases)" OFF)
# Development aid: draw the touch overlay on a desktop build so its layout can
# be inspected without a phone.
option(TOUCH_UI_TEST "Force the touch control overlay on desktop builds" OFF)
option(EMBED_AUDIO "Include the soundtrack and effects in a standalone desktop executable" OFF)

option(SANITIZE "Enable sanitization" OFF)
option(LTO "Enable link-time optimization" OFF)
option(MSVC_LINK_STATIC_RUNTIME "Link the static MSVC runtime library (Visual Studio only)" OFF)

#########
# Setup #
#########

# Define project, source, and includes
project(SoniCPort VERSION 1.1.0 LANGUAGES C)

add_executable(SoniCPort WIN32
	# Game
	"src/Main.c"
	"src/DevConsole.h"
	"src/DevConsoleServer.c"
	"src/Constants.h"
	"src/Macros.h"
	"src/Kosinski.c"
	"src/Kosinski.h"
	"src/Nemesis.c"
	"src/Nemesis.h"
	"src/MathUtil.c"
	"src/MathUtil.h"
	"src/Game.c"
	"src/Game.h"
	"src/Demo.c"
	"src/Demo.h"
	"src/Video.c"
	"src/Video.h"
	"src/Palette.c"
	"src/Palette.h"
	"src/PLC.c"
	"src/PLC.h"
	"src/PaletteCycle.c"
	"src/PaletteCycle.h"
	"src/GM_Sega.c"
	"src/GM_Sega.h"
	"src/GM_Title.c"
	"src/SaveGame.c"
	"src/StageList.c"
	"src/StageList.h"
	"src/GM_Title.h"
	"src/GM_Level.c"
	"src/GM_Level.h"
	"src/GM_Special.c"
	"src/GM_Special.h"
	"src/Level.c"
	"src/Level.h"
	"src/LevelDraw.c"
	"src/LevelDraw.h"
	"src/LevelScroll.c"
	"src/LevelScroll.h"
	"src/LevelCollision.c"
	"src/LevelCollision.h"
	"src/SpecialStage.c"
	"src/GM_Ending.c"
	"src/Object/Ending.c"
	"src/LZWaterFeatures.c"
	"src/SpecialStageBG.c"
	"src/SpecialStage.h"
	"src/HUD.c"
	"src/HUD.h"
	"src/Object.c"
	"src/Object.h"
	
	"src/Object/Sonic.c"
	"src/Object/Sonic.h"
	"src/Object/SpecialSonic.c"
	"src/Object/Signpost.c"
	"src/Object/TitleSonic.c"
	"src/Object/PSB.c"
	"src/Object/GHZBridge.c"
	"src/Object/Platform.c"
	"src/Object/Crabmeat.c"
	"src/Object/HUD.c"
	"src/Object/BuzzBomber.c"
	"src/Object/Ring.c"
	"src/Object/Monitor.c"
	"src/Object/Explosion.c"
	"src/Object/Chopper.c"
	"src/Object/TitleCard.c"
	"src/Object/Spikes.c"
	"src/Object/ShieldInvincibility.c"
	"src/Object/GameOverCard.c"
	"src/Object/GHZRock.c"
	"src/Object/Motobug.c"
	"src/Object/Spring.c"
	"src/Object/Newtron.c"
	"src/Object/GHZEdge.c"
	"src/Object/Bumper.c"
	"src/Object/Capsule.c"
	"src/Object/Collapse.c"
	"src/Object/AirBubbles.c"
	"src/Object/BallHog.c"
	"src/Object/Basaran.c"
	"src/Object/Bomb.c"
	"src/Object/Burrobot.c"
	"src/Object/Button.c"
	"src/Object/Cannonball.c"
	"src/Object/Caterkiller.c"
	"src/Object/ChainStomp.c"
	"src/Object/Checkpoint.c"
	"src/Object/DrownCount.c"
	"src/Object/Electrocuter.c"
	"src/Object/Elevator.c"
	"src/Object/Fan.c"
	"src/Object/Flamethrower.c"
	"src/Object/FlapDoor.c"
	"src/Object/FloatingBlock.c"
	"src/Object/Gargoyle.c"
	"src/Object/GeyserMaker.c"
	"src/Object/GiantRing.c"
	"src/Object/GirderBlock.c"
	"src/Object/GlassBlock.c"
	"src/Object/GrassFire.c"
	"src/Object/Harpoon.c"
	"src/Object/HiddenBonus.c"
	"src/Object/LZBlocks.c"
	"src/Object/LZConveyor.c"
	"src/Object/LZWaterfall.c"
	"src/Object/LargeGrass.c"
	"src/Object/LavaBall.c"
	"src/Object/LavaGeyser.c"
	"src/Object/LavaMaker.c"
	"src/Object/LavaWall.c"
	"src/Object/MarbleBrick.c"
	"src/Object/MovingBlock.c"
	"src/Object/Orbinaut.c"
	"src/Object/Pole.c"
	"src/Object/PushBlock.c"
	"src/Object/Roller.c"
	"src/Object/RotatingJunction.c"
	"src/Object/RunningDisc.c"
	"src/Object/SBZConveyor.c"
	"src/Object/Saw.c"
	"src/Object/ScrapStomp.c"
	"src/Object/Seesaw.c"
	"src/Object/SmallDoor.c"
	"src/Object/SmashBlock.c"
	"src/Object/SpikeBall.c"
	"src/Object/SpinConveyor.c"
	"src/Object/SpinPlatform.c"
	"src/Object/Staircase.c"
	"src/Object/Teleporter.c"
	"src/Object/VanishingPlatform.c"
	"src/Object/WaterSurface.c"
	"src/Object/Yadrin.c"
	"src/Object/ObjectAssets.c"
	"src/Object/BossBall.c"
	"src/Object/BossBlock.c"
	"src/Object/BossFinal.c"
	"src/Object/BossFire.c"
	"src/Object/BossGreenHill.c"
	"src/Object/BossLabyrinth.c"
	"src/Object/BossMarble.c"
	"src/Object/BossSpringYard.c"
	"src/Object/BossStarLight.c"
	"src/Object/ScrapEggman.c"
	"src/Object/SpecialResult.c"
	"src/Object/LevelFixtures.c"
	"src/Object/Credits.c"
	
	# Backend
	"src/Backend/MegaDrive.c"
	"src/Backend/MegaDrive.h"
	"src/Backend/VDP.c"
	"src/Backend/VDP.h"
	"src/Backend/Joypad.c"
	"src/Backend/Joypad.h"
	"src/Backend/Sound.h"
)

# Windows executable icon (ignored on other platforms).
if(WIN32)
	target_sources(SoniCPort PRIVATE "resources/windows/icon.rc")
endif()

add_executable(DeveloperConsole "src/DevConsoleClient.c")
target_include_directories(DeveloperConsole PRIVATE "src")

set(RESOURCES
	"Art/TryAgain"
	"Art/EndStH"
	"Art/EndSonic"
	"Art/EndEm"
	"Art/EndFlower"
	"Mappings/TryAgainEggman"
	"Mappings/EndingSonic"
	"Mappings/EndingSTH"
	"Mappings/EndingEmeralds"
	"Animation/TryAgainEggman"
	"Animation/EndingSonic"
	"Palette/SSCyc2"
	"Palette/SSCyc1"
	"Tilemap/SSBackground2"
	"Tilemap/SSBackground1"
	"Mappings/ActCards"
	"Mappings/ScrapEggman"
	"Mappings/SYZBossBlocks"
	"Mappings/PlasmaBalls"
	"Mappings/PlasmaBallLauncher"
	"Mappings/FZEggmobileLegs"
	"Mappings/FZEggmanCylinders"
	"Mappings/FZDamagedEggmobile"
	"Mappings/EggmanTrapFloor"
	"Mappings/Eggman"
	"Mappings/BossSpikeball"
	"Mappings/BossItems"
	"Animation/ScrapEggman"
	"Animation/PlasmaBalls"
	"Animation/PlasmaBallLauncher"
	"Animation/FZEggInShip"
	"Animation/Eggman"
	"Mappings/Yadrin"
	"Mappings/WaterSurface"
	"Mappings/VanishingPlatforms"
	"Mappings/Trapdoor"
	"Mappings/StomperDoor"
	"Mappings/Staircase"
	"Mappings/SpinningPlatforms"
	"Mappings/SpikeBallSYZ"
	"Mappings/SpikeBallLZ"
	"Mappings/SmashableGreenBlock"
	"Mappings/SmallDoor"
	"Mappings/SeesawBall"
	"Mappings/Seesaw"
	"Mappings/SawsPizzaCutters"
	"Mappings/RunningDisc"
	"Mappings/RotatingJunction"
	"Mappings/Roller"
	"Mappings/RingFlash"
	"Mappings/PushableBlocks"
	"Mappings/PoleThatBreaks"
	"Mappings/Orbinaut"
	"Mappings/MovingBlocks"
	"Mappings/MZLargeGreenGlassBlocks"
	"Mappings/MZLargeGrassyPlatforms"
	"Mappings/MZBricks"
	"Mappings/LavaWall"
	"Mappings/LavaGeyser"
	"Mappings/LZWaterfalls"
	"Mappings/LZMovingBlocks"
	"Mappings/LZConveyor"
	"Mappings/LZBlocks"
	"Mappings/HiddenBonuses"
	"Mappings/Harpoon"
	"Mappings/GirderBlock"
	"Mappings/GiantRing"
	"Mappings/Gargoyle"
	"Mappings/FloatingBlock"
	"Mappings/FlappingDoor"
	"Mappings/Flamethrower"
	"Mappings/Fireballs"
	"Mappings/Fan"
	"Mappings/Explosions"
	"Mappings/Elevator"
	"Mappings/Electrocuter"
	"Mappings/Checkpoint"
	"Mappings/ChainedStompers"
	"Mappings/Caterkiller"
	"Mappings/Button"
	"Mappings/Burrobot"
	"Mappings/Bubbles"
	"Mappings/Bomb"
	"Mappings/Basaran"
	"Mappings/BallHog"
	"Animation/Yadrin"
	"Animation/VanishingPlatforms"
	"Animation/SpinPlatform"
	"Animation/SpinConveyor"
	"Animation/SmallDoor"
	"Animation/Roller"
	"Animation/Orbinaut"
	"Animation/LavaWall"
	"Animation/LavaGeyser"
	"Animation/LZWaterfalls"
	"Animation/Harpoon"
	"Animation/GrassFire"
	"Animation/FlappingDoor"
	"Animation/Flamethrower"
	"Animation/Fireballs"
	"Animation/Electrocuter"
	"Animation/DrowningCountdown"
	"Animation/Burrobot"
	"Animation/Bubbles"
	"Animation/Bomb"
	"Animation/Basaran"
	"Animation/BallHog"
	"Icon"
	
	"Art/SegaREV00"
	"Art/SegaREV01"
	"Art/JapaneseCredits"
	"Art/TitleFG"
	"Art/Sonic"
	"Art/TitleSonic"
	"Art/TitleTM"
	"Art/TitleCard"
	"Art/GameOver"
	"Art/CreditsFont"
	"Art/Lamppost"
	"Art/HUD"
	"Art/HUDLife"
	"Art/Ring"
	"Art/Points"
	"Art/Monitor"
	"Art/Shield"
	"Art/Invincibility"
	"Art/Explosion"
	"Art/GHZStalk"
	"Art/GHZRock"
	"Art/Crabmeat"
	"Art/BuzzBomber"
	"Art/Chopper"
	"Art/Newtron"
	"Art/Motobug"
	"Art/Spikes"
	"Art/SpringH"
	"Art/SpringV"
	"Art/GHZSwing"
	"Art/SLZSwing"
	"Art/AnimalRabbit"
	"Art/AnimalChicken"
	"Art/AnimalPenguin"
	"Art/AnimalSeal"
	"Art/AnimalPig"
	"Art/AnimalFlicky"
	"Art/AnimalSquirrel"
	"Art/FZRunner"
	"Art/FZEscape"
	"Art/GHZBridge"
	"Art/GHZLog"
	"Art/GHZBall"
	"Art/GHZWall1"
	"Art/GHZWall2"
	"Art/Bumper"
	"Art/GHZ1"
	"Art/GHZ2"
	"Art/LZ"
	"Art/MZ"
	"Art/MZLavaSurface"
	"Art/MZLava"
	"Art/MZBackgroundTorch"
	"Art/SLZ"
	"Art/SYZ"
	"Art/SBZ"
	"Art/Boss_BossMain"
	"Art/Boss_BossWeapons"
	"Art/Boss_PrisonCapsule"
	"Art/Boss_BossExhaust"
	"Art/Boss_BossFinal"
	"Art/PLC_LZBlock1"
	"Art/PLC_LZBlock2"
	"Art/PLC_LZSplash"
	"Art/PLC_LZWater"
	"Art/PLC_LZSpikeChain"
	"Art/PLC_LZFlapDoor"
	"Art/PLC_LZBubbles"
	"Art/PLC_LZBlock3"
	"Art/PLC_LZDoor1"
	"Art/PLC_LZHarpoon"
	"Art/PLC_Burrobot"
	"Art/PLC_LZPole"
	"Art/PLC_LZDoor2"
	"Art/PLC_LZWheel"
	"Art/PLC_LZGargoyle"
	"Art/PLC_LZPlatform"
	"Art/PLC_Orbinaut"
	"Art/PLC_Jaws"
	"Art/PLC_LZSwitch"
	"Art/PLC_LZCork"
	"Art/PLC_MZMetal"
	"Art/PLC_MZFire"
	"Art/PLC_MZGlass"
	"Art/PLC_MZLava"
	"Art/PLC_Buzz"
	"Art/PLC_Yadrin"
	"Art/PLC_Basaran"
	"Art/PLC_Caterkiller"
	"Art/PLC_MZSwitch"
	"Art/PLC_MZBlock"
	"Art/PLC_Bomb"
	"Art/PLC_SLZOrbinaut"
	"Art/PLC_SLZFire"
	"Art/PLC_SLZBlock"
	"Art/PLC_SLZWall"
	"Art/PLC_SLZSeesaw"
	"Art/PLC_SLZFan"
	"Art/PLC_SLZPylon"
	"Art/PLC_SLZCannon"
	"Art/PLC_SLZSpike"
	"Art/PLC_Crabmeat"
	"Art/PLC_Roller"
	"Art/PLC_SYZBumper"
	"Art/PLC_SYZBigSpike"
	"Art/PLC_SYZSmallSpike"
	"Art/PLC_SBZStomper"
	"Art/PLC_SBZDoor1"
	"Art/PLC_SBZGirder"
	"Art/PLC_BallHog"
	"Art/PLC_SBZDisc"
	"Art/PLC_SBZJunction"
	"Art/PLC_SBZSpike"
	"Art/PLC_SBZCutter"
	"Art/PLC_SBZFlame"
	"Art/PLC_SBZFloor"
	"Art/PLC_SBZBlock"
	"Art/PLC_SBZSlideFloor"
	"Art/PLC_SBZDoor2"
	"Art/PLC_SBZElectric"
	"Art/PLC_SBZTrapdoor"
	"Art/PLC_SBZSpinPlatform"
	"Art/Signpost"
	"Art/HiddenBonus"
	"Art/BigFlash"
	"Art/BigRing"
	"Art/MiniSonic"
	"Art/GHZWaterfall"
	"Art/GHZFlowerLarge"
	"Art/GHZFlowerSmall"
	"Art/HUDNum"
	"Art/LifeNum"
	"Art/Text"
	"Art/SSClouds"
	"Art/SSBack"
	"Art/SSWall"
	"Art/SSGoal"
	"Art/SSSpeed"
	"Art/SSRotate"
	"Art/SSLife"
	"Art/SSTwinkle"
	"Art/SSChecker"
	"Art/SSGhost"
	"Art/SSWarp"
	"Art/SSGlass"
	"Art/SSEmerald"
	"Art/SSZone1"
	"Art/SSZone2"
	"Art/SSZone3"
	"Art/SSZone4"
	"Art/SSZone5"
	"Art/SSZone6"
	"Art/SSResultEmerald"
	
	"Tilemap/SegaREV00"
	"Tilemap/SegaREV01"
	"Tilemap/JapaneseCredits"
	"Tilemap/TitleFG"
	
	"Palette/SegaBG"
	"Palette/Title"
	"Palette/LevelSel"
	"Palette/Sonic"
	"Palette/GHZ"
	"Palette/LZ"
	"Palette/MZ"
	"Palette/SYZ"
	"Palette/SLZ"
	"Palette/SBZ1"
	"Palette/Special"
	"Palette/LZWater"
	"Palette/SBZ3"
	"Palette/SBZ3Water"
	"Palette/SBZ2"
	"Palette/SonicLZ"
	"Palette/SonicSBZ"
	"Palette/SSResults"
	"Palette/Continue"
	"Palette/Ending"
	"Palette/Sega1"
	"Palette/Sega2"
	"Palette/TitleCycle"
	"Palette/GHZCycle"
	
	"Animation/Sonic"
	"Animation/Signpost"
	"Animation/TitleSonic"
	"Animation/PSB"
	"Animation/Crabmeat"
	"Animation/BuzzBomber"
	"Animation/BuzzMissile"
	"Animation/Ring"
	"Animation/Monitor"
	"Animation/Chopper"
	"Animation/ShieldInvincibility"
	"Animation/Motobug"
	"Animation/Spring"
	"Animation/Newtron"
	
	"Mappings/Sonic"
	"Mappings/SonicDPLC"
	"Mappings/Signpost"
	"Mappings/TitleSonic"
	"Mappings/PSB"
	"Mappings/GHZBridge"
	"Mappings/Crabmeat"
	"Mappings/HUD"
	"Mappings/BuzzBomber"
	"Mappings/BuzzMissile"
	"Mappings/BuzzExplode"
	"Mappings/RingREV00"
	"Mappings/RingREV01"
	"Mappings/Monitor"
	"Mappings/Explosion"
	"Mappings/Chopper"
	"Mappings/TitleCard"
	"Mappings/Spikes"
	"Mappings/ShieldInvincibility"
	"Mappings/GameOver"
	"Mappings/GHZRock"
	"Mappings/Motobug"
	"Mappings/Spring"
	"Mappings/Newtron"
	"Mappings/GHZEdge"
	"Mappings/Bumper"
	"Mappings/Credits"
	"Mappings/SSRotate"
	"Mappings/SSGlass"
	"Mappings/SSUp"
	"Mappings/SSDown"
	"Mappings/SSEmerald"
	"Mappings/SSWall"
	"Mappings/SSResultEmerald"
	
	"Layout/GHZ1"
	"Layout/GHZ2"
	"Layout/GHZ3"
	"Layout/GHZBG"
	"Layout/LZ1"
	"Layout/LZ2"
	"Layout/LZ3"
	"Layout/LZBG"
	"Layout/MZ1"
	"Layout/MZ1BG"
	"Layout/MZ2"
	"Layout/MZ2BG"
	"Layout/MZ3"
	"Layout/MZ3BG"
	"Layout/SLZ1"
	"Layout/SLZ2"
	"Layout/SLZ3"
	"Layout/SLZBG"
	"Layout/SYZ1"
	"Layout/SYZ2"
	"Layout/SYZ3"
	"Layout/SYZBGREV00"
	"Layout/SYZBGREV01"
	"Layout/SBZ1"
	"Layout/SBZ1BG"
	"Layout/SBZ2"
	"Layout/SBZ2BG"
	"Layout/SBZ3"
	"Layout/Ending"
	
	"ObjectLayout/GHZ1"
	"ObjectLayout/GHZ2"
	"ObjectLayout/GHZ3REV00"
	"ObjectLayout/GHZ3REV01"
	"ObjectLayout/LZ1PF1"
	"ObjectLayout/LZ1PF2"
	"ObjectLayout/LZ1REV00"
	"ObjectLayout/LZ1REV01"
	"ObjectLayout/LZ2"
	"ObjectLayout/LZ2PF1"
	"ObjectLayout/LZ2PF2"
	"ObjectLayout/LZ3PF1"
	"ObjectLayout/LZ3PF2"
	"ObjectLayout/LZ3REV00"
	"ObjectLayout/LZ3REV01"
	"ObjectLayout/MZ1REV00"
	"ObjectLayout/MZ1REV01"
	"ObjectLayout/MZ2"
	"ObjectLayout/MZ3"
	"ObjectLayout/SLZ1"
	"ObjectLayout/SLZ2"
	"ObjectLayout/SLZ3"
	"ObjectLayout/SYZ1"
	"ObjectLayout/SYZ2"
	"ObjectLayout/SYZ3REV00"
	"ObjectLayout/SYZ3REV01"
	"ObjectLayout/SBZ1PF1"
	"ObjectLayout/SBZ1PF2"
	"ObjectLayout/SBZ1PF3"
	"ObjectLayout/SBZ1PF4"
	"ObjectLayout/SBZ1PF5"
	"ObjectLayout/SBZ1PF6"
	"ObjectLayout/SBZ1REV00"
	"ObjectLayout/SBZ1REV01"
	"ObjectLayout/SBZ2"
	"ObjectLayout/SBZ3"
	"ObjectLayout/FZ"
	"ObjectLayout/Ending"
	
	"Map16/GHZ"
	"Map16/LZ"
	"Map16/MZ"
	"Map16/SBZ"
	"Map16/SLZ"
	"Map16/SYZ"
	
	"Map256/GHZ"
	"Map256/LZ"
	"Map256/MZREV00"
	"Map256/MZREV01"
	"Map256/SBZREV00"
	"Map256/SBZREV01"
	"Map256/SLZ"
	"Map256/SYZ"
	
	"CollisionIndex/GHZ"
	"CollisionIndex/LZ"
	"CollisionIndex/MZ"
	"CollisionIndex/SLZ"
	"CollisionIndex/SYZ"
	"CollisionIndex/SBZ"
	
	"Collision/AngleMap"
	"Collision/HeightMap"
	"Collision/WidthMap"
	
	"Demo/IntroGHZ"
	"Demo/IntroMZ"
	"Demo/IntroSYZ"
	"Demo/IntroSS"
	"Demo/EndingGHZ1"
	"Demo/EndingMZ"
	"Demo/EndingSYZ"
	"Demo/EndingLZ"
	"Demo/EndingSLZ"
	"Demo/EndingSBZ1"
	"Demo/EndingSBZ2"
	"Demo/EndingGHZ2"
	
	"SSLayout/1"
	"SSLayout/2"
	"SSLayout/3"
	"SSLayout/4"
	"SSLayout/5REV00"
	"SSLayout/5REV01"
	"SSLayout/6REV00"
	"SSLayout/6REV01"
)

target_include_directories(SoniCPort PRIVATE "src")

##################
# Compiler flags #
##################

# Revision
if(REV01)
	target_compile_definitions(SoniCPort PRIVATE SCP_REV01)
else()
	target_compile_definitions(SoniCPort PRIVATE SCP_REV00)
endif()

# Region
if(JAPANESE)
	target_compile_definitions(SoniCPort PRIVATE SCP_JP)
endif()

# Bug fixes
if(FIX_BUGS)
	target_compile_definitions(SoniCPort PRIVATE SCP_FIX_BUGS)
endif()

# Sanitization
if(SANITIZE)
	set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Og -ggdb3 -fsanitize=address")
endif()

# Splash
if(SPLASH)
	target_compile_definitions(SoniCPort PRIVATE SCP_SPLASH)
	target_sources(SoniCPort PRIVATE
		"src/GM_SSRG.c"
		"src/GM_SSRG.h"
	)
	list(APPEND RESOURCES
		"SSRG/ArtLink"
		"SSRG/ArtMain"
		"SSRG/ArtSonic"
		"SSRG/ArtSquare"
		"SSRG/MapLink"
		"SSRG/MapMain"
		"SSRG/MapSquare"
	)
endif()

# Strip release builds
set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE} -s")

# Force warnings
if(CMAKE_C_COMPILER_ID STREQUAL "MSVC")
	target_compile_options(SoniCPort PRIVATE /W4)
else()
	target_compile_options(SoniCPort PRIVATE -Wall -Wextra -pedantic)
endif()

# Use LTO if requested
if(LTO)
	include(CheckIPOSupported)
	check_ipo_supported(RESULT result)
	if(result)
		set_target_properties(SoniCPort PROPERTIES INTERPROCEDURAL_OPTIMIZATION TRUE)
	endif()
endif()

##############################
# Other compile-time defines #
##############################

# Determine endianness
INCLUDE(TestBigEndian)
TEST_BIG_ENDIAN(ENDIAN)
if(ENDIAN)
	target_compile_definitions(SoniCPort PRIVATE SCP_BIG_ENDIAN)
else()
	target_compile_definitions(SoniCPort PRIVATE SCP_LIL_ENDIAN)
endif()

########
# MSVC #
########

# This is messy as hell, and has been replaced by CMAKE_MSVC_RUNTIME_LIBRARY,
# but that's a very recent CMake addition, so we're still doing it this way for now
if(CMAKE_C_COMPILER_ID STREQUAL "MSVC" AND MSVC_LINK_STATIC_RUNTIME)
	# Statically-link the CRT (vcpkg static libs do this)
	foreach(flag_var CMAKE_C_FLAGS CMAKE_C_FLAGS_DEBUG CMAKE_C_FLAGS_RELEASE CMAKE_C_FLAGS_MINSIZEREL CMAKE_C_FLAGS_RELWITHDEBINFO)
		if(${flag_var} MATCHES "/MD")
			string(REGEX REPLACE "/MD" "/MT" ${flag_var} "${${flag_var}}")
		endif()
	endforeach()
endif()

# Do some other MSVC fixes
if(CMAKE_C_COMPILER_ID STREQUAL "MSVC")
	# Disable warnings that normally fire up on MSVC when using "unsafe" functions instead of using MSVC's "safe" _s functions
	target_compile_definitions(SoniCPort PRIVATE _CRT_SECURE_NO_WARNINGS)
	
	# Make it so source files are recognized as UTF-8 by MSVC
	target_compile_options(SoniCPort PRIVATE "/utf-8")
	
	# Use `main` instead of `WinMain`
	set_target_properties(SoniCPort PROPERTIES LINK_FLAGS "/ENTRY:mainCRTStartup")
endif()

##########################
# Further compiler setup #
##########################

# Force strict C99
set_target_properties(SoniCPort PROPERTIES
	C_STANDARD 99
	C_STANDARD_REQUIRED ON
	C_EXTENSIONS OFF
)

# Set debug executable name
set_target_properties(SoniCPort PROPERTIES DEBUG_OUTPUT_NAME "SoniCPort_debug")

# Set output directory
set(BUILD_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin" CACHE PATH "Directory for game executables")

set_target_properties(SoniCPort PROPERTIES
	RUNTIME_OUTPUT_DIRECTORY ${BUILD_DIRECTORY}
	RUNTIME_OUTPUT_DIRECTORY_RELEASE ${BUILD_DIRECTORY}
	RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL ${BUILD_DIRECTORY}
	RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO ${BUILD_DIRECTORY}
	RUNTIME_OUTPUT_DIRECTORY_DEBUG ${BUILD_DIRECTORY}
)

set_target_properties(DeveloperConsole PROPERTIES
	RUNTIME_OUTPUT_DIRECTORY ${BUILD_DIRECTORY}
	RUNTIME_OUTPUT_DIRECTORY_RELEASE ${BUILD_DIRECTORY}
	RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL ${BUILD_DIRECTORY}
	RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO ${BUILD_DIRECTORY}
	RUNTIME_OUTPUT_DIRECTORY_DEBUG ${BUILD_DIRECTORY}
)

############
# Backends #
############

# Find PkgConfig for dependency linking
find_package(PkgConfig REQUIRED)

if(BACKEND MATCHES "SDL2")
	target_compile_definitions(SoniCPort PRIVATE SCP_BACKEND_SDL2)
	if(EMBED_AUDIO)
		if(MSVC)
			message(FATAL_ERROR "EMBED_AUDIO needs a compiler supporting GNU assembler .incbin")
		endif()
		file(GLOB AUDIO_ASSETS CONFIGURE_DEPENDS
			"${CMAKE_CURRENT_SOURCE_DIR}/audio_source/*.mp3"
			"${CMAKE_CURRENT_SOURCE_DIR}/audio_source/sfx/*.wav")
		set(AUDIO_HEADER "${CMAKE_CURRENT_BINARY_DIR}/EmbeddedAudio.h")
		add_custom_command(OUTPUT "${AUDIO_HEADER}"
			COMMAND ${CMAKE_COMMAND} "-DOUTPUT=${AUDIO_HEADER}" -P "${CMAKE_CURRENT_SOURCE_DIR}/scripts/embed-audio.cmake"
			DEPENDS ${AUDIO_ASSETS} scripts/embed-audio.cmake
			VERBATIM)
		target_sources(SoniCPort PRIVATE "${AUDIO_HEADER}")
		target_include_directories(SoniCPort PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
		target_compile_definitions(SoniCPort PRIVATE SCP_EMBED_AUDIO)
	endif()
	if(TOUCH_UI_TEST)
		target_compile_definitions(SoniCPort PRIVATE SCP_FORCE_TOUCH_UI)
	endif()
	target_sources(SoniCPort PRIVATE
		"src/Backend/SDL2/System.c"
		"src/Backend/SDL2/Render.c"
		"src/Backend/SDL2/DesktopIcon.c"
		"src/Backend/SDL2/Input.c"
		"src/Backend/SDL2/Gamepad.c"
		"src/Backend/SDL2/Feedback.c"
		"src/Backend/SDL2/Menu.c"
		"src/Backend/SDL2/Storage.c"
		"src/Backend/SDL2/Sound.c"
	)
	pkg_check_modules(MPG123 REQUIRED IMPORTED_TARGET libmpg123)
	target_link_libraries(SoniCPort PRIVATE PkgConfig::MPG123)
	target_link_directories(SoniCPort PRIVATE ${MPG123_LIBRARY_DIRS})
	# Static libmpg123 on Windows pulls path helpers from shlwapi; it must
	# follow the archive on the linker command line.
	if(WIN32)
		target_link_libraries(SoniCPort PRIVATE shlwapi)
	endif()

	# Compile and link SDL2
	set(SDL_SHARED_ENABLED_BY_DEFAULT OFF)
	if(CMAKE_C_COMPILER_ID STREQUAL "MSVC")
			set(LIBC ON CACHE INTERNAL "" FORCE)	# Needed to prevent possible 'symbol already defined' errors
	endif()
	add_subdirectory("lib/SDL" EXCLUDE_FROM_ALL)
	target_link_libraries(SoniCPort PRIVATE SDL2-static)
endif()

if(WIN32)
	target_link_libraries(SoniCPort PRIVATE ws2_32)
	target_link_libraries(DeveloperConsole PRIVATE ws2_32)
endif()

#######################
# Resource conversion #
#######################

# Build bin2h externally, so it isn't cross-compiled when SoniCPort is (Emscripten, cross-GCC, MinGW on Linux, etc.)
include(ExternalProject)

ExternalProject_Add(bin2h
	SOURCE_DIR "${CMAKE_SOURCE_DIR}/bin2h"
	DOWNLOAD_COMMAND ""
	UPDATE_COMMAND ""
	BUILD_BYPRODUCTS "<INSTALL_DIR>/bin/bin2h"
	CMAKE_ARGS
		-DCMAKE_INSTALL_PREFIX=<INSTALL_DIR>
		-DCMAKE_BUILD_TYPE=Release
	INSTALL_COMMAND
		${CMAKE_COMMAND} --build . --config Release --target install
)

ExternalProject_Get_Property(bin2h INSTALL_DIR)

add_executable(bin2h_tool IMPORTED)
add_dependencies(bin2h_tool bin2h)
set_target_properties(bin2h_tool PROPERTIES IMPORTED_LOCATION "${INSTALL_DIR}/bin/bin2h")

# Convert resources to header files
foreach(FILENAME IN LISTS RESOURCES)
	set(IN_DIR "${CMAKE_CURRENT_SOURCE_DIR}/res")
	set(OUT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src/Resource")
	get_filename_component(DIRECTORY "${FILENAME}" DIRECTORY)
	if(FILENAME MATCHES "^Layout/")
		# Level layouts are maintained as binary assets in levels/.
		get_filename_component(LAYOUT_NAME "${FILENAME}" NAME)
		if(LAYOUT_NAME STREQUAL "SYZBGREV00")
			set(IN_FILE "${CMAKE_CURRENT_SOURCE_DIR}/levels/syzbg (REV00).bin")
		elseif(LAYOUT_NAME STREQUAL "SYZBGREV01")
			set(IN_FILE "${CMAKE_CURRENT_SOURCE_DIR}/levels/syzbg (REV01).bin")
		else()
			string(TOLOWER "${LAYOUT_NAME}" LAYOUT_NAME_LOWER)
			set(IN_FILE "${CMAKE_CURRENT_SOURCE_DIR}/levels/${LAYOUT_NAME_LOWER}.bin")
		endif()
	else()
		set(IN_FILE "${IN_DIR}/${FILENAME}")
	endif()
	add_custom_command(
		OUTPUT "${OUT_DIR}/${FILENAME}.h"
		COMMAND ${CMAKE_COMMAND} -E make_directory "${OUT_DIR}/${DIRECTORY}"
		COMMAND bin2h_tool "${IN_FILE}" "${OUT_DIR}/${FILENAME}.h"
		DEPENDS bin2h_tool "${IN_FILE}"
		VERBATIM
	)
	target_sources(SoniCPort PRIVATE "${OUT_DIR}/${FILENAME}.h")
endforeach()


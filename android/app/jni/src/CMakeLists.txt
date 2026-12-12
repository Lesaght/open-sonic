cmake_minimum_required(VERSION 3.6)

project(SoniCPortAndroid)

set(SRC_ROOT ${CMAKE_CURRENT_LIST_DIR}/../../../..)

add_library(main SHARED
    ${SRC_ROOT}/src/Main.c
    ${SRC_ROOT}/src/DevConsoleServer.c
    ${SRC_ROOT}/src/Kosinski.c
    ${SRC_ROOT}/src/Nemesis.c
    ${SRC_ROOT}/src/MathUtil.c
    ${SRC_ROOT}/src/Game.c
    ${SRC_ROOT}/src/Demo.c
    ${SRC_ROOT}/src/Video.c
    ${SRC_ROOT}/src/Palette.c
    ${SRC_ROOT}/src/PLC.c
    ${SRC_ROOT}/src/PaletteCycle.c
    ${SRC_ROOT}/src/GM_Sega.c
    ${SRC_ROOT}/src/GM_Title.c
    ${SRC_ROOT}/src/SaveGame.c
    ${SRC_ROOT}/src/StageList.c
    ${SRC_ROOT}/src/GM_Level.c
    ${SRC_ROOT}/src/GM_Special.c
    ${SRC_ROOT}/src/Level.c
    ${SRC_ROOT}/src/LevelDraw.c
    ${SRC_ROOT}/src/LevelScroll.c
    ${SRC_ROOT}/src/LevelCollision.c
    ${SRC_ROOT}/src/SpecialStage.c
    ${SRC_ROOT}/src/GM_Ending.c
    ${SRC_ROOT}/src/Object/Ending.c
    ${SRC_ROOT}/src/LZWaterFeatures.c
    ${SRC_ROOT}/src/SpecialStageBG.c
    ${SRC_ROOT}/src/HUD.c
    ${SRC_ROOT}/src/Object.c
    ${SRC_ROOT}/src/Object/Sonic.c
    ${SRC_ROOT}/src/Object/SpecialSonic.c
    ${SRC_ROOT}/src/Object/Signpost.c
    ${SRC_ROOT}/src/Object/TitleSonic.c
    ${SRC_ROOT}/src/Object/PSB.c
    ${SRC_ROOT}/src/Object/GHZBridge.c
    ${SRC_ROOT}/src/Object/Platform.c
    ${SRC_ROOT}/src/Object/Crabmeat.c
    ${SRC_ROOT}/src/Object/HUD.c
    ${SRC_ROOT}/src/Object/BuzzBomber.c
    ${SRC_ROOT}/src/Object/Ring.c
    ${SRC_ROOT}/src/Object/Monitor.c
    ${SRC_ROOT}/src/Object/Explosion.c
    ${SRC_ROOT}/src/Object/Chopper.c
    ${SRC_ROOT}/src/Object/TitleCard.c
    ${SRC_ROOT}/src/Object/Spikes.c
    ${SRC_ROOT}/src/Object/ShieldInvincibility.c
    ${SRC_ROOT}/src/Object/GameOverCard.c
    ${SRC_ROOT}/src/Object/GHZRock.c
    ${SRC_ROOT}/src/Object/Motobug.c
    ${SRC_ROOT}/src/Object/Spring.c
    ${SRC_ROOT}/src/Object/Newtron.c
    ${SRC_ROOT}/src/Object/GHZEdge.c
    ${SRC_ROOT}/src/Object/Bumper.c
    ${SRC_ROOT}/src/Object/Capsule.c
    ${SRC_ROOT}/src/Object/Collapse.c
    ${SRC_ROOT}/src/Object/AirBubbles.c
    ${SRC_ROOT}/src/Object/BallHog.c
    ${SRC_ROOT}/src/Object/Basaran.c
    ${SRC_ROOT}/src/Object/Bomb.c
    ${SRC_ROOT}/src/Object/Burrobot.c
    ${SRC_ROOT}/src/Object/Button.c
    ${SRC_ROOT}/src/Object/Cannonball.c
    ${SRC_ROOT}/src/Object/Caterkiller.c
    ${SRC_ROOT}/src/Object/ChainStomp.c
    ${SRC_ROOT}/src/Object/Checkpoint.c
    ${SRC_ROOT}/src/Object/DrownCount.c
    ${SRC_ROOT}/src/Object/Electrocuter.c
    ${SRC_ROOT}/src/Object/Elevator.c
    ${SRC_ROOT}/src/Object/Fan.c
    ${SRC_ROOT}/src/Object/Flamethrower.c
    ${SRC_ROOT}/src/Object/FlapDoor.c
    ${SRC_ROOT}/src/Object/FloatingBlock.c
    ${SRC_ROOT}/src/Object/Gargoyle.c
    ${SRC_ROOT}/src/Object/GeyserMaker.c
    ${SRC_ROOT}/src/Object/GiantRing.c
    ${SRC_ROOT}/src/Object/GirderBlock.c
    ${SRC_ROOT}/src/Object/GlassBlock.c
    ${SRC_ROOT}/src/Object/GrassFire.c
    ${SRC_ROOT}/src/Object/Harpoon.c
    ${SRC_ROOT}/src/Object/HiddenBonus.c
    ${SRC_ROOT}/src/Object/LZBlocks.c
    ${SRC_ROOT}/src/Object/LZConveyor.c
    ${SRC_ROOT}/src/Object/LZWaterfall.c
    ${SRC_ROOT}/src/Object/LargeGrass.c
    ${SRC_ROOT}/src/Object/LavaBall.c
    ${SRC_ROOT}/src/Object/LavaGeyser.c
    ${SRC_ROOT}/src/Object/LavaMaker.c
    ${SRC_ROOT}/src/Object/LavaWall.c
    ${SRC_ROOT}/src/Object/MarbleBrick.c
    ${SRC_ROOT}/src/Object/MovingBlock.c
    ${SRC_ROOT}/src/Object/Orbinaut.c
    ${SRC_ROOT}/src/Object/Pole.c
    ${SRC_ROOT}/src/Object/PushBlock.c
    ${SRC_ROOT}/src/Object/Roller.c
    ${SRC_ROOT}/src/Object/RotatingJunction.c
    ${SRC_ROOT}/src/Object/RunningDisc.c
    ${SRC_ROOT}/src/Object/SBZConveyor.c
    ${SRC_ROOT}/src/Object/Saw.c
    ${SRC_ROOT}/src/Object/ScrapStomp.c
    ${SRC_ROOT}/src/Object/Seesaw.c
    ${SRC_ROOT}/src/Object/SmallDoor.c
    ${SRC_ROOT}/src/Object/SmashBlock.c
    ${SRC_ROOT}/src/Object/SpikeBall.c
    ${SRC_ROOT}/src/Object/SpinConveyor.c
    ${SRC_ROOT}/src/Object/SpinPlatform.c
    ${SRC_ROOT}/src/Object/Staircase.c
    ${SRC_ROOT}/src/Object/Teleporter.c
    ${SRC_ROOT}/src/Object/VanishingPlatform.c
    ${SRC_ROOT}/src/Object/WaterSurface.c
    ${SRC_ROOT}/src/Object/Yadrin.c
    ${SRC_ROOT}/src/Object/ObjectAssets.c
    ${SRC_ROOT}/src/Object/BossBall.c
    ${SRC_ROOT}/src/Object/BossBlock.c
    ${SRC_ROOT}/src/Object/BossFinal.c
    ${SRC_ROOT}/src/Object/BossFire.c
    ${SRC_ROOT}/src/Object/BossGreenHill.c
    ${SRC_ROOT}/src/Object/BossLabyrinth.c
    ${SRC_ROOT}/src/Object/BossMarble.c
    ${SRC_ROOT}/src/Object/BossSpringYard.c
    ${SRC_ROOT}/src/Object/BossStarLight.c
    ${SRC_ROOT}/src/Object/ScrapEggman.c
    ${SRC_ROOT}/src/Object/SpecialResult.c
    ${SRC_ROOT}/src/Object/LevelFixtures.c
    ${SRC_ROOT}/src/Object/Credits.c
    ${SRC_ROOT}/src/Backend/MegaDrive.c
    ${SRC_ROOT}/src/Backend/VDP.c
    ${SRC_ROOT}/src/Backend/Joypad.c
    ${SRC_ROOT}/src/Backend/SDL2/System.c
    ${SRC_ROOT}/src/Backend/SDL2/Render.c
    ${SRC_ROOT}/src/Backend/SDL2/DesktopIcon.c
    ${SRC_ROOT}/src/Backend/SDL2/Input.c
    ${SRC_ROOT}/src/Backend/SDL2/Gamepad.c
    ${SRC_ROOT}/src/Backend/SDL2/Feedback.c
    ${SRC_ROOT}/src/Backend/SDL2/Menu.c
    ${SRC_ROOT}/src/Backend/SDL2/Storage.c
    ${SRC_ROOT}/src/Backend/SDL2/Sound.c
)

target_include_directories(main PRIVATE
    ${SRC_ROOT}/src
    ${SRC_ROOT}/src/Resource
)

target_compile_definitions(main PRIVATE
    SCP_REV01
    SCP_BACKEND_SDL2
    SCP_LIL_ENDIAN
)

# SDL2 from project lib
set(SDL_SHARED ON CACHE BOOL "" FORCE)
set(SDL_STATIC OFF CACHE BOOL "" FORCE)
set(SDL_TEST OFF CACHE BOOL "" FORCE)
add_subdirectory("${SRC_ROOT}/lib/SDL" SDL_build)

# mpg123
set(MPG123_DIR ${CMAKE_CURRENT_LIST_DIR}/../mpg123)
add_subdirectory(${MPG123_DIR} mpg123_build)
target_include_directories(main PRIVATE ${MPG123_DIR}/include)

if(TARGET SDL2)
    target_link_libraries(main SDL2 mpg123 log android GLESv1_CM GLESv2 OpenSLES)
elseif(TARGET SDL2-static)
    target_link_libraries(main SDL2-static mpg123 log android GLESv1_CM GLESv2 OpenSLES)
else()
    message(FATAL_ERROR "SDL2 target not found")
endif()

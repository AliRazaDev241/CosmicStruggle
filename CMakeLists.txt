cmake_minimum_required(VERSION 3.16)
project(CosmicStruggle VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Fix CMake 4 compatibility for Raylib
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

# Configure FetchContent for Raylib
include(FetchContent)
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.0 # Use a stable tag instead of master to prevent unexpected breakages
)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE) # Don't build raylib examples
FetchContent_MakeAvailable(raylib)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/lib)

# Define the executable target
add_executable(${PROJECT_NAME}
    src/main.cpp
    src/core/App.cpp
    src/scenes/LoadingScene.cpp
    src/scenes/MenuScene.cpp
    src/scenes/GameplayScene.cpp
    src/scenes/SettingsScene.cpp
    src/scenes/PauseOverlay.cpp
    src/scenes/DebugMenuOverlay.cpp
    src/systems/CameraSystem.cpp
    src/entities/Player.cpp
    src/entities/Projectile.cpp
    src/entities/Enemy.cpp
    src/entities/Weapon.cpp
    src/systems/Animator.cpp
    src/systems/SpawnSystem.cpp
    src/behaviors/ChaseBehavior.cpp
    src/behaviors/KeepDistanceBehavior.cpp
    src/behaviors/BounceBehavior.cpp
    src/behaviors/StraightCardinalBehavior.cpp
    src/behaviors/LockedTrajectoryBehavior.cpp
    src/behaviors/StraightShotAttack.cpp
    src/behaviors/ProximityExplodeAttack.cpp
    src/gamemodes/StandardMode.cpp
    src/objectives/KillCountObjective.cpp
    src/objectives/SurviveTimeObjective.cpp
    src/objectives/MaxKillsObjective.cpp
    src/audio/AudioManager.cpp
    src/platform/MouseKeyboardInput.cpp
)

# Link libraries
target_link_libraries(${PROJECT_NAME} PRIVATE raylib)

# Define DEBUG_TOOLS_ENABLED for Debug builds only
target_compile_definitions(${PROJECT_NAME} PRIVATE $<$<CONFIG:Debug>:DEBUG_TOOLS_ENABLED>)

# Ensure correct linkage on Windows
if(WIN32)
    target_link_libraries(${PROJECT_NAME} PRIVATE winmm)
endif()

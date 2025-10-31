cmake_minimum_required(VERSION 3.15)
project(Skyfall VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler flags
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)

# Source files
set(SOURCES
    src/main.cpp
    src/core/Vector3.cpp
    src/core/Character.cpp
    src/core/Item.cpp
    src/core/Inventory.cpp
    src/classes/Mage.cpp
    src/classes/Warrior.cpp
    src/classes/Assassin.cpp
    src/classes/Medic.cpp
    src/classes/Ranger.cpp
    src/classes/Paladin.cpp
    src/systems/CombatSystem.cpp
    src/systems/ExtractionSystem.cpp
    src/systems/LootSystem.cpp
    src/systems/GameSession.cpp
    src/entities/Enemy.cpp
    src/entities/Map.cpp
)

# Executable
add_executable(skyfall ${SOURCES})

# Installation
install(TARGETS skyfall DESTINATION bin)

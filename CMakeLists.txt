cmake_minimum_required(VERSION 3.16)
project(HelloQt VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Needed for Qt's meta-object compiler
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets LinguistTools)

add_executable(MinecraftServerManager
  src/main.cpp
  src/MainWindow.cpp
  src/MainWindow.h
)

target_link_libraries(MinecraftServerManager PRIVATE Qt6::Widgets)

# Translations: the source language is English (the strings inside tr()),
# so only the other languages need a .ts file.
# Build target "update_translations" re-scans the code and updates the .ts files.
# Building the app compiles the .ts into .qm and embeds them in the executable.
qt_add_translations(MinecraftServerManager
  TS_FILES translations/app_fr.ts
)

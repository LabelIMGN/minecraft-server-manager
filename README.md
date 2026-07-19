# Minecraft Server Admin

Internal Qt6/C++ tool for medialab admins to start the Minecraft server
and manage users via RCON, without needing terminal access.

[!IMPORTANT]
The server executable has to run at least once to create the files this manager needs 

## Build
cmake -B build -G Ninja -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build

## Requirements
- Minecraft server files and folder
- Qt6
- mcrcon

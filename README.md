## About 
NooDS-Wii is a port of Hydr8gon's NooDS emulator to the wii by radicalten.

## Instructions:
NooDS-Wii requires original DS (Not DSi or 3ds) bios files: <br />
Settings::bios9Path    = "sd:/noods/bios/bios9.bin"; <br />
Settings::bios7Path    = "sd:/noods/bios/bios7.bin"; <br />
Settings::firmwarePath = "sd:/noods/bios/firmware.bin"; <br />
Settings::gbaBiosPath  = "sd:/noods/bios/gba_bios.bin"; <br />

The program starts in the sd:/noods/ folder and will search for these files in sd:/noods/bios/ <br />
You may store your roms in a preferred place such as sd:/noods/roms, sd:/noods/nds, or sd:/noods/gba  <br />

## Current Progress:
3D games run at 10-30 fps, 2D at 20-60 fps  <br />
Wii remote, Gamecube controller, Wii Classic controller, USB game controllers and USB keyboards are supported.

## Building
Needs devkitPro with devkitPPC and libogc. The input and update libraries are git submodules:
```
git clone --recurse-submodules https://github.com/quatric/NooDS-Wii.git
make
```
`make WII_INPUT=0` falls back to the in-tree Wii Remote / GameCube polling, and `make WII_UPDATE=0` leaves out the
update check, so the same tree can be timed with and without either library.

## Libraries
- [libwiiinput](https://github.com/quatric/libwiiinput) reads every controller: Wii Remote (with Nunchuk or Classic Controller),
  GameCube pads, the GameCube adapter for Wii U, USB game controllers and a USB keyboard as a controller.
- [libwiiupdate](https://github.com/quatric/libwiiupdate) checks GitHub for a newer release when the app starts and offers to install it
  from the file browser or settings menu (never while a game is running).

## Channel Icon
<img width="128" height="48" alt="icon" src="https://github.com/user-attachments/assets/abfebd7a-7400-481c-ad71-ae433ccf3670" />
<br />
Channel icon designed by Niuus based on Hydr8gon's NooDS logo.

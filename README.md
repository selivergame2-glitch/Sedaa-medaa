# UNDERTALE: Mega Drive Fan Demo (starter project)

A tiny, original-content fan-game prototype for Sega Mega Drive / Genesis, written for the SGDK development kit. It is not an official Undertale port and uses no original game assets or soundtrack.

## What is in this prototype
- Title screen and a short Ruins-style intro
- A simple Flowey encounter
- Bullet-dodge arena (`@` is the soul, `*` are attacks)
- D-pad movement, A = Mercy, B = Fight, Start = advance/restart

## Build to a ROM
This source requires SGDK (Sega Genesis Development Kit) and its supported m68k toolchain.

1. Install SGDK and set the `GDK` environment variable to its installation directory.
2. From this project directory, run `make` using the SGDK-provided makefile setup. If your SGDK installation expects a project Makefile, create one containing:

   ```make
   GDK ?= /path/to/sgdk
   include $(GDK)/makefile.gen
   ```

3. The generated `.bin` file in the `out` directory can be opened in a Mega Drive emulator such as BlastEm or Genesis Plus GX.

This environment did not have the SGDK compiler installed, so this package contains the source project, not a compiled ROM. The code is a starter prototype; it has not been compiled or tested on hardware.

## MikuPan PS5 v0.1.3

The PlayStation 5 build of MikuPan v0.1.5-over-shoulder: two new controls for
the Over the Shoulder camera.

## New

- **Quick Turn** (Over the Shoulder camera, on by default): hold the left
  stick towards the camera, **then** press Run. The camera swings round
  behind Miku and she keeps running that way while the stick stays held. Run
  already held when you pull the stick back just runs towards the camera, as
  before. **Settings › Game › Camera › Quick Turn** turns it off.
- **L3 Run** (Over the Shoulder camera, off by default): clicking the left
  stick runs too, and the Run button still does; L3 with R3 still opens the overlay. **Hold** runs while L3 is
  held; **Toggle** starts running on a click and stops when you let go of the
  stick or click again. While running with L3, pulling the stick back and
  pressing Run still quick-turns. **Settings › Game › Camera › L3 Run**.
- The README now documents every Over the Shoulder camera feature and setting.

## Updating

Replace `/data/homebrew/PPSA39390` with the `PPSA39390` folder from this zip.
Everything in `/data/MikuPan/` (game files, settings, saves, converted
textures) stays as it is.

## Installing

This package is for the **US (NTSC-U)** disc.

1. Copy the `PPSA39390` folder to `/data/homebrew/` on the console (or
   `homebrew/` on a USB drive) for ShadowMount+ to mount. It appears on the home
   screen as **MikuPan PS5**.
2. Copy `IMG_HD.BIN` and `IMG_BD.BIN` from your disc to `/data/MikuPan/`.
3. For the FMV cutscenes, also copy the disc's `MOVIE` and `MOVIE2` folders to
   `/data/MikuPan/`, so that `/data/MikuPan/MOVIE/SCN0010.PSS` exists.
   Upper or lower case names both work.
4. Start it. The first launch converts the game's textures once (about two
   minutes); later launches start straight away.

Settings, saves, the converted textures, the shader cache and `mikupan.log`
are kept in `/data/MikuPan/`. If the game crashes, `crash.log` there says
where; please include it and `mikupan.log` when reporting a problem.

## Known issues

- There is no on-screen keyboard and no file browser, so PS2 save transfer is
  not available on the console.

# What is MikuPan?
MikuPan is an in progress port of Fatal Frame 1 PS2 to PC running natively, no emulation. Still very early work.


![logo](resources/mikupan.png)

[![Discord](https://badgen.net/badge/icon/discord?icon=discord&label)](https://discord.gg/Ap4Sfcmwd9)
![Downloads](https://img.shields.io/github/downloads/Mikompilation/MikuPan/total)

# Camera view
The game normally frames each room with its original fixed camera angles. The
in-game Settings menu (Game page, *Camera* section) chooses the *Camera View*:
**Fixed** (the original angles, the default), **Over the Shoulder**, or **First
Person** (through Miku's eyes).

## Over the Shoulder
A modern follow camera that hangs behind and beside Miku.

### Looking and walking
- **Right stick or mouse** orbits the camera. **Click the right stick (R3)** to
  swing it back behind Miku.
- **Left stick** walks her wherever it is pushed, as the camera sees it.
- **Camera Auto Follow** (on by default): while she walks and the right stick
  is idle, the camera drifts back behind her. It follows her turns left and
  right but leaves her alone when she walks towards the camera, so you can
  still run back towards it.
- **Camera cuts keep your direction.** When the view changes under you (a
  door, a scripted angle, a search), a held stick keeps her walking the way she
  was. Steering more than 50 degrees, or letting go, hands the direction to the
  camera on screen; back on this camera with the stick still held, the
  direction eases onto it in about half a second.
- **Quick Turn** (on by default): hold the left stick towards the camera,
  **then** press Run. The camera swings round behind Miku and she keeps running
  that way while the stick stays held. The order matters: Run already held when
  you pull the stick back just runs towards the camera, as before. While L3 Run
  is running, a press of the Run button itself still quick-turns. The right
  stick, the mouse or R3 takes over the swing at once.
- **L3 Run** (off by default): clicking the left stick runs too, and the Run
  button still does.
  - **Hold** runs while L3 is held.
  - **Toggle** starts running on a click; letting go of the stick, or another
    click, stops it.
  - It only works with this camera on, and only while Miku walks freely. L3
    with Start (L3 with R3 on the PS5) still opens the overlay.

### What it sees
- **Collision:** it collides with the scenery as it is drawn. It looks over
  low furniture, stops short of walls and doors, and looks through thin props
  such as ropes and poles. If a wall pushes it right up against Miku, she is
  hidden so she does not fill the screen.
- **Doors:** doors that load the next part of the house keep the camera over
  the shoulder instead of flashing the fixed angle.
- **Coming back:** after another camera has had the screen, it returns to the
  angle you left it at if Miku is still standing where she was and facing the
  same way.
- **The Camera Obscura:** raising it turns Miku towards where the camera looks,
  so the viewfinder opens on what you were looking at.

### Scripted angles: the Scare Camera
When the game switches to one of its scripted angles for a scare or staged
moment, *Scare Camera* decides what happens: **Guided** (default) stays over
the shoulder but turns towards what the shot frames if it is off screen,
**Original** cuts to the authored shot, and **Off** ignores it. Cutscenes,
apparition events and save points keep their original cameras.

### Settings
Saved in `mikupan.ini` under `[over_shoulder_camera]`:

| Setting | ini key | Default | Range |
|---|---|---|---|
| Over the Shoulder on | `enabled` | 0 | 0 / 1 |
| Shoulder Side | `side_left` | 0 (right) | 0 right, 1 left |
| Camera Collision | `collision_enabled` | 1 | 0 / 1 |
| Camera Auto Follow | `auto_follow_enabled` | 1 | 0 / 1 |
| Scare Camera | `scare_camera` | 0 | 0 guided, 1 original, 2 off |
| Quick Turn | `quick_turn` | 1 | 0 / 1 |
| L3 Run | `l3_run` | 0 | 0 off, 1 hold, 2 toggle |
| Camera Distance | `distance` | 620 | 250–1500 (the menu offers 300–1200) |
| Camera Height | `pivot_height` | 560 | 200–900 |
| Shoulder offset | `side` | 150 | 0–400 |
| Camera Field of View | `fov_deg` | 62 | 40–100 |
| Camera Sensitivity | `sensitivity` | 1.0 | 0.1–4 |
| Stick turn speeds | `stick_yaw_speed_deg`, `stick_pitch_speed_deg` | 3.2, 2.2 | 0.1–10 degrees a frame |
| Resting pitch | `default_pitch_deg` | -8 | -40–35 |
| Smoothing | `smoothing` | 0.5 | 0 (rigid)–0.9 |
| Miku's turn speed | `turn_speed_deg` | 9 | 1–30 degrees a frame |

# Build
For now, building in `debug` is highly recommended due to issues related to the `release` build. The build process was made to automatically fetch all required dependencies of the project.

## CMake presets
Use the CMake presets to switch between the NTSC-U and PAL/EU builds without
editing cache variables manually. The default presets target NTSC-U game data;
the `*-eu` presets set `BUILD_EU_VERSION=ON` and target PAL/EU game data.

```powershell
cmake --preset debug
cmake --build --preset debug

cmake --preset debug-eu
cmake --build --preset debug-eu
```

Available native presets are `debug`, `debug-eu`, `release`, `release-eu`,
`relwithdebinfo`, and `relwithdebinfo-eu`.

## Assets
You need to copy the files `IMG_HD.BIN` and `IMG_BD.BIN` from the matching Fatal Frame ISO to the folder containing the `MikuPan` executable.

Use the NTSC-U (USA) ISO with the default presets, or the PAL (EU) ISO with an `*-eu` preset. NTSC-J (Japan) ISOs will *NOT* work.
The executable will be located at `{CMake-Build-Directory}/MikuPan`.


![logo](extern/required-files.png)

On first launch MikuPan converts the model and 2D textures of these files once
(a few seconds) into `IMG_TEX.BIN` next to its configuration; the game data
itself is not modified. Delete `IMG_TEX.BIN` to convert again.

Optionally, run [sgdstitch](tools/sgdstitch/README.md) on the two files to merge
the small PS2-sized mesh batches of the 3D models: characters need about half
the draw calls while drawing the same triangles.

## Windows
You need either `MinGW` or `Cygwin` with `gcc` and `CMake` in order to build `MikuPan`. `MSVC` with *CMake* will *ALSO* work. 

## Linux
`GCC`, `CMake`, `Make` and `Git` are required to build `MikuPan`.
FFmpeg is built automatically with only MPEG-1/2 video decoding, MPEG program
stream demuxing, MPEG elementary-stream probing, local file access and colour conversion. Movie audio uses
MikuPan's own decoder; FFmpeg audio codecs and resampling are disabled.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

To reuse shader bytecode already generated or downloaded, configure with
`-DMIKUPAN_COMPILE_SHADERS=OFF`.

## macOS
macOS is not officially supported: the maintainers have no Apple hardware to
actively test on, so it may break between releases. It has been verified to
build and run on Apple Silicon by contributors. Building needs the Xcode Command Line Tools
(`xcode-select --install`) plus `cmake`, `ninja` and `git` from Homebrew:

```sh
brew install cmake ninja git
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

SDL3, FFmpeg and SDL_shadercross are fetched and compiled from source during the
build; the first configure/build is slow because shadercross includes
DirectXShaderCompiler. The renderer uses the Metal backend of SDL_GPU, so no
Vulkan/MoltenVK install is needed. The result is a bare `build/MikuPan/MikuPan`
executable rather than a `.app` bundle.

## Android
Android builds use the NDK CMake toolchain and produce a debug-signed APK with
the `MikuPan-apk` target. Requirements: Android SDK 35 or newer, Android NDK
r28c or newer, Java JDK, Ninja, and a `zip` executable.

Android FFmpeg is consumed as prebuilt shared libraries. The preferred layout is
a merged `libffmpeg.so` for each ABI:

```text
extern/ffmpeg/android/arm64-v8a/include
extern/ffmpeg/android/arm64-v8a/lib/libffmpeg.so
```

The library may also live directly in the ABI folder:

```text
extern/ffmpeg/android/arm64-v8a/include
extern/ffmpeg/android/arm64-v8a/libffmpeg.so
```

The legacy local folder name is also supported:

```text
extern/ffmpeg/include
extern/ffmpeg-android/arm64-v8a/libffmpeg.so
```

Split FFmpeg libraries are also supported:

```text
extern/ffmpeg/android/arm64-v8a/include
extern/ffmpeg/android/arm64-v8a/lib/libavcodec.so
extern/ffmpeg/android/arm64-v8a/lib/libavformat.so
extern/ffmpeg/android/arm64-v8a/lib/libavutil.so
extern/ffmpeg/android/arm64-v8a/lib/libswscale.so
extern/ffmpeg/android/arm64-v8a/lib/libswresample.so
```

The default root is `extern/ffmpeg/android`. Set
`MIKUPAN_ANDROID_FFMPEG_ROOT` if your FFmpeg Android package lives somewhere
else. The root must contain ABI folders such as `arm64-v8a`.

If your headers are not under the ABI folder, set
`MIKUPAN_ANDROID_FFMPEG_INCLUDE_DIR` to the directory that contains
`libavcodec/avcodec.h`.

For a single merged library in a custom location, set
`MIKUPAN_ANDROID_FFMPEG_LIBRARY` directly to `libffmpeg.so`.

All native Android shared libraries must be compatible with 16 KB page-size
devices. MikuPan's Android build passes `-Wl,-z,max-page-size=16384` for
libraries it links locally, including SDL3. Prebuilt FFmpeg `.so` files must be
built with the same linker flag before they are packaged into the APK.

Example arm64 build:

```powershell
$env:ANDROID_HOME="C:\Users\willi\AppData\Local\Android\Sdk"
$env:ANDROID_NDK_HOME="$env:ANDROID_HOME\ndk\27.0.12077973"

$ninja="$env:ANDROID_HOME\cmake\3.22.1\bin\ninja.exe"
$bash="C:\msys64\usr\bin\bash.exe"
$make="C:\msys64\usr\bin\make.exe"
$zip="C:\msys64\usr\bin\zip.exe"

$buildTools="$env:ANDROID_HOME\build-tools\37.0.0"
$jbr="C:\Program Files\Android\Android Studio\jbr\bin"

cmake -S . -B cmake-build-android-arm64 -G Ninja `                
   -DCMAKE_MAKE_PROGRAM="$ninja" `
   -DBASH_EXECUTABLE="$bash" `
   -DMAKE_EXECUTABLE="$make" `
   -DCMAKE_TOOLCHAIN_FILE="$env:ANDROID_NDK_HOME\build\cmake\android.toolchain.cmake" `
   -DSDL_ANDROID_HOME="$env:ANDROID_HOME" `
   -DANDROID_ABI=arm64-v8a `
   -DANDROID_PLATFORM=android-21 `
   -DANDROID_STL=c++_static `
   -DCMAKE_BUILD_TYPE=Release

cmake --build cmake-build-android-arm64 --target MikuPan-apk
```

The APK is written to `cmake-build-android-arm64/MikuPan.apk`. You can also use
`install-MikuPan`, `start-MikuPan`, and `uninstall-MikuPan` targets when `adb` is
available. Set `-DMIKUPAN_ANDROID_APK=OFF` if you only want the Android native
`libmain.so` build.

The packaging automatically bundles the NDK's `libc++_shared.so` into
`lib/<abi>/` whenever it is needed — either because `-DANDROID_STL=c++_shared`
was used, or because a prebuilt library being packaged (such as FFmpeg) was
itself built against the shared C++ runtime. This prevents the app from crashing
on launch with "library libc++_shared.so not found". With `c++_static` and
prebuilt libraries that do not link the shared runtime, it is not bundled.

The APK packages MikuPan's own `resources/` directory. The Fatal Frame data is
not packaged; after installing, copy the required files to the app data folder:

```powershell
adb shell mkdir -p /sdcard/Android/data/io.github.mikompilation.mikupan/files
adb push IMG_HD.BIN /sdcard/Android/data/io.github.mikompilation.mikupan/files/IMG_HD.BIN
adb push IMG_BD.BIN /sdcard/Android/data/io.github.mikompilation.mikupan/files/IMG_BD.BIN
```

On Android 11 and newer, normal file managers usually cannot write to
`/sdcard/Android/data/...`. For a user-managed folder, put the files somewhere
like `Documents/MikuPan`, then use MikuPan's in-game folder picker to grant
access to that folder.

**Smooth 2D sprites** in renderer settings enables optional bilinear
magnification for UI sprites. It defaults to on; use **Save Configuration**
to retain changes. Effects and screen captures keep their original filtering.

## PlayStation 5 (experimental)
MikuPan cross-builds for a jailbroken PS5 as a native title folder that
[ShadowMount+](https://github.com/drakmor/ShadowMountPlus) can mount. It
renders with SDL_GPU's Vulkan backend on
[PS5_Vulkan](https://github.com/mihawk-99/PS5_Vulkan)'s RADV, Mesa's AMD
Vulkan driver ported to the console, which is linked into the title. SDL3 gets
the console's own video, audio and controller drivers from `ps5/sdl`. This is
early work.

What you need, on Linux or WSL2:

- `cmake`, `ninja-build`, `meson`, `git`, `curl`, `unzip`, `python3`, and
  [LLVM 22](https://github.com/llvm/llvm-project/releases) (RADV built with an
  older Clang does not link into a title).
- PS5_Vulkan with its RADV release archive built, by its own instructions:
  it fetches its payload SDK fork and builds RADV from
  [PS5_Mesa](https://github.com/mihawk-99/PS5_Mesa). Then build its
  converter and `libc.prx`:

  ```sh
  bash PS5_Vulkan/tools/rebuild-libc.sh
  ```

  That gives `.deps/native/radv-release/lib/libvulkan_radeon.ps5.a`,
  `build/runtime-shim/ps5-native-tool` and `runtime/libc.prx` inside
  PS5_Vulkan. Nothing from your console is needed.
- Compiled shaders: copy `resources/shaders/spirv`, `dxil` and `msl` from any
  MikuPan release zip into this repository's `resources/shaders/`.

Then configure and build with PS5_Vulkan's SDK and LLVM 22:

```sh
export LLVM_CONFIG=<LLVM 22>/bin/llvm-config
cmake -B build-ps5 -G Ninja \
      -DCMAKE_TOOLCHAIN_FILE=<PS5_Vulkan>/.deps/native/ps5-payload-sdk/toolchain/prospero.cmake \
      -DMIKUPAN_PS5_VULKAN_DIR=<PS5_Vulkan> \
      -DCMAKE_BUILD_TYPE=Debug -DMIKUPAN_COMPILE_SHADERS=OFF
cmake --build build-ps5 --target MikuPan
```

The title folder is written to `build-ps5/app/PPSA39390`. Copy it to
`/data/homebrew/` (or `homebrew/` on a USB drive) for ShadowMount+ to mount,
and put `IMG_HD.BIN` and `IMG_BD.BIN` from your disc in `/data/MikuPan/`, like
other homebrew keeps its files. For the FMV cutscenes, also copy the disc's
movie folders there as they are (`MOVIE` and `MOVIE2` on the US and Japanese
discs, `MOVIE3` and `MOVIE4` on the European one), so that for example
`/data/MikuPan/MOVIE/SCN0010.PSS` exists. Names are matched ignoring case.

Settings, the baked `IMG_TEX.BIN`, saves and `mikupan.log` also go to
`/data/MikuPan/`. If the title cannot write there, they go to its own
`/download0/MikuPan/` instead, and the game files can also be placed inside
the title folder itself (mounted read-only at `/app0`). The title reports its
progress as PS5 notifications, including which folder it uses.

| Option | Default | Meaning |
|---|---|---|
| `MIKUPAN_PS5_TITLE_ID` | `PPSA39390` | `PPSA` plus five digits; must be unique on the console |
| `MIKUPAN_PS5_CONCEPT_ID` | `39390` | Five digits |
| `MIKUPAN_PS5_CONTENT_SUFFIX` | `MIKUPANPROSPERO1` | 16 characters `A-Z` or `0-9` |
| `MIKUPAN_PS5_TITLE_NAME` | `MikuPan PS5` | Name on the home screen |
| `MIKUPAN_PS5_BACKGROUND` | (none) | A 16:9 picture (PNG or JPEG) for the home screen and launch screen; converted to `sce_sys/pic0.dds` and `pic1.dds` (3840x2160 BC7). Needs Python with numpy and Pillow. Use art you may redistribute if you share the title folder |
| `MIKUPAN_PS5_LAUNCH_BACKGROUND` | the background | A different picture for the launch screen |
| `MIKUPAN_PS5_BUILD_LABEL` | `MikuPanPS5-dev` | Build name on the title screen, in the start-up notification and the log |

### 5.1 surround

On the PS5, **Options → Audio → Sound Output** offers **5.1 Surround** beside
Stereo (`surround` under `[audio]` in `mikupan.ini`). It switches while the
game runs. Set the console's own audio output to 5.1 as well, and have the TV
pass the signal through. Over HDMI eARC, or with the console plugged into the
receiver, choose **Audio Format: Linear PCM**: the 5.1 mix arrives
uncompressed. Plain HDMI ARC carries only stereo PCM, so there choose
**Bitstream (Dolby)**, and the console encodes the mix as Dolby Digital 5.1.
Turn off the soundbar's or receiver's upmixing, or it spreads the stereo mix
over every speaker anyway. The PC build stays stereo.

The game was mixed for two speakers, so 5.1 moves only what the game itself
places in the room. It pans those by their direction from the camera, and that
same direction now also picks front or rear:

- In front of the camera a sound plays in front, behind it in the rears, and
  beside it between the two. Left and right work as in stereo.
- Everything the game does not place stays on the front pair, as mixed.
- The centre and the subwoofer channel are silent. A system's bass
  management still sends the low end to its subwoofer.

**Placed sounds:**

| Source | Where it is placed | Code |
|---|---|---|
| Doors | At the door | `os/eeiop/se_door.cpp`, `ingame/map/door_ctl.cpp` (`SeStartPos`) |
| Ghosts' sound effects | At the ghost, following it | `ingame/enemy/ene_ctl.cpp`, `move_ctl.cpp` (`SeStartGhost`) |
| Ghost appearances and movement, wandering souls | At their position | `ingame/entry/ap_pgost.cpp`, `ingame/enemy/move_ctl.cpp`, `ingame/event/wan_soul.cpp` (`SeStartPos`) |
| Footsteps | Where the foot lands | `os/eeiop/se_plyr.cpp` (`SeStartPut`) |
| Special furniture | At the furniture | `ingame/map/furn_spe/furn_spe.cpp` |
| Room surround sounds | At their place in the room | `SeStartPosSrundFlame`: `furn_spe.cpp`, `graphics/graph2d/effect_rdr.cpp`, `graphics/motion/mdlact.cpp` |
| Event sounds | At their position | `SeStartPosEventFlame`: `furn_spe.cpp`, `effect_rdr.cpp`, `effect_oth.cpp`, `graphics/motion/mime.cpp`, `accessory.cpp` |
| Ghost voices, auto ghosts, furniture streams (the placed ADPCM channel) | At the ghost or the furniture, following it | `os/eeiop/adpcm/ea_ghost.cpp`, `ea_autog.cpp`, `ea_furn.cpp` |

The game re-aims these every frame, so turning the camera moves them, and a
ghost's sounds and voice follow the ghost. Footsteps are the exception: each
keeps the direction it had when it started, which is over before it matters.

**Not placed**, so always in front: the music and the other ADPCM streams
(events, the game over, whispers), sound effects started without a position
(the menus and the HUD among them), and the FMVs.

See `ps5/NOTICE.md` for where the PS5 support files come from.

# PS2 save transfer

Open **Settings → PS2 save transfer…** in the overlay to transfer gameplay saves.
Import Japanese (SLPS-25074), US (SLUS-20388), European (SLES-50821),
Korean (SCPS-56008), or Asian (SCPS-55043) saves into either PC build. The source region is detected from the
save files. For export, choose the original game's region before the format.
Cross-region exports to Europe default to English/PAL; imports into an EU build
use its current language and display settings.

Import from an extracted save folder, an 8 MB memory card, or a PSU/MAX/XPS/SPS/CBS
archive. Imports create numbered PC saves, or replace a selected save.
For export, choose up to three PC saves and assign their PS2 slots. Export formats are:

- **ECC (.ps2):** a memory card with spare/ECC bytes, for PCSX2.
- **Raw (.bin):** an 8 MB card without ECC bytes, for OPL.
- **PSU (.psu):** an EMS archive, for uLaunchELF and PS2 save-transfer tools.
- **MAX (.max):** an Action Replay MAX archive.
- **XPS/SPS (.xps/.sps):** an X-Port V2 / SharkPort archive.
- **CBS (.cbs):** a CodeBreaker archive.
- **Extracted folder:** the game's save files, for tools that accept folders.

Archives contain this game's selected saves, not an entire memory card. Card
exports create a blank card populated with the selected saves. Choosing a format
opens its picker; confirming the destination exports immediately. Missing
extensions are added automatically; existing output files/folders are refused.
Load imported saves normally afterward, and close the game's save/load screen
before transferring.
Embedded photographs and battle records are retained. Saves with an active
wandering soul must be saved again after it disappears before conversion.
Cross-region conversion resets the control layout and preserves existing
photographs, documents and earned camera upgrades; it does not recalculate
regional bonus unlocks. Unsupported revisions, unfinished quest-item transfers,
and positions blocked by a different regional map are refused with an explanation.
For a card containing multiple Fatal Frame regions, choose its save region
in the transfer wizard.

## HD font textures

HD fonts are bundled for the US and EU versions. Enable **Use HD Fonts when
available** in the Game settings, or **HD Font Textures (if available)** in
ImGui. The original font is used when no matching replacement is available.

Replacement packs go in `resources/fonts/<fingerprint>/` beside the executable.
Each fingerprint identifies the original font, so different languages and
modified fonts can use separate replacements.

To export the original atlases for a replacement pack:

```sh
cmake --build build --target MikuPanFontTool
./build/MikuPan/MikuPanFontTool --data path/to/game-data --region us --out font-originals
```

Use `--region eu` for the EU language sets, or `--pk2 path/to/font.pk2` instead
of `--data` to export an individual font pack. The exporter leaves existing
output folders untouched.

Edit or upscale the exported PNGs, keeping their filenames, glyph layout and
transparency. Uniform 1×, 2×, 3× and 4× sizes are supported. Copy the resulting
fingerprint folder into `resources/fonts/` and restart the game.

# Special Thanks
Thank you to prinsep for making the logo!

# PrintOpenMenus-SSE

An SKSE plugin for Skyrim Special Edition / Anniversary Edition that adds one console command:

```
PrintOpenMenus      (short: pom)
```

It prints every menu that is open right now, by the name the game registered it under, with the
SWF file its Scaleform movie was loaded from:

```
4 open menus:
   1. HUD Menu -> Interface/hudmenu.swf
   2. Cursor Menu -> Interface/cursormenu.swf
   3. Fader Menu -> Interface/fadermenu.swf
   4. Console -> Interface/console.swf
```

(This shows the layout, not captured output: the path is whatever the movie reports as its file
URL.) Menus are listed in the order of the game's
menu stack (`UI::menuStack`). A menu another mod registered under a name the game doesn't know
shows as `<unregistered menu>`, and a menu without a Scaleform movie shows `<no movie>`. The same
lines are written to `Documents/My Games/Skyrim Special Edition/SKSE/PrintOpenMenus.log`, so you
can copy them out.

`help PrintOpenMenus` shows the command with its help text.

## Requirements

- Skyrim SE/AE **1.7.104** (the current Steam version)
- **SKSE64 2.3.1** or later
- **Address Library for SKSE Plugins**, the All-in-one (Anniversary Edition) package with the file for your game version

The plugin is built with [libxse CommonLibSSE](https://github.com/libxse/commonlibsse), which
targets the latest runtime. It declares SKSE 2.3.1 as its minimum, so it won't load on 1.6.1170
setups.

## Install

Download the `PrintOpenMenus-SSE` artifact from the latest successful run under **Actions** (or a
release zip, if there is one) and install it with your mod manager, or copy
`SKSE/Plugins/PrintOpenMenus.dll` into `Data/SKSE/Plugins`. The `.pdb` is optional; crash loggers
use it to name functions.

## How the command is added

Skyrim has no way to register new console commands, so the plugin does what SKSE does for
`GetSKSEVersion`: it takes over a vanilla command with no use on PC and gives it a new name, short
name, help text and function. It tries `ToggleESRAM` (an Xbox One memory toggle) first, then
`BetaComment`. The swap happens after all SKSE plugins have loaded, so a command another plugin has
already renamed is left alone. If the short name `pom` is already taken, the command keeps only its
long name. `PrintOpenMenus.log` says which command was used.

## Build

Needs Visual Studio 2022 Build Tools (C++ workload), [XMake](https://xmake.io) 3.0+ and Git.

```
git clone --recurse-submodules https://github.com/drvictorvs/PrintOpenMenus-SSE
cd PrintOpenMenus-SSE
xmake build
xmake install -o dist    # dist/SKSE/Plugins/PrintOpenMenus.dll
```

Set `XSE_TES5_MODS_PATH` (your MO2 `mods` folder) before `xmake install` to install straight into
a mod folder named `PrintOpenMenus`.

GitHub Actions builds every push on Windows and uploads the plugin as an artifact; pushing a tag
like `v1.0.0` also attaches a zip to a GitHub release.

## License

GPL-3.0 with the modding exception in `EXCEPTIONS`, the same terms as CommonLibSSE.

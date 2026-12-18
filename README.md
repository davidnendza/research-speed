# Research Speed

Career research finishes faster. Every research time is divided by the speed you set; the default is 4, so an
8-hour research takes 2 hours.

An SWML mod (Stormworks Mod Loader) for Stormworks.

## Install

In the SWML launcher open the **Community** tab, find Research Speed and install it, then start the game through SWML.

Or download `research_speed-<version>.zip` from the [releases](https://github.com/davidnendza/research-speed/releases).
In the SWML window click **Add Mods...** and pick the zip, then start the game through SWML. The Research Speed line
in the SWML window should read "OK - research runs 4x faster (applies when a world loads)".

## How it works

- The game works out every research time when a world loads, as a number of 5-minute units. The mod makes that unit
  shorter when the game starts, so every research in the tree, in every save, gets the shorter time.
- Nothing is written into your saves. A save only stores how far a research has got, so a research already in
  progress keeps its progress and just has less left to do.
- Turn the mod off and the normal times come back on the next load.
- Research point costs aren't changed.

Tested in single player. In multiplayer only the host needs the mod: the host's game runs research, and the host's
speed setting applies to everyone in that game.

## Settings

Change it in the SWML launcher's settings panel (it checks the values for you), or in `settings.default.ini`, section `[research]`:

- `speed`: how many times faster research runs, 1 to 100, default 4. 1 is the normal game.

Restart the game after changing it.

## Game updates

Made for Stormworks v1.15.33, the 2026-12-16 update (build PE `0x6b21ad68`). v1.15.32 needs version 1.0.5; v1.15.28 and v1.15.29 need version 1.0.3. From 1.0.7 it finds the game code it changes at start, so it keeps working
after a game update unless that code changed. It checks that code and switches itself off ("Off: ..." in the SWML
window) if it can't find it or it looks different. It never patches code it doesn't recognise.

## Building from source

- `src/research.cpp`: the mod (C++, built against the [SWML](https://github.com/kiVts/swml) SDK 4.9.1 or later).
- `build.bat`: set `SWML_SDK_DIR` to the SDK folder and `VCVARS` to your `vcvars64.bat`; needs CMake and Ninja.
- `tools/package.py`: builds the release zip in `dist/` (`--install` also installs it locally).

## Something wrong?

Its log is `research_speed.log` in `%LOCALAPPDATA%\swml\logs\mods`, or use **Open logs** in the SWML window.

## Changes

- 1.0.8: the mod no longer asks Windows for the game's module handle (GetModuleHandle) when it starts its address
  search; it uses the SWML SDK's game_base() instead, which SWML's publishing checks require. Nothing else changed.
- 1.0.7: game addresses are now found at run time, so the mod keeps working after a game update unless the code it
  relies on changed.
- 1.0.5: SWML Community release: MIT licence, mod.ini multiplayer/server, code tidy-ups; no gameplay change.

## Licence

MIT. See [LICENSE](LICENSE).

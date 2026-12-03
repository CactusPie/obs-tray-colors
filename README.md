# OBS Tray Colors

A lightweight OBS Studio plugin that changes the system tray icon indicator color depending on whether Recording, Replay Buffer, or both are active.

No additional tray icons, background applications, or WebSocket connections required.

## Features

- 🔴 **Red** — Recording is active.
- 🔵 **Blue** — Replay Buffer is active.
- 🟣 **Purple** — Recording and Replay Buffer are active.
- ⚪ **Default OBS icon** — Neither is active.

The plugin is designed to:

- Modify the existing OBS system tray icon.
- Automatically detect recording and replay buffer states.
- Update the icon within 250 milliseconds.
- Preserve the original OBS tray menu and functionality.
- Work while OBS is minimized.
- Preserve native streaming and paused-recording indicators.
- Require no additional runtime applications.

## Requirements

- Windows 10 or Windows 11 (64-bit).
- OBS Studio with Qt 6.
- OBS system tray icon enabled.

## Installation

1. Download the latest compiled DLL from the Releases page
   or GitHub Actions artifacts.
2. Close OBS Studio completely.
3. Copy `obs-tray-colors.dll` into:

   ```
   C:\Program Files\obs-studio\obs-plugins\64bit\
   ```

4. Start OBS Studio.
5. Enable the system tray icon under Settings → General
   if it is not already enabled.

The plugin works automatically and requires no configuration.

## Building with GitHub Actions

The plugin can be compiled using GitHub Actions without
installing any development dependencies locally.

1. Fork this repository.
2. Open the Actions tab.
3. Enable workflows if prompted.
4. Select the **Build OBS Tray Colors** workflow.
5. Click **Run workflow**.
6. Download the compiled artifact after a successful build.

The build environment automatically prepares the required
OBS and Qt development dependencies.

## Building locally

### Build dependencies

- Visual Studio 2022 with C++ development tools.
- CMake.
- Git.
- OBS Studio development libraries.
- Qt 6 development libraries.

### Configure

```powershell
cmake --preset windows-x64 -DENABLE_FRONTEND_API=ON -DENABLE_QT=ON
```

### Build

```powershell
cmake --build --preset windows-x64 --config Release
```

## How it works

The plugin uses the OBS frontend API to monitor recording
and replay buffer states.

It accesses the existing Qt system tray icon and applies
a colored status indicator based on the current OBS activity.

The original icon is restored when neither recording nor
Replay Buffer is active.

## Compatibility

This plugin is currently experimental and intended for
64-bit Windows installations of OBS Studio.

Compatibility with individual OBS versions is not yet verified.
The plugin depends on OBS and Qt frontend functionality,
which may change between releases.

## Uninstallation

1. Close OBS Studio.
2. Delete `obs-tray-colors.dll` from the OBS plugins directory.
3. Restart OBS Studio.

No additional configuration files need to be removed.

## Acknowledgements

- [OBS Studio](https://github.com/obsproject/obs-studio)
- [OBS Plugin Template](https://github.com/obsproject/obs-plugintemplate)
- [Qt](https://www.qt.io/)

This is an unofficial third-party plugin and is not affiliated
with or endorsed by the OBS Project.

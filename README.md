<p align="center">
  <img src="assets/app-icon.svg" width="128" height="128" alt="v0idrun icon">
</p>

<h1 align="center">v0idrun</h1>

<p align="center">
A fast, lightweight, native Windows launcher — built in pure Win32/C with no
browser engine and no Electron.
</p>

## What it is

v0idrun is a keyboard-first launcher for Windows. Press a hotkey, type, and
launch apps, files, folders, commands, or web actions. It also does inline math,
unit conversions, and currency conversion.

It runs in the tray, stays out of the way when hidden, and keeps a small
footprint.

## Features

- **Fast search** across apps, files, folders, and drives
- **Keyboard-first** — `Alt+Space` to show/hide by default
- **Recents and pins** for quick access
- **Private mode (`/p`)** — skips saving to recents and opens web results in a
  private/incognito window
- **Calculator** — type an expression and press Enter to copy the result
- **Unit conversions** — e.g. `10 km to miles`
- **Currency conversion** — offline rates by default, optional live rates
- **Web quick actions** — `/yt`, `/gh`, `/wiki`, `/reddit`, `/maps`, plus
  Google/Bing/DuckDuckGo/Brave
- **System commands** — lock, sleep, shutdown, restart, Task Manager, media keys
- **JSON plugins** — add your own commands
- **Appearance settings** — accent color, opacity, UI scale, animations
- **Fuzzy search** tolerant of typos and swapped letters
- **Tray support** and optional run at startup

## Requirements

- **Windows 10 or 11, 64‑bit**
- [TinyCC](https://bellard.org/tcc/) (x86_64) to build from source

## Build

```bat
build.bat
```

The build produces `build\v0idrun.exe`.

If TinyCC is not on your `PATH`, point the build at it first:

```bat
set TCC=C:\path\to\tcc.exe
build.bat
```

`build.bat` checks `%TCC%` first, then looks for `tcc.exe` on `PATH`, and prints
setup instructions if it cannot find a compiler.

## Usage

1. Run `v0idrun.exe` — it starts in the tray.
2. Press **`Alt+Space`** to open the launcher.
3. Type to search, then press **Enter** to launch.

### Commands

| Command | What it does | Example |
|---|---|---|
| `/apps` | Search apps | `/apps notepad` |
| `/files` | Search files | `/files report.pdf` |
| `/folders` | Search folders | `/folders projects` |
| `/drives` | List drives | `/drives` |
| `/settings` | Open settings | `/settings` |
| `/cmd` | Run a terminal command | `/cmd ipconfig` |
| `/p` | Private mode | `/p github` |
| `/refresh` | Rebuild the index | `/refresh` |
| `/quit` | Exit | `/quit` |

### Web actions

| Command | Example |
|---|---|
| `@google` / `/google` | `@google rust win32` |
| `@bing` / `/bing` | `@bing weather` |
| `@duck` / `/duck` | `@duck privacy browser` |
| `@brave` / `/brave` | `@brave search engine` |
| `/yt` | `/yt lo-fi music` |
| `/gh` | `/gh tauri-apps/tauri` |
| `/wiki` | `/wiki alan turing` |
| `/reddit` | `/reddit mechanical keyboards` |
| `/maps` | `/maps paris` |

### Calculator and conversions

Type expressions or conversions directly:

```text
(12 + 8) * 3
sqrt(144)
10 km to miles
100 usd to eur
```

Press **Enter** on a result to copy it. Calculator support includes
`+ - * / % ( )`, decimals, `pi`, `e`, `sqrt()`, `abs()`, `sin()`, `cos()`,
`tan()`, `ln()`, `log()`, and `pow(a,b)`.

### Keyboard

- `Alt+Space` — show/hide the launcher (default)
- `Enter` — open the selected result or copy a result
- `Esc` — close the panel
- `Tab` — complete the selected item name
- `Up`/`Down` — navigate results
- Right‑click the input or a result for context actions

## Settings

Open settings with the gear button or `/settings`.

- **General** — recents, run at startup, animations, pins, private mode, fuzzy
  search, calculator, conversions, online currency rates
- **Appearance** — UI scale, opacity, accent color, default search provider,
  icon cache reset, reset settings
- **Performance** — optional optimizations such as render buffer reuse, object
  caching, a persistent search worker, and a smaller growing index

## Plugins

Create `plugins.json` next to `v0idrun.exe` (or `plugins/plugins.json`):

```json
[
  {
    "name": "Open Projects",
    "keyword": "projects",
    "command": "explorer.exe ${cdir}/projects",
    "desc": "Open projects folder"
  }
]
```

`${cdir}` is replaced with the current working directory.

## Notes

- Some features depend on Windows APIs and the apps/browsers you have installed.
- Private mode opens web results in a private/incognito window when supported.
- Online currency rates require internet access.

## License

MIT — see [LICENSE](LICENSE).

<div align="center">

<img src="docs/demo.png" width="620" alt="Slate demo rendered headlessly with --snap">

# Slate

**Header-only C++20 native UI for Windows (Win32 + GDI) and a Linux launcher palette (GTK4).**

[![CI](https://github.com/SergioJuniorCE/slate/actions/workflows/ci.yml/badge.svg)](https://github.com/SergioJuniorCE/slate/actions/workflows/ci.yml)
[![Windows 10 | 11 x64](https://img.shields.io/badge/Windows-10%20%7C%2011%20x64-0078D4?logo=windows11&logoColor=white)](#requirements)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?logo=cplusplus&logoColor=white)](#quickstart)
[![Header-only](https://img.shields.io/badge/header--only-no%20DLL-2b2b2b)](#headers)
[![Headless](https://img.shields.io/badge/headless-PNG%20%2B%20tree%20JSON-3fb950)](#headless-agent-tooling)
[![License: AGPL-3.0](https://img.shields.io/badge/license-AGPL--3.0-blue)](LICENSE)

</div>

Slate is the reusable GUI layer extracted from [NanoCast for Windows](https://github.com/SergioJuniorCE/nanocast) (a native Windows launcher and port of Tinycast). It gives small native Windows apps a dark, polished look without Electron, Qt, .NET, or a UI framework runtime: nine header files, the static CRT, a dark theme, owner-drawn Win32 controls, and a headless renderer that lets coding agents check their own UI work without touching the desktop.

The image above was rendered by `slate-demo --snap docs/demo.png` with **no window on screen**.

## Linux launcher palette

Use [`slate/gtk/palette.h`](slate/gtk/palette.h) for a searchable GTK4 window with icon rows, keyboard navigation and mouse activation. See the [Linux build, API and tests](examples/gtk-palette/README.md). The remaining sections cover Windows.

## Headers

| Header | What it gives you |
|---|---|
| `slate/theme.h` | Dark palette colors, font helpers, `mix`, `roundRect`, `tile`, `keycap` |
| `slate/ui.h` | `ui::Canvas` — double-buffered anti-aliased rounded shapes, strokes and text into a DIB; dark `frame`/scrollbars; owner-drawn buttons, toggles, segments, framed fields, keycap hotkey fields, combo boxes, list views and list items; the shared `ui::handle` window-proc tail |
| `slate/gridtile.h` | Grid tile sizing and painting: image `aspectRatio`, `fit` (contain/fill), `inset`, labels, placeholder glyph, hover and selection ring |
| `slate/gridview.h` | Grid layout and 2D keyboard selection math |
| `slate/listview.h` | Pure scrolling, section grouping, reveal, wrap and hit-slot math |
| `slate/shot.h` | Offscreen `shot::Surface` (32bpp top-down DIB + memory DC), pixel reads, PNG/BMP save through WIC |
| `slate/elements.h` | Flat `Element { key, role, label, text, rect, state }` list, rect helpers (`contains`/`overlaps`/`clipped`) and JSON writer for `--tree` |
| `slate/hotkey.h` | Parses hotkey text like `Ctrl+Alt+Space` into `RegisterHotKey` modifiers + virtual key, and binds/unbinds `WM_HOTKEY` ids |
| `slate/tray.h` | Tray icon add/modify/remove, info balloon, taskbar-recreated message and popup-menu helpers |

All headers are header-only, `/W4`-clean, and allocate nothing while idle: canvases and temporary fonts live only for the paint that needs them. Controls stay real Win32 controls, so focus, Tab order, mnemonics and screen readers keep working.

## Quickstart

Requirements: **Windows 10/11 x64** and **Visual Studio 2022** with the *Desktop development with C++* workload. No package manager, runtime, or extra SDK.

Compile with `/std:c++20 /utf-8 /DUNICODE /D_UNICODE /W4` and `/Islate` (or `/Ipath\to\slate`). Link pragmas live in the headers: `user32`, `gdi32`, `comctl32`, `dwmapi`, `uxtheme`, `msimg32`, `windowscodecs`, `ole32`.

```cpp
#include "ui.h"
#include "gridtile.h"
#include "shot.h"
#include "elements.h"

// Create ordinary Win32 child controls, then attach Slate's paint behaviour:
ui::field(edit);                  // parent paints the rounded frame
ui::keycapField(hotkey, ui::kBg); // self-painted keycap field
ui::combo(combo, ui::kBg);        // CBS_DROPDOWNLIST | CBS_OWNERDRAWFIXED | CBS_HASSTRINGS
ui::setDescription(toggle, L"Second line below the checkbox");
```

See [`slate/README.md`](slate/README.md) for the paint loop, window-proc tail, control wiring and full API notes.

## Demo

`examples/slate-demo/` is a standalone app built only against `slate/` headers (no app code, no dependencies):

```bat
cmd /c examples\slate-demo\build.bat
examples\slate-demo\build\slate-demo.exe
```

It builds a 720×480 dark window with a framed edit, Save/Cancel buttons, a toggle, a keycap hotkey field, a column combo box and a four-tile grid. `build.bat` also runs the headless self-test automatically.

## Headless agent tooling

Every visual state can be rendered offscreen with no visible window, so agents (and CI) can look at the UI without disturbing the user:

```bat
slate-demo.exe --list-scenes
slate-demo.exe --scene main --snap out.png
slate-demo.exe --scene compact --snap out.png --tree out.json --scale 2 --settle
slate-demo.exe --self-test
```

| Flag | Meaning |
|---|---|
| `--list-scenes` | List named scenes (`main`, `compact`) |
| `--scene NAME` | Pick a scene; default `main` |
| `--snap OUT.png\|OUT.bmp` | Render offscreen, run pixel checks, save through WIC (alias `--render`) |
| `--tree OUT.json` | Write the element tree built from the same rects that are painted |
| `--scale N` | Render at N× 96 dpi (1..4, e.g. 2 for 144 dpi) |
| `--settle` | Run extra repaint passes before checking/capturing |
| `--self-test` | Render offscreen and run the built-in pixel checks; non-zero exit on failure |

How it works: real Win32 controls are created inside a hidden owner window that is **never shown**, their paint routines draw into the memory DC, and the full scene is painted through the same `ui::Canvas` / `gridtile::paintGridTile` code as a visible window. The CLI convention (named scenes, `--snap`, `--tree`, `--scale`, `--settle`) follows the headless-first pattern popularized by [OpenCode's Rune](https://github.com/anomalyco/rune): agents verify the app itself instead of mocking it.

What stays app-side: window shells (borderless acrylic palette, popovers), tray/hotkey behavior and registration policy, app state, layout, fonts, event handling and persistence. Slate paints and wires the standard Win32 controls and provides small tray/hotkey helpers; apps bring the rest.

## Repository layout

```
slate/                 the header-only framework
examples/slate-demo/   standalone demo app + build.bat
examples/gtk-palette/  Linux launcher demo and X11 tests
docs/                  headless-rendered screenshots
LICENSE                AGPL-3.0
```

## Provenance and syncing

Slate was extracted from NanoCast for Windows (`slate/` headers + `examples/slate-demo/`). NanoCast vendors a snapshot of `slate/` and `examples/slate-demo/` and keeps it in step with this repository through its `tools/sync-slate.ps1` script; the framework itself is developed and released here.

## License

[AGPL-3.0](LICENSE). Slate is derived from NanoCast for Windows, a port of [Tinycast](https://github.com/abue-ammar/tinycast); apps that link Slate must comply with the AGPL.

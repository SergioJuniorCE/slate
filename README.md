# Slate

**A tiny native UI toolkit for Windows: C++20, Win32 + GDI, no runtime — and headless-first by design.**

Slate is the reusable GUI layer extracted from [Tinycast for Windows](https://github.com/SergioJuniorCE/tinycast-win). It gives small native Windows apps a dark, Raycast-style look without Electron, Qt, .NET, or a UI framework runtime: one header-only library, static CRT, a few megabytes of private memory.

Every screen can be rendered offscreen to a PNG, dumped as a JSON element tree, and driven without a visible window, so coding agents can check their own UI work without touching the desktop.

## What's in it

- **`theme.h`** — colors and metrics.
- **`ui.h`** — `ui::Canvas`, a double-buffered anti-aliased GDI painter, plus owner-drawn Win32 controls (buttons, toggles, framed fields, keycap hotkey fields, combo boxes, list items, list views) that stay real Win32 controls for focus, Tab order, mnemonics and screen readers.
- **`tile.h`** — sizing and painting for image/title grid tiles with `aspectRatio`, `fit` and `inset` options.
- **`gridview.h` / `listview.h`** — pure layout and selection arithmetic.
- **`shot.h`** — offscreen 32bpp DIB rendering and PNG/BMP saving through WIC.
- **`elements.h`** — a flat element list (`key`, `role`, `label`, `rect`, state) and JSON writer for `--tree` output, including overlap and clipping checks.
- **`examples/tinygui-demo/`** — a standalone demo app that uses only Slate headers, with headless scenes, snapshots and element trees.

## Headless usage

```cmd
demo.exe --list-scenes
demo.exe --scene gallery --snap out.png
demo.exe --scene gallery --tree out.json
demo.exe --scene gallery --snap out.png --scale 2 --settle
```

No window is shown while snapping; the same painting code that draws the real window renders into an offscreen bitmap.

## Requirements

- Windows 10 or 11, x64
- Visual Studio 2022 with the Desktop development with C++ workload

## Status

Extraction from Tinycast for Windows is in progress: the headers and demo are being finalized in the `tinygui/` branch before they are imported here as the first commit of the library.

## License

AGPL-3.0, as a derived part of Tinycast for Windows. See [LICENSE](LICENSE).

# GTK4 launcher palette

Vendor [palette.h](../../slate/gtk/palette.h) under `gtk/` in your include directory.
It uses the GTK4 C API directly. Build the [demo](main.cpp) from the Slate root
with a C++20 compiler, pkg-config and GTK4 development files.

```sh
# Debian / Ubuntu
sudo apt install g++ pkg-config libgtk-4-dev
mkdir -p build
g++ -std=c++20 -Islate examples/gtk-palette/main.cpp \
    $(pkg-config --cflags --libs gtk4) -o build/slate-palette
./build/slate-palette
```

Type `cal`, press Down and hit Enter. The demo prints `Calendar` and exits.
It uses sample data. The host owns discovery, filtering, ranking and launching.

## Embedding

Include `"gtk/palette.h"`. Create `slate::gtk::Palette palette;` after
`gtk_init()`, or pass a registered `GtkApplication*` in the application's
activate handler. Keep the palette alive on the GTK main thread through all
callbacks. Its destructor destroys the window. Use the borrowed `GtkWindow*`
from `window()` to customize the title, decorations or size.

- Assign `on_search(std::string query)` before calling `present()`. Each
  presentation focuses the entry and sends an empty query once. Subsequent
  edits send the current UTF-8 text.
- Call `set_rows(const std::vector<slate::gtk::Row>&)` with the current results.
  Each row holds a UTF-8 label and an optional `GIcon*`, for example from
  `g_app_info_get_icon()`. GTK retains the icon and copies the label.
  A null icon uses the generic application icon. Replacing results selects
  the first row and scrolls to the top. Empty results ignore Enter.
- Up and Down stop at the ends. Enter or a single click hides the window
  and calls `on_activate(std::size_t index)` with the zero-based index in
  the latest results. Keep matching application IDs in the same order.
- Escape, a window close request or `dismiss()` hides the visible window
  and calls `on_dismiss()`. Activation skips this callback. Call `present()`
  again to reuse the window. A one-shot GtkApplication should quit explicitly
  in both callbacks because the hidden window stays registered.

## Headless tests

Run the built demo on a private virtual X display. These tests use xdotool
for real keyboard and mouse input. Neither Xvfb nor xdotool is needed by
the palette itself.

```sh
sudo apt install xvfb xauth xdotool
xvfb-run -a sh examples/gtk-palette/test.sh ./build/slate-palette
```

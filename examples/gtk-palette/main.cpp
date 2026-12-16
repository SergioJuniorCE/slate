#include "gtk/palette.h"

#include <iostream>

int main() {
    gtk_init();
    auto* loop = g_main_loop_new(nullptr, false);
    slate::gtk::Palette palette;
    gtk_window_set_title(palette.window(), "Slate Palette");
    gtk_window_set_decorated(palette.window(), false);

    auto* calculator = g_themed_icon_new("accessories-calculator");
    auto* calendar = g_themed_icon_new("x-office-calendar");
    const std::vector<slate::gtk::Row> apps{
        {"Calculator", calculator}, {"Calendar", calendar}, {"Terminal"}
    };
    std::vector<slate::gtk::Row> matches;
    palette.on_search = [&](std::string query) {
        matches.clear();
        for (const auto& app : apps)
            if (query.empty() || g_str_match_string(query.c_str(), app.label.c_str(), true))
                matches.push_back(app);
        palette.set_rows(matches);
    };
    palette.on_activate = [&](std::size_t index) {
        std::cout << matches.at(index).label << '\n';
        g_main_loop_quit(loop);
    };
    palette.on_dismiss = [&] {
        std::cout << "Dismissed\n";
        g_main_loop_quit(loop);
    };
    palette.present();
    g_main_loop_run(loop);
    g_object_unref(calculator);
    g_object_unref(calendar);
    g_main_loop_unref(loop);
}

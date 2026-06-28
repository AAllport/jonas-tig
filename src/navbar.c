/* Copyright (c) 2006-2026 Jonas Fonseca <jonas.fonseca@gmail.com>
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2 of
 * the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 */

#include "tig/tig.h"
#include "tig/keys.h"
#include "tig/request.h"
#include "tig/line.h"
#include "tig/view.h"
#include "tig/display.h"
#include "tig/string.h"
#include "tig/navbar.h"

static WINDOW* display_navbar;

void
resize_navbar(int width)
{
    if (!display_navbar)
    {
        display_navbar = newwin(1, width, 0, 0);
        if (!display_navbar)
            die("Failed to create navbar window");
    }
    else
    {
        wresize(display_navbar, 1, width);
        mvwin(display_navbar, 0, 0);
    }
}

void
redraw_navbar(void)
{
    const struct keymap* generic = get_keymap("generic", STRING_SIZE("generic"));
    const struct view* active = display[current_view];
    struct view* view;
    int col = 0;
    int height_unused, width;

    if (!display_navbar)
        return;

    getmaxyx(display_navbar, height_unused, width);
    (void)height_unused;

    wbkgdset(display_navbar, get_line_attr(nullptr, LINE_TITLE_BLUR));
    werase(display_navbar);

    for (int i = 0; (view = get_view(i)); i++)
    {
        char req_name[32];
        const char* name = view->name;
        const attr_t name_attr = get_line_attr(nullptr, view == active ? LINE_TITLE_FOCUS : LINE_TITLE_BLUR);
        const attr_t key_attr = get_line_attr(nullptr, LINE_DEFAULT);

        string_format(req_name, "VIEW_%s", name);
        for (char* p = req_name; *p; p++)
            *p = ascii_toupper(*p);

        const char* key = get_keys(generic, get_request(req_name), false);

        // Skip unbound views
        if (!key || !*key)
            continue;

        // Overflow Prevention
        int key_len = strlen(key);
        if (col + key_len + 1 + strlen(name) >= (size_t)width)
            break;

        // Display Keybind
        wattrset(display_navbar, key_attr);
        mvwaddch(display_navbar, 0, col++, ' ');
        mvwaddstr(display_navbar, 0, col, key);
        col += key_len;

        // Display Name
        wattrset(display_navbar, name_attr);
        mvwaddstr(display_navbar, 0, col, name);
        col += strlen(name);
    }

    wnoutrefresh(display_navbar);
}

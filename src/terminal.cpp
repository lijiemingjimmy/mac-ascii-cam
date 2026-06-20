#include "terminal.hpp"

#include <cstdio>
#include <unistd.h>
#include <sys/ioctl.h>

Terminal::Terminal() : width(80), height(24) {
    update_size();
}

void Terminal::update_size() {
    struct winsize ws {};

    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0) {
        if (ws.ws_col > 0) width = ws.ws_col;
        if (ws.ws_row > 0) height = ws.ws_row;
    }
}

void Terminal::clear() {
    // clear screen and move cursor home
    std::printf("\033[2J\033[H");
    std::fflush(stdout);
}

void Terminal::move_cursor_home() {
    std::printf("\033[H");
    std::fflush(stdout);
}

void Terminal::print(const char *str) {
    std::fputs(str, stdout);
    std::fflush(stdout);
}

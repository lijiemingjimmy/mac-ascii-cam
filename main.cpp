#include <csignal>
#include <cstdio>
#include <cstring>
#include <string>
#include <cstdlib>

#include "matrix_renderer.hpp"
#include "renderer.hpp"

Renderer *g_renderer = nullptr;
MatrixRenderer *g_matrix_renderer = nullptr;

void handle_signal(int) {
    if (g_renderer) g_renderer->stop();
    if (g_matrix_renderer) g_matrix_renderer->stop();

    // reset terminal color and show cursor
    std::printf("\033[0m\033[?25h\n");
    std::fflush(stdout);
    std::exit(0);
}

int main(int argc, char *argv[]) {
    std::signal(SIGINT, handle_signal);

    bool matrix_mode = false;
    std::string video_path = "";

    for (int i = 1; i < argc; i++) {
        if (std::strcmp(argv[i], "--matrix") == 0) {
            matrix_mode = true;
        } else if (std::strcmp(argv[i], "--video") == 0 && i + 1 < argc) {
            video_path = argv[++i];
        }
    }

    if (matrix_mode) {
        MatrixRenderer renderer(video_path);
        g_matrix_renderer = &renderer;

        if (!renderer.init()) {
            std::fprintf(stderr, "Failed to initialize matrix renderer\n");
            return 1;
        }

        renderer.run();
        renderer.stop();
    } else {
        Renderer renderer(video_path);
        g_renderer = &renderer;

        if (!renderer.init()) {
            std::fprintf(stderr, "Failed to initialize renderer\n");
            return 1;
        }

        renderer.run();
        renderer.stop();
    }

    std::printf("\033[0m\033[?25h\n");
    return 0;
}

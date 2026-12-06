#include <raylib.h>
#include <pybind11/embed.h>
#include <algorithm>
#include <iostream>
#include <string>

namespace py = pybind11;

int main() {
    const int screenWidth = 960;
    const int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "Mini Engine - C++ + Python");
    SetTargetFPS(60);

    // Inicia o interpretador Python embutido no processo C++.
    try {
        py::scoped_interpreter python{};
        py::module_ sys = py::module_::import("sys");
        sys.attr("path").attr("insert")(0, SCRIPT_DIR);
        py::module_ behaviour = py::module_::import("player");
        py::object update = behaviour.attr("update");

        Vector2 player{120.0f, 120.0f};
        const float radius = 18.0f;
        std::string message = "Use WASD ou setas para mover; ESC para sair.";

        while (!WindowShouldClose()) {
            const float dt = GetFrameTime();
            const bool up = IsKeyDown(KEY_W) || IsKeyDown(KEY_UP);
            const bool down = IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN);
            const bool left = IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT);
            const bool right = IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT);

            // Python recebe estado + entradas e devolve uma nova posição (x, y).
            py::tuple result = update(player.x, player.y, dt, up, down, left, right,
                                      static_cast<float>(screenWidth), static_cast<float>(screenHeight));
            player.x = std::clamp(result[0].cast<float>(), radius, screenWidth - radius);
            player.y = std::clamp(result[1].cast<float>(), radius + 50.0f, screenHeight - radius);

            BeginDrawing();
            ClearBackground(Color{22, 27, 36, 255});
            DrawRectangle(0, 0, screenWidth, 50, Color{34, 43, 57, 255});
            DrawText("MINI ENGINE", 18, 15, 22, RAYWHITE);
            DrawText("C++ gerencia a janela; Python define o movimento", 250, 18, 17, LIGHTGRAY);
            DrawRectangleLines(20, 70, screenWidth - 40, screenHeight - 95, Color{75, 91, 109, 255});
            DrawCircleV(player, radius, Color{82, 190, 255, 255});
            DrawCircleLines(static_cast<int>(player.x), static_cast<int>(player.y), radius, RAYWHITE);
            DrawText(message.c_str(), 22, screenHeight - 20, 14, LIGHTGRAY);
            EndDrawing();
        }
    } catch (const py::error_already_set& error) {
        std::cerr << "Falha no script Python: " << error.what() << std::endl;
        CloseWindow();
        return 1;
    } catch (const std::exception& error) {
        std::cerr << "Falha na Mini Engine: " << error.what() << std::endl;
        CloseWindow();
        return 1;
    }

    CloseWindow();
    return 0;
}

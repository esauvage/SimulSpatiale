#include "window.h"
#include <raylib.h>

Window::Window() {
    InitWindow(Largeur, Hauteur, Titre);
}

Window::~Window() {
    CloseWindow();
}

void Window::Update(vector<Corps *> corps) {
    SetTargetFPS(30);
    for (auto c : corps) {
            c->Update();
        }
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);

        for (auto c : corps) {
            c->Update();
        }

        EndDrawing();
    }
}
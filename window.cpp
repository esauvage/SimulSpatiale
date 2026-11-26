#include "window.h"
#include <raylib.h>

Window::Window() {
    InitWindow(Largeur, Hauteur, Titre);
}

Window::~Window() {
    CloseWindow();
}

void Window::Update(vector<Corps *> corps) {
    // SetTargetFPS(60);
    for (auto c : corps) {
        c->Update();
        c->Move();
    }

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);

        for (auto c : corps) {
            c->Update();
            c->Move();
        }

        EndDrawing();
    }
}
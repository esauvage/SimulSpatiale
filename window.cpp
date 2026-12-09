#include "window.h"
#include <raylib.h>
#include <cmath>

Window::Window() {
    InitWindow(Largeur, Hauteur, Titre);
    camera = {0};
    camera.target = (Vector2){(float)Largeur / 2, (float)Hauteur / 2};
    // camera.target = (Vector2){(float)Largeur / 2, (float)Hauteur / 2};
    camera.offset = (Vector2){ GetRenderWidth() / 2.0f, GetRenderHeight()/2.0f };
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;
}

Window::~Window() {
    CloseWindow();
}

void Window::Update(vector<Corps *> corps) {
    // SetTargetFPS(60);
    vector<Corps> _corps;

    for (auto c : corps) {
        _corps.push_back(*c);
        c->Update(&corps);
        c->Move();
    }

    bool EnPause = false;
    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_SPACE)) {
            EnPause = !EnPause;
        }
        if (IsKeyDown(KEY_RIGHT)) camera.target.x += 10;
        if (IsKeyDown(KEY_LEFT)) camera.target.x -= 10;
        if (IsKeyDown(KEY_UP)) camera.target.y -= 10;
        if (IsKeyDown(KEY_DOWN)) camera.target.y += 10;

        camera.zoom = expf(logf(camera.zoom) + ((float)GetMouseWheelMove()*0.1f));

        // if (camera.zoom > 3.0f) camera.zoom = 3.0f;
        // else if (camera.zoom < 0.1f) camera.zoom = 0.1f;

        BeginDrawing();
        BeginMode2D(camera);
        ClearBackground(BLACK);

        for (auto c : corps) {
            if (!EnPause) {
                c->Update(&corps);
                c->Move();   
            }
            c->Draw();
        }
        EndMode2D();
        EndDrawing();
    }
}
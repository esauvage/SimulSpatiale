#include "window.h"
#include <cmath>
#include "include/raylib.h"

using namespace std;

Window::Window() {
    InitWindow(Largeur, Hauteur, Titre);
    camera = {0};
    camera.target = (Vector2){(float)Largeur / 2, (float)Hauteur / 2};
    // camera.target = (Vector2){(float)Largeur / 2, (float)Hauteur / 2};
    camera.offset =
        (Vector2){GetRenderWidth() / 2.0f, GetRenderHeight() / 2.0f};
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;

    FileReader f;
    corps = f.GetCorpsFromFile("conf.sconf");
}

Window::~Window() { CloseWindow(); }

void Window::Update() {
	cout << "Taille du vecteur corps : " << corps.size() << endl;
    SetTargetFPS(60);

	for (int c = 0; c < corps.size(); c++)
		corps[c] = corps[c].Update(corps);

	for (int c = 0; c < corps.size(); c++)
		corps[c] = corps[c].Move();

    bool EnPause = false;
    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_SPACE)) {
            EnPause = !EnPause;
        }
        if (IsKeyDown(KEY_RIGHT))
            camera.target.x += 10;
        if (IsKeyDown(KEY_LEFT))
            camera.target.x -= 10;
        if (IsKeyDown(KEY_UP))
            camera.target.y -= 10;
        if (IsKeyDown(KEY_DOWN))
            camera.target.y += 10;

        camera.zoom =
            expf(logf(camera.zoom) + ((float)GetMouseWheelMove() * 0.1f));

        BeginDrawing();
        BeginMode2D(camera);
        ClearBackground(BLACK);

		for (int c = 0; c < corps.size(); c++) {
            if (!EnPause)
				corps[c] = corps[c].Update(corps);
        }

		for (int c = 0; c < corps.size(); c++) {
            if (!EnPause)
				corps[c] = corps[c].Move();
			corps[c].Draw();
        }

        EndMode2D();
        EndDrawing();
    }
}

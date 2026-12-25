#include "include/window.h"
#include <cmath>

using namespace std;

Window::Window() {
    InitWindow(Largeur, Hauteur, Titre);
    camera = {0};
    camera.target = (Vector2){(float)Largeur / 2, (float)Hauteur / 2};
    camera.offset = (Vector2){GetRenderWidth() / 2.0f, GetRenderHeight() / 2.0f};
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;

    FileReader f;
    FileReader::ReturnValue ReturnValue = f.GetCorpsFromFile("conf.sconf");
    corps = ReturnValue.corps;

    for (auto &c : corps) {
        c.SetG(ReturnValue.G);
    }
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

        MoveCam();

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

void Window::MoveCam() {
    Vector2 Deplacement = {0, 0};
    if (IsKeyDown(KEY_RIGHT))
        Deplacement.x = 1;
    if (IsKeyDown(KEY_LEFT))
        Deplacement.x = -1;
    if (IsKeyDown(KEY_UP))
        Deplacement.y = -1;
    if (IsKeyDown(KEY_DOWN))
        Deplacement.y = 1;

    // En diagonale, la caméra irait plus vite sans ça
    float Norme = sqrt(Deplacement.x * Deplacement.x + Deplacement.y * Deplacement.y);
    if (Norme != 0) {
        Deplacement.x /= Norme;
        Deplacement.y /= Norme;
    }

    camera.target.x += Deplacement.x * 10;
    camera.target.y += Deplacement.y * 10;

    camera.zoom = expf(logf(camera.zoom) + ((float)GetMouseWheelMove() * 0.1f));
}
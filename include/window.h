#include "ReadConf.h"
#include "../moteur.h"
#include "raylib.h"
#include <vector>

class Window {
  public:
    Window();
    ~Window();

	void Update();

    const int Largeur = 700;
    const int Hauteur = 500;
    const char *Titre = "Simulateur spatial";

  private:
    Camera2D camera;
	FileReader freader;
	std::vector<Corps> corps;
	Moteur _moteur;

	int dt = 8;

    void MoveCam();
    void UpdateDt();

    void DrawDt();
};

#include "ReadConf.h"
#include "corps.h"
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

    int dt = 100000;

    void MoveCam();
    void UpdateDt();

    void DrawDt();
};

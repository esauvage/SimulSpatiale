#include "ReadConf.h"
#include "corps.h"
#include "raylib.h"
#include <vector>

using namespace std;

class Window {
  public:
    Window();
    ~Window();

    void Update(vector<Corps> corps);

    const int Largeur = 1500;
    const int Hauteur = 1000;
    const char *Titre = "Simulateur spatial";

  private:
    Camera2D camera;
    FileReader freader;
};

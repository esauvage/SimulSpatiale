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

    const int Largeur = 700;
    const int Hauteur = 500;
    const char *Titre = "Simulateur spatial";

  private:
    Camera2D camera;
    FileReader freader;
    vector<Corps> corps;
};

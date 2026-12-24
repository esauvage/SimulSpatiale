#include "window.h"
#include "raylib.h"
#include <vector>

using namespace std;

int main() {
    vector<Corps> corps;

    Window window;
    Corps soleil;
    Corps terre;
    Corps lune;

    /* NOTE :
        Le vecteur passé en paramètre NE SERT À RIEN ICI !
    */

    soleil.Init((double)window.Largeur / 2, (double)window.Hauteur / 2, 10000,
                50, {0, 0}, RED, "Soleil");
    terre.Init((double)window.Largeur / 2 - 500, (double)window.Hauteur / 2,
               100, 4, {0, -50}, BLUE, "La Terre");
    lune.Init((double)window.Largeur / 2 - 510, (double)window.Hauteur / 2, 1,
              2, {0, -50}, GRAY, "La Lune");

    terre.SetVitesse(soleil);
    lune.SetVitesse(terre);

    corps.push_back(soleil);
    corps.push_back(terre);
    corps.push_back(lune);

    window.Update(corps);
    return 0;
}

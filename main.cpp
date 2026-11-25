#include "window.h"
#include <raylib.h>
#include <vector>

using namespace std;

int main() {
    vector<Corps *> corps;

    Window window;
    Corps soleil;
    Corps terre;
    Corps mercure;
    Corps venus;
    Corps lune;

    // soleil.Init((double)window.Largeur / 2, (double)window.Hauteur / 2, 1.9884e30, 50, 0, RED, "Soleil", &terre);
    // terre.Init(400.0, 500.0, 5.9722e24, 20, 1, BLUE, "La Terre", &soleil);
    soleil.Init((double)window.Largeur / 2, (double)window.Hauteur / 2, 10000, 50, RED, "Soleil", &terre);
    terre.Init(400.0, (double)window.Hauteur / 2, 1000, 20, BLUE, "La Terre", &soleil);
    mercure.Init(950, (double)window.Hauteur / 2, 700, 10, ORANGE, "Mercure", &soleil);
    venus.Init(450, (double)window.Hauteur / 2, 900, 13, YELLOW, "Vénus", &soleil);
    lune.Init(430, (double)window.Hauteur / 2, 1, 5, GRAY, "La Lune", &terre);

    terre.SetVitesse();
    lune.SetVitesse();
    mercure.SetVitesse();
    venus.SetVitesse();

    corps.push_back(&soleil);
    corps.push_back(&terre);
    corps.push_back(&mercure);
    corps.push_back(&venus);
    corps.push_back(&lune);

    window.Update(corps);
    return 0;
}
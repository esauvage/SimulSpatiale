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
    Corps PlaneteRandom;

    // Corps etoile1;
    // Corps etoile2;

    // etoile1.Init((double)window.Largeur / 2 - 200, (double)window.Hauteur / 2, 10000, 50, RED, "Étoile 1", &etoile2);
    // etoile2.Init((double)window.Largeur / 2 + 200, (double)window.Hauteur / 2, 10000, 50, RED, "Étoile 2", &etoile1);
    
    soleil.Init((double)window.Largeur / 2, (double)window.Hauteur / 2, 10000, 50, RED, "Soleil", &corps);
    terre.Init(400.0, (double)window.Hauteur / 2, 1000, 20, BLUE, "La Terre", &corps);
    mercure.Init(1000, (double)window.Hauteur / 2, 700, 10, ORANGE, "Mercure", &corps);
    // venus.Init(100, (double)window.Hauteur / 2, 900, 13, YELLOW, "Vénus", &corps);
    lune.Init(370, (double)window.Hauteur / 2, 1, 5, GRAY, "La Lune", &corps);
    // PlaneteRandom.Init(430, 700, 1, 15, GREEN, "Planète random", &corps);

    terre.SetVitesse(&soleil);
    lune.SetVitesse(&terre);
    mercure.SetVitesse(&soleil);
    // venus.SetVitesse(&soleil);
    // PlaneteRandom.SetVitesse(&soleil);
    
    // etoile1.SetVitesse();
    // etoile2.SetVitesse();

    // corps.push_back(&etoile1);
    // corps.push_back(&etoile2);

    corps.push_back(&soleil);
    corps.push_back(&terre);
    corps.push_back(&mercure);
    // corps.push_back(&venus);
    corps.push_back(&lune);
    // corps.push_back(&PlaneteRandom);

    window.Update(corps);
    return 0;
}
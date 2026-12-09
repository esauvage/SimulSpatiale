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

    // etoile1.Init((double)window.Largeur / 2 - 200, (double)window.Hauteur /
    // 2, 10000, 50, RED, "Étoile 1", &etoile2);
    // etoile2.Init((double)window.Largeur / 2 + 200, (double)window.Hauteur /
    // 2, 10000, 50, RED, "Étoile 2", &etoile1);
    /* NOTE :
        Le vecteur passé en paramètre NE SERT À RIEN ICI !
    */
    // soleil.Init((double)window.Largeur / 2, (double)window.Hauteur /
    // 2, 1.9884e30, 50, {0, 0}, RED, "Soleil");
    // terre.Init((double)window.Largeur / 2 - 149597870.7e3,
    // (double)window.Hauteur / 2, 5.9722e24, 4, {0, -50}, BLUE, "La Terre");
    // mercure.Init((double)window.Largeur / 2 + 57.9e9, (double)window.Hauteur
    // / 2, 3.30e23, 10, {0, 50}, ORANGE, "Mercure");
    // venus.Init((double)window.Largeur / 2 - 108.2e9, (double)window.Hauteur /
    // 2, 4.868e24, 18, {0, -50}, YELLOW, "Vénus");
    // lune.Init((double)window.Largeur / 2 - 149597870.7e3 - 384400000,
    // (double)window.Hauteur / 2, 7.35e22, 2, {0, -50}, GRAY, "La Lune");

    soleil.Init((double)window.Largeur / 2, (double)window.Hauteur / 2, 10000,
                50, {0, 0}, RED, "Soleil");
    terre.Init((double)window.Largeur / 2 - 500, (double)window.Hauteur / 2,
               100, 4, {0, -50}, BLUE, "La Terre");
    // mercure.Init((double)window.Largeur / 2 + 57.9e9, (double)window.Hauteur
    // / 2, 3.30e23, 10, {0, 50}, ORANGE, "Mercure");
    // venus.Init((double)window.Largeur / 2 - 108.2e9, (double)window.Hauteur /
    // 2, 4.868e24, 18, {0, -50}, YELLOW, "Vénus");
    lune.Init((double)window.Largeur / 2 - 510, (double)window.Hauteur / 2, 1,
              2, {0, -50}, GRAY, "La Lune");
    // PlaneteRandom.Init(430, 700, 1, 15, GREEN, "Planète random", &corps);

    terre.SetVitesse(&soleil);
    lune.SetVitesse(&terre);
    // mercure.SetVitesse(&soleil);
    // venus.SetVitesse(&soleil);
    // PlaneteRandom.SetVitesse(&soleil);

    // etoile1.SetVitesse();
    // etoile2.SetVitesse();

    // corps.push_back(&etoile1);
    // corps.push_back(&etoile2);

    corps.push_back(&soleil);
    corps.push_back(&terre);
    // corps.push_back(&mercure);
    // corps.push_back(&venus);
    corps.push_back(&lune);
    // corps.push_back(&PlaneteRandom);

    window.Update(corps);
    return 0;
}

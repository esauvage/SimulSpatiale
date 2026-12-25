#include "include/corps.h"
#include <cmath>
#include <cstdlib>
#include <ctime>

using namespace std;

void Corps::Init(const double x, const double y, const double masse,
                 const unsigned rayon, Vecteur<double> VitesseInitiale,
                 const Color couleur, const string nom) {
    srand(time(NULL));

    // _x = x;
    // _y = y;

    Pos.push(x);
    Pos.push(y);

    _masse = masse;
    _rayon = rayon;
    _couleur = couleur;
    _nom = nom;

    // Bon, on va dire qu'on est en mètre et qu'on utilise des kilogrammes
    // G est par défaut à cette valeur, mais peut être modifiée via la classe FileReader
    G = 6.67430e-11;

    v = VitesseInitiale;

    LargeurPolice = MeasureText(nom.c_str(), 20);
}

Corps Corps::Update(vector<Corps> &corps) {
    Vecteur<double> sommeForce({0, 0});
    for (auto co : corps) {
        if (co._nom == _nom) {
            continue;
        }

        Vecteur<double> u = co.Pos - Pos;
        
        auto distance = u.Norme();
        // Pour mettre le vecteur sur 1
        u /= distance;

        auto s = (G * _masse * co._masse) / (distance * distance);

        // Le vecteur de la force gravitationnelle
        auto F = u * s;

        sommeForce += F;
    }

    // Le vecteur de l'accélération
    auto a = sommeForce / _masse;

    // dt = GetFrameTime();
    dt = 100000;
    // dt = 3600;
    // dt = 5000;

    v += a * dt;

    // cout << _nom << " : pos : (" << _x << "; " << _y << ")" << endl;
    // cout << _nom << " : vitesse : (" << v[0] << "; " << v[1] << ")" << endl;

    int i = 0;
    while (trajectoire.size() > 2000) {
        trajectoire.remove(i);
        i++;
    }

    return *this;
}

Corps Corps::Move() {
    if (_nom == "Soleil") {
        return *this;
    }

    Pos += v * dt;

    trajectoire.push(Pos);

    return *this;
}

void Corps::Draw() {
    int size = trajectoire.size();
    for (int i = 0; i < size; i++) {
        DrawCircle((float)trajectoire[i][0], (float)trajectoire[i][1], 1, WHITE);
    }

    DrawCircle(Pos[0], Pos[1], _rayon, _couleur);
    DrawText(_nom.c_str(), (int)(Pos[0]) - LargeurPolice / 2, Pos[1] + _rayon + 10, 20, WHITE);
}

void Corps::SetVitesse(Corps CorpsRef) {

    double vOrbitale = sqrt((G * CorpsRef._masse) /
                            sqrt((Pos[0] - CorpsRef.GetPos()[0]) * (Pos[0] - CorpsRef.GetPos()[0]) +
                                 (Pos[1] - CorpsRef.GetPos()[1]) * (Pos[01] - CorpsRef.GetPos()[1])));

    if (Pos[0] <= CorpsRef.GetPos()[0])
        v[1] = -vOrbitale;
    else {
        v[1] = vOrbitale;
    }

    v += CorpsRef.v;
}

string Corps::GetName() {
    return _nom;
}

void Corps::SetG(const double G) {
    this->G = G;
}
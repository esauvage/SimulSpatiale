#include "include/corps.h"
#include <cmath>
#include <cstdlib>
#include <ctime>

using namespace std;

void Corps::Init(const double x, const double y, const double masse,
                 const unsigned rayon, vector<double> VitesseInitiale,
                 const Color couleur, const string nom) {
    srand(time(NULL));

    _x = x;
    _y = y;

    Pos.push(_x);
    Pos.push(_y);

    _masse = masse;
    _rayon = rayon;
    _couleur = couleur;
    _nom = nom;

    // Bon, on va dire qu'on est en mètre et qu'on utilise des kilogrammes
    // G est par défaut à cette valeur
    G = 6.67430e-11;
    // G = 10;

    v.resize(2);
    v[0] = VitesseInitiale[0];
    v[1] = VitesseInitiale[1];

    // _corps = corps;

    LargeurPolice = MeasureText(nom.c_str(), 20);
    // cout << nom << endl;
}

Corps Corps::Update(vector<Corps> &corps) {
    // Draw();
    // if (_nom == "Soleil") {
    //     return;
    // }

    vector<double> sommeForce;
    sommeForce.resize(2);
    for (auto co : corps) {
        if (co._nom == _nom) {
            continue;
        }

        Vecteur<double> u = co.Pos - Pos;
        // u.resize(2);
        // u[0] = co._x - _x;
        // u[1] = co._y - _y;

        std::cout << co.GetName() << " : " << u.Norme() << std::endl;
        // u /= u.Norme();
        
        auto distance = sqrt(u[0] * u[0] + u[1] * u[1]);
        // Pour mettre le vecteur sur 1
        u[0] = u[0] / distance;
        u[1] = u[1] / distance;

        auto s = (G * _masse * co._masse) / (u.Norme() * u.Norme());

        // Le vecteur de la force gravitationnelle
        vector<double> F;
        F.resize(2);
        F[0] = u[0] * s;
        F[1] = u[1] * s;

        sommeForce[0] += F[0];
        sommeForce[1] += F[1];
    }

    // Le vecteur de l'accélération
    vector<double> a;
    a.resize(2);
    a[0] = sommeForce[0] / _masse;
    a[1] = sommeForce[1] / _masse;

    // dt = GetFrameTime();
    dt = 10000;
    // dt = 3600;
    // dt = 5000;

    v[0] += a[0] * dt;
    v[1] += a[1] * dt;

    cout << _nom << " : pos : (" << _x << "; " << _y << ")" << endl;
    cout << _nom << " : vitesse : (" << v[0] << "; " << v[1] << ")" << endl;

    int i = 0;
    while (trajectoire.size() > 2000) {
        trajectoire.erase(trajectoire.begin() + i);
        i++;
    }

    return *this;
}

Corps Corps::Move() {
    if (_nom == "Soleil") {
        return *this;
    }

    _x += v[0] * dt;
    _y += v[1] * dt;

    Pos[0] = _x;
    Pos[1] = _y;

    trajectoire.push_back({});
    trajectoire.back().push_back(_x);
    trajectoire.back().push_back(_y);

    return *this;
}

void Corps::Draw() {
    for (auto point : trajectoire) {
        DrawCircle((float)point[0], (float)point[1], 1, WHITE);
    }

    DrawCircle(_x, _y, _rayon, _couleur);
    DrawText(_nom.c_str(), (int)(_x)-LargeurPolice / 2, _y + _rayon + 10, 20,
             WHITE);
}

void Corps::SetVitesse(Corps CorpsRef) {
    /*if (CorpsRef == NULL) {
        return;
    }*/

    double vOrbitale = sqrt((G * CorpsRef._masse) /
                            sqrt((_x - CorpsRef._x) * (_x - CorpsRef._x) +
                                 (_y - CorpsRef._y) * (_y - CorpsRef._y)));

    if (_x <= CorpsRef._x)
        v[1] = -vOrbitale;
    else {
        v[1] = vOrbitale;
    }

    v[0] += CorpsRef.v[0];
    v[1] += CorpsRef.v[1];
    // if (_nom == "La Lune") {
    //     v[0] += CorpsRef->v[0];
    //     v[1] += CorpsRef->v[1];
    // }
}

string Corps::GetName() {
    return _nom;
}

void Corps::SetG(const double G) {
    this->G = G;
}
#include "include/corps.h"
//On va utiliser une fonction de solveur pour intégrer accélération, vitesse, etc.
#include "solveur.h"
#include <cmath>

using namespace std;

void Corps::Init(const Vecteur <double> &pos, const double masse,
                 const unsigned rayon, Vecteur<double> VitesseInitiale,
                 const Color couleur, const string nom) {
	_etatCourant.setPosition(pos);
	_etatCourant.setVitesse(VitesseInitiale);
	_etatSuivant = _etatCourant;

    _masse = masse;
    _rayon = rayon;
    _couleur = couleur;
    _nom = nom;

    // Bon, on va dire qu'on est en mètre et qu'on utilise des kilogrammes
    // G est par défaut à cette valeur, mais peut être modifiée via la classe FileReader
    G = 6.67430e-11;

	dt = 7.5;
    LargeurPolice = MeasureText(nom.c_str(), 20);
}

Corps Corps::Update(vector<Corps> &corps, double dt) {
	_etatCourant = _etatSuivant;
	_etatSuivant.setDate(_etatCourant.date() + dt);
    Vecteur<double> sommeForce({0, 0});
	for (auto &co : corps) {
        if (co._nom == _nom) {
            continue;
        }

		Vecteur<double> u = co.GetPos() - GetPos();
        auto distance = u.Norme();
        // Pour mettre le vecteur sur 1
        if (distance != 0)
            u /= distance;

        auto s = (G * _masse * co._masse) / (distance * distance);

        // Le vecteur de la force gravitationnelle
        auto F = u * s;

        sommeForce += F;
    }

    // Le vecteur de l'accélération
	auto a = sommeForce / _masse;
	_etatSuivant.setAcceleration(a);
	const auto increment = RungeKutta(a, this->dt);
	/// Ce code commenté est un point de départ pour avoir un dt variable.///
	// const auto erreur = increment.Norme()/v.Norme();
	// if (erreur < 0.1) {
	// 	dt *= 2.;//dt * 0.1/erreur * 0.9;
	// }
	// if (erreur > 0.1) {
	// 	dt /= 2.;//dt * 0.1/erreur * 0.9;
	// }
	// if ((erreur < 0.1) || !isfinite(erreur)) {
	_etatSuivant.setVitesse(_etatCourant.vitesse() + increment);
	// } else {
//		Update(corps);
	// }

    // cout << _nom << " : pos : (" << _x << "; " << _y << ")" << endl;
    // cout << _nom << " : vitesse : (" << v[0] << "; " << v[1] << ")" << endl;

    return *this;
}

Corps Corps::Move() {
	_etatSuivant.setPosition(_etatCourant.position() + RungeKutta(_etatSuivant.vitesse(), dt));
	trajectoire.push_back(Vector2(GetPos()[0], GetPos()[1]));
	while (trajectoire.size() > 2000) {
		trajectoire.erase(trajectoire.begin());
	}

    return *this;
}

void Corps::Draw() {
	DrawSplineLinear(trajectoire.data(), trajectoire.size(), 3, _couleur);

	DrawCircle(GetPos()[0], GetPos()[1], _rayon, _couleur);
	DrawText(_nom.c_str(), (int)(GetPos()[0]) - LargeurPolice / 2, GetPos()[1] + _rayon + 10, 20, WHITE);
}

void Corps::SetVitesse(Corps CorpsRef) {
	const double vOrbitale = sqrt((G * CorpsRef._masse) / (GetPos() - CorpsRef.GetPos()).Norme());
	Vecteur<double> v({0, 0});
	if (GetPos()[0] <= CorpsRef.GetPos()[0])
        v[1] = -vOrbitale;
    else {
        v[1] = vOrbitale;
    }
	v+= CorpsRef.vitesse();
	_etatCourant.setVitesse(v);
	_etatSuivant.setVitesse(v);
}

string Corps::GetName() const {
    return _nom;
}

void Corps::SetG(const double G) {
    this->G = G;
}
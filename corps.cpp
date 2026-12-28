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

	dt = 6;
    LargeurPolice = MeasureText(nom.c_str(), 20);
}

Corps Corps::Update(double dt) {
	_etatCourant = _etatSuivant;
	_etatSuivant.setDate(_etatCourant.date() + dt);
	const auto increment = RungeKutta(_etatCourant.acceleration(), this->dt);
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

void Corps::SetVitesse(Corps CorpsRef, double G) {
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

void Corps::setAcceleration(const Vecteur<double> &v)
{
	_etatCourant.setAcceleration(v); //Il y en a un de trop... TODO
	_etatSuivant.setAcceleration(v);
}
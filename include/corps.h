#ifndef CORPS_H
#define CORPS_H

#include <string>
#include "etat.h"
#include "raylib.h"

class Corps {
  public:
	void Init(const Vecteur <double> &pos, const double masse,
              const unsigned rayon, Vecteur<double> VitesseInitiale,
              const Color couleur, const std::string nom);
	Corps Update(double dt = -1);
    Corps Move();
    void Draw();
	void SetVitesse(Corps CorpsRef, double G);
	Vecteur<double> vitesse() const {return _etatSuivant.vitesse();}
	void setVitesse(const Vecteur<double>&v) {_etatSuivant.setVitesse(v);}
	std::string GetName() const;
	Vecteur<double> GetPos() const {
	  return _etatSuivant.position();
    }

	double GetMasse() const {
      return _masse;
    }

	unsigned GetRayon() const {
      return _rayon;
    }

    void SetDt(const float dt) {
      this->dt = dt;
    }

	void setAcceleration(const Vecteur <double> & v);

  private:
    double _masse;
    unsigned _rayon;

	double dt;//le pas de temps est par corps et en double, car il va évoluer.

    Color _couleur;
    std::string _nom;

	std::vector<Vector2> trajectoire;

    int LargeurPolice;
	Etat<double> _etatCourant;
	Etat<double> _etatSuivant;
};

#endif // CORPS_H

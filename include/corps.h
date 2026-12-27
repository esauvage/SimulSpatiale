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
	Corps Update(std::vector<Corps> &corps, double dt = -1);
    Corps Move();
    void Draw();
    void SetVitesse(Corps CorpsRef);
	Vecteur<double> vitesse() const {return _etatSuivant.vitesse();}
    void SetG(const double G);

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

  private:
    double _masse;
    unsigned _rayon;

    double G;

	double dt;//le pas de temps est par corps et en double, car il va évoluer.

    Color _couleur;
    std::string _nom;

	std::vector<Vector2> trajectoire;

    int LargeurPolice;
	Etat<double> _etatCourant;
	Etat<double> _etatSuivant;
};

#endif // CORPS_H

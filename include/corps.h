#ifndef CORPS_H
#define CORPS_H

#include <iostream>
#include <string>
#include "vecteur.h"
#include "raylib.h"

class Corps {
  public:
    void Init(const double x, const double y, const double masse,
              const unsigned rayon, Vecteur<double> VitesseInitiale,
              const Color couleur, const std::string nom);
    Corps Update(std::vector<Corps> &corps);
    Corps Move();
    void Draw();
    void SetVitesse(Corps CorpsRef);
    void SetG(const double G);

	std::string GetName() const;
	Vecteur<double> GetPos() const {
      return Pos;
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
    Vecteur<double> Pos;

    double _masse;
    unsigned _rayon;

    double G;

	double dt;//le pas de temps est par corps et en double, car il va évoluer.

    Color _couleur;
    std::string _nom;

    Vecteur<double> v;
	std::vector<Vector2> trajectoire;

    int LargeurPolice;
    int i = 0;
};

#endif // CORPS_H

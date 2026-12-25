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

    std::string GetName();
    Vecteur<double> GetPos() {
      return Pos;
    }

    double GetMasse() {
      return _masse;
    }

    unsigned GetRayon() {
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

    int dt;

    Color _couleur;
    std::string _nom;

    Vecteur<double> v;
    Vecteur<Vecteur<double>> trajectoire;

    int LargeurPolice;
    int i = 0;
};

#endif // CORPS_H

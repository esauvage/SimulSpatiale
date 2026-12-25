#ifndef CORPS_H
#define CORPS_H

#include <iostream>
#include <string>
#include "vecteur.h"
#include "raylib.h"

class Corps {
  public:
    void Init(const double x, const double y, const double masse,
              const unsigned rayon, std::vector<double> VitesseInitiale,
              const Color couleur, const std::string nom);
    Corps Update(std::vector<Corps> &corps);
    Corps Move();
    void Draw();
    void SetVitesse(Corps CorpsRef);
    void SetG(const double G);

    std::string GetName();
    Vector2 GetPos() {
      return (Vector2){(float)_x, (float)_y};
    }

    double GetMasse() {
      return _masse;
    }

    unsigned GetRayon() {
      return _rayon;
    }

    double _x;
    double _y;

  private:
    Vecteur<double> Pos;

    double _masse;
    unsigned _rayon;

    double G;

    float dt;

    Color _couleur;
    std::string _nom;

    // std::vector<Corps *> *_corps;

    std::vector<double> v;
    std::vector<std::vector<int>> trajectoire;

    int LargeurPolice;
    int i = 0;
};

#endif // CORPS_H

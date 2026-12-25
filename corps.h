#ifndef CORPS_H
#define CORPS_H

#include <iostream>
#include <string>
#include <vector>
#include "include/raylib.h"

using namespace std;

class Corps {
  public:
    void Init(const double x, const double y, const double masse,
              const unsigned rayon, vector<double> VitesseInitiale,
              const Color couleur, const string nom);
    Corps Update(vector<Corps> &corps);
    Corps Move();
    void Draw();
    void SetVitesse(Corps CorpsRef);

    string GetName();

    double _x;
    double _y;

  private:
    double _masse;
    unsigned _rayon;

    double G;

    float dt;

    Color _couleur;
    string _nom;

    vector<Corps *> *_corps;

    vector<double> v;
    vector<vector<int>> trajectoire;

    int LargeurPolice;
    int i = 0;
};

#endif // CORPS_H

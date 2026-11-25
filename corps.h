#include <raylib.h>
#include <string>
#include <iostream>
#include <vector>

using namespace std;

class Corps {
public:
    void Init(const double x, const double y, const double masse, const unsigned rayon, const Color couleur, const string nom, Corps *cRef);
    void Update();
    void SetVitesse();

    double _x;
    double _y;
private:

    double _masse;
    unsigned _rayon;

    double G;

    Color _couleur;
    string _nom;

    Corps *CorpsRef;

    vector<double> v;
    vector<vector<int>> trajectoire;

    int LargeurPolice;
    int i = 0;

    void Draw();
};
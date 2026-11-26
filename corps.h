#include <raylib.h>
#include <string>
#include <iostream>
#include <vector>

using namespace std;

class Corps {
public:
    void Init(const double x, const double y, const double masse, const unsigned rayon, const Color couleur, const string nom, vector<Corps *> *corps);
    void Update();
    void Move();
    void SetVitesse(Corps *CorpsRef);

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

    void Draw();
};
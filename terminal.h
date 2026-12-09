#include <raylib.h>
#include <string>
#include <vector>
#include "corps.h"

using namespace std;

class Terminal {
public:
    void Init(const unsigned LargeurEcran, const unsigned HauteurEcran);
    void Update();

    bool IsNewCorps = false;
    bool RemoveCorps = false;

    unsigned IndexCorpsRemove = 0;
    Corps corps;
    vector<Corps> CorpsCopy;

private:
    void Draw();
    int GetInput();
    void Eval();
    Color GetColor(string str);

    unsigned TailleFont = 20;

    unsigned LargeurEcran;
    unsigned HauteurEcran;
    unsigned Largeur;
    unsigned Hauteur;

    Vector2 pos;

    string str;

    vector<string> couleurs = {"red", "orange", "yellow", "green", "blue", "purple", "pink", "brown", "gray", "black", "white"};
};
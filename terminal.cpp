#include "terminal.h"
#include <raylib.h>
#include <string>
#include <algorithm>
#include <cctype>

void Terminal::Init(const unsigned LargeurEcran, const unsigned HauteurEcran) {
    this->LargeurEcran = LargeurEcran;
    this->HauteurEcran = HauteurEcran;

    this->Largeur = LargeurEcran;
    this->Hauteur = HauteurEcran / 5;

    this->pos.x = 0;
    this->pos.y = HauteurEcran - this->Hauteur;
}

void Terminal::Update() {
    Draw();

    if (int key = GetInput()) {
        switch (key) {
            case KEY_A:
                str.push_back('a');
                break;

            case KEY_B:
                str.push_back('b');
                break;

            case KEY_C:
                str.push_back('c');
                break;

            case KEY_D:
                str.push_back('d');
                break;

            case KEY_E:
                str.push_back('e');
                break;

            case KEY_F:
                str.push_back('f');
                break;

            case KEY_G:
                str.push_back('g');
                break;

            case KEY_H:
                str.push_back('h');
                break;

            case KEY_I:
                str.push_back('i');
                break;

            case KEY_J:
                str.push_back('j');
                break;

            case KEY_K:
                str.push_back('k');
                break;

            case KEY_L:
                str.push_back('l');
                break;

            case KEY_M:
                str.push_back('m');
                break;

            case KEY_N:
                str.push_back('n');
                break;

            case KEY_O:
                str.push_back('o');
                break;

            case KEY_P:
                str.push_back('p');
                break;

            case KEY_Q:
                str.push_back('q');
                break;

            case KEY_R:
                str.push_back('r');
                break;

            case KEY_S:
                str.push_back('s');
                break;

            case KEY_T:
                str.push_back('t');
                break;

            case KEY_U:
                str.push_back('u');
                break;

            case KEY_V:
                str.push_back('v');
                break;

            case KEY_W:
                str.push_back('w');
                break;

            case KEY_X:
                str.push_back('x');
                break;

            case KEY_Y:
                str.push_back('y');
                break;

            case KEY_Z:
                str.push_back('z');
                break;

            case KEY_KP_0:
                str.push_back('0');
                break;
            
            case KEY_KP_1:
                str.push_back('1');
                break;
            
            case KEY_KP_2:
                str.push_back('2');
                break;

            case KEY_KP_3:
                str.push_back('3');
                break;
            
            case KEY_KP_4:
                str.push_back('4');
                break;
                
            case KEY_KP_5:
                str.push_back('5');
                break;
            
            case KEY_KP_6:
                str.push_back('6');
                break;
            
            case KEY_KP_7:
                str.push_back('7');
                break;

            case KEY_KP_8:
                str.push_back('8');
                break;
            
            case KEY_KP_9:
                str.push_back('9');
                break;

            case KEY_SPACE:
                str.push_back(' ');
                break;

            // case KEY_BACKSPACE:
            //     if (str.size())
            //         str.pop_back();
            //     break;

            case 335: // La touche entrée
                Eval();
                break;
        }
    }
    if (IsKeyDown(KEY_BACKSPACE)) {
        if (str.size())
            str.pop_back();
    }
}

void Terminal::Draw() {
    DrawRectangle(pos.x, pos.y, Largeur, Hauteur, DARKGRAY);
    DrawText(str.c_str(), pos.x, pos.y, TailleFont, WHITE);
}

int Terminal::GetInput() {
    return GetKeyPressed();
}

vector<string> split(string s, const string& delimiter) {
    vector<string> tokens;
    size_t pos = 0;
    string token;
    while ((pos = s.find(delimiter)) != string::npos) {
        token = s.substr(0, pos);
        tokens.push_back(token);
        s.erase(0, pos + delimiter.length());
    }
    tokens.push_back(s);

    return tokens;
}

Color Terminal::GetColor(string str) {
    if (str == "red")
        return RED;
    if (str == "orange")
        return ORANGE;
    if (str == "yellow")
        return YELLOW;
    if (str == "green")
        return GREEN;
    if (str == "blue")
        return BLUE;
    if (str == "purple")
        return PURPLE;
    if (str == "pink")
        return PINK;
    if (str == "brown")
        return BROWN;
    if (str == "gray")
        return GRAY;
    if (str == "black")
        return BLACK;
    if (str == "white")
        return WHITE;
    return GRAY;
}

void Terminal::Eval() {
    auto args = split(str, " ");

    if (args[0] == "cc") {
        if (args.size() != 8) {
            str = "Usage : cc <nom> <masse> <rayon> <x> <y> <corps de référence> <couleur>";
            return;
        }

        bool couleurTrouvee = false;
        for (auto couleur : couleurs) {
            if (couleur == args[7])
                couleurTrouvee = true;
        }
        if (!couleurTrouvee) {
            str = "Les couleurs disponibles sont : red, orange, yellow, green, blue, purple, pink, brown, gray, black, white";
            return;
        }

        string nom = args[1];
        double masse = stod(args[2]);
        double rayon = stod(args[3]);
        Vector2 pos = {stof(args[4]), stof(args[5])};

        unsigned IndexCorpsRef = 0;
        bool CorpsRefTrouve = false;
        unsigned SizeCorps = CorpsCopy.size();

        if (args[6] == "none") {
            // auto c = MakeCorps();

            corps.Init(pos, masse, rayon, {0, 0}, GetColor(args[7]), nom);
            IsNewCorps = true;

            CorpsCopy.push_back(corps);

            return;
        }

        string s;
        for (int i = 0; i < SizeCorps; i++) {
            s.resize(CorpsCopy[i]._nom.size());
            std::transform(CorpsCopy[i]._nom.begin(), CorpsCopy[i]._nom.end(), s.begin(), ::tolower);

            if (s == args[6]) {
                IndexCorpsRef = i;
                CorpsRefTrouve = true;
                break;
            }
        }
        if (!CorpsRefTrouve) {
            str = "Le corps que vous avez mentionné n'existe pas";
            return;
        }
        // auto c = MakeCorps();
        corps.Init(pos, masse, rayon, {0, 0}, GetColor(args[7]), nom);
        corps.SetVitesse(CorpsCopy[IndexCorpsRef]);
        IsNewCorps = true;

        CorpsCopy.push_back(corps);
    }
    // else if (args[0] == "rmc") {
    //     if (args.size() != 2) {
    //         str = "Usage : rmc <corps>";
    //         return;
    //     }
        
    //     bool CorpsTrouve = false;
    //     unsigned SizeCorps = CorpsCopy.size();
    
    //     for (int i = 0; i < SizeCorps; i++) {

    //         string s;
    //         s.resize(CorpsCopy[i]._nom.size());
    //         std::transform(CorpsCopy[i]._nom.begin(), CorpsCopy[i]._nom.end(), s.begin(), ::tolower);

    //         if (s == args[1]) {
    //             IndexCorpsRemove = i;
    //             RemoveCorps = true;
    //             CorpsCopy.erase(CorpsCopy.begin() + i);
    //             CorpsTrouve = true;
    //             break;
    //         }
    //     }
    //     if (!CorpsTrouve) {
    //         str = "Aucun corps ne s'appelle comme cela";
    //         return;
    //     }
    // }
}
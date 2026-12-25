#include "include/ReadConf.h"
#include <sstream>
#include <map>
#include <variant>

using namespace std;

vector<string> FileReader::Split(string str, char delimiter) {
    stringstream ss(str);
    string token;
    vector<string> result;

    while (getline(ss, token, delimiter)) {
        // cout << token << endl;
        result.push_back(token);
    }
    return result;
}

FileReader::ReturnValue FileReader::GetCorpsFromFile(string filename) {
    vector<Corps> corps;
    vector<string> lignes;
    string data;

    ifstream ConfFile(filename);

    ReturnValue rv = {{}, 6.67430e-11};

    while (getline(ConfFile, data)) {
        lignes.push_back(data);
    }

    ConfFile.close();

    int IndexLine = 0;
    for (auto &ligne : lignes) {
        /*
        Récupérer en premier la constance gravitationnelle
        */
        if (IndexLine == 0) {
            auto args = Split(ligne, '=');
            try {
                rv.G = atof(args[1].c_str());
            }
            catch (const std::exception &e) {
                cout << "Erreur : Vous avez probablement mal défini votre variable de gravitation.";
                return rv;
            }
            IndexLine++;
            continue;
        }

        auto args = Split(ligne, ' ');
        if (args.size() != 7) { 
            cout << "Ligne " << IndexLine + 1 << " : " << args.size() << " arguments donnés à la place de 7." << endl;
            continue;
        }
        string Nom;
        Vector2 Pos = {0, 0};
        double Masse;
        unsigned Rayon;
        Color Couleur;
        Corps CorpsRef;

        bool IsCorpsRef = false;
		// map<string, variant<int, Color, string> > Properties;

        for (auto &arg : args) {
            vector<string> VecteurArgument = Split(arg, '=');
			//TODO : enlever le if en passant par une map de variant
			// Properties[VecteurArgument[0]] = variant<int, Color, string>(atoi(VecteurArgument[1].c_str()));
            try {
                if (VecteurArgument[0] == "name") {
                    Nom = VecteurArgument[1];
                }
                else if (VecteurArgument[0] == "posX") {
                    Pos.x = atoi(VecteurArgument[1].c_str());
                }
                else if (VecteurArgument[0] == "posY") {
                    Pos.y = atoi(VecteurArgument[1].c_str());
                }
                else if (VecteurArgument[0] == "masse") {
                    Masse = atof(VecteurArgument[1].c_str());
                }
                else if (VecteurArgument[0] == "rayon") {
                    Rayon = atoi(VecteurArgument[1].c_str());
                }
                else if (VecteurArgument[0] == "CorpsRef") {
                    for (auto &c : corps) {
                        if (c.GetName() == VecteurArgument[1]) {
                            CorpsRef = c;
                            IsCorpsRef = true;
                        }
                    }
                }
                else if (VecteurArgument[0] == "couleur") {
                    if (VecteurArgument[1] == "red") Couleur = RED;
                    else if (VecteurArgument[1] == "orange") Couleur = ORANGE;
                    else if (VecteurArgument[1] == "yellow") Couleur = YELLOW;
                    else if (VecteurArgument[1] == "green") Couleur = GREEN;
                    else if (VecteurArgument[1] == "blue") Couleur = BLUE;
                    else if (VecteurArgument[1] == "purple") Couleur = PURPLE;
                    else if (VecteurArgument[1] == "pink") Couleur = PINK;
                    else if (VecteurArgument[1] == "brown") Couleur = BROWN;
                    else if (VecteurArgument[1] == "white") Couleur = WHITE;
                    else if (VecteurArgument[1] == "gray") Couleur = GRAY;
                    else Couleur = RED;
                }
                // cout << Valeur << endl;
            }
            catch (const std::exception& e) {
                cout << "Erreur : vous avez probablement mal écrit votre fichier de configuration." << endl;
                continue;
            }
        }
        cout << "Création d'un corps avec un nom " << Nom << " rayon : " << Rayon << " Masse : " << Masse << " Pos.x : " << Pos.x << " Pos.y : " << Pos.y << endl;
        
        Corps c;
        c.Init(Pos.x, Pos.y, Masse, Rayon, {0.0, 0.0}, Couleur, Nom);

        if (IsCorpsRef) {
            c.SetVitesse(CorpsRef);
        }

        corps.push_back(c);

        IndexLine++;
    }

    // cout << corps.size() << endl;
    rv.corps = corps;

    return rv;
}

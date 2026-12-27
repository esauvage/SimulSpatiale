#include "include/ReadConf.h"
#include "include/vecteur.h"
#include <sstream>
// #include <map>
// #include <variant>
#include "include/json.hpp"

using namespace std;
using nlohmann::json;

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
    /*vector<string> lignes;
    string data;*/

    ifstream f(filename + ".json");
    json JsonData = json::parse(f);
    f.close();

    ReturnValue rv = {{}, 6.67430e-11};
    rv.G = JsonData["G"];

    auto o = JsonData["corps"];

    for (json::iterator it = o.begin(); it != o.end(); ++it) {
        Corps c;
        auto j = it.value();
        
        Color Couleur;
        if (j["couleur"] == "red") Couleur = RED;
        else if (j["Couleur"] == "orange") Couleur = ORANGE;
        else if (j["Couleur"] == "yellow") Couleur = YELLOW;
        else if (j["Couleur"] == "green") Couleur = GREEN;
        else if (j["Couleur"] == "blue") Couleur = BLUE;
        else if (j["Couleur"] == "purple") Couleur = PURPLE;
        else if (j["Couleur"] == "pink") Couleur = PINK;
        else if (j["Couleur"] == "brown") Couleur = BROWN;
        else if (j["Couleur"] == "white") Couleur = WHITE;
        else if (j["Couleur"] == "gray") Couleur = GRAY;
        else Couleur = RED;

		c.Init(Vecteur <double>({j["Position"]["x"], j["Position"]["y"]}), j["Masse"], j["Rayon"], Vecteur<double>({0.0, 0.0}), Couleur, j["Nom"]);

        if (j["CorpsRef"] != "Aucun") {
            for (auto &co : corps) {
                if (j["CorpsRef"] == co.GetName()) {
                    c.SetVitesse(co);
                    break;
                }
            }
        }
        
        cout << "Création d'un corps avec un nom " << c.GetName() << " rayon : " << c.GetRayon() << " Masse : " << c.GetMasse() << " Pos.x : " << c.GetPos()[0] << " Pos.y : " << c.GetPos()[1] << endl;
        corps.push_back(c);
    }
    rv.corps = corps;

    /*ifstream ConfFile(filename);

    ReturnValue rv = {{}, 6.67430e-11};

    while (getline(ConfFile, data)) {
        lignes.push_back(data);
    }

    ConfFile.close();

    int IndexLine = 0;
    for (auto &ligne : lignes) {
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

    return rv;*/
    return rv;
}

#ifndef VECTEUR_H
#define VECTEUR_H

#include <vector>
#include <cmath>

template<typename T>
class Vecteur {
public:
    Vecteur(std::vector<T> Valeurs = std::vector<T>()) {
        this->Valeurs = Valeurs;
    }
    Vecteur<T> operator + (Vecteur<T> a) {
        std::vector<T> c;
        for (int i = 0; i < Valeurs.size(); i++) {
            c.push_back(a.GetValeurs()[i] + Valeurs[i]);
        }

        Vecteur<T> v;
        v.SetValeurs(c);
        return v;
    }
    Vecteur<T> operator - (Vecteur<T> a) {
        std::vector<T> c;
        for (int i = 0; i < Valeurs.size(); i++) {
            c.push_back(Valeurs[i] - a.GetValeurs()[i]);
        }

        Vecteur<T> v;
        v.SetValeurs(c);
        return v;
    }
    Vecteur<T> operator * (T a) {
        std::vector<T> c;
        for (int i = 0; i < Valeurs.size(); i++) {
            c.push_back(a * Valeurs[i]);
        }

        Vecteur<T> v;
        v.SetValeurs(c);
        return v;
    }

    Vecteur<T> operator / (T a) {
        std::vector<T> c;
        for (int i = 0; i < Valeurs.size(); i++) {
            c.push_back(Valeurs[i] / a);
        }

        Vecteur<T> v;
        v.SetValeurs(c);
        return v;
    }

    void operator /= (T a) {
        for (auto &v : Valeurs) {
            v /= a;
        }
    }

    T &operator [] (size_t a) {
        return Valeurs[a];
    }

    void push(T a) {
        Valeurs.push_back(a);
    }

    T Norme() {
        T s = 0;
        for (auto &c : Valeurs) {
            s += c * c;
        }
        return sqrt(s);
    }

    std::vector<T> GetValeurs() {
        return Valeurs;
    }

    void SetValeurs(std::vector<T> &v) {
        Valeurs = v;
    }
private:
    std::vector<T> Valeurs;
};

#endif
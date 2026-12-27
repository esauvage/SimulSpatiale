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

    void operator = (Vecteur<T> a) {
        Valeurs = a.GetValeurs();
    }

	Vecteur<T> operator + (const Vecteur<T> a) const {
        std::vector<T> c;
        for (int i = 0; i < Valeurs.size(); i++) {
            c.push_back(a.GetValeurs()[i] + Valeurs[i]);
        }

        Vecteur<T> v;
        v.SetValeurs(c);
        return v;
    }

	Vecteur<T> operator - (const Vecteur<T> a) const {
        std::vector<T> c;
        for (int i = 0; i < Valeurs.size(); i++) {
            c.push_back(Valeurs[i] - a.GetValeurs()[i]);
        }

        Vecteur<T> v;
        v.SetValeurs(c);
        return v;
    }

	Vecteur<T> operator * (T a) const {
        std::vector<T> c;
        for (int i = 0; i < Valeurs.size(); i++) {
            c.push_back(a * Valeurs[i]);
        }

		Vecteur<T> v;
		v.SetValeurs(c);
        return v;
    }

	Vecteur<T> operator / (T a) const {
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

	void operator += (const Vecteur<T> a) {
        *this = *this + a;
    }

    T &operator [] (size_t a) {
        return Valeurs[a];
    }

    void push(T a) {
        Valeurs.push_back(a);
    }

	T Norme() const {
        T s = 0;
        for (auto &c : Valeurs) {
            s += c * c;
        }
        return sqrt(s);
    }

	const std::vector<T> &GetValeurs() const {
        return Valeurs;
    }

    void SetValeurs(std::vector<T> &v) {
        Valeurs = v;
    }

	ssize_t size() const {
        return Valeurs.size();
    }

    void remove(ssize_t i) {
        Valeurs.erase(Valeurs.begin() + i);
    }
private:
    std::vector<T> Valeurs;
};

template <typename T>
Vecteur<T> operator * (Vecteur<T>a, T b) {
	std::vector<T> c;
	for (int i = 0; i < a.GetValeurs().size(); i++) {
		c.push_back(b * a[i]);
	}

	Vecteur<T> v;
	v.SetValeurs(c);
	return v;
}

template <typename T>
Vecteur<T> operator * (T a, Vecteur<T>b) {
	return b * a;
}

#endif
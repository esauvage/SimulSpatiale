#ifndef MOTEUR_H
#define MOTEUR_H

#include "include/corps.h"
/**
 * @brief La classe Moteur a pour objectif de mettre à jour les forces qui s'appliquent aux objets.
 */
class Moteur
{
public:
	Moteur();
	/**
	 * @brief gravite applique la loi de la gravitation universelle aux corps. On utilise la loi de Newton : g = G * m1 * m2/distance²
	 * @param corps
	 */
	void gravite(std::vector<Corps> &corps);
	/**
	 * @brief G est la constante de gravitation universelle à appliquer. Valeur par défaut : 6.67430e-11
	 * @return
	 */
	double G() const {return _G;}
	void setG(double val) { _G = val; }
	void gereCollisions(std::vector<Corps> &corps);
	bool collisionne(const Corps &a, const Corps &b);
private:
	// Bon, on va dire qu'on est en mètres et qu'on utilise des kilogrammes
	// G est par défaut à cette valeur, mais peut être modifiée via la classe FileReader
	double _G {6.67430e-11};
};

#endif // MOTEUR_H

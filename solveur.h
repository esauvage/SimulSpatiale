#ifndef SOLVEUR_H
#define SOLVEUR_H

#include "include/vecteur.h"

//Il y a plusieurs méthodes pour faire de l'intégration numérique.
//Celle qu'on utilisait jusqu'à présent s'appelle la méthode d'Euler :
template <typename T>
Vecteur<T> Euler(const Vecteur<T> &a, T dt) {
	return a * dt;
}

//Mais on peut faire mieux, notamment avec la méthode de Runge Kutta. Ici, la méthode est d'ordre 4.
//https://fr.wikipedia.org/wiki/M%C3%A9thodes_de_Runge-Kutta
template <typename T>
Vecteur<T> RungeKutta(const Vecteur<T> &a, T dt) {
	auto k1 = Euler(a, dt);
	auto dt2 = dt/2.;
	auto k2 = dt2 * (a + k1 * dt2);
	auto k3 = dt2 * (a + k2 * dt2);
	auto k4 = dt * (a + k3 * dt);
	return dt/6. * (k1 + 2. * k2 + 2. * k3 + k4);
}

#endif // SOLVEUR_H

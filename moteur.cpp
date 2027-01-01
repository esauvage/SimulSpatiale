#include "moteur.h"

using namespace std;

Moteur::Moteur() {}

void Moteur::gravite(vector<Corps> &corps)
{
	for (auto & c : corps) {
		Vecteur<double> sommeForce({0, 0});
		for (auto &co : corps) {
			if (&co == &c) {
				continue;
			}

			Vecteur<double> u = co.GetPos() - c.GetPos();
			auto distance = u.Norme();
			// Pour mettre le vecteur sur 1
			if (distance != 0)
				u /= distance;

			auto s = (_G * c.GetMasse() * co.GetMasse()) / (distance * distance);

			// Le vecteur de la force gravitationnelle
			auto F = u * s;

			sommeForce += F;
		}

		// Le vecteur de l'accélération
		auto a = sommeForce / c.GetMasse();
		c.setAcceleration(a);
	}
}

void Moteur::gereCollisions(vector<Corps> &corps)
{
	for (int i = 0; i < corps.size(); ++i) {
		auto &c1 = corps[i];
		for (int j = i; j < corps.size(); ++j) {
			auto &c2 = corps[j];
			if (&c1 == &c2) continue;
			if (collisionne(c1, c2)) {
				//On collisionne !
				//Bon, réfléchissement, Jean-Pierre.
				// D'abord, on a conservation de la quantité de mouvement.
				// C = m1 * v1 + m2 * v2;
				// v1-v2 = v1a-v2a;
				// D = m1 * v1²*0,5 + m2 * v2²*0,5;
				// m1 * v1 = C - m2 * v2;
				// D = ((C - m2 * v2) * v1 + m2 * v2²) * 0,5;
				// 2D = C * v1 - m2v2v1 + m2v2²;
				// Cv1 - m2v2v1 = 2D + m2v2²;
				// v1 = (2D + m2v2²)/(C - m2v2);
				// C = m1(2D * m2v2²)/(C - m2v2) + m2v2;
				// C² - Cm2v2 = 2Dm1m2v2² + Cm2v2 - m2²v2²;
				// c² = 2Dm1m2v2² + 2Cm2v2 - m2²v2²;
				// (C - m2v2)² = 2Dm1m2v2²;
				// C - m2v2 = sqrt(2Dm1m2)v2;
				// v2 = C/(sqrt(2Dm1m2) + m2);

				// Les vitesses sont colinéaires à la perpendiculaire de la droite joignant les centres. (la vitesse tangentielle n'intervient pas)
				//Orientation des rebonds.
				auto direction = c2.GetPos()-c1.GetPos();
				direction /= direction.Norme();
				auto v1 = c1.vitesse().dot(direction);
				auto v2 = c2.vitesse().dot(direction);
				v1 -= v2; // On dit que c2 est au repos : on travaille dans son référentiel.
				auto nV1 = -(c1.GetMasse() - c2.GetMasse())/(c1.GetMasse() + c2.GetMasse()) * v1;
				auto nV2 = 2 * v1 * c1.GetMasse()/(c1.GetMasse() + c2.GetMasse());
				//On ajoute la vitesse v2
				nV1 += v2;
				nV2 += v2;
				//On enlève la vitesse précédente
				nV1 -= v1 + v2;
				nV2 -= v2;
				c1.setVitesse(c1.vitesse()+direction*(nV1));
				c2.setVitesse(c2.vitesse()+direction*(nV2));
			}
		}
	}
}

bool Moteur::collisionne(const Corps &a, const Corps &b)
{
	auto distance = (b.GetPos()-a.GetPos()).Norme();
	if (distance < b.GetRayon() + a.GetRayon())
		return true;
	return false;
}

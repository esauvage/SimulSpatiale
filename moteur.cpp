#include "moteur.h"

Moteur::Moteur() {}

void Moteur::gravite(std::vector<Corps> &corps)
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

bool Moteur::collisionne(const Corps &a, const Corps &b)
{
	auto distance = (b.GetPos()-a.GetPos()).Norme();
	if (distance < b.GetRayon() + a.GetRayon())
		return true;
	return false;
}

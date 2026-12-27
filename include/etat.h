#ifndef ETAT_H
#define ETAT_H

#include "vecteur.h"

template <typename T>
class Etat {
public:
	Etat(){}
	void setAcceleration(Vecteur<T>val)	{
		_acceleration = val;
	}
	void setVitesse(Vecteur<T>val)	{
		_vitesse = val;
	}
	void setPosition(Vecteur<T> val) {
		_position = val;
	}
	void setDate(T val) {
		_date = val;
	}
	Vecteur<T> acceleration() const	{
		return _acceleration;
	}
	Vecteur<T> vitesse() const	{
		return _vitesse;
	}
	Vecteur<T> position() const	{
		return _position;
	}
	T date() const {
		return _date;
	}

private:
	T _date;
	Vecteur<T> _position;
	Vecteur<T> _vitesse;
	Vecteur<T> _acceleration;
};

#endif // ETAT_H

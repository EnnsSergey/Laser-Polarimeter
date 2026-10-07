#include "G4SystemOfUnits.hh"

struct Event
{
	G4double photon_energy; //энергия фотона

	G4double theta_x, theta_y; // углы рассеяния

	G4double x,y,z; // координаты рассеяния

	struct Hit
	{
		G4int charge; // заряд в паде (в единицах e-)
		G4int x,y; // индексы пада
	};

	std::vector<Hit> hits;

};

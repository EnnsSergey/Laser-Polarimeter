#ifndef GENERATOR_HH
#define GENERATOR_HH

#include "G4VUserPrimaryGeneratorAction.hh"
#include "G4ParticleGun.hh"
#include "G4SystemOfUnits.hh"
#include "G4ParticleTable.hh"
#include "compton.hh"
#include "G4EventManager.hh"
#include "G4GenericMessenger.hh"
#include "G4AnalysisManager.hh"
#include "event.hh"
#include "construction.hh"
class PrimaryGenerator : public G4VUserPrimaryGeneratorAction
{
	public:
		PrimaryGenerator(int thr_num);
		~PrimaryGenerator();
		virtual void GeneratePrimaries(G4Event*);
		Compton compt;

	private:
		G4GenericMessenger *messenger;

		G4double P, Q, beta;
		G4double d_theta_x, d_theta_y, sigma_x, sigma_y;

		G4ParticleGun* fParticleGun; 
};


#endif

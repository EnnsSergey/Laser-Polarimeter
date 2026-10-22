#include "generator.hh"
#include "G4SystemOfUnits.hh"
#include <cmath>
#include "Randomize.hh"
PrimaryGenerator::PrimaryGenerator(int thr_num) : compt(1000+thr_num + 20, 4730.0)
{

	messenger = new G4GenericMessenger(this, "/pol_params/", "parameters");
	messenger -> DeclareProperty("el_pol", P, "electron beam polarization");
	messenger -> DeclareProperty("lin_pol", Q, "linear laser polarization");
	messenger -> DeclareProperty("pol_angle", beta, "angle of laser polarization");
	messenger -> DeclareProperty("disp_x", d_theta_x, "electron X angle dispersion");
	messenger -> DeclareProperty("disp_y", d_theta_y, "electron Y angle dispersion");
	messenger -> DeclareProperty("x", sigma_x, "electron X coordinate dispersion");
	messenger -> DeclareProperty("y", sigma_y, "electron Y coordinate dispersion");

	fParticleGun = new G4ParticleGun(1);

	G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
	G4String particleName = "gamma";
	G4ParticleDefinition* particle = particleTable->FindParticle(particleName);

	G4ThreeVector pos(G4RandGauss::shoot(0, sigma_x), G4RandGauss::shoot(0, sigma_y), 0);	
	fParticleGun->SetParticlePosition(pos);

	fParticleGun->SetParticleDefinition(particle);
	
}

PrimaryGenerator::~PrimaryGenerator()
{
	delete fParticleGun;
}

void PrimaryGenerator::GeneratePrimaries(G4Event* event)
{	
	
	G4int nEvent = event -> GetEventID();
	bool pol = (nEvent % 2 == 0);
//	std::cout<<"POL "<< pol<<std::endl;
	std::tuple<double, double>  angles = compt.Neumann(P, Q, beta, pol);
	double theta_x = 0; //std::get<0>(angles);
	double theta_y = 0; //std::get<1>(angles);

	double disp_x = G4RandGauss::shoot(0, d_theta_x);
	double disp_y = G4RandGauss::shoot(0, d_theta_y);

	double theta_e = sqrt(disp_x*disp_x + disp_y*disp_y);        // угол электрона

	double theta = sqrt(theta_x*theta_x + theta_y*theta_y);
	// проекции полного угла отклонения фотона
	
	double beta = sqrt(1 - 1/(compt.gamma * compt.gamma));
	
	double bracket1 = 1 - (theta_e*theta_e)/2;
	double bracket2 = 1 - (theta * theta) / 2;
	double bracket3 = 2 - ((theta_x + disp_x)*(theta_x+disp_x) + (theta_y + disp_y)*(theta_y + disp_y))/2;
	double PhotonEnergy = (compt.o) * (1 + beta * bracket1) / (1 - beta * bracket2 + compt.o * bracket3/compt.get_energy());

	fParticleGun -> SetParticleEnergy(PhotonEnergy * MeV);

	G4ThreeVector mom(theta_x + disp_x, theta_y + disp_y, 1); 
	//G4ThreeVector mom(0,0,1);
	fParticleGun->SetParticleMomentumDirection(mom);
		
	fParticleGun->GeneratePrimaryVertex(event);
	
	auto eventManager = G4EventManager::GetEventManager();
	auto eventAction = static_cast<EventAction*>(eventManager->GetUserEventAction());

	if (eventAction) {
		eventAction->photon_energy = PhotonEnergy;
		eventAction->eta_x = compt.gamma * theta_x;
		eventAction->eta_y = compt.gamma * theta_y;
	}

}

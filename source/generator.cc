#include "generator.hh"
#include "G4SystemOfUnits.hh"
#include <cmath>
#include "Randomize.hh"
PrimaryGenerator::PrimaryGenerator(int thr_num) : compt(1000+thr_num + 21, 4730.0)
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


	fParticleGun->SetParticleDefinition(particle);
	
}

PrimaryGenerator::~PrimaryGenerator()
{
	delete fParticleGun;
}

void PrimaryGenerator::GeneratePrimaries(G4Event* event)
{	
	
	int number_of_photons = 3;
	
	const DetectorConstruction* detector = static_cast<const DetectorConstruction*>(G4RunManager::GetRunManager()->GetUserDetectorConstruction());

	G4double dist = detector->distance;

	G4int nEvent = event -> GetEventID();
	bool pol = (nEvent % 2 == 0);
	double theta_x, theta_y, disp_x, disp_y, PhotonEnergy;
	G4ThreeVector mom, pos;
	for(int i = 0; i < number_of_photons; i++)
	{

		std::tuple<double, double>  angles = compt.Neumann(P, Q, beta, pol);
		
		theta_x = 0; //std::get<0>(angles);
		theta_y = 0; //std::get<1>(angles);
		
		
		disp_x = G4RandGauss::shoot(0, d_theta_x);
		disp_y = G4RandGauss::shoot(0, d_theta_y);

		double theta_e = sqrt(disp_x*disp_x + disp_y*disp_y);        // угол электрона

		double theta = sqrt(theta_x*theta_x + theta_y*theta_y);
		// проекции полного угла отклонения фотона

		double beta = sqrt(1 - 1/(compt.gamma * compt.gamma));

		double bracket1 = 1 - (theta_e*theta_e)/2;
		double bracket2 = 1 - (theta * theta) / 2;
		double bracket3 = 2 - ((theta_x + disp_x)*(theta_x+disp_x) + (theta_y + disp_y)*(theta_y + disp_y))/2;
		PhotonEnergy = (compt.o) * (1 + beta * bracket1) / (1 - beta * bracket2 + compt.o * bracket3/compt.get_energy());

		fParticleGun -> SetParticleEnergy(PhotonEnergy * MeV);

		mom = G4ThreeVector(theta_x + disp_x, theta_y + disp_y, 1); 
		//G4ThreeVector mom(0,0,1);
		fParticleGun->SetParticleMomentumDirection(mom);

		//pos = G4ThreeVector(G4RandGauss::shoot(0, sigma_x), G4RandGauss::shoot(0, sigma_y), 0);	

		pos = G4ThreeVector(G4RandFlat::shoot(-5, 5), G4RandFlat::shoot(-5, 5), 0);

		//std::cout <<"Координаты: "<< pos.getX()<<" "<< pos.getY() << std::endl;

		fParticleGun->SetParticlePosition(pos);

		fParticleGun->GeneratePrimaryVertex(event);
	}

	auto eventManager = G4EventManager::GetEventManager();
	auto eventAction = static_cast<EventAction*>(eventManager->GetUserEventAction());

	if (eventAction) {
		eventAction->photon_energy = PhotonEnergy;
		eventAction->eta_x = compt.gamma * theta_x;
		eventAction->eta_y = compt.gamma * theta_y;
		eventAction->ph_pos_x = pos.getX();
		eventAction->ph_pos_y = pos.getY();
	}

}

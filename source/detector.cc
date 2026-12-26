#include "detector.hh"
#include <cmath>
SensitiveDetector::SensitiveDetector(G4String name) : G4VSensitiveDetector(name)
{
	
	transfer = 1.5;
	induction = 2;
	mess = new G4GenericMessenger(this, "/det/", "detector");
	mess -> DeclareProperty("transfer", transfer, "transfer");
	mess -> DeclareProperty("induction", induction, "induction");
}

SensitiveDetector::~SensitiveDetector()
{}

G4bool SensitiveDetector::ProcessHits(G4Step *step, G4TouchableHistory* ROhist)
{
	G4Track* track = step -> GetTrack();

	G4StepPoint* preStepPoint = step->GetPreStepPoint();

	G4ThreeVector particlePos = preStepPoint->GetPosition();

	const G4VTouchable* touchable = preStepPoint->GetTouchable();

	G4ThreeVector localPos = touchable -> GetHistory() -> GetTopTransform().TransformPoint(particlePos); // координаты хита в системе детектора
	G4Box* det = static_cast<G4Box*>(touchable->GetSolid());
	G4double halfZ = det->GetZHalfLength();
	
	G4double pad_dist = std::abs(localPos.z() - halfZ) + 2*transfer + induction;	
//	std::cout << pad_dist / mm << " mm\n";
	auto eventManager = G4EventManager::GetEventManager();
	auto eventAction = static_cast<EventAction*>(eventManager->GetUserEventAction());

	if(eventAction) {

		// определяем какие частицы попали в детектор
		auto particleName = track->GetParticleDefinition()->GetParticleName();
		auto momentum = track -> GetMomentum();
		auto ang = sqrt(momentum[0]*momentum[0] + momentum[1]*momentum[1])/momentum[2];
		auto energy = track -> GetTotalEnergy();
		

		auto fRunAction = eventAction -> GetRunAction();	
		

		//G4cout << "частица: " << particleName<<" энергия: "<< energy << G4endl;
		// Рассчитываем заряд (энергия/энергия ионизации)
		G4double energyDeposit = step->GetTotalEnergyDeposit();
		G4double ionizationEnergy = 30*eV;  // средняя энергия образования электрон-ионной пары в смеси аргон + диоксид углерода
		double charge = energyDeposit / ionizationEnergy;
	
		// Добавляем заряд в ReadOut

		if(charge>0)
		{
		eventAction->readOut.AddCharge(particlePos.x(), particlePos.y(), pad_dist, charge);
		
		fRunAction -> hit_pos_x.push_back(particlePos.x());		
		fRunAction -> hit_pos_y.push_back(particlePos.y());
		fRunAction -> hit_charge.push_back(charge);		
		}
	}
	return true;
}

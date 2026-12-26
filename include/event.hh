#ifndef EVENT_HH
#define EVENT_HH

#include "G4UserEventAction.hh"
#include "readOut.hh"
#include "run.hh"
#include "G4EventManager.hh"
#include "G4RunManager.hh"
#include "G4AnalysisManager.hh"

class RunAction;

class EventAction : public G4UserEventAction
{
	public:
		EventAction(RunAction* runAction);
		~EventAction();

		virtual void BeginOfEventAction(const G4Event*);
		virtual void EndOfEventAction(const G4Event*);
		
		G4double photon_energy;
		
		G4double eta_x, eta_y;
			
		G4double ph_pos_x, ph_pos_y;

		ReadOut readOut;  
		
		RunAction* GetRunAction()
		{
			return fRunAction;
		}
	private:
		RunAction* fRunAction;
};

#endif

#include "action.hh"

ActionInitialization::ActionInitialization(int thr_num) : fThrNum(thr_num)
{}

ActionInitialization::~ActionInitialization()
{}

void ActionInitialization::Build() const
{
	PrimaryGenerator* generator = new PrimaryGenerator(fThrNum);
	SetUserAction(generator);

	RunAction* runAct = new RunAction(fThrNum);
	SetUserAction(runAct);

	EventAction* eventAct = new EventAction(runAct);
	SetUserAction(eventAct);
}

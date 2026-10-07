#ifndef ACTION_HH
#define ACTION_HH

#include "G4VUserActionInitialization.hh"
#include "generator.hh"
#include "run.hh"
#include "event.hh"

class ActionInitialization : public G4VUserActionInitialization
{
	public:
		ActionInitialization(int thr_num);
		~ActionInitialization();
		virtual void Build() const;
	private:

		int fThrNum;
};


#endif

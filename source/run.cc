#include "run.hh"
#include <filesystem>
#include <iomanip>


RunAction::RunAction(int thr_num) : thr_num(thr_num)
{
	for(auto& row : histogram_r)
		row.fill(0);

	for(auto& row : histogram_l)
		row.fill(0);
}

RunAction::~RunAction()
{}

void RunAction::BeginOfRunAction(const G4Run* run)
{
	for(auto& row : histogram_r)
		row.fill(0);
 
	for(auto& row : histogram_l)
		row.fill(0);
}
void RunAction::EndOfRunAction(const G4Run*)
{	
	G4int hitNum = 0;

	G4cout << "=== СУММА ГИСТОГРАММ ===" << G4endl;

	for(int i = 0; i < ReadOut::YSIZE; i++)
	{
		for(int j = 0; j < ReadOut::XSIZE; j++)
		{
			G4cout << std::setw(5) << histogram_r[i][j] + histogram_l[i][j] << " ";
			hitNum += histogram_r[i][j] + histogram_l[i][j];
		}
		G4cout << G4endl;
	}
	G4cout << "КОЛИЧЕСТВО ХИТОВ " << hitNum << G4endl;
	G4cout << "ПОЛНЫЙ ЗАРЯД " << totalCharge << G4endl;
	
	G4cout << "=== РАЗНОСТЬ ГИСТОГРАММ ===" << G4endl;

	for(int i = 0; i < ReadOut::YSIZE; i++)
	{
		for(int j = 0; j < ReadOut::XSIZE; j++)
		{
			G4cout << std::setw(5) << histogram_r[i][j] - histogram_l[i][j] << " ";

		}
		G4cout << G4endl;
	}


}

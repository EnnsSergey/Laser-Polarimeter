#include "run.hh"
#include <filesystem>
#include <iomanip>


RunAction::RunAction(int thr_num) : thr_num(thr_num)
{
/*	for(auto& row : histogram_r)
		row.fill(0);

	for(auto& row : histogram_l)
		row.fill(0);
*/
	auto analysisManager = G4AnalysisManager::Instance();
	/*analysisManager -> CreateH2("hist_l", "left_histogram",
                             ReadOut::XSIZE, 0, ReadOut::XSIZE,
 	                     ReadOut::YSIZE, 0, ReadOut::YSIZE);

	analysisManager -> CreateH2("hist_r", "right_histogram",
                             ReadOut::XSIZE, 0, ReadOut::XSIZE,
 	                     ReadOut::YSIZE, 0, ReadOut::YSIZE);
*/


	analysisManager -> CreateH2("hist", "sum_histogram",
                             ReadOut::XSIZE, 0, ReadOut::XSIZE,
 	                     ReadOut::YSIZE, 0, ReadOut::YSIZE);
	
	analysisManager -> CreateNtuple("lsrp", "Events");
	analysisManager -> CreateNtupleDColumn("photon_energy");
	analysisManager -> CreateNtupleDColumn("eta_x");
	analysisManager -> CreateNtupleDColumn("eta_y");

	analysisManager -> CreateNtupleDColumn("ph_pos_x");
	analysisManager -> CreateNtupleDColumn("ph_pos_y");

	analysisManager -> CreateNtupleDColumn("hit_pos_x", hit_pos_x);
	analysisManager -> CreateNtupleDColumn("hit_pos_y", hit_pos_y);

	analysisManager -> CreateNtupleDColumn("hit_charge", hit_charge);

	analysisManager -> FinishNtuple(0);
}

RunAction::~RunAction()
{}

void RunAction::BeginOfRunAction(const G4Run* run)
{	
	auto analysisManager = G4AnalysisManager::Instance();
/*	
	for(auto& row : histogram_r)
		row.fill(0);
 
	for(auto& row : histogram_l)
		row.fill(0);
*/
	G4String file = "histogram.root";
	analysisManager -> OpenFile(file);
}
void RunAction::EndOfRunAction(const G4Run*)
{	
	/*G4int hitNum = 0;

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
	*/
	auto analysisManager = G4AnalysisManager::Instance();

	analysisManager -> Write();
	analysisManager -> CloseFile();


}

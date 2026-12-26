#include "event.hh"
#include <fstream>
#include <iostream>


EventAction::EventAction(RunAction* runAction)
	: fRunAction(runAction)
{}

EventAction::~EventAction()
{}

void EventAction::BeginOfEventAction(const G4Event*)
{
	// Очищаем ReadOut в начале каждого события
	readOut.Clear();
	fRunAction -> ClearHits();


}

void EventAction::EndOfEventAction(const G4Event* evt)
{
	auto analysisManager = G4AnalysisManager::Instance();

	G4int nEvent = evt -> GetEventID();

	std::string path = "histograms/hist_" + std::to_string(nEvent) + ".txt";
	std::ofstream out(path);

	// Заполняем гистограмму в RunAction
	long hit_count = 0;
	for(int i = 0; i < ReadOut::YSIZE; i++) {
		for(int j = 0; j < ReadOut::XSIZE; j++) {
			//if( readOut.charge[i][j] > 0 ) {
			//std::cout <<  readOut.charge[i][j] << std::endl;
			//}
			
			if(readOut.charge[i][j] > 10000){
				out << readOut.charge[i][j] << " ";}
			else{
				out << 0 << " ";
			}
			if(abs(readOut.charge[i][j]) > 0) { 
			//std::cout <<  readOut.charge[i][j] << std::endl;
			hit_count++;

				//analysisManager -> FillH2(0, j, i);
				
				fRunAction -> totalCharge += readOut.charge[i][j];
				

				if (nEvent % 2 == 0)
				{ 
					analysisManager -> FillH2(0, j, i); // 0 левая
					//fRunAction->histogram_l[i][j] += 1; 
				}
				else 
				{ 
					//fRunAction->histogram_r[i][j] += 1; 
					analysisManager -> FillH2(0, j, i); // 1 правая
				} 

				//fRunAction -> hit_pos_x.push_back(j);
				//fRunAction -> hit_pos_y.push_back(i);
				//fRunAction -> hit_charge.push_back(readOut.charge[i][j]);
			}
		}
		out << '\n';
	}

	out.close();
	//if(hit_count >0) {
	//std::cout << "number of hits in event: " << hit_count << std::endl;
	//}


	analysisManager -> FillNtupleDColumn(0, photon_energy);
	
	analysisManager -> FillNtupleDColumn(1, eta_x);
	analysisManager -> FillNtupleDColumn(2, eta_y);

	analysisManager -> FillNtupleDColumn(3, ph_pos_x);
	analysisManager -> FillNtupleDColumn(4, ph_pos_y);
	
	analysisManager -> AddNtupleRow(0);
//	G4cout << "====================" << G4endl;
}

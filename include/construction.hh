#ifndef  CONSTRUCTION_HH
#define CONSTRUCTION_HH

#include "G4SystemOfUnits.hh"
#include "G4VUserDetectorConstruction.hh"
#include "G4VPhysicalVolume.hh"
#include "G4Box.hh"
#include "G4PVPlacement.hh"
#include "G4NistManager.hh"
#include "G4LogicalVolume.hh"
#include "G4VisAttributes.hh"
#include "detector.hh"
#include "G4Tubs.hh"
#include "G4AssemblyVolume.hh"
#include "G4GenericMessenger.hh"

class DetectorConstruction : public G4VUserDetectorConstruction
{
	public:
		DetectorConstruction();
		~DetectorConstruction();

		G4double distance;
		virtual G4VPhysicalVolume* Construct();
	private:

		G4NistManager* nist;
	
		G4Element *elC, *elO;

		G4Material *Fe, *Ni, *Co;

		G4Element *elSi;

		G4Material *convMat, *worldMat, *flMat, *CO2, *Ar, *detMat, *vacuum;
		
		G4Material* kovar;
		
		G4Material* SiC;

		G4Material* mirrMat[4];

		G4Box *solidConv, *solidWorld, *solidDet, *solidVacuum;
		G4Tubs* solidFlange;
	
		G4Tubs* solidMirr[4];

		G4LogicalVolume *logicDet, *logicConv, *logicWorld, *logicFlange, *logicVacuum;
		G4LogicalVolume *logicMirr[4];
		
		G4VPhysicalVolume *physConv, *physWorld, *physDet, *physFlange, *physVacuum;
		G4AssemblyVolume *mirror;
	       	G4RotationMatrix* rotation;
		
		G4double flange_diam, flange_thick, fl_dist;
		G4double d_fl_dist;
		G4double mirrorDiam, mirror_angle;
	
		G4double mirrorThick[4];
	
		G4double conv_dist, conv_sizeX, conv_sizeY, conv_sizeZ;
		G4double det_sizeX, det_sizeY, det_sizeZ;
		G4double conv_det_dist;
		G4double d_fl_mirr;
		
		virtual void ConstructSDandField();

		G4GenericMessenger* genMess;

		// цвета
		
		G4VisAttributes *worldCol, *detCol, *flCol, *vacCol;
		G4VisAttributes *mirrCol[4];
		G4Colour colors[4];

};


#endif  

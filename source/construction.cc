#include "construction.hh"
#include <cmath>


DetectorConstruction::DetectorConstruction()
{

	//фланец
	flange_diam = 40*mm;
	flange_thick = 1.5*mm;

	//зеркало
	mirrorDiam = 100*mm;

	mirrorThick[0] = 4*mm;
	mirrorThick[1] = 1*mm;
	mirrorThick[2] = 17*mm;
	mirrorThick[3] = 1*mm;


	fl_dist=8.835*m; // расстояние до фланца
	d_fl_mirr = 230*mm;  //расстояние между зеркалом и фланцем - 23 см


	//поворот зеркала
	mirror_angle = 45.0*deg;


	//конвертер
	conv_dist = 29.9*m;
	conv_sizeX = 161.4*mm;
	conv_sizeY = 50.35*mm;
	conv_sizeZ = 12*mm;
	

	//детектор
	det_sizeX = 161.4*mm;
	det_sizeY = 50.35*mm;
	det_sizeZ = 3 * mm;

	//расстояние между детектором и конвертером
	conv_det_dist = 0*mm;
	
	genMess = new G4GenericMessenger(this, "/geom/", "lsrp geometry");
	genMess -> DeclareProperty("flange_diam", flange_diam, "flange diameter");
	genMess -> DeclareProperty("flange_thick", flange_thick, "flange thickness");
	genMess -> DeclareProperty("flange_dist", fl_dist, "distance to flange");

	genMess -> DeclareProperty("mirror_diam", mirrorDiam, "mirror diameter");
	genMess -> DeclareProperty("mirror_thick_Cu", mirrorThick[0], "copper mirror thickness");
	genMess -> DeclareProperty("mirror_thick_Fe1", mirrorThick[1], "thickness of iron");
	genMess -> DeclareProperty("mirror_thick_water", mirrorThick[2], "thickness of water");
	genMess -> DeclareProperty("mirror_thick_Fe2", mirrorThick[3], "thickness of iron");
	genMess -> DeclareProperty("mirror_angle", mirror_angle, "mirror angle");

	genMess -> DeclareProperty("flange_mirror_dist", d_fl_mirr, "distance between flange and mirror");

	genMess -> DeclareProperty("conv_dist", conv_dist, "distance to converter");
	genMess -> DeclareProperty("conv_sizeX", conv_sizeX, "converter X size");
	genMess -> DeclareProperty("conv_sizeY", conv_sizeY, "converter Y size");
	genMess -> DeclareProperty("conv_sizeZ", conv_sizeZ, "converter Z size");

	genMess -> DeclareProperty("det_sizeX", det_sizeX, "detector X size");
	genMess -> DeclareProperty("det_sizeY", det_sizeY, "detector Y size");
	genMess -> DeclareProperty("drift", det_sizeZ, "detector Z size");
	genMess -> DeclareProperty("conv_det_dist", conv_det_dist, "distance between converter and detector");

	genMess -> DeclareProperty("det_mirror_dist", d_fl_mirr, "distance between detector and mirror");

	}




DetectorConstruction::~DetectorConstruction()
{}

G4VPhysicalVolume* DetectorConstruction::Construct()
{
		
		G4double mr_dist = fl_dist - d_fl_mirr; // расстояние до зеркала



		G4double det_dist = conv_dist+conv_sizeZ; 


		G4double Zsize = det_sizeZ + conv_sizeZ + conv_det_dist; 
		rotation = new G4RotationMatrix();
		rotation->rotateY(mirror_angle);

		G4double worldSizeXY = 2 * mirrorDiam;
		G4double worldSizeZ = 2 * det_dist;
		//std::cout << "CONV " << conv_sizeZ << std::endl;
		//вакуум

	G4double vacuumSizeXY = worldSizeXY;
	G4double vacuumSizeZ = fl_dist;

	// материалы:
	nist = G4NistManager::Instance();

	vacuum = nist->FindOrBuildMaterial("G4_Galactic");
	
	convMat = nist->FindOrBuildMaterial("G4_Pb");

	
	worldMat = nist -> FindOrBuildMaterial("G4_AIR");

	worldMat = vacuum;//TEST_CODE_MUST_BE_REMOVED

	flMat = nist -> FindOrBuildMaterial("G4_Fe");

	flMat = vacuum; //TEST_CODE_MUST_BE_REMOVED



	// материал детектора 75% Ar и 25% CO2
	
	elC = nist->FindOrBuildElement("C");
	elO = nist->FindOrBuildElement("O");
	CO2 = new G4Material("CO2", 1.977 * kg/m3, 2);
	CO2 -> AddElement(elC, 1);
	CO2 -> AddElement(elO, 2);
	
	Ar = nist->FindOrBuildMaterial("G4_Ar");

	detMat = new G4Material("detMat", 1.83 * kg/m3, 2);
	detMat -> AddMaterial(Ar, 0.75);
	detMat -> AddMaterial(CO2, 0.25);
	



	//МАТЕРИАЛЫ ДЛЯ ЗЕРКАЛА ИЗ КАРБИДА КРЕМНИЯ
	
	elSi = nist->FindOrBuildElement("Si");

	kovar = new G4Material("kovar", 8 * g/cm3, 3);
	Fe = nist -> FindOrBuildMaterial("G4_Fe");
	Co = nist -> FindOrBuildMaterial("G4_Co");
	Ni = nist -> FindOrBuildMaterial("G4_Ni");

	kovar -> AddMaterial(Fe, 0.54);
      	kovar -> AddMaterial(Co, 0.17);
	kovar -> AddMaterial(Ni, 0.29);	

	SiC = new G4Material("SiC", 3.21 * g/cm3, 2);

	SiC -> AddElement(elC, 1);
	SiC -> AddElement(elSi, 1);

	
	//////////////////////////////
	
	mirrMat[0] = nist->FindOrBuildMaterial("G4_Cu");
	mirrMat[1] = nist->FindOrBuildMaterial("G4_Fe");
	mirrMat[2] = nist->FindOrBuildMaterial("G4_WATER");
	mirrMat[3] = nist->FindOrBuildMaterial("G4_Fe");



	for(int i=0;i<4;++i) mirrMat[i] = vacuum; //TEST_CODE_MUST_BE_REMOVED

	//солиды:
	solidConv = new G4Box("solidConv", 0.5*conv_sizeX, 0.5*conv_sizeY, 0.5*conv_sizeZ);

	solidWorld = new G4Box("solidWorld", 0.5*worldSizeXY, 0.5*worldSizeXY, worldSizeZ);

	solidDet = new G4Box("solidDet", 0.5*det_sizeX, 0.5*det_sizeY, 0.5*det_sizeZ);

	solidFlange = new G4Tubs("solidFlange", 0.0, 0.5*flange_diam, 0.5*flange_thick, 0.0*deg, 360.0*deg);

	solidVacuum = new G4Box("solidVacuum",0.5*vacuumSizeXY, 0.5*vacuumSizeXY, 0.5*vacuumSizeZ);



	//логические:
	logicConv = new G4LogicalVolume(solidConv, convMat, "logicConv");

	logicWorld = new G4LogicalVolume(solidWorld, worldMat, "logicWorld");

	logicDet = new G4LogicalVolume(solidDet, detMat, "logicDet");

	logicFlange = new G4LogicalVolume(solidFlange, flMat, "logicFlange");

	logicVacuum = new G4LogicalVolume(solidVacuum, vacuum, "logicVacuum");

/*
	//цвета:

	G4VisAttributes* worldColour = new G4VisAttributes();
	worldColour -> SetVisibility(false);
	logicWorld -> SetVisAttributes(worldColour);
	
	G4VisAttributes* detColour = new G4VisAttributes(G4Colour(0.5, 0.2, 1.0));
	detColour -> SetVisibility(true);
	logicDet -> SetVisAttributes(detColour);

	G4VisAttributes* flangeColour = new G4VisAttributes(G4Colour(1., 1., 1.));
	flangeColour -> SetVisibility(true);
	logicFlange -> SetVisAttributes(flangeColour);

	G4VisAttributes* vacuumColour = new G4VisAttributes(G4Colour(0.5, 0.2, 1.0));
	vacuumColour -> SetVisibility(false);
	logicVacuum -> SetVisAttributes(vacuumColour);
*/
	//физические:

	physWorld = new G4PVPlacement(0, G4ThreeVector(0,0,0), logicWorld, "physWorld", 0, false, 0, true);

	physConv = new G4PVPlacement(0, G4ThreeVector(0,0,conv_dist+0.5*conv_sizeZ), logicConv, "physConv", logicWorld, false, 0, true);

	physDet = new G4PVPlacement(0, G4ThreeVector(0, 0, det_dist+0.5*det_sizeZ), logicDet, "physDet", logicWorld, false, 0, true);

	physFlange = new G4PVPlacement(0, G4ThreeVector(0,0,fl_dist+0.5*flange_thick), logicFlange, "physFlange", logicWorld, false, 0, true);

	physVacuum = new G4PVPlacement(0, G4ThreeVector(0,0,0.5*vacuumSizeZ), logicVacuum, "physVacuum", logicWorld, false, 0, true);




	//ЗЕРКАЛО

	G4double mirrorLayerZ = mr_dist;
/*
	std::vector<G4Colour> mirrCol = 
	{
		G4Colour(1., 0., 0),
		G4Colour(1, 1., 1),
		G4Colour(0, 0., 1),
		G4Colour(1, 1., 1),
	}; */
	mirror = new G4AssemblyVolume();	
	
	G4double totalThick = 0;
	for (auto t : mirrorThick) totalThick += t; //расчёт толщины зеркала
	G4double zPos = -totalThick/2; //локальная координа z начинается с -половины всей толщины, чтобы центр был в нуле

	G4double vacuumCenter = 0.5 * vacuumSizeZ;
	G4double mirrorRelZ = mr_dist - vacuumCenter; // координата зеркала относительно вакуума
	
	for (int i = 0; i<4; i++)
	{	
		solidMirr[i] = new G4Tubs("solidMirr" + std::to_string(i), 0.0, 0.5 * mirrorDiam, 0.5 * mirrorThick[i], 0.0*deg, 360*deg);
		logicMirr[i] = new G4LogicalVolume(solidMirr[i], mirrMat[i], "logicMirr" + std::to_string(i));

//		G4VisAttributes* mirrColour = new G4VisAttributes(mirrCol[i]);
//		mirrColour -> SetVisibility(true);
//		logicMirror -> SetVisAttributes(mirrColour);

		G4ThreeVector pos(0,0,zPos + 0.5*mirrorThick[i]);	
		mirror -> AddPlacedVolume(logicMirr[i], pos, nullptr);
		zPos += mirrorThick[i];	
	}




	G4ThreeVector mirrorPos = G4ThreeVector(0,0,mirrorRelZ);
	mirror -> MakeImprint(logicVacuum, mirrorPos,  rotation); // размещение и поворот
	return physWorld;
}



void DetectorConstruction::ConstructSDandField()
{
	SensitiveDetector* sensDet = new SensitiveDetector("SensitiveDetector");
	logicDet->SetSensitiveDetector(sensDet);
}

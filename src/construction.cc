#include "construction.hh"
#include "event.hh"
#include "detector.hh"
#include "G4SDManager.hh"
#include "G4RunManager.hh"   



MyDetectorConstruction::MyDetectorConstruction() {}
MyDetectorConstruction::~MyDetectorConstruction() {}

G4VPhysicalVolume* MyDetectorConstruction::Construct()
{
    G4NistManager* nist = G4NistManager::Instance();
    
    G4Material *SiO2 = new G4Material("SiO2", 2.0211*g/cm3, 2);
    SiO2->AddElement(nist->FindOrBuildElement("Si"), 1);
    SiO2->AddElement(nist->FindOrBuildElement("O"), 2);
    
    G4Material *H2O = new G4Material("H2O", 1.000*g/cm3, 2);
    H2O->AddElement(nist->FindOrBuildElement("H"), 2);
    H2O->AddElement(nist->FindOrBuildElement("O"), 1);
    
    G4Element *C = nist->FindOrBuildElement("C");
    
    G4Material *Aerogel = new G4Material("Aerogel", 0.200*g/cm3, 3);
    Aerogel->AddMaterial(SiO2, 62.5*perCent);
    Aerogel->AddMaterial(H2O, 37.4*perCent);
    Aerogel->AddElement(C, 0.1*perCent);
    
    G4Material* detectorMat = nist->FindOrBuildMaterial("G4_Si");
    G4Material *vaccum = nist->FindOrBuildMaterial("G4_Galactic");
    
    const G4int nEntries = 6;
    G4double energy[nEntries] = {2.03*eV, 2.38*eV, 2.81*eV, 3.10*eV, 3.54*eV, 4.13*eV};
    G4double rindexAerogel[nEntries] = {1.0220, 1.0301, 1.0394, 1.0475, 1.0603, 1.0800};

    
    G4double abslength[nEntries];
    G4double rayleigh[nEntries];
    G4double E_ref = 3.1*eV;
    G4double L_ref = 20.0*mm; 

    for (int i = 0; i < nEntries; i++) {
        abslength[i] = (20 + i)*cm;
        rayleigh[i] = L_ref * std::pow((E_ref / energy[i]), 4);
    }
    
    G4MaterialPropertiesTable *mptAerogel = new G4MaterialPropertiesTable();
    mptAerogel->AddProperty("RINDEX", energy, rindexAerogel, nEntries);
    //mptAerogel->AddProperty("RAYLEIGH", energy, rayleigh, nEntries);
    //mptAerogel->AddProperty("ABSLENGTH", energy, abslength, nEntries);
    Aerogel->SetMaterialPropertiesTable(mptAerogel);
    
    G4double energyVaccum[2] = {2.03*eV, 4.13*eV};
    G4double rindexVaccum[2] = {1.0, 1.0};
    
    Aerogel->SetMaterialPropertiesTable(mptAerogel);
  
    //G4Material *worldMat = nist->FindOrBuildMaterial("G4_AIR");
    //G4MaterialPropertiesTable *mptWorld = new G4MaterialPropertiesTable();
    //mptWorld->AddProperty("RINDEX", energy, rindexWorld, 2);
    //worldMat->SetMaterialPropertiesTable(mptWorld); 
    
    G4MaterialPropertiesTable* mptSi = new G4MaterialPropertiesTable();
    //G4double siAbs[2] = {0.0001*mm, 0.0001*mm};
    //mptSi->AddProperty("ABSLENGTH", energyVaccum, siAbs, 2);
    
    G4double rindexSi[2] = {3.4, 3.4};
    mptSi->AddProperty("RINDEX", energyVaccum, rindexSi, 2);
    
    detectorMat->SetMaterialPropertiesTable(mptSi);
    
   
    G4MaterialPropertiesTable *mptVaccum = new G4MaterialPropertiesTable();
    mptVaccum->AddProperty("RINDEX", energyVaccum, rindexVaccum, 2);
    vaccum->SetMaterialPropertiesTable(mptVaccum);

    G4Box* solidWorld = new G4Box("solidWorld", 50*mm, 50*mm, 200*mm);
    G4LogicalVolume *logicWorld = new G4LogicalVolume(solidWorld, vaccum, "logicWorld");

    G4VPhysicalVolume *physWorld = new G4PVPlacement(
        0,                      // rotation
        G4ThreeVector(0., 0., 0.),        // position
        logicWorld,             // logical volume
        "physWorld",            // name
        nullptr,                // mother
        false,                  // boolean operation
        0,                      // copy number
        true                    // check overlaps
    );
   
   G4Box *solidRadiator = new G4Box("solidRadiator", 25.0*mm, 25.0*mm, 2.5*mm);
   G4LogicalVolume *logicRadiator = new G4LogicalVolume(solidRadiator, Aerogel, "logicRadiator");
   
   G4VPhysicalVolume *physradiator = new G4PVPlacement(
        0,                      // rotation
        G4ThreeVector(0., 0., 0.),        // position
        logicRadiator,            // logical volume
        "physRadiator",            // name
        logicWorld,                // mother
        false,                  // boolean operation
        0,                      // copy number
        true                    // check overlaps
    );
   
   // Define one single large detector plate instead of 10,000 pixels
   	
	G4Box *solidDetector = new G4Box("solidDetector", 35*mm, 35*mm, 1*mm);
	logicDetector = new G4LogicalVolume(solidDetector, detectorMat, "logicDetector");

	// Place the detector once at the back of the world
	G4VPhysicalVolume *physDetector = new G4PVPlacement(
	    0,                                // no rotation
	    G4ThreeVector(0., 0., 50*mm),    // centered at the back
	    logicDetector,                    // logical volume
	    "physDetector",                   // name
	    logicWorld,                       // mother volume
	    false,                            // no boolean operation
	    0,                                // copy number
	    true                              // check overlaps
	);

   
  return physWorld;
}

void MyDetectorConstruction::ConstructSDandField()
{
    auto eventAction =
        const_cast<MyEventAction*>(
            static_cast<const MyEventAction*>(
                G4RunManager::GetRunManager()->GetUserEventAction()));

    auto sensDet =
        new MySensitiveDetector("SensitiveDetector", eventAction);

    G4SDManager::GetSDMpointer()->AddNewDetector(sensDet);
    logicDetector->SetSensitiveDetector(sensDet);
}



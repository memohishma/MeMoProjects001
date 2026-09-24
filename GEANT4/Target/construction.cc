//lITHIUM TARGET ONLY
#include "construction.hh"
#include "G4VisAttributes.hh"
#include "G4Colour.hh"

MyDetectorConstruction::MyDetectorConstruction()
: logicTarget(nullptr), logicDetector(nullptr)
{}

MyDetectorConstruction::~MyDetectorConstruction()
{}

G4VPhysicalVolume *MyDetectorConstruction::Construct()
{
    G4NistManager *nist = G4NistManager::Instance();

    G4Material *vacuum = nist->BuildMaterialWithNewDensity("vacuum", "G4_AIR", (0.011 / (287 * 300)));  
    G4Material *Li = nist->FindOrBuildMaterial("G4_Li");
    
    // تعريف مادة غاز BF3 للكاشف
    G4Element* elB = nist->FindOrBuildElement("B");
    G4Element* elF = nist->FindOrBuildElement("F");
    G4Material* BF3Gas = new G4Material("BF3Gas", 0.00276*g/cm3, 2);
    BF3Gas->AddElement(elB, 1); 
    BF3Gas->AddElement(elF, 3);  

    G4double LWorld = 20*cm;
    G4double targetX = 6.*cm;     // نصف الطول
    G4double targetY = 6.*cm;     // نصف العرض
    G4double targetZ = (80 / 2.0) *um;    // نصف السُمك

    G4ThreeVector xyzTarget(0., 0., targetZ);
    G4ThreeVector xyzDetector(0., 0., 6.1*cm);

    // World Volume
    G4Box *solidWorld = new G4Box("solidWorld", LWorld, LWorld, LWorld);
    G4LogicalVolume *logicWorld = new G4LogicalVolume(solidWorld, vacuum, "logicWorld");
    G4VPhysicalVolume *physWorld = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.), logicWorld, "physWorld", 0, false, 0, true);

    // Target Volume & Visualization (Yellow-Orange)
    G4Box *solidTarget = new G4Box("solidTarget", targetX, targetY, targetZ);
    logicTarget = new G4LogicalVolume(solidTarget, Li, "logicTarget");
    
    G4VisAttributes *targetVis = new G4VisAttributes(G4Colour(1.0, 0.6, 0.0)); // Yellow-Orange
    targetVis->SetForceSolid(true);
    logicTarget->SetVisAttributes(targetVis);

    new G4PVPlacement(0, xyzTarget, logicTarget, "physTarget", logicWorld, false, 0, true);

    // Detector Volume & Visualization (Green) - باستخدام غاز BF3 بدلاً من الألمنيوم
    G4Tubs *solidBF3Detector = new G4Tubs("solidBF3Detector", 0.*mm, 6*cm, 6.*cm, 0.*deg, 360.*deg);
    logicDetector = new G4LogicalVolume(solidBF3Detector, BF3Gas, "LogicDetector");
    
    G4VisAttributes *detectorVis = new G4VisAttributes(G4Colour::Green());
    detectorVis->SetForceSolid(true);
    logicDetector->SetVisAttributes(detectorVis);

    new G4PVPlacement(0, xyzDetector, logicDetector, "physDetector", logicWorld, false, 0, true);

    return physWorld;
}

void MyDetectorConstruction::ConstructSDandField()
{
    MySensitiveDetector *targetDet = new MySensitiveDetector("TargetDetector");
    if(logicTarget) logicTarget->SetSensitiveDetector(targetDet);
    
    MySensitiveDetector *neutronDet = new MySensitiveDetector("NeutronDetector");
    if(logicDetector) logicDetector->SetSensitiveDetector(neutronDet);
}


#include "messenger.hh"
#include "construction.hh"

MyDetectorMessenger::MyDetectorMessenger(MyDetectorConstruction* myDet)
: G4UImessenger(), fDetectorConstruction(myDet)
{
    fCollimatorThicknessCmd = new G4UIcmdWithADoubleAndUnit("/detector/setCollimatorThickness", this);
    fCollimatorThicknessCmd->SetGuidance("Set the thickness of the collimator.");
    fCollimatorThicknessCmd->SetParameterName("thickness", false);
    fCollimatorThicknessCmd->SetUnitCategory("Length");
}

MyDetectorMessenger::~MyDetectorMessenger()
{
    delete fCollimatorThicknessCmd;
}

void MyDetectorMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{
    if (command == fCollimatorThicknessCmd) {
        fDetectorConstruction->SetCollimatorThickness(fCollimatorThicknessCmd->GetNewDoubleValue(newValue));
    }
}

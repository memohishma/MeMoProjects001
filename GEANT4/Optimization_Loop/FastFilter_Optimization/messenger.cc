#include "messenger.hh"
#include "construction.hh"

MyDetectorMessenger::MyDetectorMessenger(MyDetectorConstruction* myDet)
: G4UImessenger(), fDetectorConstruction(myDet)
{
    fFastFilterThicknessCmd = new G4UIcmdWithADoubleAndUnit("/detector/setFastFilterThickness", this);
    fFastFilterThicknessCmd->SetGuidance("Set the thickness of the fast filter.");
    fFastFilterThicknessCmd->SetParameterName("thickness", false);
    fFastFilterThicknessCmd->SetUnitCategory("Length");
}

MyDetectorMessenger::~MyDetectorMessenger()
{
    delete fFastFilterThicknessCmd;
}

void MyDetectorMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{
    if (command == fFastFilterThicknessCmd) {
        fDetectorConstruction->SetFastFilterThickness(fFastFilterThicknessCmd->GetNewDoubleValue(newValue));
    }
}

#include "messenger.hh"
#include "construction.hh"

MyDetectorMessenger::MyDetectorMessenger(MyDetectorConstruction* myDet)
: G4UImessenger(), fDetectorConstruction(myDet)
{
    fGammaFilterThicknessCmd = new G4UIcmdWithADoubleAndUnit("/detector/setGammaFilterThickness", this);
    fGammaFilterThicknessCmd->SetGuidance("Set the thickness of the gamma filter.");
    fGammaFilterThicknessCmd->SetParameterName("thickness", false);
    fGammaFilterThicknessCmd->SetUnitCategory("Length");
}

MyDetectorMessenger::~MyDetectorMessenger()
{
    delete fGammaFilterThicknessCmd;
}

void MyDetectorMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{
    if (command == fGammaFilterThicknessCmd) {
        fDetectorConstruction->SetGammaFilterThickness(fGammaFilterThicknessCmd->GetNewDoubleValue(newValue));
    }
}

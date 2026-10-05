#ifndef RUNACTION_HH
#define RUNACTION_HH

#include <iostream>
#include <fstream>

#include "G4UserRunAction.hh"
#include "G4AnalysisManager.hh"
#include "G4RootAnalysisManager.hh"
#include "G4RunManager.hh"
#include "G4Threading.hh"
#include "G4Accumulable.hh"

class MyDetectorConstruction;

class MyRunAction : public G4UserRunAction
{
    public:
        MyRunAction();
        ~MyRunAction();

        virtual void BeginOfRunAction(const G4Run*);
        virtual void EndOfRunAction(const G4Run*);
        
         G4int fConfigId;
        
         //void SetDetectorConstruction(MyDetectorConstruction* det) { fDetector = det; }
        
    G4Accumulable<G4int> nTarget = 0;
    G4Accumulable<G4int> nModerator = 0;
    G4Accumulable<G4int> nGammaFilter = 0;
    G4Accumulable<G4int> nFastFilter = 0;
    G4Accumulable<G4int> nCollimator = 0;
    G4Accumulable<G4int> nReflector = 0;
    G4Accumulable<G4int> nDetector = 0;
     
    // Dose Accumulables
    G4Accumulable<G4double> dFastAccumulated = 0;
    G4Accumulable<G4double> dGammaAccumulated = 0;
    G4Accumulable<G4double> dFastFluxAccumulated = 0;
    G4Accumulable<G4double> dFastCurrentAccumulated = 0;
    G4Accumulable<G4double> dGammaFluxAccumulated = 0;
    G4Accumulable<G4double> dGammaCurrentAccumulated = 0;
    
    G4Accumulable<G4int> nNeutronsFromTarget = 0;

    // Flux Accumulables
    G4Accumulable<G4double> nThermalFluxCount = 0; 
    G4Accumulable<G4double> nEpithermal = 0;
    G4Accumulable<G4double> nEpithermalFlux = 0;
    G4Accumulable<G4double> nCurrentEpithermal = 0; 
    G4Accumulable<G4double> nFast = 0;
    G4Accumulable<G4double> nFastFlux = 0;
    G4Accumulable<G4double> nGamma = 0;   
    G4Accumulable<G4double> nGammaFlux = 0;

    // Current Accumulables
    G4Accumulable<G4double> nThermalCurrentCount = 0;
    G4Accumulable<G4double> nEpithermalCurrent = 0;
    G4Accumulable<G4double> nFastCurrent = 0;
    G4Accumulable<G4double> nGammaCurrent = 0;
    
    private:
    MyDetectorConstruction* fDetector;          
};

#endif

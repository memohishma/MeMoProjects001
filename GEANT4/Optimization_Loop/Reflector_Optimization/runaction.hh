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
        
        void SetDetectorConstruction(MyDetectorConstruction* det) { fDetector = det; }

    // Counter Accumulables
    G4Accumulable<G4double> nTarget = 0;
    G4Accumulable<G4double> nModerator = 0;
    G4Accumulable<G4double> nGammaFilter = 0; 
    G4Accumulable<G4double> nFastFilter = 0;
    G4Accumulable<G4double> nCollimator = 0;
    G4Accumulable<G4double> nReflector = 0;
    G4Accumulable<G4double> nDetector = 0;
     
    // Dose Accumulables
    G4Accumulable<G4double> dFastAccumulated = 0;
    G4Accumulable<G4double> dGammaAccumulated = 0;
    G4Accumulable<G4double> dFastFluxAccumulated = 0;
    G4Accumulable<G4double> dFastCurrentAccumulated = 0;
    G4Accumulable<G4double> dGammaFluxAccumulated = 0;
    G4Accumulable<G4double> dGammaCurrentAccumulated = 0;
    
    G4Accumulable<G4double> nNeutronsFromTarget = 0;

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


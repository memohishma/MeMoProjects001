#include "runaction.hh"
#include "construction.hh"
#include <fstream>
#include <vector>
#include <sstream>
#include "G4AccumulableManager.hh"
#include "G4Run.hh"
#include "G4ScoringManager.hh"
#include "G4SDManager.hh"
#include "G4THitsMap.hh"
#include "G4Event.hh"
#include "G4AnalysisManager.hh"
#include "G4RunManager.hh"

MyRunAction::MyRunAction()
{
    G4AnalysisManager* man = G4AnalysisManager::Instance();
    man->SetDefaultFileType("csv");
    man->SetNtupleMerging(true);

    // Ntuple 0: Target 
    man->CreateNtuple("Target", "Target"); 
    man->CreateNtupleIColumn("fEvent"); 
    man->CreateNtupleDColumn("PreStepEnergy_keV"); 
    man->CreateNtupleDColumn("PostStepEnergy_keV"); 
    man->CreateNtupleDColumn("fX_m");
    man->CreateNtupleDColumn("fY_m");
    man->CreateNtupleDColumn("fZ_m");
    man->FinishNtuple(0); 

    // Ntuple 1: Detector (BSA_Output_Neutrons) -> ID = 1
    man->CreateNtuple("Detector", "BSA_Output_Neutrons"); 
    man->CreateNtupleIColumn("fEvent");                     
    man->CreateNtupleDColumn("Energy_eV");            
    man->CreateNtupleDColumn("CosTheta");             
    man->CreateNtupleDColumn("fX_cm");                    
    man->CreateNtupleDColumn("fY_cm");                    
    man->CreateNtupleDColumn("R_cm");                     
    man->CreateNtupleDColumn("FluxWeight");           
    man->FinishNtuple(1); 

    // Ntuple 2: GammaOutput -> ID = 2
    man->CreateNtuple("GammaOutput", "BSA_Output_Gamma");
    man->CreateNtupleIColumn("fEvent");                     
    man->CreateNtupleDColumn("Energy_MeV");           
    man->CreateNtupleDColumn("fX_cm");                    
    man->CreateNtupleDColumn("fY_cm");                    
    man->CreateNtupleDColumn("FluxWeight");           
    man->FinishNtuple(2);

    // Ntuple 3: TargetInterface -> ID = 3
    man->CreateNtuple("TargetInterface", "Target_Moderator_Interface");
    man->CreateNtupleIColumn("fEvent");
    man->CreateNtupleDColumn("Energy_eV");
    man->FinishNtuple(3);

    man->CreateNtuple("Target_Exit", "Neutrons_After_Target");
    man->CreateNtupleIColumn("fEvent");
    man->CreateNtupleDColumn("Energy_eV");
    man->CreateNtupleDColumn("Weight");
    man->FinishNtuple(4);

    man->CreateNtuple("Moderator_Exit", "Neutrons_After_Moderator");
    man->CreateNtupleIColumn("fEvent");
    man->CreateNtupleDColumn("Energy_eV");
    man->CreateNtupleDColumn("Weight");
    man->FinishNtuple(5);

    man->CreateNtuple("FastFilter_Exit", "Neutrons_After_FastFilter");
    man->CreateNtupleIColumn("fEvent");
    man->CreateNtupleDColumn("Energy_eV");
    man->CreateNtupleDColumn("Weight");
    man->FinishNtuple(6);

    man->CreateNtuple("GammaFilter_Exit", "Neutrons_After_GammaFilter");
    man->CreateNtupleIColumn("fEvent");
    man->CreateNtupleDColumn("Energy_eV");
    man->CreateNtupleDColumn("Weight");
    man->FinishNtuple(7);

    // تسجيل العدادات التراكمية (Accumulables)
    G4AccumulableManager* accumulableManager = G4AccumulableManager::Instance();
    accumulableManager->Register(nTarget);
    accumulableManager->Register(nModerator);
    accumulableManager->Register(nFastFilter);
    accumulableManager->Register(nGammaFilter);
    accumulableManager->Register(nCollimator);
    accumulableManager->Register(nReflector);
    accumulableManager->Register(nDetector);
    
    accumulableManager->Register(dFastFluxAccumulated);
    accumulableManager->Register(dFastCurrentAccumulated);
    accumulableManager->Register(dGammaFluxAccumulated);
    accumulableManager->Register(dGammaCurrentAccumulated);

    accumulableManager->Register(nThermalFluxCount);
    accumulableManager->Register(nEpithermalFlux);
    accumulableManager->Register(nFastFlux);

    accumulableManager->Register(nThermalCurrentCount);
    accumulableManager->Register(nEpithermalCurrent);
    accumulableManager->Register(nFastCurrent);

    accumulableManager->Register(nGammaFlux);
    accumulableManager->Register(nGammaCurrent);
}

MyRunAction::~MyRunAction()
{} 

void MyRunAction::BeginOfRunAction(const G4Run*)
{
    G4AccumulableManager* accumulableManager = G4AccumulableManager::Instance();
    accumulableManager->Reset();

    // Get current reflector thickness to create unique file names per loop iteration
    auto detectorConstruction = static_cast<const MyDetectorConstruction*>(
        G4RunManager::GetRunManager()->GetUserDetectorConstruction()
    );
    G4double reflectorThick_cm = detectorConstruction ? (detectorConstruction->GetReflectorThickness() / CLHEP::cm) : 0.0;

    G4AnalysisManager* man = G4AnalysisManager::Instance();
    
    std::ostringstream fileNameStream;
    fileNameStream << "output_reflector_" << (int)reflectorThick_cm << "cm";
    man->OpenFile(fileNameStream.str());
}

void MyRunAction::EndOfRunAction(const G4Run* aRun)
{
    G4AnalysisManager* man = G4AnalysisManager::Instance();
    man->Write();
    man->CloseFile();

    G4AccumulableManager::Instance()->Merge();

    if (G4Threading::IsMasterThread()) 
    {
        G4cout << "------------------- Run Complete! -------------------" << G4endl;

        G4double countTarget     = nTarget.GetValue();
        G4double countModerator  = nModerator.GetValue();
        G4double countFastFilt   = nFastFilter.GetValue();
        G4double countGammaFilt  = nGammaFilter.GetValue();
        G4double numDetectorNeutrons = nDetector.GetValue();  

        G4double masterThermalCurrent     = nThermalCurrentCount.GetValue();
        G4double masterEpithermalCurrent  = nEpithermalCurrent.GetValue();
        G4double masterFastCurrent        = nFastCurrent.GetValue();
        G4double masterGammaCurrent       = nGammaCurrent.GetValue();

        G4double masterThermalFlux        = nThermalFluxCount.GetValue();
        G4double masterEpithermalFlux     = nEpithermalFlux.GetValue();
        G4double masterFastFlux           = nFastFlux.GetValue();
        G4double masterGammaFlux          = nGammaFlux.GetValue();

        G4cout << "\n=====================================================" << G4endl;
        G4cout << "         NEUTRON COUNTS AFTER EACH COMPONENT         " << G4endl;
        G4cout << "=====================================================" << G4endl;
        G4cout << "Neutrons exiting Target (toward moderator) : " << countTarget << G4endl;
        G4cout << "Neutrons exiting Moderator   : " << countModerator << G4endl;
        G4cout << "Neutrons exiting Fast Filter : " << countFastFilt << G4endl;
        G4cout << "Neutrons exiting Gamma Filter: " << countGammaFilt << G4endl;
        G4cout << "Total Detector Crossings     : " << numDetectorNeutrons << G4endl;
        G4cout << "=====================================================\n" << G4endl;

        G4cout << "\n=====================================================" << G4endl;
        G4cout << "                DEBUG COUNTS (CURRENT)               " << G4endl;
        G4cout << "=====================================================" << G4endl;
        G4cout << "Raw Thermal Surface-Current Sum    (< 0.5 eV)   : " << masterThermalCurrent << G4endl;
        G4cout << "Raw Epithermal Surface-Current Sum(0.5eV-10keV): " << masterEpithermalCurrent << G4endl;
        G4cout << "Raw Fast Surface-Current Sum       (> 10 keV)   : " << masterFastCurrent << G4endl;
        G4cout << "Raw Gamma Surface-Current Sum      (At Boundary): " << masterGammaCurrent << G4endl;
        G4cout << "Raw Detector Crossing Count                     : " << numDetectorNeutrons << G4endl;
        G4cout << "=====================================================\n" << G4endl;

        G4double radius = 7.0 * CLHEP::cm; 
        G4double A_cm2 = (CLHEP::pi * radius * radius) / (CLHEP::cm * CLHEP::cm);
        G4double N_p = aRun->GetNumberOfEventToBeProcessed(); 

        G4double curThermal    = masterThermalCurrent / (A_cm2 * N_p); 
        G4double curEpithermal = masterEpithermalCurrent / (A_cm2 * N_p);
        G4double curFast       = masterFastCurrent / (A_cm2 * N_p);
        G4double curGamma      = masterGammaCurrent / (A_cm2 * N_p); 

        G4double fluxThermal    = masterThermalFlux / (A_cm2 * N_p); 
        G4double fluxEpithermal = masterEpithermalFlux / (A_cm2 * N_p);
        G4double fluxFast       = masterFastFlux / (A_cm2 * N_p);
        G4double fluxGamma      = masterGammaFlux / (A_cm2 * N_p); 

        G4cout << "=====================================================" << G4endl;
        G4cout << "        FINAL PARTICLE CURRENT AT BSA OUTPUT         " << G4endl;
        G4cout << "=====================================================" << G4endl;
        G4cout << std::scientific; 
        G4cout << "Thermal Current (<0.5 eV)        : " << curThermal    << " n/cm^2.primary" << G4endl;
        G4cout << "Epithermal Current (0.5eV-10keV) : " << curEpithermal << " n/cm^2.primary" << G4endl;
        G4cout << "Fast Current (>10 keV)           : " << curFast       << " n/cm^2.primary" << G4endl;
        G4cout << "-----------------------------------------------------" << G4endl;
        G4cout << "Gamma Contamination Current      : " << curGamma      << " photons/cm^2.primary" << G4endl;
        G4cout << "=====================================================" << G4endl;

        G4double beamCurrent = 20.0e-3; 
        G4double protonCharge = 1.602176634e-19; 
        G4double protonsPerSecond = beamCurrent / protonCharge; 

        G4double realCurThermal    = curThermal * protonsPerSecond;
        G4double realCurEpithermal = curEpithermal * protonsPerSecond;
        G4double realCurFast       = curFast * protonsPerSecond;
        G4double realCurGamma      = curGamma * protonsPerSecond;

        G4double realFluxThermal    = fluxThermal * protonsPerSecond;
        G4double realFluxEpithermal = fluxEpithermal * protonsPerSecond;
        G4double realFluxFast       = fluxFast * protonsPerSecond;
        G4double realFluxGamma      = fluxGamma * protonsPerSecond;

        G4cout << G4endl;
        G4cout << "=====================================================" << G4endl;
        G4cout << "     REAL ABSOLUTE CURRENT AT BEAM CURRENT           " << G4endl;
        G4cout << "=====================================================" << G4endl;
        G4cout << "Real Thermal Current            : " << realCurThermal    << " n/cm^2.s" << G4endl;
        G4cout << "Real Epithermal Current (BNCT)  : " << realCurEpithermal << " n/cm^2.s" << G4endl;
        G4cout << "Real Fast Current               : " << realCurFast       << " n/cm^2.s" << G4endl;
        G4cout << "-----------------------------------------------------" << G4endl;
        G4cout << "Real Gamma Contamination Current: " << realCurGamma      << " photons/cm^2.s" << G4endl;
        G4cout << "=====================================================" << G4endl;
        
        G4double ratioEpithermalThermal = (realCurThermal > 0.0) ? (realCurEpithermal / realCurThermal) : 0.0;
        
        G4double doseFastPerEpithermal  = (masterEpithermalCurrent > 0.0) ? (dFastCurrentAccumulated.GetValue() / masterEpithermalCurrent) : 0.0; 
        G4double doseGammaPerEpithermal = (masterEpithermalCurrent > 0.0) ? (dGammaCurrentAccumulated.GetValue() / masterEpithermalCurrent) : 0.0;

        G4double doseFastPerPhiEpithermal  = (masterEpithermalFlux > 0.0) ? (dFastFluxAccumulated.GetValue() / masterEpithermalFlux) : 0.0; 
        G4double doseGammaPerPhiEpithermal = (masterEpithermalFlux > 0.0) ? (dGammaFluxAccumulated.GetValue() / masterEpithermalFlux) : 0.0;

        G4double directionality = (masterEpithermalFlux > 0.0) ? (masterEpithermalCurrent / masterEpithermalFlux) : 0.0;

        // =====================================================
        // 1. طباعة مقاييس التيار (Current Metrics)
        // =====================================================
        G4cout << G4endl;
        G4cout << "=====================================================" << G4endl;
        G4cout << "      BEAM PERFORMANCE & DESIGN METRICS (CURRENT)    " << G4endl;
        G4cout << "=====================================================" << G4endl;
        G4cout << std::defaultfloat; 
        
        G4cout << "1. Epithermal Current Value             -> Value: " << realCurEpithermal << G4endl;
        G4cout << "3. J_epithermal / J_thermal (Target:>20)-> Value: " << ratioEpithermalThermal << G4endl;
        
        G4cout << std::scientific;
        G4cout << "4. D_fast / J_epithermal                -> Value: " << doseFastPerEpithermal  << " Gy.cm^2" << G4endl;
        G4cout << "5. D_gamma / J_epithermal               -> Value: " << doseGammaPerEpithermal << " Gy.cm^2" << G4endl;
     
        // =====================================================
        // 2. طباعة مقاييس الفيض الحقيقي (Cosine-Corrected Flux Metrics)
        // =====================================================
        G4double ratioFluxEpithermalThermal = (realFluxThermal > 0.0) ? (realFluxEpithermal / realFluxThermal) : 0.0;

        G4cout << G4endl;
        G4cout << "=====================================================" << G4endl;
        G4cout << "       BEAM PERFORMANCE & DESIGN METRICS (FLUX)      " << G4endl;
        G4cout << "=====================================================" << G4endl;
        G4cout << std::defaultfloat; 
        
        G4cout << "1. Epithermal Flux Value                -> Value: " << realFluxEpithermal << " n/cm^2.s" << G4endl;
        G4cout << "3. Phi_epithermal / Phi_thermal (:>20)  -> Value: " << ratioFluxEpithermalThermal << G4endl;
        
        G4cout << std::scientific;
        G4cout << "4. D_fast / Phi_epithermal              -> Value: " << doseFastPerPhiEpithermal  << " Gy.cm^2" << G4endl;
        G4cout << "5. D_gamma / Phi_epithermal             -> Value: " << doseGammaPerPhiEpithermal << " Gy.cm^2" << G4endl;
        
        G4cout << std::defaultfloat;
        G4cout << "6. Beam Directionality (J / Phi_epi)    -> Value: " << directionality << G4endl;
        G4cout << "=====================================================" << G4endl;

        auto detectorConstruction = static_cast<const MyDetectorConstruction*>(
            G4RunManager::GetRunManager()->GetUserDetectorConstruction()
        );
        G4double reflectorThick_cm = detectorConstruction ? (detectorConstruction->GetReflectorThickness() / CLHEP::cm) : 0.0;

        // --- 1. حفظ نتائج التيار في ملف reflector_sweep_surface_current.csv ---
        {
            std::ofstream file1("reflector_sweep_surface_current.csv", std::ios::app);
            file1.seekp(0, std::ios::end);
            if (file1.tellp() == 0) {
                file1 << "ReflectorThickness_cm,ThermalCurrent,EpithermalCurrent,FastCurrent,J_epi_per_J_fast,J_epi_per_J_thermal,D_fast_per_J_epi,D_gamma_per_J_epi\n";
            }
            file1 << reflectorThick_cm << ","
                  << realCurThermal << ","
                  << realCurEpithermal << ","
                  << realCurFast << ","
                  << (realCurFast > 0.0 ? realCurEpithermal / realCurFast : 0.0) << ","
                  << ratioEpithermalThermal << ","
                  << doseFastPerEpithermal << ","
                  << doseGammaPerEpithermal << "\n";
            file1.close();
        }

        // --- 2. حفظ نتائج الفيض في ملف reflector_sweep_surface_flux.csv ---
        {
            std::ofstream file2("reflector_sweep_surface_flux.csv", std::ios::app);
            file2.seekp(0, std::ios::end);
            if (file2.tellp() == 0) {
                file2 << "ReflectorThickness_cm,ThermalFlux,EpithermalFlux,FastFlux,Phi_epi_per_Phi_fast,Phi_epi_per_Phi_thermal,D_fast_per_Phi_epi,D_gamma_per_Phi_epi\n";
            }
            file2 << reflectorThick_cm << ","
                  << realFluxThermal << ","
                  << realFluxEpithermal << ","
                  << realFluxFast << ","
                  << (realFluxFast > 0.0 ? realFluxEpithermal / realFluxFast : 0.0) << ","
                  << (realFluxThermal > 0.0 ? realFluxEpithermal / realFluxThermal : 0.0) << ","
                  << doseFastPerPhiEpithermal << ","
                  << doseGammaPerPhiEpithermal << "\n";
            file2.close();
        }

        G4cout << "-> Results successfully appended to summary CSV files." << G4endl;
    }
}


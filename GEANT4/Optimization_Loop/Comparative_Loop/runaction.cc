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
: fConfigId(0) // تهيئة عداد التكوينات يبدأ من الصفر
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

    G4AnalysisManager* man = G4AnalysisManager::Instance();
    man->OpenFile("output.root");
}

void MyRunAction::EndOfRunAction(const G4Run* aRun)
{
    G4AnalysisManager* man = G4AnalysisManager::Instance();
    man->Write();
    man->CloseFile();

    G4AccumulableManager::Instance()->Merge();

    if (G4Threading::IsMasterThread()) 
    {
        fConfigId++; // زيادة رقم التكوين تلقائياً مع كل وتشغيل وانتهاء للـ Run

        G4cout << "------------------- Run Complete! (Config ID: " << fConfigId << ") -------------------" << G4endl;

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

        G4double beamCurrent = 30.0e-3; // تم ضبطه على 30mA حسب النسخة الثانية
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

        G4double ratioEpithermalThermal = (realCurThermal > 0.0) ? (realCurEpithermal / realCurThermal) : 0.0;
        G4double ratioFluxEpithermalThermal = (realFluxThermal > 0.0) ? (realFluxEpithermal / realFluxThermal) : 0.0;
        
        G4double doseFastPerEpithermal  = (masterEpithermalCurrent > 0.0) ? (dFastCurrentAccumulated.GetValue() / masterEpithermalCurrent) : 0.0; 
        G4double doseGammaPerEpithermal = (masterEpithermalCurrent > 0.0) ? (dGammaCurrentAccumulated.GetValue() / masterEpithermalCurrent) : 0.0;

        G4double doseFastPerPhiEpithermal  = (masterEpithermalFlux > 0.0) ? (dFastFluxAccumulated.GetValue() / masterEpithermalFlux) : 0.0; 
        G4double doseGammaPerPhiEpithermal = (masterEpithermalFlux > 0.0) ? (dGammaFluxAccumulated.GetValue() / masterEpithermalFlux) : 0.0;

        G4double directionality = (masterEpithermalFlux > 0.0) ? (masterEpithermalCurrent / masterEpithermalFlux) : 0.0;

        // طباعة الملخص للـ Run الحالي
        G4cout << "\n=====================================================" << G4endl;
        G4cout << "         COMPARATIVE RUN RESULTS (Config " << fConfigId << ")   " << G4endl;
        G4cout << "=====================================================" << G4endl;
        G4cout << "Epithermal Flux (Real)       : " << realFluxEpithermal << " n/cm^2.s" << G4endl;
        G4cout << "J_epithermal / J_thermal     : " << ratioEpithermalThermal << G4endl;
        G4cout << "Directionality (J / Phi_epi) : " << directionality << G4endl;
        G4cout << "=====================================================\n" << G4endl;

        // استخراج أبعاد المكونات الحالية للـ 108 حالات
        auto detectorConstruction = static_cast<const MyDetectorConstruction*>(
            G4RunManager::GetRunManager()->GetUserDetectorConstruction()
        );
        
        G4double modThick   = detectorConstruction ? (detectorConstruction->GetModeratorThickness() / CLHEP::cm) : 0.0;
        G4double refThick   = detectorConstruction ? (detectorConstruction->GetReflectorThickness() / CLHEP::cm) : 0.0;
        G4double fastThick  = detectorConstruction ? (detectorConstruction->GetFastFilterThickness() / CLHEP::cm) : 0.0;
        G4double gammaThick = detectorConstruction ? (detectorConstruction->GetGammaFilterThickness() / CLHEP::cm) : 0.0;
        G4double collLength = detectorConstruction ? (detectorConstruction->GetCollimatorLength() / CLHEP::cm) : 0.0;

        // --- 1. حفظ نتائج التيار في ملف bnct_108_sweep_surface_current.csv ---
        {
            std::ifstream checkFile1("bnct_108_sweep_surface_current.csv");
            bool isEmpty1 = !checkFile1.is_open() || checkFile1.peek() == std::ifstream::traits_type::eof();
            checkFile1.close();

            std::ofstream file1("bnct_108_sweep_surface_current.csv", std::ios::app);
            if (isEmpty1) {
                file1 << "ConfigID,ModThick_cm,RefThick_cm,FastFilt_cm,GammaFilt_cm,CollLength_cm,EpithermalCurrent,J_epi_per_J_thermal,D_fast_per_J_epi,D_gamma_per_J_epi\n";
            }
            file1 << fConfigId << ","
                  << modThick << ","
                  << refThick << ","
                  << fastThick << ","
                  << gammaThick << ","
                  << collLength << ","
                  << realCurEpithermal << ","
                  << ratioEpithermalThermal << ","
                  << doseFastPerEpithermal << ","
                  << doseGammaPerEpithermal << "\n";
            file1.close();
        }

        // --- 2. حفظ نتائج الفيض في ملف bnct_108_sweep_surface_flux.csv ---
        {
            std::ifstream checkFile2("bnct_108_sweep_surface_flux.csv");
            bool isEmpty2 = !checkFile2.is_open() || checkFile2.peek() == std::ifstream::traits_type::eof();
            checkFile2.close();

            std::ofstream file2("bnct_108_sweep_surface_flux.csv", std::ios::app);
            if (isEmpty2) {
                file2 << "ConfigID,ModThick_cm,RefThick_cm,FastFilt_cm,GammaFilt_cm,CollLength_cm,RealEpithermalFlux,Phi_epi_per_Phi_thermal,D_fast_per_Phi_epi,D_gamma_per_Phi_epi,Directionality\n";
            }
            file2 << fConfigId << ","
                  << modThick << ","
                  << refThick << ","
                  << fastThick << ","
                  << gammaThick << ","
                  << collLength << ","
                  << realFluxEpithermal << ","
                  << ratioFluxEpithermalThermal << ","
                  << doseFastPerPhiEpithermal << ","
                  << doseGammaPerPhiEpithermal << ","
                  << directionality << "\n";
            file2.close();
        }

        G4cout << "-> Comparative results successfully saved for Configuration ID = " << fConfigId << G4endl;
    }
}

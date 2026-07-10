//
// ********************************************************************
// * License and Disclaimer                                           *
// *                                                                  *
// * The  Geant4 software  is  copyright of the Copyright Holders  of *
// * the Geant4 Collaboration.  It is provided  under  the terms  and *
// * conditions of the Geant4 Software License,  included in the file *
// * LICENSE and available at  http://cern.ch/geant4/license .  These *
// * include a list of copyright holders.                             *
// *                                                                  *
// * Neither the authors of this software system, nor their employing *
// * institutes,nor the agencies providing financial support for this *
// * work  make  any representation or  warranty, express or implied, *
// * regarding  this  software system or assume any liability for its *
// * use.  Please see the license in the file  LICENSE  and URL above *
// * for the full disclaimer and the limitation of liability.         *
// *                                                                  *
// * This  code  implementation is the result of  the  scientific and *
// * technical work of the GEANT4 collaboration.                      *
// * By using,  copying,  modifying or  distributing the software (or *
// * any work based  on the software)  you  agree  to acknowledge its *
// * use  in  resulting  scientific  publications,  and indicate your *
// * acceptance of all terms of the Geant4 Software license.          *
// ********************************************************************
//
//
/// \file B2/B2a/src/RunAction.cc
/// \brief Implementation of the B2::RunAction class

#include "RunAction.hh"
#include "G4AnalysisManager.hh"
#include "G4RunManager.hh"
#include "G4AccumulableManager.hh"
namespace B2
{

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

RunAction::RunAction()
{
  // set printing event number per each 100 events
  G4RunManager::GetRunManager()->SetPrintProgress(1000);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void RunAction::BeginOfRunAction(const G4Run*)
{
  // inform the runManager to save random number seed
  G4RunManager::GetRunManager()->SetRandomNumberStore(false);
//root


  G4AnalysisManager* analysisManager = G4AnalysisManager::Instance();


  analysisManager->SetNtupleMerging(true);
  analysisManager->OpenFile("Edeposit.root"); 
  G4int ntupleId = analysisManager->CreateNtuple("tree", "Energy Deposition Data");
 // ===== 基本信息 =====
  analysisManager->CreateNtupleIColumn("EventID");
  analysisManager->CreateNtupleDColumn("Z");
  analysisManager->CreateNtupleDColumn("A");
  analysisManager->CreateNtupleDColumn("EnterEnergy");
  analysisManager->CreateNtupleDColumn("ExitEnergy");

  // ===== 6段 IC =====
  analysisManager->CreateNtupleDColumn("Edep0");
  analysisManager->CreateNtupleDColumn("Edep1");
  analysisManager->CreateNtupleDColumn("Edep2");
  analysisManager->CreateNtupleDColumn("Edep3");
  analysisManager->CreateNtupleDColumn("Edep4");
  analysisManager->CreateNtupleDColumn("Edep5");

  analysisManager->CreateNtupleDColumn("IonEdep0");
  analysisManager->CreateNtupleDColumn("IonEdep1");
  analysisManager->CreateNtupleDColumn("IonEdep2");
  analysisManager->CreateNtupleDColumn("IonEdep3");
  analysisManager->CreateNtupleDColumn("IonEdep4");
  analysisManager->CreateNtupleDColumn("IonEdep5");

  analysisManager->CreateNtupleDColumn("ElecEdep0");
  analysisManager->CreateNtupleDColumn("ElecEdep1");
  analysisManager->CreateNtupleDColumn("ElecEdep2");
  analysisManager->CreateNtupleDColumn("ElecEdep3");
  analysisManager->CreateNtupleDColumn("ElecEdep4");
  analysisManager->CreateNtupleDColumn("ElecEdep5");

  // analysisManager->CreateNtupleDColumn("EnterBeta0");
  // analysisManager->CreateNtupleDColumn("EnterBeta1");
  // analysisManager->CreateNtupleDColumn("EnterBeta2");
  // analysisManager->CreateNtupleDColumn("EnterBeta3");
  // analysisManager->CreateNtupleDColumn("EnterBeta4");
  // analysisManager->CreateNtupleDColumn("EnterBeta5");

  // analysisManager->CreateNtupleDColumn("EnterX0");
  // analysisManager->CreateNtupleDColumn("EnterX1");
  // analysisManager->CreateNtupleDColumn("EnterX2");
  // analysisManager->CreateNtupleDColumn("EnterX3");  
  // analysisManager->CreateNtupleDColumn("EnterX4");
  // analysisManager->CreateNtupleDColumn("EnterX5");

  // analysisManager->CreateNtupleDColumn("EnterY0");
  // analysisManager->CreateNtupleDColumn("EnterY1");
  // analysisManager->CreateNtupleDColumn("EnterY2");
  // analysisManager->CreateNtupleDColumn("EnterY3");
  // analysisManager->CreateNtupleDColumn("EnterY4");
  // analysisManager->CreateNtupleDColumn("EnterY5");
  analysisManager->CreateNtupleDColumn("InitialEnergy");
  analysisManager->CreateNtupleIColumn("InitialQ");
  analysisManager->CreateNtupleIColumn("QEnter0");
  analysisManager->CreateNtupleIColumn("QEnter1");
  analysisManager->CreateNtupleIColumn("QEnter2");
  analysisManager->CreateNtupleIColumn("QEnter3");
  analysisManager->CreateNtupleIColumn("QEnter4");
  analysisManager->CreateNtupleIColumn("QEnter5");
  analysisManager->CreateNtupleIColumn("QExit0");
  analysisManager->CreateNtupleIColumn("QExit1");
  analysisManager->CreateNtupleIColumn("QExit2");
  analysisManager->CreateNtupleIColumn("QExit3");
  analysisManager->CreateNtupleIColumn("QExit4");
  analysisManager->CreateNtupleIColumn("QExit5");
  analysisManager->CreateNtupleIColumn("QFinal");
  analysisManager->CreateNtupleIColumn("NChargeChanges");

  analysisManager->FinishNtuple(ntupleId);
  //  G4int electronNtupleId = analysisManager->CreateNtuple("electron", "Electron initial kinetic energy");
  //     analysisManager->CreateNtupleDColumn("eInit");
  // analysisManager->FinishNtuple(electronNtupleId);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void RunAction::EndOfRunAction(const G4Run*) {
    // Merge accumulables
  G4AccumulableManager* accumulableManager = G4AccumulableManager::Instance();
  accumulableManager->Merge();
// // ========== 新增代码：写入并关闭ROOT文件 ==========
  G4AnalysisManager* analysisManager = G4AnalysisManager::Instance();
   analysisManager->Write();
   analysisManager->CloseFile();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

}  // namespace B2

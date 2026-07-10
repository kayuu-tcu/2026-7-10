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
/// \file B2/B2a/src/TrackerSD.cc
/// \brief Implementation of the B2::TrackerSD class
#include "G4Electron.hh"
#include "TrackerSD.hh"
#include "G4AnalysisManager.hh"
#include "G4HCofThisEvent.hh"
#include "G4SDManager.hh"
#include "G4Step.hh"
#include "G4IonTable.hh"
#include "G4ThreeVector.hh"
#include "G4ios.hh"
#include "G4Event.hh"
#include "EventAction.hh"
#include "G4RunManager.hh"
#include "DetectorConstruction.hh"
#include "IonChargeInfo.hh"
#include "G4SystemOfUnits.hh"
#include <cmath>
namespace B2
{

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

TrackerSD::TrackerSD(const G4String& name, const G4String& hitsCollectionName, EventAction* eventAction, G4int segmentID)
  : G4VSensitiveDetector(name), fEventAction(eventAction), fSegmentID(segmentID), fTotalSegments(-1),
    fEventEdep(0.),
    fEventElectronEdep(0.),
    fEventIonEdep(0.),
    fEventEnterEnergy(0.),
    fEventExitEnergy(0.),
    fEventInitialEnergy(0.),
    fEventParticleZ(0),
    fEventParticleA(0),
    fEventQEnter(-1),
    fEventQExit(-1),
    fEventInitialQ(-1),
    fEventNChargeChanges(0),
    fEventParticleName(""),
    fFirstStepInEvent(true)
{

  collectionName.insert(hitsCollectionName);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void TrackerSD::Initialize(G4HCofThisEvent* hce)
{
  fEventEdep = 0.;
  fEventElectronEdep = 0.;
  fEventIonEdep = 0.;
  fEventEnterEnergy = 0.;
  fEventExitEnergy = 0.;
  fEventInitialEnergy = 0.;
  fEventParticleZ = 0;
  fEventParticleA = 0;
  fEventQEnter = -1;
  fEventQExit = -1;
  fEventInitialQ = -1;
  fEventNChargeChanges = 0;
  fEventParticleName = "";
  fFirstStepInEvent = true;
   if (fEventAction && fTotalSegments < 0) {
    fTotalSegments = fEventAction->GetTotalSegments();
  }
    fEnterBetaSeg.assign(fTotalSegments, 0.);
  fEnterXSeg.assign(fTotalSegments, 0.);
  fEnterYSeg.assign(fTotalSegments, 0.);
  // Create hits collection

  fHitsCollection = new TrackerHitsCollection(SensitiveDetectorName, collectionName[0]);
  // Add this collection in hce

  G4int hcID = G4SDManager::GetSDMpointer()->GetCollectionID(collectionName[0]);
  hce->AddHitsCollection(hcID, fHitsCollection);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4bool TrackerSD::ProcessHits(G4Step* step, G4TouchableHistory*)
{
    

  G4int trackID = step->GetTrack()->GetTrackID();
  G4int stepNumber = step->GetTrack()->GetCurrentStepNumber();
  G4VPhysicalVolume* volume = step->GetPreStepPoint()->GetTouchable()->GetVolume();
G4String volumeName = volume->GetName();
/////////////////
G4double edep = step->GetTotalEnergyDeposit();
  if (edep == 0. && trackID != 1) return true;
  fEventEdep += edep;

  const G4ParticleDefinition* particle = step->GetTrack()->GetParticleDefinition();
  G4String particleName = particle->GetParticleName();

    if (particle == G4Electron::ElectronDefinition() || particleName == "e-") {
    fEventElectronEdep += edep;
  } else if (trackID == 1) {
    fEventIonEdep += edep;
  }
  if (trackID == 1) {
  auto* chargeInfo = dynamic_cast<IonChargeInfo*>(step->GetTrack()->GetUserInformation());
  G4int currentQ = -1;
  G4int nChargeChanges = 0;
  if (chargeInfo != nullptr) {
    currentQ = chargeInfo->GetCurrentQ();
    fEventInitialQ = chargeInfo->GetInitialQ();
    nChargeChanges = chargeInfo->GetNChargeChanges();
  } else {
    currentQ = static_cast<G4int>(
      std::lround(step->GetTrack()->GetDynamicParticle()->GetCharge() / eplus));
  }

  if (fEventQEnter < 0) {
    fEventQEnter = currentQ;
  }
  fEventQExit = currentQ;
  fEventNChargeChanges = nChargeChanges;
}
if (trackID == 1 && stepNumber == 1) {
fEventInitialEnergy = step->GetTrack()->GetVertexKineticEnergy();
  }

  // 记录入射能量（仅在第一个分段，且是第一步）
  if (trackID == 1 &&fSegmentID == 0 && fFirstStepInEvent) {
    G4StepPoint* preStepPoint = step->GetPreStepPoint();
    fEventEnterEnergy = preStepPoint->GetKineticEnergy();
    
    // 记录入射粒子信息
    fEventParticleName = particleName;
    fEventParticleZ = particle->GetAtomicNumber();
    fEventParticleA = particle->GetBaryonNumber();
    fFirstStepInEvent = false;
  }
  // 记录出射能量（仅在最后一个分段，且粒子离开几何边界时）
  if (trackID == 1 && fTotalSegments > 0 && fSegmentID == fTotalSegments - 1) {
    G4StepPoint* postStepPoint = step->GetPostStepPoint();
    if (postStepPoint->GetStepStatus() == fGeomBoundary) {
      fEventExitEnergy = postStepPoint->GetKineticEnergy();
    }
  }
// record initial energy of electrons at the vertex if they are generated inside any segment
G4Track* track = step->GetTrack();
G4int nPrimary = 0;
const G4Event* event = G4RunManager::GetRunManager()->GetCurrentEvent();
for (G4int i = 0; i < event->GetNumberOfPrimaryVertex(); ++i) {
    nPrimary += event->GetPrimaryVertex(i)->GetNumberOfParticle();
}
if (nPrimary == 1) {
  if (particle == G4Electron::ElectronDefinition() && track->GetCurrentStepNumber() == 1)
{
    const auto detConst = static_cast<const B2a::DetectorConstruction*>(
        G4RunManager::GetRunManager()->GetUserDetectorConstruction());
    const G4LogicalVolume* vertexLV = track->GetLogicalVolumeAtVertex();
    
    bool insideAnySegment = false;
    for (G4int i = 0; i < detConst->GetNbOfSegments(); ++i) {
        if (vertexLV == detConst->GetLogicSegment(i)) {
            insideAnySegment = true;
            break;
        }
    }
//record initial energy for electrons generated inside any segment

    // if (insideAnySegment) {
    //     auto analysisManager = G4AnalysisManager::Instance();
    //     G4double eInit = step->GetPreStepPoint()->GetKineticEnergy();
    //     analysisManager->FillNtupleDColumn(1, 0, eInit);
    //     analysisManager->AddNtupleRow(1);
    // }
    }
}
// record beta at the entry point for the primary ion (trackID == 1) when it crosses the geometry boundary
// if (trackID == 1) {
//     G4StepPoint* postStepPoint = step->GetPostStepPoint();
//     if (postStepPoint->GetStepStatus() == fGeomBoundary) {
//        //beta
//         G4int segID = step->GetPreStepPoint()->GetTouchable()->GetCopyNumber();
//         G4double beta = step->GetPreStepPoint()->GetBeta();
//                //position
// G4ThreeVector position = step->GetPreStepPoint()->GetPosition();
//         G4double x = position.x();
//         G4double y = position.y();    
//         if (fEnterBetaSeg[segID] == 0.) {
//             fEnterBetaSeg[segID] = beta;
//             fEnterXSeg[segID] = x;      
//             fEnterYSeg[segID] = y;
//         }
//        G4double stepLength = step->GetStepLength();
//        G4double currentCharge = step->GetTrack()->GetDynamicParticle()->GetCharge();
//        G4double currentMass = step->GetTrack()->GetDynamicParticle()->GetMass();
//        auto particle = step->GetTrack()->GetParticleDefinition();

      //  G4cout << "eventID: " << event->GetEventID()
      //         << " Volume = " << volumeName
      //         << " Z=" << fEventParticleZ 
      //         << ", charge = " << currentCharge/CLHEP::eplus  <<" e" //CLHEP::eplus converts charge from energy units to elementary charge units
      //         << ", mass = " << currentMass/CLHEP::amu_c2 << " amu" //CLHEP::amu_c2 converts mass from energy units to atomic mass units
      //         << ", beta: " << beta
      //          << ", step length: " << stepLength/CLHEP::mm << " mm"
      //         << ", kinetic energy: " << step->GetPreStepPoint()->GetKineticEnergy()/CLHEP::MeV << " MeV"
      //         << ", particle: " << particle->GetParticleName() << G4endl;
    // }
// }

// if(trackID == 1) {
//        if (currentCharge != 25) {
//     G4cout 
//    << "Warning: Volume = " << volumeName
//     << "PDG charge = " << fEventParticleZ 
//     << ", Current particle: " << particle->GetParticleName()
//            << ", but dynamic charge = " << currentCharge << G4endl;
// }else {
// G4cout 
// << " Volume = " << volumeName
// << " Z=" << fEventParticleZ << ", charge = " << currentCharge << G4endl;
// }
// }
  return true;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void TrackerSD::EndOfEvent(G4HCofThisEvent*)
{
  auto hit = new TrackerHit();
  hit->SetSegmentID(fSegmentID);
  hit->SetEdep(fEventEdep);
  hit->SetElectronEdep(fEventElectronEdep);
  hit->SetIonEdep(fEventIonEdep);
  hit->SetEnterEnergy(fEventEnterEnergy);
  hit->SetExitEnergy(fEventExitEnergy);
  hit->SetInitialEnergy(fEventInitialEnergy);
  hit->SetParticleZ(fEventParticleZ);
  hit->SetParticleA(fEventParticleA);
  hit->SetParticleName(fEventParticleName);
  hit->SetQEnter(fEventQEnter);
hit->SetQExit(fEventQExit);
hit->SetInitialQ(fEventInitialQ);
hit->SetNChargeChanges(fEventNChargeChanges);
// hit->SetEnterBeta(fEnterBetaSeg[fSegmentID]);
// hit->SetEnterX(fEnterXSeg[fSegmentID]);
// hit->SetEnterY(fEnterYSeg[fSegmentID]);
  
  fHitsCollection->insert(hit);


  if (verboseLevel > 1) {
    std::size_t nofHits = fHitsCollection->entries();
    G4cout << G4endl << "-------->Hits Collection: in this event they are " << nofHits
           << " hits in the tracker chambers: " << G4endl;
    for (std::size_t i = 0; i < nofHits; i++)
      (*fHitsCollection)[i]->Print();
  }

}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

}  // namespace B2

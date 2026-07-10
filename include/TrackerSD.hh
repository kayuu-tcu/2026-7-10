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
/// \file B2/B2a/include/TrackerSD.hh
/// \brief Definition of the B2::TrackerSD class

#ifndef B2TrackerSD_h
#define B2TrackerSD_h 1

#include "TrackerHit.hh"

#include "G4VSensitiveDetector.hh"

#include <vector>

class G4Step;
class G4HCofThisEvent;
namespace B2 {
  class EventAction;
}
namespace B2
{

/// Tracker sensitive detector class
///
/// The hits are accounted in hits in ProcessHits() function which is called
/// by Geant4 kernel at each step. A hit is created with each step with non zero
/// energy deposit.

class TrackerSD : public G4VSensitiveDetector
{
  public:
    TrackerSD(const G4String& name, const G4String& hitsCollectionName, EventAction* eventAction, G4int segmentID = -1);
    ~TrackerSD() override = default;

    // methods from base class
    void Initialize(G4HCofThisEvent* hitCollection) override;
    G4bool ProcessHits(G4Step* step, G4TouchableHistory* history) override;
    void EndOfEvent(G4HCofThisEvent* hitCollection) override;

 void SetTotalSegments(G4int total) { fTotalSegments = total; }

  private:
      G4double fEventEdep;
    G4double fEventElectronEdep;
    G4double fEventIonEdep;
    G4double fEventEnterEnergy;
    G4double fEventExitEnergy;
    G4double fEventInitialEnergy;
    G4int fEventParticleZ;
    G4int fEventParticleA;
    G4int fEventQEnter;
    G4int fEventQExit;
    G4int fEventInitialQ;
    G4int fEventNChargeChanges;
    G4String fEventParticleName;
    G4bool fHasRecordedEnter;
    G4bool fHasRecordedExit;
G4bool fFirstStepInEvent; 
std::vector<G4double> fEnterBetaSeg;
std::vector<G4double> fEnterXSeg;
std::vector<G4double> fEnterYSeg;
    G4int fSegmentID;
    G4int fTotalSegments;
    EventAction* fEventAction;
    TrackerHitsCollection* fHitsCollection;
  
};

}  // namespace B2

#endif

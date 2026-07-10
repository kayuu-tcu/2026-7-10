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
/// \file B2/B2a/include/TrackerHit.hh
/// \brief Definition of the B2::TrackerHit class
#ifndef B2TrackerHit_h
#define B2TrackerHit_h 1

#include "G4Allocator.hh"
#include "G4THitsCollection.hh"
#include "G4Threading.hh"
#include "G4ThreeVector.hh"
#include "G4VHit.hh"
#include "G4String.hh"

namespace B2 {

class TrackerHit : public G4VHit
{
public:
    TrackerHit() = default;
    TrackerHit(const TrackerHit&) = default;
    ~TrackerHit() override = default;

    // operators
    TrackerHit& operator=(const TrackerHit&) = default;
    G4bool operator==(const TrackerHit&) const;

    inline void* operator new(size_t);
    inline void operator delete(void*);

    // methods from base class
    void Draw() override;
    void Print() override;

    // Set methods
    void SetTrackID(G4int track) { fTrackID = track; }
    void SetEdep(G4double de) { fEdep = de; }
    void SetPos(G4ThreeVector xyz) { fPos = xyz; }
    void SetParticleName(G4String name) { fParticleName = name; }
    void SetParticleZ(G4int z) { fParticleZ = z; }
    void SetParticleA(G4int a) { fParticleA = a; }
    void SetKineticEnergy(G4double e) { fKineticEnergy = e; }
    void SetStepNumber(G4int step) { fStepNumber = step; }
    void SetVolumeName(G4String name) { fVolumeName = name; }
    void SetInitialEnergy(G4double e) { fInitialEnergy = e; }
    void SetEnterEnergy(G4double e) { fEnterEnergy = e; }
    void SetExitEnergy(G4double e) { fExitEnergy = e; }
    void SetIonEdep(G4double edep) { fIonEdep = edep; }
    void SetElectronEdep(G4double edep) { fElectronEdep = edep; }
    void SetSegmentID(G4int id) { fSegmentID = id; }
    void SetEnterBeta(G4double beta) { fEnterBeta = beta; }
    void SetEnterX(G4double x) { fEnterX = x; }
    void SetEnterY(G4double y) { fEnterY = y; }
    void SetQEnter(G4int q) { fQEnter = q; }
    void SetQExit(G4int q) { fQExit = q; }
    void SetInitialQ(G4int q) { fInitialQ = q; }
    void SetNChargeChanges(G4int n) { fNChargeChanges = n; }

    // Get methods
    G4int GetTrackID() const { return fTrackID; }
    G4double GetEdep() const { return fEdep; }
    G4ThreeVector GetPos() const { return fPos; }
    G4String GetParticleName() const { return fParticleName; }
    G4int GetParticleZ() const { return fParticleZ; }
    G4int GetParticleA() const { return fParticleA; }
    G4double GetKineticEnergy() const { return fKineticEnergy; }
    G4int GetStepNumber() const { return fStepNumber; }
    G4String GetVolumeName() const { return fVolumeName; }
    G4double GetInitialEnergy() const { return fInitialEnergy; }
    G4double GetEnterEnergy() const { return fEnterEnergy; }
    G4double GetExitEnergy() const { return fExitEnergy; }
    G4double GetIonEdep() const { return fIonEdep; }
    G4double GetElectronEdep() const { return fElectronEdep; }
    G4int GetSegmentID() const { return fSegmentID; }
    G4double GetEnterBeta() const { return fEnterBeta; }
    G4double GetEnterX() const { return fEnterX; }
    G4double GetEnterY() const { return fEnterY; }
        G4int GetQEnter() const { return fQEnter; }
    G4int GetQExit() const { return fQExit; }
    G4int GetInitialQ() const { return fInitialQ; }
    G4int GetNChargeChanges() const { return fNChargeChanges; }

private:
    G4int fTrackID = -1;
    G4double fEdep = 0.;
    G4ThreeVector fPos;
    G4String fParticleName = "";
    G4int fParticleZ = 0;
    G4int fParticleA = 0;
    G4double fKineticEnergy = 0.;
    G4int fStepNumber = 0;
    G4String fVolumeName = "";
    G4double fInitialEnergy = 0.;
    G4double fEnterEnergy = 0.;
    G4double fExitEnergy = 0.;
    G4double fIonEdep = 0.;
    G4double fElectronEdep = 0.;
    G4int fSegmentID = -1;
    G4double fEnterBeta = 0.;
    G4double fEnterX = 0.;
    G4double fEnterY = 0.;
    G4int fQEnter = -1;
    G4int fQExit = -1;
    G4int fInitialQ = -1;
    G4int fNChargeChanges = 0;
};

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

using TrackerHitsCollection = G4THitsCollection<TrackerHit>;

extern G4ThreadLocal G4Allocator<TrackerHit>* TrackerHitAllocator;

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

inline void* TrackerHit::operator new(size_t)
{
    if (!TrackerHitAllocator) TrackerHitAllocator = new G4Allocator<TrackerHit>;
    return (void*)TrackerHitAllocator->MallocSingle();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

inline void TrackerHit::operator delete(void* hit)
{
    if (TrackerHitAllocator)
        TrackerHitAllocator->FreeSingle((TrackerHit*)hit);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

inline G4bool TrackerHit::operator==(const TrackerHit& right) const
{
    return (fTrackID == right.fTrackID);
}

}  // namespace B2

#endif

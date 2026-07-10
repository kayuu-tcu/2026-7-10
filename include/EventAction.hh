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
/// \file B2/B2a/include/EventAction.hh
/// \brief Definition of the B2::EventAction class

#ifndef B2EventAction_h
#define B2EventAction_h 1

#include "G4UserEventAction.hh"
#include <vector>
#include "globals.hh"
class G4Event;

namespace B2
{

class EventAction : public G4UserEventAction
{
public:
  EventAction();
  ~EventAction() override;

  void BeginOfEventAction(const G4Event*) override;
  void EndOfEventAction(const G4Event*) override;

  // ===== getter（可选，用于别的类访问）=====
  G4double GetEnterEnergy() const { return EnterEnergy; }
  G4double GetExitEnergy()  const { return ExitEnergy; }
  G4int GetParticleZ() const { return Z; }
  G4int GetParticleA() const { return A; }
  G4double GetInitialEnergy() const { return InitialEnergy; }
  G4int GetInitialQ() const { return fInitialQ; }

  // 分段访问（如果以后要用）
  G4double GetEdep(G4int i) const { return fEdepSeg[i]; }
  G4double GetIonEdep(G4int i) const { return fIonEdepSeg[i]; }
  G4double GetElectronEdep(G4int i) const { return fElectronEdepSeg[i]; }
  G4double GetEnterBeta(G4int i) const { return fEnterBeta[i]; }
    G4int GetQEnter(G4int i) const { return fQEnterSeg[i]; }
  G4int GetQExit(G4int i) const { return fQExitSeg[i]; }

  G4int GetTotalSegments() const { return fTotalSegments; }

private:

  // ===== 全局信息 =====
  G4int Z = 0;
  G4int A = 0;
  G4double EnterEnergy = 0.;
  G4double ExitEnergy  = 0.;
  G4double InitialEnergy = 0.;
G4bool particleInfoSet = false; 
  // ===== 分段信息 =====
  G4int fTotalSegments = 6;

  std::vector<G4int> fTrackerHCIDs;

  std::vector<G4double> fEdepSeg;
  std::vector<G4double> fEnterBeta;
  std::vector<G4double> fEnterXSeg;
  std::vector<G4double> fEnterYSeg;
  std::vector<G4double> fIonEdepSeg;
  std::vector<G4double> fElectronEdepSeg;
  std::vector<G4int> fQEnterSeg;
  std::vector<G4int> fQExitSeg;
  G4int fInitialQ = -1;
  G4int fNChargeChanges = 0;
};

}  // namespace B2

#endif

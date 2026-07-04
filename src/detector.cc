#include "detector.hh"
#include "event.hh"
#include "G4OpticalPhoton.hh"
#include "G4Step.hh"
#include "G4AnalysisManager.hh"
#include "G4RunManager.hh"
#include "G4PhysicalConstants.hh"
#include "G4SystemOfUnits.hh"

MySensitiveDetector::MySensitiveDetector(const G4String& name, MyEventAction* eventAction)
 : G4VSensitiveDetector(name),
   fEventAction(eventAction)
{}

G4bool MySensitiveDetector::ProcessHits(G4Step *Step, G4TouchableHistory *history)
{
    G4Track *track = Step->GetTrack();

    // 1. Only process optical photons
    if (track->GetDefinition() != G4OpticalPhoton::OpticalPhotonDefinition())
        return false;

    G4StepPoint* preStepPoint  = Step->GetPreStepPoint();
    G4StepPoint* postStepPoint = Step->GetPostStepPoint();

    // 2. Only process photons arriving at the geometric boundary
    if (preStepPoint->GetStepStatus() != fGeomBoundary)
        return false;

    // 3. Collect all data BEFORE killing the track
    G4ThreeVector pos = preStepPoint->GetPosition();
    G4ThreeVector detCenter(0., 0., 50*mm);
    G4ThreeVector localPos = pos - detCenter;

    G4double Time          = postStepPoint->GetGlobalTime();
    G4double energy        = track->GetKineticEnergy();
    G4double energy_eV     = energy / eV;
    G4double wavelength_nm = (h_Planck * c_light / energy) / nm;

    G4int evt = G4RunManager::GetRunManager()->GetCurrentEvent()->GetEventID();

    // 4. Kill the track after reading all data
    track->SetTrackStatus(fStopAndKill);

    // 5. Fill Ntuple and commit the row
    G4AnalysisManager* man = G4AnalysisManager::Instance();
    man->FillNtupleIColumn(0, evt);
    man->FillNtupleIColumn(1, 1);
    man->FillNtupleIColumn(2, 0);
    man->FillNtupleDColumn(3, localPos.x());
    man->FillNtupleDColumn(4, localPos.y());
    man->FillNtupleDColumn(5, localPos.z());
    man->FillNtupleDColumn(6, wavelength_nm);
    man->FillNtupleDColumn(7, energy_eV);
    man->FillNtupleDColumn(8, Time);
    man->AddNtupleRow();   // ← commits this photon's row to the file

    // 6. Update event counter
    if (fEventAction)
        fEventAction->AddDetectedPhoton();

    return true;
}

#include "stepping.hh"
#include "G4Track.hh"
#include "G4OpticalPhoton.hh"
#include "G4SystemOfUnits.hh"

MySteppingAction::MySteppingAction(MyEventAction* eventAction)
 : fEventAction(eventAction)
{}

MySteppingAction::~MySteppingAction()
{}

void MySteppingAction::UserSteppingAction(const G4Step* step)
{
    const G4Track* track = step->GetTrack();

    // Count optical photons created in the radiator
   if(track->GetDefinition() == G4OpticalPhoton::OpticalPhotonDefinition())
{
    if(track->GetParentID() > 0)
    {
        // Count produced photon
        fEventAction->AddProducedPhoton();

        // Get detector volume
        const G4StepPoint* postStepPoint = step->GetPostStepPoint();
        G4VPhysicalVolume* volume = postStepPoint->GetPhysicalVolume();

        // Count detected photons
        if(volume && volume->GetName() == "PhotonDetector")
        {
            fEventAction->AddDetectedPhoton();
        }

        // Project photon to detector plane (z = 10 cm)
        G4double z_detector = 10*mm;
        G4ThreeVector pos = track->GetPosition();
        G4ThreeVector dir = track->GetMomentumDirection();
        G4double t = (z_detector - pos.z()) / dir.z();
        G4double x_hit = pos.x() + t*dir.x();
        G4double y_hit = pos.y() + t*dir.y();

        // Fill ntuple with X, Y
        auto analysisManager = G4AnalysisManager::Instance();
        analysisManager->FillNtupleDColumn(2, x_hit); // fX
        analysisManager->FillNtupleDColumn(3, y_hit); // fY
    }
}
}


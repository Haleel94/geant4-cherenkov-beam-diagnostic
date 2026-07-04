#include "event.hh"
#include "G4Event.hh"
#include "G4AnalysisManager.hh"

MyEventAction::MyEventAction() : G4UserEventAction(),
                                 fProducedPhotons(0),
                                 fDetectedPhotons(0),
                                 fX(0.), fY(0.), fZ(0.) 
{}

MyEventAction::~MyEventAction()
{}

void MyEventAction::BeginOfEventAction(const G4Event*)
{
    // Reset counters for the new event
    fProducedPhotons = 0;
    fDetectedPhotons = 0;
    
    // We don't strictly need to reset fX, fY, fZ here anymore 
    // if we aren't filling them in EndOfEventAction, 
    // but it's good practice.
    fX = 0.; fY = 0.; fZ = 0.;
}

void MyEventAction::EndOfEventAction(const G4Event* event)
{
    // LOGIC CHECK: 
    // We REMOVE the FillNtuple and AddNtupleRow lines from here.
    // Why? Because mydetector.cc is already doing this for every photon.
    
    // Optional: Print summary to terminal
    if(fDetectedPhotons > 0) {
        G4cout << "Event " << event->GetEventID() 
               << " finished. Photons detected: " << fDetectedPhotons << G4endl;
    }
}

void MyEventAction::AddProducedPhoton() { fProducedPhotons++; }
void MyEventAction::AddDetectedPhoton() { fDetectedPhotons++; }

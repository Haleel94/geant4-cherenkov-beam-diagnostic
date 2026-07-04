#ifndef EVENT_HH
#define EVENT_HH

#include "G4UserEventAction.hh"
#include "G4AnalysisManager.hh"
#include "globals.hh" // For G4double and G4int

class MyEventAction : public G4UserEventAction
{
public:
    MyEventAction();
    virtual ~MyEventAction();

    virtual void BeginOfEventAction(const G4Event*) override;
    virtual void EndOfEventAction(const G4Event*) override;

    void AddProducedPhoton();
    void AddDetectedPhoton();
    
    // Method to store the hit position
    void SetHitPos(G4double x, G4double y, G4double z) { fX = x; fY = y; fZ = z; }

private:    
    G4int fProducedPhotons;
    G4int fDetectedPhotons;
    
    // New variables to store coordinates
    G4double fX;
    G4double fY;
    G4double fZ;
};

#endif

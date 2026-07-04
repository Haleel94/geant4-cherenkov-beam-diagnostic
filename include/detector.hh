#ifndef DETECTOR_HH
#define DETECTOR_HH

#include "G4VSensitiveDetector.hh"
#include "G4Step.hh"

class MyEventAction;

class MySensitiveDetector: public G4VSensitiveDetector
{
public:
	MySensitiveDetector(const G4String& name, MyEventAction* eventAction);
	virtual ~MySensitiveDetector() = default;

	virtual G4bool ProcessHits(G4Step* step, G4TouchableHistory* history) override;

private:
    MyEventAction* fEventAction;


};

#endif

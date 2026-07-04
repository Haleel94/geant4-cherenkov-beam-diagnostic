#include "action.hh"
#include "event.hh"


MyActionInitialization::MyActionInitialization() : G4VUserActionInitialization()
{}

MyActionInitialization::~MyActionInitialization()
{}

void MyActionInitialization::Build() const
{
    // Primary generator
    MyPrimaryGenerator* generator = new MyPrimaryGenerator();
    SetUserAction(generator);

    // Optionally, add RunAction, EventAction, etc.
    MyRunAction* run = new MyRunAction();
    SetUserAction(run);
    
    MyEventAction* event = new MyEventAction();
    SetUserAction(event);
    
    //SetUserAction(new MySteppingAction(event));
}


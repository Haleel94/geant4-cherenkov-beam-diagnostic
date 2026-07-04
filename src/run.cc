
#include "run.hh"
#include "G4AnalysisManager.hh"
#include "G4RootAnalysisManager.hh"
#include "G4ios.hh"

MyRunAction::MyRunAction()
{
	auto analysisManager = G4AnalysisManager::Instance();
	analysisManager->SetVerboseLevel(1);
	
	
	analysisManager->CreateNtuple("Cherenkov", "Photon Counts");
	analysisManager->CreateNtupleIColumn("fEvent");
	analysisManager->CreateNtupleIColumn("NDetected");
	analysisManager->CreateNtupleIColumn("NProduce");
	analysisManager->CreateNtupleDColumn("fX");
	analysisManager->CreateNtupleDColumn("fY");
	analysisManager->CreateNtupleDColumn("fZ");
	analysisManager->CreateNtupleDColumn("wavelength_nm");
	analysisManager->CreateNtupleDColumn("energy_eV");
	analysisManager->CreateNtupleDColumn("Time");
	analysisManager->FinishNtuple();

}
MyRunAction::~MyRunAction()
{
	delete G4AnalysisManager::Instance();
}

void MyRunAction::BeginOfRunAction(const G4Run*)
{
	
	auto analysisManager = G4AnalysisManager::Instance();
	analysisManager->OpenFile("output4.root");
	
}
void MyRunAction::EndOfRunAction(const G4Run*)
{
	auto analysisManager = G4AnalysisManager::Instance();
	analysisManager->Write();
	analysisManager->CloseFile();
}

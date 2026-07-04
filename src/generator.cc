#include "generator.hh"

MyPrimaryGenerator::MyPrimaryGenerator()
{
    fParticleGun = new G4ParticleGun(100);
}

MyPrimaryGenerator::~MyPrimaryGenerator()
{
    delete fParticleGun;
}

void MyPrimaryGenerator::GeneratePrimaries(G4Event* anEvent)
{
    auto particle = 
        G4ParticleTable::GetParticleTable()->FindParticle("e-");
        fParticleGun->SetParticleDefinition(particle);
        
        G4double sigmaX = 1.*mm;
        G4double sigmaY = 1.*mm;
        
        
        G4double x0 = G4RandGauss::shoot(0, sigmaX);
        G4double y0 = G4RandGauss::shoot(0, sigmaY);
        G4double z0 = 0;
        

    	// Start 10 cm before the detector to ensure visible track
    	G4ThreeVector pos(x0, y0, -150*mm);
    	fParticleGun->SetParticlePosition(pos);

    	// Momentum direction
  
    	G4double sigmaTheta = 0.001;
    	G4double px = G4RandGauss::shoot(0, sigmaTheta);
    	G4double py = G4RandGauss::shoot(0, sigmaTheta);
    	
    	fParticleGun->SetParticleMomentumDirection(G4ThreeVector(px, py, 1.0).unit());

	G4double meanE = 50.*MeV;
	G4double sigmaE = 0.001 * meanE;
	
    	
    	fParticleGun->SetParticleEnergy(G4RandGauss::shoot(meanE, sigmaE));
    	
    	G4double sigmaT = 1.0*ps;
    	G4double t0 = G4RandGauss::shoot(0.0, sigmaT);
    	fParticleGun->SetParticleTime(t0);
    	

    	fParticleGun->GeneratePrimaryVertex(anEvent);
}


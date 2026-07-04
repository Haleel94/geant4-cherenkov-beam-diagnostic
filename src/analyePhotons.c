void analyzePhotons() {
    // Open ROOT file
    TFile *f = TFile::Open("output.root");
    if(!f || f->IsZombie()){ 
        std::cerr << "Cannot open output.root" << std::endl; 
        return; 
    }

    // Get tree (replace with your actual tree name)
    TTree *tree = (TTree*)f->Get("fEventTree"); 
    if(!tree){ 
        std::cerr << "Tree 'fEventTree' not found. Use f->ls() to check names." << std::endl; 
        f->ls();
        return; 
    }

    // Set branch addresses
    Int_t fEvent;
    Double_t fX, fY, fZ;

    tree->SetBranchAddress("fEvent", &fEvent);
    tree->SetBranchAddress("fX", &fX);
    tree->SetBranchAddress("fY", &fY);
    tree->SetBranchAddress("fZ", &fZ);

    // Map to store photon count per event
    std::map<int,int> photonsPerEvent;

    // Histogram for angular distribution
    TH1D *hTheta = new TH1D("hTheta", "Photon angular distribution;#theta [deg];Counts", 180, 0, 180);

    Long64_t nEntries = tree->GetEntries();
    std::cout << "Total entries in tree: " << nEntries << std::endl;

    for(Long64_t i=0; i<nEntries; ++i){
        tree->GetEntry(i);

        // Count photons per event
        photonsPerEvent[fEvent]++;

        // Compute angle theta for angular distribution
        double r = sqrt(fX*fX + fY*fY + fZ*fZ);
        double theta = acos(fZ/r) * 180./TMath::Pi(); // in degrees
        hTheta->Fill(theta);
    }

    // Compute statistics
    double totalPhotons = 0;
    double sumSq = 0;
    for(auto &p : photonsPerEvent){
        totalPhotons += p.second;
        sumSq += p.second*p.second;
    }

    double mean = totalPhotons / photonsPerEvent.size();
    double stddev = sqrt(sumSq/photonsPerEvent.size() - mean*mean);

    std::cout << "Number of events: " << photonsPerEvent.size() << std::endl;
    std::cout << "Total photons: " << totalPhotons << std::endl;
    std::cout << "Mean photons/event: " << mean << std::endl;
    std::cout << "Standard deviation: " << stddev << std::endl;

    // Draw angular distribution
    TCanvas *c1 = new TCanvas("c1","Photon Angular Distribution",800,600);
    hTheta->Draw();
    c1->SaveAs("angular_distribution.png");

    std::cout << "Angular distribution saved as 'angular_distribution.png'" << std::endl;

    f->Close();
}


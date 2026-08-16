#include "Cyto_Endo.h"

///////// ----------- Cytoplasm Class ----------- ///////////

// Constructor: Create cytoplasm with L ribosomes
// Also prints construction message
Cytoplasm::Cytoplasm(int L) : L(L) {
    cout << "A Cytoplasm was just constructed" << endl;
    
    // Create L ribosomes with unique names
    // depending on the total number of ribosomes
    for (int i = 0; i < L; i++) {
        ribosomes.push_back(Ribosome("Ribosome_" + to_string(i)));
    }
}

// Destructor: Print destruction message
Cytoplasm::~Cytoplasm() {
    cout << "Deleting Cytoplasm" << endl;
}

// Print information about the cytoplasm and its ribosomes
void Cytoplasm::print() {
    cout << "Cytoplasm with " << L << " Ribosomes" << endl;
    for (int i = 0; i < L; i++) {
        ribosomes[i].print();
    }
}

// Return the total number of ribosomes in the cytoplasm
int Cytoplasm::getRibosomesNumber() const {
    return L;
}

// Get reference to a specific ribosome by index
// Returns reference to avoid copying the ribosome object
Ribosome& Cytoplasm::getRibosomeAt(int i) {
    return ribosomes[i];
}   

///////// ----------- Endoplasmic_Reticulum Class ----------- ///////////
 
// Default Constructor
// Just prints construction message
Endoplasmic_Reticulum::Endoplasmic_Reticulum() {
    cout << "An Endoplasmic Reticulum was just constructed" << endl;
}

// Default Destructor
// Just prints destruction message
Endoplasmic_Reticulum::~Endoplasmic_Reticulum() {
    cout << "Deleting Endoplasmic Reticulum" << endl;
}

// Print information about the endoplasmic reticulum
void Endoplasmic_Reticulum::print() {
    cout << "Endoplasmic Reticulum" << endl;
}

// Transfer RNA to a randomly selected ribosome in the cytoplasm
// RNA parameter is kept for realistic simulation but not actively used
// Returns reference to the selected ribosome
Ribosome& Endoplasmic_Reticulum::transition(RNASequence& RNA, Cytoplasm& cytoplasm) {
    // RNA is not being used but we keep it for the full visualization
    (void)RNA;
    
    // Get the total number of ribosomes
    int L = cytoplasm.getRibosomesNumber();
    
    // Using the rand() function for random ribosome selection
    // Generate random index: 0 to L-1
    int random_i = rand() % L;
    
    // Informative messege about which ribosome is being used
    cout << "The Ribosome with number: " << random_i << " is being used" << endl;
    
    // Return reference to the randomly selected ribosome
    return cytoplasm.getRibosomeAt(random_i);
}
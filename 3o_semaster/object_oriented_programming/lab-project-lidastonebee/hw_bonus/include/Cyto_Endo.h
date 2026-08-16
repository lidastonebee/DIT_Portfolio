#pragma once

#include <vector>
#include "Ribosome.h"


////// Cytoplasm class - represents the cytoplasm that contains ribosomes //////

class Cytoplasm {
private:
    int L;                        // Number of ribosomes
    vector<Ribosome> ribosomes;   // The full vector of the final ribosomes (with just a name to differentiate them)
public:

    // Constructor: creates cytoplasm with L ribosomes
    Cytoplasm(int L);

    // Destructor
    ~Cytoplasm();

    // Print the name and the components of the cytoplasm
    void print();
    
    // Accessor for the number of ribosomes
    int getRibosomesNumber() const;
    
    // Accessor for the reference to ribosome at index i (it returns reference to avoid copying)
    Ribosome& getRibosomeAt(int i);
}; 


////// Endoplasmic_Reticulum class - is responsible for RNA transport to ribosomes //////

class Endoplasmic_Reticulum {
public:

    // Default Constructor    
    Endoplasmic_Reticulum();

    // Default Destructor
    ~Endoplasmic_Reticulum();
    
    // Print the name of the endoplasmic reticulum
    void print();
    
    // Transition of a RNA to a random ribosome in the cytoplasm
    // Returns reference to the selected ribosome
    Ribosome& transition(RNASequence& RNA, Cytoplasm& cytoplasm);
};
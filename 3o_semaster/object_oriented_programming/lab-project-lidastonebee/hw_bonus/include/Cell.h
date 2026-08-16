#pragma once

#include "Gene.h"
#include "Cyto_Endo.h"


 ////// Cell class - represents a biological cell with its organelles //////
 //////    Contains nucleus, endoplasmic reticulum, and cytoplasm     //////
 
class Cell {
private:     
    Nucleus nucleus;                              // Nucleus contains the genetic material of the cell
    Endoplasmic_Reticulum endoplasmic_reticulum;  // Endoplasmic reticulum is responsible for RNA transport
    Cytoplasm cytoplasm;                          // Cytoplasm contains a number of ribosomes
public:    

    // Constructor: creates a cell with L ribosomes and K DNA sequences
    Cell(int L, int K, vector<DNASequence> dna_sequences);

    // Destructor
    ~Cell();
    
    // Print the name and all the components of the cell
    void print();
    
    // An accessor for the nucleus transcription function
    vector<RNASequence> getRNAs();
    
    // Phases of protein synthesis: transcription -> transfer -> translation
    vector<ProteinSequence> protein_synthesis();
};
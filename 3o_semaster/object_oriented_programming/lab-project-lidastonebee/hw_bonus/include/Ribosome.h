#pragma once

#include "Sequences.h"


////// Ribosome class - represents a ribosome that translates RNA to proteins //////
//////       Ribosomes are the main mechanism for protein synthesis       //////

class Ribosome {
private:
    string name;  // Name identifier for this ribosome
    
    // Additional function: corresponds RNA codon (triplet) to amino acid
    // Returns the single-letter amino acid code or '*' for STOP codons
    char appendix(string codon);
public: 

    // Constructor with default name
    Ribosome(const string& Name = "Ribosome1");

    // Destructor
    ~Ribosome();  

    // Print the name of the ribosome
    void print();
    
    // Translation of RNA sequence to protein sequence
    // Splits RNA into codons (triplets) and converts each to an amino acid
    ProteinSequence translation(RNASequence RNA);
};
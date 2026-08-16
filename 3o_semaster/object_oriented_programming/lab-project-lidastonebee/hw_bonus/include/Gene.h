#pragma once

#include "Sequences.h"
#include <vector>

////// Gene class - represents a single gene with DNA sequence //////

class Gene {
private:
    DNASequence dnasequence;  // The DNA sequence of this gene
public:

    // Constructor: creates gene with a DNA sequence
    Gene(const DNASequence& seq);

    // Destructor
    ~Gene();

    // Print the name and the components of the gene
    void print();
    
    // Transcription DNA to RNA (A->U, T->A, C->G, G->C)
    RNASequence transcription();
};


////// Genetic_Material class - represents a collection of genes //////

class Genetic_Material {
private:    
    int K;               // Number of genes
    vector<Gene> genes;  // The full vector of the final genes
public:

    // Constructor: creates genetic material with K genes
    Genetic_Material(int K, vector<DNASequence> dna_sequences);

    // Destructor
    ~Genetic_Material();

    // Print the name and the components of the genetic material
    void print();
    
    // Transcription of all genes (their DNA sequences) to RNA sequences
    vector<RNASequence> transcription();

};

////// Nucleus class - represents the cell nucleus containing genetic material //////

class Nucleus {
private:
    Genetic_Material DNA;  // The genetic material (collection of genes)
public:

    // Constructor: creates nucleus with K genes
    Nucleus (int K, vector<DNASequence> dna_sequences);

    // Destructor
    ~Nucleus();
    
    // Print the name and the components of the nucleus
    void print();
    
    // Transcription of genetic material to RNA
    vector<RNASequence> transcription();
};
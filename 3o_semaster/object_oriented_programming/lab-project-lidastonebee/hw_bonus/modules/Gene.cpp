#include "Gene.h"

///////// ----------- Gene Class ----------- ///////////

// Constructor: Create gene with a DNA sequence
// Also prints construction message
Gene::Gene(const DNASequence& seq) :  dnasequence(seq) {
    cout << "A Gene was just constructed" << endl;
}

// Destructor: Print destruction message
Gene::~Gene() {
    cout << "Deleting Gene" << endl;
}

// Print information about the gene and its DNA sequence
void Gene::print() {
    dnasequence.print();
}

// Transcribe DNA to RNA using the following rules:
// DNA: A -> RNA: U
// DNA: T -> RNA: A
// DNA: C -> RNA: G
// DNA: G -> RNA: C
RNASequence Gene::transcription() {
    string rna_data = dnasequence.getData();
    int size = rna_data.length();
    
    // Replace each DNA nucleotide with its RNA complement
    for (int i = 0; i < size; i++) {
        if (rna_data[i] == 'A') {
            rna_data.replace(i, 1, "U"); 
        }
        else if (rna_data[i] == 'T') {
            rna_data.replace(i, 1, "A");
        }
        else if (rna_data[i] == 'C') {
            rna_data.replace(i, 1, "G");
        }
        else if (rna_data[i] == 'G') {
            rna_data.replace(i, 1, "C");
        }
    }
    
    return RNASequence(rna_data);
}

///////// ----------- Genetic_Material Class ----------- ///////////

// Constructor: Create genetic material with K genes
// Also prints construction message
Genetic_Material::Genetic_Material(int K, vector<DNASequence> dna_sequences) : K(K) {
    // Create a gene for each DNA sequence
    for (int i = 0; i < K; i++) {
        Gene gene(dna_sequences[i]);
        genes.push_back(gene);
    }
    cout << "A Genetic Material was just constructed" << endl;
}

// Destructor: Print destruction message
Genetic_Material::~Genetic_Material() {
    cout << "Deleting Genetic Material" << endl;
}

// Print information about the genetic material and its genes
void Genetic_Material::print() {
    cout << "Genetic Material with " << K << " Genes" << endl;
    for (int i = 0; i < K; i++) {
        genes[i].print();
    }
}

// Transcribe all genes to produce RNA sequences
vector<RNASequence> Genetic_Material::transcription() {
    vector<RNASequence> rna_sequences;
    RNASequence rna("AUGGCCAUGGCGCCC"); 
    
    // Transcribe each gene
    for (int i = 0; i < K; i++){
        rna = genes[i].transcription();
        rna_sequences.push_back(rna);
    }    
    
    return rna_sequences;
}   

///////// ----------- Nucleus Class ----------- ///////////

// Constructor: Create nucleus with K genes
// Also prints construction message
Nucleus::Nucleus (int K, vector<DNASequence> dna_sequences) : DNA(K, dna_sequences) {
    cout << "A Nucleus was just constructed" << endl;
}

// Destructor: Print destruction message
Nucleus::~Nucleus() {
    cout << "Deleting Nucleus" << endl;
}

// Print information about the nucleus and its genetic material
void Nucleus::print() {
    cout << "Nucleus with components:" << endl;
    DNA.print();
}

// Transcribe genetic material
vector<RNASequence> Nucleus::transcription() {
    return DNA.transcription();
}
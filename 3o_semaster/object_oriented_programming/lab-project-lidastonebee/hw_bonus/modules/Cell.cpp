#include "Cell.h"

///////// ----------- Cell Class ------------ ///////////

// Constructor: Initialize cell with nucleus, endoplasmic reticulum, and cytoplasm
// Is also prints construction message
Cell::Cell(int L, int K, vector<DNASequence> dna_sequences) : nucleus(K, dna_sequences), endoplasmic_reticulum(), cytoplasm(L) {    
    cout << "A Cell was just constructed" << endl;
}

// Destructor: Print destruction message
Cell::~Cell() {
    cout << "Deleting Cell" << endl;
}

// Print information about the cell and its organelles
void Cell::print() {
    cout << "Cell with organelles:" << endl;
    nucleus.print();
    endoplasmic_reticulum.print();
    cytoplasm.print();
}

// Get RNA sequences by transcribing the nucleus DNA
vector<RNASequence> Cell::getRNAs() {
    return nucleus.transcription();
}

// The whole proccess of protein synthesis:
// 1. Transcribe DNA to RNA in the nucleus
// 2. Transfer each RNA to a random ribosome via endoplasmic reticulum
// 3. Translate RNA to protein in the ribosome
vector<ProteinSequence> Cell::protein_synthesis() {
    vector<ProteinSequence> proteins;
    
    // Step 1: Transcription - convert DNA to RNA
    vector<RNASequence> rna_sequences = nucleus.transcription();
    
    // Step 2 & 3: For each RNA, transfer to ribosome and translate
    for (size_t i = 0; i < rna_sequences.size(); i++) {
        // Transfer RNA to a random ribosome
        Ribosome& ribosome = endoplasmic_reticulum.transition(rna_sequences[i], cytoplasm);
        
        // Translate RNA to protein
        ProteinSequence new_protein = ribosome.translation(rna_sequences[i]);
        proteins.push_back(new_protein);
    }
    
    return proteins;
}

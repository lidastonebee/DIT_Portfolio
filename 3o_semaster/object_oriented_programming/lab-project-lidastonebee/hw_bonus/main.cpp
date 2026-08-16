#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include "Cell.h" 
#include "Sequences.h"

using namespace std;


// Main program - Simulates protein synthesis in a biological cell
// 
// Process:
// 1. Get user input for K DNA sequences, L ribosomes, and M simulation cycles
// 2. For each cycle:
//    - Read K DNA sequences from user
//    - Validate each DNA sequence
//    - Create a Cell with the DNA sequences
//    - Run protein synthesis (transcription -> transfer -> translation)
//    - Validate and print RNA and Protein sequences

int main() {
    // Initialize random number generator for ribosome selection
    srand(time(NULL));    
    
    int K, L, M;
    
    // Get number of DNA sequences
    cout << "Please enter a number of DNA Sequences (K): " << endl;
    cin >> K;
    
    // Get number of ribosomes
    cout << "Please enter a number of Ribosomes (L): " << endl;
    cin >> L;
    
    // Get number of simulation cycles
    cout << "Please enter a number of circles (M): " << endl;
    cin >> M;
    
    // Run M simulation cycles
    for (int i = 0; i < M; i++) {
        vector<DNASequence> dna_sequences;
        
        // Read K DNA sequences from user
        for (int j = 0; j < K; j++) {
            string dna_input;
            cout << "Please enter DNA Sequence: " << endl;
            cin >> dna_input;
            
            DNASequence dna_seq(dna_input);
            
            // Validate DNA sequence 
            // if we don't get the right one we continue until we have a valid DNA sequence
            while (!dna_seq.isValid()) {
                cout << "Please enter again a DNA Sequence: " << endl;
                cin >> dna_input;
                dna_seq = DNASequence(dna_input);
            }
            
            dna_sequences.push_back(dna_seq);
        }
        
        // Create a cell with L ribosomes and K DNA sequences
        Cell cell(L, K, dna_sequences);
        
        // Get RNA sequences from transcription
        vector<RNASequence> final_rnas = cell.getRNAs();
        
        // Run protein synthesis
        vector<ProteinSequence> final_proteins = cell.protein_synthesis();
        
        // Print cell information
        cell.print();
        
        // Validate and print RNA sequences
        for (size_t i = 0; i < final_rnas.size(); i++) {
            if (final_rnas[i].isValid()) {
                cout << "The RNA Sequence " << final_rnas[i].getData() << " is valid" << endl;
            } else {
                cout << "The RNA Sequence " << final_rnas[i].getData() << " is NOT valid" << endl;
            }
        }
        
            // Validate and print Protein sequences
        for (size_t i = 0; i < final_proteins.size(); i++) {
            if (final_proteins[i].isValid()) {
                cout << "The Protein Sequence " << final_proteins[i].getData() << " is valid" << endl;
            } else {
                cout << "The Protein Sequence " << final_proteins[i].getData() << " is NOT valid" << endl;
            }
        }
    }
    
    return 0;
}
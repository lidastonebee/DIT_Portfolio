#include "Sequences.h"

///////// ----------- Base Sequence Class ----------- ///////////

// Return the length of the sequence
int Sequence::length() {
    return data.size();        
}

// Constructor: Initialize sequence with given data
// Also prints construction message
Sequence::Sequence(const string& Data) : data(Data) {
    cout << "A Sequence was just constructed" << endl;
}

// Virtual destructor: Print destruction message
Sequence::~Sequence() {
    cout << "Deleting Sequence: " << data << endl;
}

// Copy constructor: Create a new sequence by copying another
// Also prints copy construction message
Sequence::Sequence(const Sequence& s) : data(s.data) {
    cout << "A sequence was created by copying ... " << endl;
}

// Assignment operator: Assign one sequence to another
// Also prints assignment message
Sequence& Sequence::operator=(const Sequence& s) {
    if (this != &s) {
        data = s.data;
    }
    cout << "A sequence was created by assignment ... " << endl;
    return *this;
}

// Getter: Return sequence data
string Sequence::getData() const {
    return data;
}

///////// ----------- DNASequence Class ----------- ///////////

// Constructor: Create DNA sequence with given data
// Also prints construction message
DNASequence::DNASequence(const string& seq) : Sequence(seq) {
    cout << "A DNA Sequence was just constructed" << endl;
}

// Destructor: Print destruction message
DNASequence::~DNASequence() {
    cout << "Deleting DNA Sequence" << endl;
}

// Print information about the DNA sequence
void DNASequence::print() {
    cout << "DNA sequence: " << data << endl;
    cout << "The length of the DNA sequence is: " << length() << endl;
}

// Check if DNA sequence is valid (contains only A, T, C, G)
bool DNASequence::isValid() {
    int size = length();
    for (int i = 0; i < size; i++) {
        if ((data.at(i) ==  'A') || (data.at(i) ==  'C') || (data.at(i) ==  'G') || (data.at(i) ==  'T')) {
            continue;
        }
        return false;   
    }
    return true;
}

///////// ----------- RNASequence Class ----------- ///////////

// Constructor: Create RNA sequence with given data
// Also prints construction message
RNASequence::RNASequence(const string& seq) : Sequence(seq) {
    cout << "A RNA Sequence was just constructed" << endl;
}

// Destructor: Print destruction message
RNASequence::~RNASequence() {
    cout << "Deleting RNA Sequence" << endl;
}

// Print information about the RNA sequence
void RNASequence::print() {
    cout << "RNA sequence: " << data << endl;
    cout << "The length of the RNA sequence is: " << length() << endl;
}

// Check if RNA sequence is valid (contains only A, U, C, G)
bool RNASequence::isValid() {
    int size = length();
    for (int i = 0; i < size; i++) {
        if ((data.at(i) ==  'A') || (data.at(i) ==  'C') || (data.at(i) ==  'G') || (data.at(i) ==  'U')) {
            continue;
        }
        return false;   
    }
    return true;
}

///////// ----------- ProteinSequence Class ----------- ///////////

// Constructor: Create protein sequence with given data
// Also prints construction message
ProteinSequence::ProteinSequence(const string& seq) : Sequence(seq) {
    cout << "A Protein Sequence was just constructed" << endl;
}

// Destructor: Print destruction message
ProteinSequence::~ProteinSequence() {
    cout << "Deleting Protein Sequence" << endl;
}

// Print information about the protein sequence
void ProteinSequence::print() {
    cout << "Protein sequence: " << data << endl;
    cout << "The length of the Protein sequence is: " << length() << endl;
}

// Check if protein sequence is valid (contains only valid amino acid codes)
// Valid amino acids: A, V, G, L, I, T, S, M, P, F, Y, W, Q, N, H, K, R, D, E
bool ProteinSequence::isValid() {
    int size = length();
    for (int i = 0; i < size; i++) {
        if ((data.at(i) ==  'A') || (data.at(i) ==  'V') || (data.at(i) ==  'G') || (data.at(i) ==  'L') ||
            (data.at(i) ==  'I') || (data.at(i) ==  'T') || (data.at(i) ==  'S') || (data.at(i) ==  'M') ||
            (data.at(i) ==  'P') || (data.at(i) ==  'F') || (data.at(i) ==  'Y') || (data.at(i) ==  'W') ||
            (data.at(i) ==  'Q') || (data.at(i) ==  'N') || (data.at(i) ==  'H') || (data.at(i) ==  'K') ||
            (data.at(i) ==  'R') || (data.at(i) ==  'D') || (data.at(i) ==  'E')) {
            continue;
        }   
        return false;
    }
    return true;
}
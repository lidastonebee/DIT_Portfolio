#pragma once

#include <string>
#include <iostream>
#include <vector>

using namespace std;


//////           Abstract base class for biological sequences            //////
////// Provides common functionality for DNA, RNA, and Protein sequences //////

class Sequence {  
protected: 
    string data;  // The sequence data (nucleotides or amino acids)
public:

    // Pure virtual function (for the abstractation of the class)
    // Print the sequence data and its length
    // Is being implemented differently for each derived class
    virtual void print() = 0; 
    
    // Return the length of the sequence
    int length();
    
    // Constructor with default sequence
    Sequence(const string& Data = "AUGGCCAUGGCGCCC");
    // Virtual destructor
    virtual ~Sequence();
    
    // Copy constructor
    Sequence(const Sequence& s);
    
    // Assignment operator
    Sequence& operator=(const Sequence& s);
    
    // Check if sequence is valid
    // The same as the print function
    virtual bool isValid() = 0;
    
    // Accesor for sequence data
    string getData() const;
};


//////              DNASequence class - represents a DNA sequence            //////
////// Valid characters: A (Adenine), T (Thymine), C (Cytosine), G (Guanine) //////

class DNASequence : public Sequence {
public:

    // Constructor: creates DNA sequence with given data
    DNASequence(const string& seq);

    // Destructor
    ~DNASequence();

    // Print the DNA sequence data and its length
    void print();
    
    // Check if DNA sequence contains only valid nucleotides (A, T, C, G)
    bool isValid();
};


//////           RNASequence class - represents an RNA sequence             //////
////// Valid characters: A (Adenine), U (Uracil), C (Cytosine), G (Guanine) //////

class RNASequence : public Sequence {
public:

    // Constructor: creates RNA sequence with given data
    RNASequence(const string& seq);

    // Destructor
    ~RNASequence();

    // Print the RNA sequence data and its length
    void print();
    
    // Check if RNA sequence contains only valid nucleotides (A, U, C, G)
    bool isValid();
};

//////                   ProteinSequence class - represents a protein (amino acid) sequence                //////
////// Valid characters: 20 standard amino acids (A, V, G, L, I, T, S, M, P, F, Y, W, Q, N, H, K, R, D, E) //////

class ProteinSequence : public Sequence {
public:

    // Constructor: creates protein sequence with given data
    ProteinSequence(const string& seq);

    // Destructor
    ~ProteinSequence();
    
    // Print the protein sequence data and its length
    void print();
    
    // Check if protein sequence contains only valid amino acids
    bool isValid();
};
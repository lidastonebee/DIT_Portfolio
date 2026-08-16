#include "Ribosome.h"

///////// ----------- Ribosome Class ----------- ///////////


// Convert RNA codon (3 nucleotides) to amino acid using the genetic code
// Returns single-letter amino acid code or special characters:
// '*' for STOP codons (UAA, UAG, UGA)
// '?' for unknown/invalid codons

char Ribosome::appendix(string codon) {
    // Alanine (A) - GCU, GCC, GCA, GCG
    if (codon == "GCU" || codon == "GCC" || codon == "GCA" || codon == "GCG") {
        return 'A';
    }
    // Arginine (R) - CGU, CGC, CGA, CGG, AGA, AGG
    if (codon == "CGU" || codon == "CGC" || codon == "CGA" || codon == "CGG" || codon == "AGA" || codon == "AGG") {
        return 'R';
    }
    // Asparagine (N) - AAU, AAC
    if (codon == "AAU" || codon == "AAC") {
        return 'N';
    }
    // Aspartic acid (D) - GAU, GAC
    if (codon == "GAU" || codon == "GAC") {
        return 'D';
    }
    // Cysteine (C) - UGU, UGC
    if (codon == "UGU" || codon == "UGC") {
        return 'C';
    }
    // Glutamic acid (E) - GAA, GAG
    if (codon == "GAA" || codon == "GAG") {
        return 'E';
    }
    // Glutamine (Q) - CAA, CAG
    if (codon == "CAA" || codon == "CAG") {
        return 'Q';
    }
    // Glycine (G) - GGU, GGC, GGA, GGG
    if (codon == "GGU" || codon == "GGC" || codon == "GGA" || codon == "GGG") {
        return 'G';
    }
    // Histidine (H) - CAU, CAC
    if (codon == "CAU" || codon == "CAC") {
        return 'H';
    }
    // Isoleucine (I) - AUU, AUC, AUA
    if (codon == "AUU" || codon == "AUC" || codon == "AUA") {
        return 'I';
    }
    // Leucine (L) - UUA, UUG, CUU, CUC, CUA, CUG
    if (codon == "UUA" || codon == "UUG" || codon == "CUU" || codon == "CUC" || codon == "CUA" || codon == "CUG") {
        return 'L';
    }
    // Lysine (K) - AAA, AAG
    if (codon == "AAA" || codon == "AAG") {
        return 'K';
    }
    // Methionine (M) - AUG
    if (codon == "AUG") {
        return 'M';
    }
    // Phenylalanine (F) - UUU, UUC
    if (codon == "UUU" || codon == "UUC") {
        return 'F';
    }
    // Proline (P) - CCU, CCC, CCA, CCG
    if (codon == "CCU" || codon == "CCC" || codon == "CCA" || codon == "CCG") {
        return 'P';
    }
    // Serine (S) - UCU, UCC, UCA, UCG, AGU, AGC
    if (codon == "UCU" || codon == "UCC" || codon == "UCA" || codon == "UCG" || codon == "AGU" || codon == "AGC") {
        return 'S';
    }
    // Threonine (T) - ACU, ACC, ACA, ACG
    if (codon == "ACU" || codon == "ACC" || codon == "ACA" || codon == "ACG") {
        return 'T';
    }
    // Tryptophan (W) - UGG
    if (codon == "UGG") {
        return 'W';
    }
    // Tyrosine (Y) - UAU, UAC
    if (codon == "UAU" || codon == "UAC") {
        return 'Y';
    }
    // Valine (V) - GUU, GUC, GUA, GUG
    if (codon == "GUU" || codon == "GUC" || codon == "GUA" || codon == "GUG") {
        return 'V';
    }
    // STOP codons - UAA, UAG, UGA (terminate translation)
    if (codon == "UAA" || codon == "UAG" || codon == "UGA") {
        return '*';
    }
    // Unknown or invalid codon
    return '?'; 
}

// Constructor with default name
// Also prints construction message
Ribosome::Ribosome(const string& Name) : name(Name) {
    cout << "A Ribosome named " << name << " was just constructed" << endl;
}

// Destructor: Print destruction message
Ribosome::~Ribosome() {
    cout << "Deleting Ribosome with name " << name << endl;
}

// Print information about the ribosome
void Ribosome::print() {
    cout << "Ribosome with name: " << name << endl;
}

// Translate RNA sequence to protein sequence
// Process:
// 1. Split RNA into codons (triplets of 3 nucleotides)
// 2. Convert each codon to its corresponding amino acid
// 3. Stop translation when encountering a STOP codon (*)
// 4. Ignore unknown codons (?)

ProteinSequence Ribosome::translation(RNASequence RNA) {
    string rna_sequence = RNA.getData();
    string protein_sequence = "";
    const size_t rna_length = rna_sequence.length();
    
    // Process RNA in triplets (codons)
    for (size_t i = 0; i + 3 <= rna_length; i += 3) {
        // Extract a codon (3 nucleotides)
        string codon = rna_sequence.substr(i, 3);
        
        // Convert codon to amino acid
        char amino_acid = appendix(codon);
        
        // STOP codon encountered - terminate translation
        if (amino_acid == '*') {
            break; 
        }
        
        // Skip unknown codons ('?')
        if (amino_acid != '?') {
            // Add valid amino acids to the protein sequence
            protein_sequence += amino_acid;
        }
    }
    
    return ProteinSequence(protein_sequence);
}


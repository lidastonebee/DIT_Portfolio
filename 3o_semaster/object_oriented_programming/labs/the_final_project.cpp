#include <iostream>
#include <string>
#include <vector>
#include <cstdlib> 
#include <ctime>   
using namespace std;

class Sequence {  
protected: 
    string data;
public:
    virtual void print() = 0; 
    int length() {
        return data.size();        
    }
    Sequence(const string& Data = "AUGGCCAUGGCGCCC") : 
    data(Data) {
        //cout << "A Sequence was just constructed " << endl;
    }
   virtual ~Sequence() {
        //cout << "Deleting Sequence: " << data << endl;
    }
    Sequence(const Sequence& s) : 
    data(s.data) {
        //cout << "A sequence was just created by copying ... " << endl;
    }
    virtual bool isValid() = 0;
};

class DNASequence : public Sequence {
public:
    DNASequence(const string& seq) :
    Sequence(seq) {
        cout << "A DNA Sequence was just constructed " << endl;
    }
    ~DNASequence() {
        cout << "Deleting DNA Sequence" << endl;
    }
    void print() {
        cout << "DNA sequence: " << data << endl;
        cout << "The length of the sequence is: " << length() << endl;
    }
    string getData() const{
        return data;
    }
    bool isValid() {
        int size = length();
        for (int i = 0; i < size; i++) {
            if ((data.at(i) ==  'A') || (data.at(i) ==  'C') || (data.at(i) ==  'G') || (data.at(i) ==  'T')) {
                continue;
            }
            return false;   
        }
        return true;
    }

};

class RNASequence : public Sequence {
public:
    RNASequence(const string& seq) :
    Sequence(seq) {
        cout << "A RNA Sequence was just constructed " << endl;
    }
    ~RNASequence() {
        cout << "Deleting RNA Sequence" << endl;
    }
    string getData() const { 
        return data; 
    }
    void print() {
        cout << "RNA sequence: " << data << endl;
        cout << "The length of the sequence is: " << length() << endl;
    }
    bool isValid() {
        int size = length();
        for (int i = 0; i < size; i++) {
            if ((data.at(i) ==  'A') || (data.at(i) ==  'C') || (data.at(i) ==  'G') || (data.at(i) ==  'U')) {
                continue;
            }
            return false;   
        }
        return true;
    }   

};

class ProteinSequence : public Sequence {
public:
    ProteinSequence(const string& seq) :
    Sequence(seq) {
        cout << "A Protein Sequence was just constructed " << endl;
    }
    ~ProteinSequence() {
        cout << "Deleting Protein Sequence" << endl;
    }
    void print() {
        cout << "Protein sequence: " << data << endl;
        cout << "The length of the sequence is: " << length() << endl;
    }
    bool isValid() {
        int size = length();
        for (int i = 0; i < size; i++) {
            if ((data.at(i) ==  'A') || (data.at(i) ==  'V') || (data.at(i) ==  'G') || (data.at(i) ==  'L') ||
                (data.at(i) ==  'I') || (data.at(i) ==  'T') || (data.at(i) ==  'S') || (data.at(i) ==  'M') ||
                (data.at(i) ==  'C') || (data.at(i) ==  'P') || (data.at(i) ==  'F') || (data.at(i) ==  'Y') ||
                (data.at(i) ==  'W') || (data.at(i) ==  'H') || (data.at(i) ==  'K') || (data.at(i) ==  'R') ||
                (data.at(i) ==  'D') || (data.at(i) ==  'E') || (data.at(i) ==  'N') || (data.at(i) ==  'Q')) {
                continue;
            }
            return false;   
        }
        return true;
    }     

};

class Gene {
private:
    DNASequence dnasequence;
public:
    Gene(const DNASequence& seq) :
    dnasequence(seq) {
        cout << "A Gene was just constructed " << endl;
    }
   ~Gene() {
        cout << "Deleting Gene" << endl;
    }
    void print() {
        dnasequence.print();
    }
    RNASequence transcription() {
        string rna_data = dnasequence.getData();
        int size = rna_data.length();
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
};

class Ribosomes {
private:
    string name;
    // Βοηθητική συνάρτηση για μετατροπή Codon -> Amino Acid (char)
    char codonToAminoAcid(string codon) {
        // Alanine (A)
        if (codon == "GCU" || codon == "GCC" || codon == "GCA" || codon == "GCG") {
            return 'A';
        }
        // Arginine (R)
        if (codon == "CGU" || codon == "CGC" || codon == "CGA" || codon == "CGG" || codon == "AGA" || codon == "AGG") {
            return 'R';
        }
        // Asparagine (N)
        if (codon == "AAU" || codon == "AAC") {
            return 'N';
        }
        // Aspartic acid (D)
        if (codon == "GAU" || codon == "GAC") {
            return 'D';
        }
        // Cysteine (C)
        if (codon == "UGU" || codon == "UGC") {
            return 'C';
        }
        // Glutamic acid (E)
        if (codon == "GAA" || codon == "GAG") {
            return 'E';
        }
        // Glutamine (Q)
        if (codon == "CAA" || codon == "CAG") {
            return 'Q';
        }
        // Glycine (G)
        if (codon == "GGU" || codon == "GGC" || codon == "GGA" || codon == "GGG") {
            return 'G';
        }
        // Histidine (H)
        if (codon == "CAU" || codon == "CAC") {
            return 'H';
        }
        // Isoleucine (I)
        if (codon == "AUU" || codon == "AUC" || codon == "AUA") {
            return 'I';
        }
        // Leucine (L)
        if (codon == "UUA" || codon == "UUG" || codon == "CUU" || codon == "CUC" || codon == "CUA" || codon == "CUG") {
            return 'L';
        }
        // Lysine (K)
        if (codon == "AAA" || codon == "AAG") {
            return 'K';
        }
        // Methionine (M)
        if (codon == "AUG") {
            return 'M';
        }
        // Phenylalanine (F)
        if (codon == "UUU" || codon == "UUC") {
            return 'F';
        }
        // Proline (P)
        if (codon == "CCU" || codon == "CCC" || codon == "CCA" || codon == "CCG") {
            return 'P';
        }
        // Serine (S)
        if (codon == "UCU" || codon == "UCC" || codon == "UCA" || codon == "UCG" || codon == "AGU" || codon == "AGC") {
            return 'S';
        }
        // Threonine (T)
        if (codon == "ACU" || codon == "ACC" || codon == "ACA" || codon == "ACG") {
            return 'T';
        }
        // Tryptophan (W)
        if (codon == "UGG") {
            return 'W';
        }
        // Tyrosine (Y)
        if (codon == "UAU" || codon == "UAC") {
            return 'Y';
        }
        // Valine (V)
        if (codon == "GUU" || codon == "GUC" || codon == "GUA" || codon == "GUG") {
            return 'V';
        }
        // STOP codons (Επιστρέφουμε ειδικό χαρακτήρα, π.χ. τελεία)
        if (codon == "UAA" || codon == "UAG" || codon == "UGA") {
            return '.';
        }
        return '?'; // Error case
    }
public: 
    Ribosomes(const string& Name = "Ribosome1") :
    name(Name) {
        cout << "A Ribosome was just constructed " << endl;
    }
   ~Ribosomes() {
        cout << "Deleting Ribosome with name " << name << endl;
    }  
    void print() {
        cout << "Ribosome with name: " << name << endl;
    }
    ProteinSequence translation(RNASequence RNA) {
        string rna_sequence = RNA.getData(); // Παίρνουμε την αλληλουχία
        string protein_sequence = ""; // Αρχικοποιούμε την πρωτεϊνική αλληλουχία
        
        // Διατρέχουμε το RNA ανά 3 χαρακτήρες
        for (int i = 0; i + 3 <= rna_sequence.length(); i += 3) {

            string codon = rna_sequence.substr(i, 3);
            
            char amino_acid = codonToAminoAcid(codon);
            
            // Αν βρούμε STOP (το σύμβολο '.' που βάλαμε πριν), σταματάμε τη μετάφραση
            if (amino_acid == '.') {
                break; 
            }
            
            // Αν δεν είναι άγνωστο (?), το προσθέτουμε
            if (amino_acid != '?') {
                protein_sequence += amino_acid;
            }
        }

        return ProteinSequence(protein_sequence);
    }
};

class Cytoplasm {
private:
    int L;
    vector<Ribosomes> ribosomes;
public:
    Cytoplasm(int L) : L(L) {
            cout << "A Cytoplasm was just constructed " << endl;
            for(int i = 0; i < L; i++) {
                ribosomes.push_back(Ribosomes("Ribosome_" + to_string(i)));
        }
    }
    ~Cytoplasm() {
        cout << "Deleting Cytoplasm" << endl;
    }
    void print() {
        cout << "Cytoplasm with " << L << " Ribosomes" << endl;
        for (int i = 0; i < L; i++) {
            ribosomes[i].print();
        }
    }
    int getRibosomesCount() {
        return L;
    }
    // Επιστρέφουμε αναφορά (&) για να πάρουμε το ΠΡΑΓΜΑΤΙΚΟ ριβόσωμα, όχι αντίγραφο
    Ribosomes& getRibosomeAt(int index) {
        return ribosomes[index];
    }   

}; 

class Genetic_Material {
private:    
    int K;
    vector<Gene> genes;
public:
    Genetic_Material(int K, vector<DNASequence> dna_sequences) : K(K) {
        for (int i = 0; i < K; i++) {
            Gene gene(dna_sequences[i]);
            genes.push_back(gene);
        }
        cout << " A Genetic Material was just constructed." << endl;
    }
    ~Genetic_Material() {
        cout << "Deleting Genetic Material" << endl;
    }
    void print() {
        cout << "Genetic Material with " << K << " Genes" << endl;
        for (int i = 0; i < K; i++) {
            genes[i].print();
        }
    }
    vector<RNASequence> transcription() {
        vector<RNASequence> rna_sequences;
        RNASequence rna("AUGGCCAUGGCGCCC"); 
        for (int i = 0; i < K; i++){
            rna = genes[i].transcription();
            rna_sequences.push_back(rna);
        }    
        return rna_sequences;
    }   

};

class Nucleus {
private:
    Genetic_Material DNA; 
public:
    Nucleus (int K, vector<DNASequence> dna_sequences) : DNA(K, dna_sequences) {
        cout << " A Nucleus was just constructed." << endl;
    }
    ~Nucleus() {
        cout << "Deleting Nucleus" << endl;
    }
    void print() {
        cout << "Nucleus containing Genetic Material:" << endl;
        DNA.print();
    }
    vector<RNASequence> transcription() {
        return DNA.transcription();
    }   
};

class Endoplasmic_Reticulum {
public:    
    Endoplasmic_Reticulum() {
        cout << " An Endoplasmic Reticulum was just constructed." << endl;
    }
    ~Endoplasmic_Reticulum() {
        cout << "Deleting Endoplasmic Reticulum" << endl;
    }
    void print() {
        cout << "Endoplasmic Reticulum" << endl;
    }
    // Η συνάρτηση παίρνει το RNA και μια αναφορά στο Κυτταρόπλασμα
    Ribosomes& transition(RNASequence& RNA, Cytoplasm& cytoplasm) {
        
        // 1. Βρίσκουμε πόσα ριβοσώματα υπάρχουν (L)
        int L = cytoplasm.getRibosomesCount();

        // 2. Επιλέγουμε τυχαία έναν δείκτη από 0 έως L-1
        int random_index = rand() % L;

        cout << "Endoplasmic Reticulum: Transporting RNA to Ribosome at index " << random_index << endl;

        // 3. Επιστρέφουμε το τυχαίο ριβόσωμα
        return cytoplasm.getRibosomeAt(random_index);
    }

};

class Cell {
private:     
    Nucleus nucleus;
    Endoplasmic_Reticulum endoplasmic_reticulum;
    Cytoplasm cytoplasm;
public:    
    Cell(int L, int K, vector<DNASequence> dna_sequences) : nucleus(K, dna_sequences), endoplasmic_reticulum(), cytoplasm(L) {    
        cout << "A Cell was just constructed" << endl;
    }
    ~Cell() {
        cout << "Deleting Cell" << endl;
    }
    void print() {
        cout << "Cell Structure:" << endl;
        nucleus.print();
        endoplasmic_reticulum.print();
        cytoplasm.print();
    }
    vector<RNASequence> getRNAs() {
        return nucleus.transcription();
    }
    vector<ProteinSequence> protein_synthesis() {
        vector<ProteinSequence> proteins;
        
        cout << "--- Starting Protein Synthesis Process ---" << endl;

        // 1. Μεταγραφή (transcription) στο Nucleus
        // Παίρνουμε όλα τα RNA που παρήγαγε ο πυρήνας
        vector<RNASequence> rna_sequences = nucleus.transcription();

        // 2. Για κάθε RNA που παρήχθη
        for (size_t i = 0; i < rna_sequences.size(); i++) {

            if (rna_sequences[i].isValid()) {
                cout << "RNA Sequence " << i + 1 << " is valid" << endl;
            } else {
                cout << "RNA Sequence " << i + 1 << " is NOT valid" << endl;
            }
            
            // 2.1 Μεταφορά RNA στο κατάλληλο Ribosome μέσω Endoplasmic Reticulum
            // Το ER διαλέγει τυχαία ένα ριβόσωμα από το κυτταρόπλασμα
            Ribosomes& ribosome = endoplasmic_reticulum.transition(rna_sequences[i], cytoplasm);
            
            // 2.2 Μετάφραση (Translation)
            // Το ριβόσωμα κάνει τη δουλειά και μας δίνει έτοιμη την Πρωτεΐνη
            ProteinSequence new_protein = ribosome.translation(rna_sequences[i]);
            
            // 3. Αποθήκευση της πρωτεΐνης στο vector
            proteins.push_back(new_protein);
            
            cout << "Protein " << i + 1 << " created" << endl;
        }

        return proteins;
    }

};

int main() {
    srand(time(NULL));    
    // θα δωθούν από τον χρήστη οι παράμετροι K, L, M
    int K, L, M;
    cout << "Please enter a number of DNA Sequences (K): " << endl;
    cin >> K;
    cout << "Please enter a number of Ribosomes (L): " << endl;
    cin >> L;
    cout << "Please enter a number of circles (M): " << endl;
    cin >> M;
    for (int i = 0; i < M; i++) {
        vector<DNASequence> dna_sequences;
        for (int j = 0; j < K; j++) {
            string dna_input;
            cout << "Please enter DNA Sequence: " << endl;
            cin >> dna_input;
            DNASequence dna_seq(dna_input);
            while (!dna_seq.isValid()) {
                cout << "Please enter again a DNA Sequence: " << endl;
                cin >> dna_input;
                dna_seq = DNASequence(dna_input);
            }
            dna_sequences.push_back(dna_seq);
        }
        // Δημιουργία κυττάρου
        // Πυρήνας που περιέχει K Γονίδια  καθένα με ένα έγκυρο DNA
        Cell cell(L, K, dna_sequences);
        vector<RNASequence> final_rnas = cell.getRNAs();
        vector<ProteinSequence> final_proteins = cell.protein_synthesis();
        cell.print();
        for (int i = 0; i < final_rnas.size(); i++) {
            if (final_rnas[i].isValid()) {
                cout << "The RNA Sequence is valid" << endl;
            } else {
                cout << "The RNA Sequence is NOT valid" << endl;
            }
        }
        for (int i = 0; i < final_proteins.size(); i++) {
            if (final_proteins[i].isValid()) {
                cout << "The Protein Sequence is valid" << endl;
            } else {
                cout << "The Protein Sequence is NOT valid" << endl;
            }
        }
    }
    return 0;
}


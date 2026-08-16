#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Protein {
private:
    string id;
    string name;
    string sequence;
public:
    Protein(string ID = "P001", string Name = "PTEN", string Sequence = "MTAIIKEIVSRNKRRYQEDGFDLDLTYIYPNIIAMGFPA") : 
    id(ID), name(Name), sequence(Sequence) {
        cout << "A Protein was just constructed " << endl;
    }
   ~Protein() {
        cout << "Deleting Protein with name " << name << endl;
    } 
    void describe() {
        cout << name << " " << id << "    " << sequence << endl;
    }
    int length() {
        return sequence.size();
    } 
};

class Sequence {  
protected:
    static int count; 
    string data;
public:
    void describe() {
        cout << "The sequence is: " << data << endl;
    }
    int length() {
        return data.size();        
    }
    Sequence(string Data = "AUGGCCAUGGCGCCC") : 
    data(Data) {
        cout << "A Sequence was just constructed " << endl;
        count++;
    }
   ~Sequence() {
        cout << "Deleting Sequence: " << data << endl;
        count--;
    }
    Sequence(const Sequence& s) : 
    data(s.data) {
        cout << "A sequence was just created by copying ... " << endl;
    }
    static int getCount() {
        return count;
    }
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
    void describe() {
        cout << "DNA sequence: " << endl;
        Sequence::describe();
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
    void describe() {
        cout << "RNA sequence: " << endl;
        Sequence::describe();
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
    void describe() {
        cout << "Protein sequence: " << endl;
        Sequence::describe();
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

class Isoform {
private:
    RNASequence  rnasequence;
    string id;
    string name;
public:
    Isoform(const RNASequence& seq, string ID = "IS001", string Name = "ISOFORM") :
    rnasequence(seq), id(ID), name(Name) {
        cout << "A Isoform was just constructed " << endl;
    }
    ~Isoform() {
        cout << "Deleting Isoform with name " << name << endl;
    }
    void describe() {
        cout << name << " " << id << "    " << endl;
        rnasequence.describe();
    }


};

class Gene {
private:
    string id;
    string name;
    int chrom, start, end;
    char strand;
    vector<Isoform> isoforms;
public:
    Gene(string ID = "G001", string Name = "GTEN", int Chrom = 21, int Start = 458975621, int End = 632514859, char Strand = '+') : 
    id(ID), name(Name), chrom(Chrom), start(Start), end(End), strand(Strand) {
        cout << "A Gene was just constructed " << endl;
    }
   ~Gene() {
        cout << "Deleting Gene with name " << name << endl;
    }
    void addIsoform(const Isoform& p) {
        isoforms.push_back(p);
    }
    void describe() {
        cout << name << " " << id << " (chr" << chrom << ":" << start << "-" << end << ", " << strand << " strand)." << endl;
        int size = isoforms.size();
        for (int i = 0; i < size; i++) {
            cout << " --- Inside the Gene --- " << endl;
            isoforms.at(i).describe();
        }
    }
};

int Sequence::count = 0;


int main() {
    DNASequence dnaseq1("ACTGGAGAAA");
    RNASequence rnaseq1("ACCUGGGAU");
    ProteinSequence prtseq1("ATFRATFR");
    DNASequence dnaseq2("ACUTGGGG");
    RNASequence rnaseq2("ACTGACCT");
    ProteinSequence prtseq2("BBBBBB");
    prtseq1.describe();
    cout << " The lenght of the first DNA is: " << dnaseq1.length() << endl;
    cout << " The first RNA is: " << rnaseq1.isValid() << endl;
    cout << " The second Protein is: " << prtseq2.isValid() << endl;
    int number = Sequence::getCount();
    cout << " Number of sequence: " << number << endl;
    Gene g1;
    Isoform iso1(rnaseq1);
    g1.addIsoform(iso1);
    Isoform iso2(rnaseq2);
    g1.addIsoform(iso2);
    g1.describe();
    return 0;
}


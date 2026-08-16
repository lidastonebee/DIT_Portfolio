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
    Protein(const string& ID = "P001", const string& Name = "PTEN", const string& Sequence = "MTAIIKEIVSRNKRRYQEDGFDLDLTYIYPNIIAMGFPA") : 
    id(ID), name(Name), sequence(Sequence) {
        cout << "A Protein was just constructed " << endl;
    }
   ~Protein() {
        cout << "Deleting Protein with name " << name << endl;
    } 
    void describe() const {
        cout << name << " " << id << "    " << sequence << endl;
    }
    int length() const {
        return sequence.size();
    } 
};

class Sequence {  
protected:
    static int count; 
    string data;
public:
    virtual void describe() const = 0; 
    int length() const {
        return data.size();        
    }
    Sequence(const string& Data = "AUGGCCAUGGCGCCC") : 
    data(Data) {
        cout << "A Sequence was just constructed " << endl;
        count++;
    }
   virtual ~Sequence() {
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
    virtual bool isValid() const = 0;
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
    void describe() const override {
        cout << "DNA sequence: " << DNASequence::data << endl;
    }
    bool isValid() const override {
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
    void describe() const override {
        cout << "RNA sequence: " << RNASequence::data << endl;
    }
    bool isValid() const override {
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
    void describe() const override {
        cout << "Protein sequence: " << ProteinSequence::data << endl;
    }
    bool isValid() const override {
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
    void describe() const {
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
    Gene(const string& ID = "G001", const string& Name = "GTEN", int Chrom = 21, int Start = 458975621, int End = 632514859, char Strand = '+') : 
    id(ID), name(Name), chrom(Chrom), start(Start), end(End), strand(Strand) {
        cout << "A Gene was just constructed " << endl;
    }
   ~Gene() {
        cout << "Deleting Gene with name " << name << endl;
    }
    void addIsoform(const Isoform& p) {
        isoforms.push_back(p);
    }
    void describe() const {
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
    RNASequence rnaseq1("ACCUGGGAU");
    RNASequence rnaseq2("ACTGACCT");    
    Sequence* s1 = new DNASequence("ACGTACGT");
    Sequence* s2 = new RNASequence("AUGGCUAG");
    Sequence* s3 = new ProteinSequence("MTAPQL");
    vector<Sequence*> seq;
    seq.push_back(s1);
    seq.push_back(s2);
    seq.push_back(s3);
    int size = seq.size();
    for (int i = 0; i < size; i++) {
        seq[i]->describe();
        seq[i]->length();
        seq[i]->isValid();
    }
    delete s1;
    delete s2;
    delete s3;
    Gene g1;
    Isoform iso1(rnaseq1);
    g1.addIsoform(iso1);
    Isoform iso2(rnaseq2);
    g1.addIsoform(iso2);
    g1.describe();
    return 0;
}


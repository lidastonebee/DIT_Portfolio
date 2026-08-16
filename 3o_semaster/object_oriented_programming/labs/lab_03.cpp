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
private:
    string type;
    string data;
public:
    void describe() {
        cout << "The type of the sequence is: "<< type << " and the sequence itself is: " << data << endl;
    }
    int length() {
        return data.size();        
    }
    Sequence(string Type = "DNA", string Data = "AUGGCCAUGGCGCCC") : 
    type(Type), data(Data) {
        cout << "A Sequence was just constructed " << endl;
    }
   ~Sequence() {
        cout << "Deleting Sequence: " << type << " " << data << endl;
   }
};

class Isoform {
private:
    Sequence sequence;
    string id;
    string name;
public:
    Isoform( Sequence seq, string ID = "IS001", string Name = "ISOFORM") :
    sequence(seq), id(ID), name(Name) {
        cout << "A Isoform was just constructed " << endl;
    }
    ~Isoform() {
        cout << "Deleting Isoform with name " << name << endl;
    }
    void describe() {
        cout << name << " " << id << "    " << endl;
        sequence.describe();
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

int main() {
    Gene g1;
    Sequence seq1;
    cout << "The lenght of the first sequence is: " <<seq1.length() << endl;
    Sequence seq2("RNA", "GAGUAUGGCCAUGGCGCCC");
    Isoform* pp = new Isoform (seq1);
    g1.addIsoform(*pp);
    pp = new Isoform(seq2);
    g1.addIsoform(*pp);
    g1.describe();
    delete pp;
    return 0;
}


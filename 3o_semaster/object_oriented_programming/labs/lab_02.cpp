#include <iostream>
#include <string>
#include <vector>
using namespace std;

int protein_count = 0, gene_count = 0;

class Protein {
private:
    string id;
    string name;
    string sequence;
public:
    Protein(string ID = "P001", string Name = "PTEN", string Sequence = "MTAIIKEIVSRNKRRYQEDGFDLDLTYIYPNIIAMGFPA") : 
    id(ID), name(Name), sequence(Sequence) {
        cout << "A Protein was just constructed " << endl;
        protein_count++;
    }
   ~Protein() {
        cout << "Deleting Protein with name " << name << endl;
        protein_count--;
   } 
    void describe();
    int length(); 
};



class Gene {
private:
    string id;
    string name;
    int chrom, start, end;
    char strand;
    vector<Protein> proteins;
public:
    Gene(string ID = "G001", string Name = "GTEN", int Chrom = 21, int Start = 458975621, int End = 632514859, char Strand = '+') : 
    id(ID), name(Name), chrom(Chrom), start(Start), end(End), strand(Strand) {
        cout << "A Gene was just constructed " << endl;
        gene_count++;
    }
   ~Gene() {
        cout << "Deleting Gene with name " << name << endl;
        gene_count--;
    }
    void add_protein(const Protein& p) {
        proteins.push_back(p);
    }
    void describe();
};

int main() {
    Gene g1;
    Gene g2("G002", "GOPI", 17, 858975621, 932514859, '-');
    cout << "Number of Genes in main " << gene_count << endl;
    Protein p1;
    Protein p2("P002", "PKON", "KTAIIKEIVSRNKRRYQEDGFDLDLTYIYPNIIAMGFPA");
    cout << "Number of Proteins in main " << protein_count << endl;
    vector<Protein> many_proteins;
    vector<Gene> many_gene;
    many_proteins.push_back(p1);
    many_proteins.push_back(p2);
    many_proteins.push_back(Protein ("P003", "PDFR", "KTAIIKEIVSRNNPORYQEDGFDLDLTYIYPNIIAMGFPA"));
    many_gene.push_back(g1);
    many_gene.push_back(g2);
    many_gene.push_back(Gene ("G003", "GBVC", 8, 598623487, 263597841, '+'));
    vector<Protein*> other_proteins;
    Protein* pp = new Protein("P004", "POIU", "MMKAIIKEIVSRNKRRYQEDGFDLDLTYIYPNIIAMGFPA");
    other_proteins.push_back(pp);
    other_proteins.push_back(new Protein("P005", "PAQW", "MVKMDKSELVQKAKLAEQAERYDDMAAAMKAVTEQGHELSNEERNLLSVAYKNV"));
    cout << "Number of Proteins in vector: " << many_proteins.size() << endl; 
    cout << "Number of Genes in vector: " << many_gene.size() << endl; 
    cout << "Number of Proteins in dynamically allocated protein-vector: " << other_proteins.size() << endl;
    p1.describe();
    int size1 = p1.length();
    cout << "The lenght of the first protein is: " << size1 << endl;
    g1.describe();
    while (!other_proteins.empty()) {
        delete other_proteins.back();
        other_proteins.pop_back();
    }
    other_proteins.clear();
    Protein* n_p = new Protein("P006","PVXK","MVKMDKSELVQKAKLAEQAERKAVTEQGHELSNEERNLLSVAYKNV");
    Gene g4("G004", "GRZP", 10, 158965621, 232514741, '-');
    g4.add_protein(*n_p); 
    delete n_p;
    return 0;
}


void Gene::describe()
{
    cout << name << " " << id << " (chr" << chrom << ":" << start << "-" << end << ", " << strand << " strand)." << endl;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

int Protein::length()
{
    return sequence.size();
}

void Protein::describe()
{
    cout << name << " " << id << "    " << sequence << endl;

}

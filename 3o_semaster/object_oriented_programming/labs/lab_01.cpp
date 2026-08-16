#include <iostream>
#include <cstring>
using namespace std;

class Gene {
private:
    char* id;
    char* name;
    int chrom, start, end;
    char strand;
public:
    void set_name(const char*);
    void set_id(const char*);
    char* get_name() const;
    char* get_id() const;
    void set_pos(int, int, int);
    void get_pos(int&, int&, int&);
    void set_strand(char);
    void get_strand(char&); 
    void describe();
};

class Protein {
private:
    char* id;
    char* name;
    char* sequence;
public:
    void set_name(const char*);
    void set_id(const char*);
    void set_sequence(const char*);
    char* get_name() const;
    char* get_id() const;
    char* get_sequence() const; 
    void describe();
    int length(); 
};

int main() {
    Gene g1, g2;
    Protein p1, p2;
    char* p1_id;
    char* p2_id;
    char* p1_name;
    char* p2_name;
    char* p1_sequence;
    char* p2_sequence;
    p1.set_id("P001");
    p1.set_name("PTEN");
    p1.set_sequence("MTAIIKEIVSRNKRRYQEDGFDLDLTYIYPNIIAMGFPA");
    p1.describe();
    p2.set_id("P002");
    p2.set_name("PTEN");
    p2.set_sequence("NBAILTIVSRNEERUYMKFDLDLTYIYPNDKAPOF");
    p2.describe();
    p1_name = p1.get_name();
    p1_id = p1.get_id();
    p1_sequence = p1.get_sequence();
    int size1 = p1.length();
    cout << "The lenght of the first protein is: " << size1 << endl;
    p2_name = p2.get_name();
    p2_id = p2.get_id();
    p2_sequence = p2.get_sequence();
    int size2 = p2.length();
    cout << "The lenght of the second protein is: " << size2 << endl;
    char* g1_id;
    char* g1_name;
    int g1_chrom, g1_start, g1_end;
    char g1_strand;
    char* g2_id;
    char* g2_name;
    int g2_chrom, g2_start, g2_end;
    char g2_strand;
    g1.set_id("G001");
    g1.set_name("GTEN");
    g1_name = g1.get_name();
    g1_id = g1.get_id();
    g1.set_pos(5, 458975621, 632514859);
    g1.get_pos(g1_chrom, g1_start, g1_end);
    g1.set_strand('+');
    g1.get_strand(g1_strand);
    g1.describe();
    g2.set_id("G002");
    g2.set_name("GTEN");
    g2_name = g2.get_name();
    g2_id = g2.get_id();
    g2.set_pos(12, 962458113, 62597497);
    g2.get_pos(g2_chrom, g2_start, g2_end);
    g2.set_strand('-');
    g2.get_strand(g2_strand);
    g2.describe();
    return 0;
}

void Gene::set_name(const char* nam)
{
    name = new char[strlen(nam)+1];
    strcpy(name,nam);
}

void Gene::set_id(const char* i)
{
    id = new char[strlen(i)+1];
    strcpy(id,i);
}

char* Gene::get_name() const
{
return name;
}

char* Gene::get_id() const
{
return id;
}

void Gene::set_pos(int i, int j, int k)
{
   chrom  = i;
   start = j;
   end = k;
}

void Gene::get_pos(int& i, int& j, int& k)
{
   i = chrom;
   j = start;
   k = end;
}

void Gene::set_strand(char c)
{
   strand  = c;
}

void Gene::get_strand(char& c)
{
   c  = strand;
}

void Gene::describe()
{
    cout << name << " " << id << " (chr" << chrom << ":" << start << "-" << end << ", " << strand << " strand)." << endl;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

int Protein::length()
{
    int size = strlen(this->sequence);
    return size;
}


void Protein::set_name(const char* nam)
{
    name = new char[strlen(nam)+1];
    strcpy(name,nam);
}

void Protein::set_id(const char* i)
{
    id = new char[strlen(i)+1];
    strcpy(id,i);
}

void Protein::set_sequence(const char* seq)
{
    sequence = new char[strlen(seq)+1];
    strcpy(sequence,seq);
}

char* Protein::get_name() const
{
return name;
}

char* Protein::get_id() const
{
return id;
}

char* Protein::get_sequence() const
{
return sequence;
}

void Protein::describe()
{
    cout << name << " " << id << "    " << sequence << endl;

}

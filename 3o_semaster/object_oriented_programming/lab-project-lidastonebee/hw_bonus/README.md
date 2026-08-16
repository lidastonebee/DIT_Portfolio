# Object-Oriented Programming Laboratory Project

## Table of Contents
- [Student Information](#student-information)
- [Compilation and Execution](#compilation-and-execution)
- [Methodology](#methodology)

## Student Information

**Name**: *Amaryllis Papoutsa*

**Student ID**: *1115202400159*

## Compilation and Execution

In order to compile our program, we have to run the following command manually.

```bash
g++ -I include main.cpp modules/*.cpp -o ooplabproj_2025
```
We can also add some flags for warnings and optimization.
```bash
g++ -Wall -Wextra -O2 -I include main.cpp modules/*.cpp -o ooplabproj_2025
```

So as to run the executable program, we run the command:
```bash
./ooplabproj_2025
```

If we would like to clean the build artifact, we run:
```bash
rm -f ooplabproj_2025
```

## Methodology

We start managing the project by dividing the program into classes, but for even better management, we split it into smaller files, each containing a set of classes according to their category.

We emphasize that each `.cpp` file in the `modules` subfolder, where the implementation of specific classes is done, has a corresponding header file `.h` in the `include` subfolder, which contains a simple declaration of the data members and methods of each class.

The `Cell.cpp` file contains constructors and destructors of the `Cell` class and some other helper functions, such as `print()`, `getRNAs()` and `protein_synthesis()`.

In the protein synthesis method we perform the following steps:
- Transcription of gene DNA into RNA
- Transfer of each produced RNA to a random ribosome
- Translation in that specific ribosome to produce a protein
- Return to the second step until all produced RNAs are transferred
- Return the generated `vector` with all the proteins that have been created so far

The following files are constructed in a similar way:

`Cyto_Endo.cpp`: for the cytoplasm and endoplasmic reticulum

`Gene.cpp`: for genes, genetic material and the nucleus

`Ribosome.cpp`: for ribosomes

`Sequence.cpp`: for DNA, RNA and protein sequences

It is worth mentioning that the `transcription()` method starts from nucleus transcription, continues with genetic material transcription and ends with gene transcription. So each method internally calls the next one, resulting in the final product being a `vector` of `RNASequence` that the nucleus will return.

In the `Sequence.cpp` file we have some functions as `pure virtual`, since we are not interested in constructing an object from this specific class, but rather to create subclasses that each use their own method inherited from the "parent class". Additionally, we use the `const` reference because practically we only retrieve the data without modifying it. And of course we include the copy constructor and assignment operator.

We should emphasize that in the `Cyto_Endo.cpp` file, some methods have been created which return a reference to a ribosome, `Ribosome&`, and also use other references as arguments, in order to avoid creating additional objects.

Now for the transfer function, `transition()`, the RNA sequence reference argument has been added only for completeness and more realistic simulation, because in reality in the transfer process we transfer an RNA sequence to a random ribosome. This random transfer is done with the help of the `rand()` function, so essentially through the cytoplasm reference we get as an argument, we retrieve the number of ribosomes and then one of the L ribosomes is randomly selected with the following division:
```c++
int random_i = rand() % L;
```
and thus we find the index of a random ribosome from the `vector` of ribosomes. Through the cytoplasm we have direct access to the ribosomes from the nucleus.

In the `Ribosome.cpp` file we have the `appendix()` function that maps each triplet of ribonucleotides to an amino acid.

Each ribosome is represented by a name that is essentially a string `Ribosome_` concatenated with a number, which is the incremental number of the total ribosomes that exist.

In the translation method on the other hand, we take an RNA sequence, split it into triplets and find the amino acid that corresponds to each one. We concatenate the amino acids and finally create a protein sequence.

Finally, in the `main.cpp` file we create objects of the aforementioned classes and check the proper functioning of the program. 
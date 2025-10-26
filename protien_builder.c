#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    char codon[4];  // 3 letters + null terminator
    char amino;     // single-letter amino acid code
} CodonMap;
CodonMap genetic_code[] = {
    {"UUU",'F'}, {"UUC",'F'},
    {"UUA",'L'}, {"UUG",'L'}, {"CUU",'L'}, {"CUC",'L'}, {"CUA",'L'}, {"CUG",'L'},
    {"AUU",'I'}, {"AUC",'I'}, {"AUA",'I'},
    {"AUG",'M'}, // Start codon
    {"GUU",'V'}, {"GUC",'V'}, {"GUA",'V'}, {"GUG",'V'},

    {"UCU",'S'}, {"UCC",'S'}, {"UCA",'S'}, {"UCG",'S'},
    {"AGU",'S'}, {"AGC",'S'},

    {"CCU",'P'}, {"CCC",'P'}, {"CCA",'P'}, {"CCG",'P'},
    {"ACU",'T'}, {"ACC",'T'}, {"ACA",'T'}, {"ACG",'T'},
    {"GCU",'A'}, {"GCC",'A'}, {"GCA",'A'}, {"GCG",'A'},

    {"UAU",'Y'}, {"UAC",'Y'},
    {"UAA",'*'}, {"UAG",'*'}, // Stop codons
    {"CAU",'H'}, {"CAC",'H'},
    {"CAA",'Q'}, {"CAG",'Q'},
    {"AAU",'N'}, {"AAC",'N'},
    {"AAA",'K'}, {"AAG",'K'},
    {"GAU",'D'}, {"GAC",'D'},
    {"GAA",'E'}, {"GAG",'E'},

    {"UGU",'C'}, {"UGC",'C'},
    {"UGA",'*'}, // Stop codon
    {"UGG",'W'},

    {"CGU",'R'}, {"CGC",'R'}, {"CGA",'R'}, {"CGG",'R'},
    {"AGA",'R'}, {"AGG",'R'},
    {"GGU",'G'}, {"GGC",'G'}, {"GGA",'G'}, {"GGG",'G'}
};
int genetic_code_size = sizeof(genetic_code)/sizeof(CodonMap);

void show_progress(const char *type, long current, long total) {
    printf("\rProcessed %s: %ld/%ld",type, current, total);
    fflush(stdout); // make sure it prints immediately
}

int main() {
    srand(time(NULL));
    char type[10];
    bool random_sequence = true;
    char sequence[1000001];
    char rna[1000001];
    int length;
    if (random_sequence == false){
        printf("Please entee the geneic sequence you need to pair:\n");
        scanf("%s", sequence);
    } else {
        printf("Enter length of the random sequence:\n");
        scanf("%d", &length);
        for (int i = 0; i < length; i++) {
            int r = rand() % 4;
            if (r == 0) {
                sequence[i] = 'A';
            } else if (r == 1) {
                sequence[i] = 'T';
            } else if (r == 2) {
                sequence[i] = 'C';
            } else if (r == 3) {
                sequence[i] = 'G';
            }
        }
    }
    sequence[length] = '\0';
    int length1 = strlen(sequence);
    strcpy(type, "RNA");
    
    for (int i = 0; sequence[i] != '\0'; i++) {
        if (sequence[i]=='A'){
            rna[i] = 'U';
        } else if (sequence[i]=='T'){
            rna[i] = 'A';
        } else if (sequence[i]=='C'){
            rna[i] = 'G';
        } else if (sequence[i]=='G'){
            rna[i] = 'C';
        } else {
            printf("Error");
            return 1;
        }
        if (i % 1 == 0 || i == length1) {
            show_progress(type ,i+1, length1);
        }
        //printf("%c", sequence[i]);
        //printf("-");
        //printf("-");
        //printf("%c\n", matched_sequence[i]);
    }
    rna[length1] = '\0';
    printf("\n");
    strcpy(type, "Codons");
    int num_codons = length1 / 3;
    char **codons = malloc(num_codons * sizeof(char*));
    for (int i = 0; i < num_codons; i++) {
        codons[i] = malloc(4 * sizeof(char));
        strncpy(codons[i], rna + i*3, 3);
        codons[i][3] = '\0';
        if (i % 1 == 0 || i == length1) {
            show_progress(type ,i+1, num_codons);
        }
    }
    char amino_acids[num_codons + 1];
    amino_acids[num_codons] = '\0';
    printf("\n");
    strcpy(type, "Amino acids"); // +1 for null terminator
    for (int i = 0; i < num_codons; i++) {
        amino_acids[i] = '?'; // default unknown
        for (int j = 0; j < genetic_code_size; j++) {
            if (strcmp(codons[i], genetic_code[j].codon) == 0) {
                amino_acids[i] = genetic_code[j].amino;
                break;
            }
            if (i % 1 == 0 || i == length1) {
                show_progress(type ,i+1, num_codons);
            }
        }
    }
    for (int i = 0; i < num_codons; i++) {
        free(codons[i]);
    }
    free(codons);
    printf("\n%s\n%s\n", sequence, rna);
    return 0;
}
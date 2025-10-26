#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>
void show_progress(long current, long total) {
    printf("\rProcessed: %ld/%ld", current, total);
    fflush(stdout); // make sure it prints immediately
}

int main() {
    srand(time(NULL));
    bool random_sequence = true;
    char sequence[1000001];
    char matched_sequence[1000001];
    if (random_sequence == false){
        printf("Please entee the geneic sequence you need to pair:\n");
        scanf("%s", sequence);
    } else {
        int length;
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
    printf("Processing:\n[");
    int length1 = strlen(sequence);
    for (int i = 0; sequence[i] != '\0'; i++) {
        if (sequence[i]=='A'){
            matched_sequence[i] = 'T';
        } else if (sequence[i]=='T'){
            matched_sequence[i] = 'A';
        } else if (sequence[i]=='C'){
            matched_sequence[i] = 'G';
        } else if (sequence[i]=='G'){
            matched_sequence[i] = 'C';
        } else {
            printf("Error");
            return 1;
        }
        if (i % 1 == 0 || i == length1) {
            show_progress(i, length1);
        }
        //printf("%c", sequence[i]);
        //printf("-");
        //printf("-");
        //printf("%c\n", matched_sequence[i]);
    }
    printf("]\n%s\n%s\n", sequence, matched_sequence);
    return 0;
}
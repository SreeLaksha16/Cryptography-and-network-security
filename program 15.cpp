

#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX 1024


double engfreq[26] = {
    8.167, 1.492, 2.782, 4.253, 12.702,
    2.228, 2.015, 6.094, 6.966, 0.153,
    0.772, 4.025, 2.406, 6.749, 7.507,
    1.929, 0.095, 5.987, 6.327, 9.056,
    2.758, 0.978, 2.360, 0.150, 1.974, 0.074
};


double score_text(const char *txt) {
    int count[26] = {0};
    int total = 0;

    for (int i = 0; txt[i]; i++) {
        if (isalpha((unsigned char)txt[i])) {
            count[toupper(txt[i]) - 'A']++;
            total++;
        }
    }
    if (total == 0) return -1e9;  

    double score = 0.0;
    for (int i = 0; i < 26; i++) {
        double f = (double)count[i] * 100.0 / total;
        score -= (f - engfreq[i]) * (f - engfreq[i]);  
    }
    return score;
}


void decrypt_shift(const char *cipher, char *out, int shift) {
    for (int i = 0; cipher[i]; i++) {
        if (isalpha((unsigned char)cipher[i])) {
            char base = isupper(cipher[i]) ? 'A' : 'a';
            out[i] = (cipher[i] - base - shift + 26) % 26 + base;
        } else {
            out[i] = cipher[i];
        }
    }
    out[strlen(cipher)] = '\0';
}

typedef struct {
    int shift;
    double score;
    char text[MAX];
} Result;

int cmp(const void *a, const void *b) {
    double s1 = ((Result*)a)->score;
    double s2 = ((Result*)b)->score;
    if (s2 > s1) return 1;
    if (s2 < s1) return -1;
    return 0;
}

int main(void) {
    char cipher[MAX];
    Result results[26];
    int topN;

    printf("Enter ciphertext:\n");
    fgets(cipher, MAX, stdin);

    printf("How many top plaintexts should I show? ");
    scanf("%d", &topN);
    if (topN > 26) topN = 26;

   
    for (int shift = 0; shift < 26; shift++) {
        decrypt_shift(cipher, results[shift].text, shift);
        results[shift].shift = shift;
        results[shift].score = score_text(results[shift].text);
    }

    
    qsort(results, 26, sizeof(Result), cmp);

    printf("\n=== TOP %d MOST LIKELY PLAINTEXTS ===\n", topN);
    for (int i = 0; i < topN; i++) {
        printf("\nRank %d  (Shift = %d)\n", i+1, results[i].shift);
        printf("Plaintext: %s\n", results[i].text);
    }

    return 0;
}


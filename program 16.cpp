#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 5000

/* English frequency order */
char english_order[] = "ETAOINSHRDLCUMWFGYPBVKJXQZ";

typedef struct {
    char plaintext[MAX];
    double score;
} Result;

void count_freq(const char *text, int freq[26]) {
    int i;
    for (i = 0; i < 26; i++)
        freq[i] = 0;

    for (i = 0; text[i] != '\0'; i++) {
        char c = text[i];
        if (isalpha((unsigned char)c)) {
            c = toupper(c);
            freq[c - 'A']++;
        }
    }
}

void sort_letters_by_freq(int freq[26], int order[26]) {
    int i, j;

    for (i = 0; i < 26; i++)
        order[i] = i;

    for (i = 0; i < 26; i++) {
        for (j = i + 1; j < 26; j++) {
            if (freq[order[j]] > freq[order[i]]) {
                int temp = order[i];
                order[i] = order[j];
                order[j] = temp;
            }
        }
    }
}

void build_map(char map[26], int order[26], int shift) {
    int i;
    for (i = 0; i < 26; i++) {
        int cipher_letter = order[i];
        map[cipher_letter] = english_order[(i + shift) % 26];
    }
}

void decrypt_with_map(const char *cipher, char *plain, char map[26]) {
    int i;
    for (i = 0; cipher[i] != '\0'; i++) {
        char c = cipher[i];
        if (isalpha((unsigned char)c)) {
            char u = toupper(c);
            char p = map[u - 'A'];
            if (isupper(c))
                plain[i] = p;
            else
                plain[i] = tolower(p);
        } else {
            plain[i] = c;
        }
    }
    plain[i] = '\0';
}

int compare_results(const void *a, const void *b) {
    double s1 = ((Result*)a)->score;
    double s2 = ((Result*)b)->score;
    if (s2 > s1) return 1;
    if (s2 < s1) return -1;
    return 0;
}

int main() {
    char cipher[MAX];
    int freq[26];
    int order[26];
    Result results[26];
    int topN;
    int i;

    printf("Enter ciphertext:\n");
    fgets(cipher, MAX, stdin);

    printf("How many top plaintexts (1-26)? ");
    scanf("%d", &topN);
    if (topN < 1) topN = 1;
    if (topN > 26) topN = 26;

    count_freq(cipher, freq);
    sort_letters_by_freq(freq, order);

    for (i = 0; i < 26; i++) {
        char map[26];
        build_map(map, order, i);
        decrypt_with_map(cipher, results[i].plaintext, map);

        /* simple scoring heuristic (more spaces = more likely text) */
        results[i].score = 0;
        {
            int j;
            for (j = 0; results[i].plaintext[j] != '\0'; j++) {
                if (results[i].plaintext[j] == ' ')
                    results[i].score += 1.0;
            }
        }
    }

    qsort(results, 26, sizeof(Result), compare_results);

    printf("\nTop %d guesses:\n", topN);
    for (i = 0; i < topN; i++) {
        printf("\nRank %d:\n", i + 1);
        printf("%s\n", results[i].plaintext);
    }

    return 0;
}



#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define SIZE 5
#define MAXTEXT 4096


void build_table(const char *key, char table[SIZE][SIZE]) {
    int used[26] = {0};
    int r = 0, c = 0;

    
    for (size_t i = 0; key[i] != '\0'; ++i) {
        if (!isalpha((unsigned char)key[i])) continue;
        char ch = toupper((unsigned char)key[i]);
        if (ch == 'J') ch = 'I';
        int idx = ch - 'A';
        if (!used[idx]) {
            used[idx] = 1;
            table[r][c] = ch;
            c++;
            if (c == SIZE) { c = 0; r++; }
        }
    }

   
    for (char ch = 'A'; ch <= 'Z' && r < SIZE; ++ch) {
        if (ch == 'J') continue;
        int idx = ch - 'A';
        if (!used[idx]) {
            used[idx] = 1;
            table[r][c] = ch;
            c++;
            if (c == SIZE) { c = 0; r++; }
        }
    }
}


void find_pos(char table[SIZE][SIZE], char ch, int *row, int *col) {
    if (ch == 'J') ch = 'I';
    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) {
            if (table[r][c] == ch) {
                *row = r; *col = c;
                return;
            }
        }
    }
    
    *row = -1; *col = -1;
}


void clean_text(const char *in, char *out) {
    size_t j = 0;
    for (size_t i = 0; in[i] != '\0'; ++i) {
        if (isalpha((unsigned char)in[i])) {
            char ch = toupper((unsigned char)in[i]);
            if (ch == 'J') ch = 'I';
            out[j++] = ch;
        }
    }
    out[j] = '\0';
}


void playfair_decrypt(const char *ct, char table[SIZE][SIZE], char *pt) {
    size_t n = strlen(ct);
    size_t p = 0;
    for (size_t i = 0; i + 1 < n; i += 2) {
        char a = ct[i], b = ct[i+1];
        int ra, ca, rb, cb;
        find_pos(table, a, &ra, &ca);
        find_pos(table, b, &rb, &cb);

        if (ra == rb) {
            
            int ca2 = (ca + SIZE - 1) % SIZE;
            int cb2 = (cb + SIZE - 1) % SIZE;
            pt[p++] = table[ra][ca2];
            pt[p++] = table[rb][cb2];
        } else if (ca == cb) {
           
            int ra2 = (ra + SIZE - 1) % SIZE;
            int rb2 = (rb + SIZE - 1) % SIZE;
            pt[p++] = table[ra2][ca];
            pt[p++] = table[rb2][cb];
        } else {
            
            pt[p++] = table[ra][cb];
            pt[p++] = table[rb][ca];
        }
    }
    pt[p] = '\0';
}

int main(void) {
    char key[256];
    char raw_ct[MAXTEXT];
    char ct[MAXTEXT];
    char pt[MAXTEXT];
    char table[SIZE][SIZE];

    printf("Enter keyword (letters only), e.g. CIPHER:\n> ");
    if (!fgets(key, sizeof(key), stdin)) return 0;
    key[strcspn(key, "\r\n")] = '\0';

    if (strlen(key) == 0) {
        printf("Empty key. Exiting.\n");
        return 0;
    }

    printf("\nEnter ciphertext (can include spaces/punctuation). End with newline:\n> ");
    if (!fgets(raw_ct, sizeof(raw_ct), stdin)) return 0;
    raw_ct[strcspn(raw_ct, "\r\n")] = '\0';

   
    build_table(key, table);
    printf("\nPlayfair table (rows):\n");
    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) printf("%c ", table[r][c]);
        printf("\n");
    }

    /* Clean ciphertext: letters only, J->I */
    clean_text(raw_ct, ct);

    /* Ensure even length: if odd, append 'X' (common padding) */
    size_t len = strlen(ct);
    if (len % 2 == 1) {
        ct[len] = 'X';
        ct[len+1] = '\0';
        len++;
    }

    /* Decrypt */
    playfair_decrypt(ct, table, pt);

    /* Print results */
    printf("\nCleaned ciphertext (pairs):\n");
    for (size_t i = 0; i < len; i += 2) {
        printf("%c%c ", ct[i], ct[i+1]);
    }
    printf("\n\nDecrypted plaintext:\n%s\n", pt);

    return 0;
}


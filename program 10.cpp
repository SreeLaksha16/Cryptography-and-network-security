#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define SIZE 5
#define MAXTEXT 512

int main(void) {
    
    char table[SIZE][SIZE] = {
        {'M','F','H','I','K'},
        {'U','N','O','P','Q'},
        {'Z','V','W','X','Y'},
        {'E','L','A','R','G'},
        {'D','S','T','B','C'}
    };

    
    int row[26], col[26];
    for (int i = 0; i < 26; ++i) { row[i] = col[i] = -1; }
    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) {
            char ch = table[r][c];
            row[ch - 'A'] = r;
            col[ch - 'A'] = c;
            if (ch == 'I') { 
                row['J' - 'A'] = r;
                col['J' - 'A'] = c;
            }
        }
    }

    
    const char *plaintext = "Must see you over Cadogan West. Coming at once.";

   
    char clean[MAXTEXT];
    int clen = 0;
    for (size_t i = 0; i < strlen(plaintext) && clen < MAXTEXT - 1; ++i) {
        if (isalpha((unsigned char)plaintext[i])) {
            char ch = toupper((unsigned char)plaintext[i]);
            if (ch == 'J') ch = 'I';
            clean[clen++] = ch;
        }
    }
    clean[clen] = '\0';

    
    char a, b;
    char digraphs[MAXTEXT];
    int dlen = 0;
    int i = 0;
    while (i < clen) {
        a = clean[i];
        if (i + 1 < clen) {
            b = clean[i+1];
            if (a == b) {
                digraphs[dlen++] = a;
                digraphs[dlen++] = 'X';
                i += 1; 
            } else {
                digraphs[dlen++] = a;
                digraphs[dlen++] = b;
                i += 2;
            }
        } else {
            
            digraphs[dlen++] = a;
            digraphs[dlen++] = 'X';
            i += 1;
        }
    }
    digraphs[dlen] = '\0';

    
    char cipher[MAXTEXT];
    int clen_cipher = 0;
    for (int k = 0; k + 1 < dlen; k += 2) {
        char p1 = digraphs[k];
        char p2 = digraphs[k+1];
        int r1 = row[p1 - 'A'], c1 = col[p1 - 'A'];
        int r2 = row[p2 - 'A'], c2 = col[p2 - 'A'];

        char c1ch, c2ch;
        if (r1 == r2) {
            
            c1ch = table[r1][(c1 + 1) % SIZE];
            c2ch = table[r2][(c2 + 1) % SIZE];
        } else if (c1 == c2) {
            
            c1ch = table[(r1 + 1) % SIZE][c1];
            c2ch = table[(r2 + 1) % SIZE][c2];
        } else {
            
            c1ch = table[r1][c2];
            c2ch = table[r2][c1];
        }
        cipher[clen_cipher++] = c1ch;
        cipher[clen_cipher++] = c2ch;
    }
    cipher[clen_cipher] = '\0';

   
    printf("Playfair table (rows):\n");
    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) printf("%c ", table[r][c]);
        printf("\n");
    }
    printf("\nPlaintext (cleaned): %s\n", clean);

    printf("\nDigraphs:\n");
    for (int k = 0; k < dlen; k += 2) {
        printf("%c%c ", digraphs[k], digraphs[k+1]);
    }
    printf("\n");

    printf("\nCiphertext (pairs):\n");
    for (int k = 0; k < clen_cipher; k += 2) {
        printf("%c%c ", cipher[k], cipher[k+1]);
    }
    printf("\n\nCiphertext (continuous):\n%s\n", cipher);

    return 0;
}


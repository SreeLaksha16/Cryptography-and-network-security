/* mono_keyword.c
   Monoalphabetic substitution generated from a keyword.
   Example keyword: "CIPHER"
   Compile: gcc -o mono_keyword mono_keyword.c
   (In Dev-C++ save as .c and press Compile & Run)
*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define ALPHABET_LEN 26
#define MAXLINE 4096


void build_cipher_from_keyword(const char *keyword, char cipher_out[ALPHABET_LEN]) {
    int used[ALPHABET_LEN] = {0};
    int pos = 0;

    
    for (size_t i = 0; keyword[i] != '\0'; ++i) {
        if (isalpha((unsigned char)keyword[i])) {
            char up = (char)toupper((unsigned char)keyword[i]);
            int idx = up - 'A';
            if (!used[idx]) {
                used[idx] = 1;
                cipher_out[pos++] = up;
                if (pos >= ALPHABET_LEN) break;
            }
        }
    }

    
    for (char ch = 'A'; ch <= 'Z' && pos < ALPHABET_LEN; ++ch) {
        int idx = ch - 'A';
        if (!used[idx]) {
            used[idx] = 1;
            cipher_out[pos++] = ch;
        }
    }
}


char encrypt_char(char plain, const char cipher[ALPHABET_LEN]) {
    if (isupper((unsigned char)plain)) {
        int idx = plain - 'A';
        return cipher[idx];
    } else if (islower((unsigned char)plain)) {
        int idx = plain - 'a';
        return (char)tolower(cipher[idx]);
    } else {
        return plain;
    }
}


char decrypt_char(char cipherch, const char revmap[ALPHABET_LEN]) {
    if (isupper((unsigned char)cipherch)) {
        int idx = cipherch - 'A';
        int p = revmap[idx];
        if (p >= 0) return (char)('A' + p);
    } else if (islower((unsigned char)cipherch)) {
        int idx = cipherch - 'a';
        int p = revmap[idx];
        if (p >= 0) return (char)('a' + p);
    }
    return cipherch;
}


void build_reverse_map(const char cipher[ALPHABET_LEN], char revmap_out[ALPHABET_LEN]) {
    for (int i = 0; i < ALPHABET_LEN; ++i) revmap_out[i] = -1;
    for (int i = 0; i < ALPHABET_LEN; ++i) {
        int idx = cipher[i] - 'A';
        revmap_out[idx] = (char)i;
    }
}

int main(void) {
    char keyword[128];
    char cipher[ALPHABET_LEN + 1];
    char revmap[ALPHABET_LEN];
    char line[MAXLINE];

    
    printf("Enter keyword (letters only). Example: CIPHER\n> ");
    if (!fgets(keyword, sizeof(keyword), stdin)) return 0;
    
    keyword[strcspn(keyword, "\r\n")] = '\0';

    if (strlen(keyword) == 0) {
        printf("Empty keyword. Exiting.\n");
        return 0;
    }

    build_cipher_from_keyword(keyword, cipher);
    cipher[ALPHABET_LEN] = '\0';

    printf("\nGenerated cipher alphabet (mapped to plaintext a..z):\n");
    printf("plain: ");
    for (char ch = 'a'; ch <= 'z'; ++ch) putchar(ch);
    putchar('\n');

    printf("cipher: ");
    for (int i = 0; i < ALPHABET_LEN; ++i) putchar(cipher[i]);
    putchar('\n');

    
    printf("\nEnter plaintext to encrypt (single line):\n> ");
    if (!fgets(line, sizeof(line), stdin)) return 0;
    line[strcspn(line, "\r\n")] = '\0';

    
    char ciphertext[MAXLINE];
    size_t L = strlen(line);
    for (size_t i = 0; i < L; ++i) ciphertext[i] = encrypt_char(line[i], cipher);
    ciphertext[L] = '\0';

    printf("\nCiphertext:\n%s\n", ciphertext);

   
    build_reverse_map(cipher, revmap);
    char recovered[MAXLINE];
    for (size_t i = 0; i < L; ++i) recovered[i] = decrypt_char(ciphertext[i], revmap);
    recovered[L] = '\0';

    printf("\nDecrypted back (to verify):\n%s\n", recovered);

    return 0;
}


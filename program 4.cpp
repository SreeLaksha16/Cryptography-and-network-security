#include <stdio.h>
#include <ctype.h>
#include <string.h>

int main() {
    char text[100], key[100];
    int i, j = 0;

    printf("Enter plaintext: ");
    scanf(" %[^\n]", text);

    printf("Enter key: ");
    scanf("%s", key);

    int keyLen = strlen(key);

    for (i = 0; text[i] != '\0'; i++) {
        char c = text[i];

        if (isalpha(c)) {
            char base = isupper(c) ? 'A' : 'a';
            char k = toupper(key[j % keyLen]) - 'A';   

            c = (c - base + k) % 26 + base;           
            j++;                                       
        }

        text[i] = c; 
    }

    printf("Ciphertext: %s\n", text);

    return 0;
}


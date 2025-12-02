

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

int main(void) {
    char plaintext[256];
    int key[256];
    char ciphertext[256];
    char decrypted[256];

    printf("Enter plaintext: ");
    fgets(plaintext, sizeof(plaintext), stdin);

    srand(time(NULL));  

    int i, n = 0;

   
    for (i = 0; plaintext[i] != '\0'; i++) {
        if (isalpha((unsigned char)plaintext[i])) {
            char p = toupper((unsigned char)plaintext[i]) - 'A';
            key[n] = rand() % 26;        
            ciphertext[n] = (p + key[n]) % 26 + 'A';
            n++;
        }
    }
    ciphertext[n] = '\0';

   
    for (i = 0; i < n; i++) {
        decrypted[i] = ((ciphertext[i] - 'A') - key[i] + 26) % 26 + 'A';
    }
    decrypted[n] = '\0';

   
    printf("\nGenerated key (numbers):\n");
    for (i = 0; i < n; i++)
        printf("%2d ", key[i]);

    printf("\n\nCiphertext:\n%s\n", ciphertext);

    printf("\nDecrypted text (should match original letters):\n%s\n", decrypted);

    return 0;
}


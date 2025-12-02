#include <stdio.h>
#include <ctype.h>


int modInverse(int a) {
    for (int x = 1; x < 26; x++) {
        if ((a * x) % 26 == 1)
            return x;
    }
    return -1; 
}

int main() {
    int a = 3;
    int b = 15;
    int a_inv = modInverse(a);

    if (a_inv == -1) {
        printf("No modular inverse; invalid key.\n");
        return 0;
    }

    char text[1000];
    printf("Enter ciphertext: ");
    scanf("%s", text);

    printf("Decrypted text: ");

    for (int i = 0; text[i] != '\0'; i++) {
        char ch = text[i];

        if (isalpha(ch)) {
            ch = toupper(ch);
            int C = ch - 'A';

            int P = (a_inv * (C - b + 26)) % 26;
            printf("%c", P + 'A');
        } else {
            printf("%c", ch);
        }
    }

    printf("\n");
    return 0;
}


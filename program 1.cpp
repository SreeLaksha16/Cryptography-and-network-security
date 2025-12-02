#include <stdio.h>

int main() {
    char text[100], key[27];
    
    printf("Enter substitution key (26 letters): ");
    scanf("%s", key);

    printf("Enter plaintext: ");
    scanf(" %[^\n]", text);

    for (int i = 0; text[i] != '\0'; i++) {
        char c = text[i];

        if (c >= 'A' && c <= 'Z') {
            text[i] = key[c - 'A'];        
        }
        else if (c >= 'a' && c <= 'z') {
            text[i] = key[c - 'a'] + 32;   
        }
    }

    printf("Ciphertext: %s\n", text);

    return 0;
}


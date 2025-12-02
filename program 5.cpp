#include <stdio.h>
#include <ctype.h>

int main() {
    int a, b;
    char ch;

    printf("Enter value of a (must be coprime with 26): ");
    scanf("%d", &a);

    printf("Enter value of b: ");
    scanf("%d", &b);

    printf("Enter a letter to encrypt: ");
    scanf(" %c", &ch);

    ch = toupper(ch);

    if (ch < 'A' || ch > 'Z') {
        printf("Invalid letter.\n");
        return 0;
    }

    int p = ch - 'A';               // convert to 0–25
    int C = (a * p + b) % 26;       // affine cipher
    char encrypted = C + 'A';

    printf("Encrypted letter: %c\n", encrypted);

    return 0;
}


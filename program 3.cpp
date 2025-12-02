#include <stdio.h>
#include <string.h>
#include <ctype.h>

char matrix[5][5];

void createMatrix(char key[]) {
    int used[26] = {0};
    used['J' - 'A'] = 1; 
    int row = 0, col = 0;

    
    for (int i = 0; key[i] != '\0'; i++) {
        char c = toupper(key[i]);
        if (c < 'A' || c > 'Z') continue;
        if (c == 'J') c = 'I';
        if (!used[c - 'A']) {
            matrix[row][col++] = c;
            used[c - 'A'] = 1;
            if (col == 5) { col = 0; row++; }
        }
    }

   
    for (char c = 'A'; c <= 'Z'; c++) {
        if (!used[c - 'A']) {
            matrix[row][col++] = c;
            used[c - 'A'] = 1;
            if (col == 5) { col = 0; row++; }
        }
    }
}

void preprocess(char text[], char out[]) {
    int k = 0;
    for (int i = 0; text[i] != '\0'; i++) {
        if (isalpha(text[i])) {
            out[k++] = toupper(text[i] == 'J' ? 'I' : text[i]);
        }
    }
    out[k] = '\0';

   
    char temp[200];
    int j = 0;
    for (int i = 0; out[i] != '\0'; i++) {
        temp[j++] = out[i];
        if (out[i] == out[i+1]) temp[j++] = 'X';
    }
    if (j % 2 != 0) temp[j++] = 'X'; 
    temp[j] = '\0';
    strcpy(out, temp);
}

void findPos(char c, int *row, int *col) {
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++)
            if (matrix[i][j] == c) {
                *row = i; *col = j;
                return;
            }
}

void encrypt(char text[]) {
    printf("Ciphertext: ");
    for (int i = 0; text[i] != '\0'; i += 2) {
        int r1, c1, r2, c2;
        findPos(text[i], &r1, &c1);
        findPos(text[i+1], &r2, &c2);

        if (r1 == r2) { 
            printf("%c%c", matrix[r1][(c1+1)%5], matrix[r2][(c2+1)%5]);
        }
        else if (c1 == c2) { 
            printf("%c%c", matrix[(r1+1)%5][c1], matrix[(r2+1)%5][c2]);
        }
        else { 
            printf("%c%c", matrix[r1][c2], matrix[r2][c1]);
        }
    }
    printf("\n");
}

int main() {
    char key[100], text[200], processed[200];

    printf("Enter keyword: ");
    scanf("%s", key);

    printf("Enter plaintext: ");
    scanf(" %[^\n]", text);

    createMatrix(key);
    preprocess(text, processed);

    encrypt(processed);

    return 0;
}


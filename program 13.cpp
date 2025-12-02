
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>


int egcd(int a, int b, int *x, int *y) {
    if (b == 0) { *x = 1; *y = 0; return a; }
    int x1, y1;
    int g = egcd(b, a % b, &x1, &y1);
    *x = y1;
    *y = x1 - (a / b) * y1;
    return g;
}

int modinv(int a, int m) {
    int x, y;
    int g = egcd((a%m + m)%m, m, &x, &y);
    if (g != 1) return -1;
    x %= m; if (x < 0) x += m;
    return x;
}


int mod26(int x) {
    x %= 26;
    if (x < 0) x += 26;
    return x;
}


int invert2x2_mod26(int M[2][2], int Inv[2][2]) {
    int det = mod26(M[0][0]*M[1][1] - M[0][1]*M[1][0]);
    int invdet = modinv(det, 26);
    if (invdet == -1) return -1;
    
    Inv[0][0] = mod26( invdet *  M[1][1]);
    Inv[0][1] = mod26(-invdet *  M[0][1]);
    Inv[1][0] = mod26(-invdet *  M[1][0]);
    Inv[1][1] = mod26( invdet *  M[0][0]);
    return 0;
}


void mul2x2(int A[2][2], int B[2][2], int Out[2][2]) {
    Out[0][0] = mod26(A[0][0]*B[0][0] + A[0][1]*B[1][0]);
    Out[0][1] = mod26(A[0][0]*B[0][1] + A[0][1]*B[1][1]);
    Out[1][0] = mod26(A[1][0]*B[0][0] + A[1][1]*B[1][0]);
    Out[1][1] = mod26(A[1][0]*B[0][1] + A[1][1]*B[1][1]);
}


int read_pair_vec(const char *prompt, int v[2]) {
    char s[32];
    printf("%s (two letters, e.g. AB): ", prompt);
    if (!fgets(s, sizeof(s), stdin)) return -1;
    
    int found=0;
    for (int i=0; s[i]!=0 && found<2; ++i) {
        if (isalpha((unsigned char)s[i])) {
            v[found++] = toupper((unsigned char)s[i]) - 'A';
        }
    }
    if (found < 2) {
        printf("Need two letters.\n");
        return -1;
    }
    return 0;
}


void print_mat(const char *name, int M[2][2]) {
    printf("%s = [ [%2d %2d] [%2d %2d] ]\n", name, M[0][0], M[0][1], M[1][0], M[1][1]);
}


void enc_pair(int K[2][2], int v[2], int out[2]) {
    out[0] = mod26(K[0][0]*v[0] + K[0][1]*v[1]);
    out[1] = mod26(K[1][0]*v[0] + K[1][1]*v[1]);
}


void vec_to_letters(int v[2], char out[3]) {
    out[0] = 'A' + v[0];
    out[1] = 'A' + v[1];
    out[2] = '\0';
}

int main(void) {
    printf("=== Hill cipher key recovery (2x2) ===\n\n");
    printf("You must provide TWO plaintext 2-letter pairs and their corresponding\n");
    printf("ciphertext 2-letter pairs (known or chosen plaintext). The program computes\n");
    printf("the 2x2 key matrix K (mod 26) such that C = K * P.\n\n");

    int p1[2], p2[2], c1[2], c2[2];
    if (read_pair_vec("Plaintext pair 1", p1) != 0) return 0;
    if (read_pair_vec("Ciphertext pair 1", c1) != 0) return 0;
    if (read_pair_vec("Plaintext pair 2", p2) != 0) return 0;
    if (read_pair_vec("Ciphertext pair 2", c2) != 0) return 0;

    
    int P[2][2] = { { p1[0], p2[0] }, { p1[1], p2[1] } };
    int C[2][2] = { { c1[0], c2[0] }, { c1[1], c2[1] } };

    print_mat("P (plaintext matrix)", P);
    print_mat("C (ciphertext matrix)", C);

   
    int Pinv[2][2];
    if (invert2x2_mod26(P, Pinv) != 0) {
        printf("\nMatrix P is not invertible modulo 26. Choose different plaintext pairs.\n");
        return 0;
    }

    print_mat("P^{-1} (mod26)", Pinv);

   
    int K[2][2];
    mul2x2(C, Pinv, K);
    print_mat("Recovered key K", K);

    printf("\nVerify by encrypting the plaintext pairs with recovered K:\n");
    int enc[2]; char s[4];
    enc_pair(K, p1, enc); vec_to_letters(enc, s);
    printf("Encrypt p1 -> %c%c (expected %c%c)\n", s[0], s[1], 'A'+c1[0], 'A'+c1[1]);
    enc_pair(K, p2, enc); vec_to_letters(enc, s);
    printf("Encrypt p2 -> %c%c (expected %c%c)\n", s[0], s[1], 'A'+c2[0], 'A'+c2[1]);

    
    int Kinverse[2][2];
    if (invert2x2_mod26(K, Kinverse) == 0) {
        print_mat("\nK^{-1} (mod26)", Kinverse);
        printf("\nYou can decrypt any 2-letter ciphertext pair by multiplying K^{-1}.\n");
    } else {
        printf("\nRecovered K is not invertible mod26 (unusual). Cannot compute K^{-1}.\n");
    }

    printf("\nDone.\n");
    return 0;
}


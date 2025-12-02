
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAXTXT 1024


void mat2_mul_vec(const int M[2][2], const int v[2], int out[2]) {
    out[0] = (M[0][0]*v[0] + M[0][1]*v[1]) % 26;
    if (out[0] < 0) out[0] += 26;
    out[1] = (M[1][0]*v[0] + M[1][1]*v[1]) % 26;
    if (out[1] < 0) out[1] += 26;
}


void print_vec_letters(const int v[2]) {
    printf("(%2d,%2d) -> '%c%c'  ", v[0], v[1], 'A'+v[0], 'A'+v[1]);
}


void clean_text(const char *in, char *out) {
    int j = 0;
    for (int i = 0; in[i] != '\0'; ++i) {
        if (isalpha((unsigned char)in[i])) {
            out[j++] = tolower((unsigned char)in[i]);
        }
    }
    if (j % 2 == 1) {
        out[j++] = 'x'; 
    }
    out[j] = '\0';
}

int main(void) {
    const char *raw_plain =
        "meet me at the usual place at ten rather than eight oclock";

    
    int K[2][2] = { {9, 4}, {5, 7} };

    
    int Kinv[2][2] = { {5, 12}, {15, 25} };

    char plain[MAXTXT];
    clean_text(raw_plain, plain);

    printf("Original raw plaintext:\n%s\n\n", raw_plain);
    printf("Cleaned plaintext (letters only, lowercase, padded if needed):\n%s\n\n", plain);

    int n = (int)strlen(plain);
    printf("Using 2x2 key K = [ [%d %d] [%d %d] ]\n\n", K[0][0], K[0][1], K[1][0], K[1][1]);

   
    printf("ENCRYPTION STEPS (A=0,...,Z=25):\n");
    char ciphertext[MAXTXT];
    int ci = 0;
    for (int i = 0; i < n; i += 2) {
        int v[2];
        v[0] = plain[i] - 'a';
        v[1] = plain[i+1] - 'a';

        
        int cvec[2];
        mat2_mul_vec(K, v, cvec);

        
        printf("Plain pair '%c%c' -> ", plain[i], plain[i+1]);
        printf("vector ");
        print_vec_letters(v);
        printf("  K * v = ");
        printf("(%2d,%2d) -> '%c%c'\n", cvec[0], cvec[1], 'A'+cvec[0], 'A'+cvec[1]);

        
        ciphertext[ci++] = (char)('A' + cvec[0]);
        ciphertext[ci++] = (char)('A' + cvec[1]);
    }
    ciphertext[ci] = '\0';

    printf("\nFull ciphertext (continuous):\n%s\n\n", ciphertext);

    
    printf("DECRYPTION STEPS USING K^-1 = [ [%d %d] [%d %d] ]\n\n",
           Kinv[0][0], Kinv[0][1], Kinv[1][0], Kinv[1][1]);

    char recovered[MAXTXT];
    int ri = 0;
    int clen = (int)strlen(ciphertext);
    for (int i = 0; i < clen; i += 2) {
        int cvec[2];
        cvec[0] = ciphertext[i] - 'A';
        cvec[1] = ciphertext[i+1] - 'A';

        int pvec[2];
        mat2_mul_vec(Kinv, cvec, pvec);

        
        printf("Cipher pair '%c%c' -> vector (%2d,%2d)  Kinv * c = ",
               ciphertext[i], ciphertext[i+1], cvec[0], cvec[1]);
        printf("(%2d,%2d) -> '%c%c'\n", pvec[0], pvec[1], 'a'+pvec[0], 'a'+pvec[1]);

        recovered[ri++] = (char)('a' + pvec[0]);
        recovered[ri++] = (char)('a' + pvec[1]);
    }
    recovered[ri] = '\0';

    printf("\nRecovered plaintext (cleaned form):\n%s\n\n", recovered);

    if (strcmp(recovered, plain) == 0) {
        printf("Success: decrypted text matches the cleaned original (including padding).\n");
    } else {
        printf("Warning: decrypted text DOES NOT match cleaned original. Check steps.\n");
    }

    return 0;
}


#include <stdio.h>
#include <stdint.h>

#define N 4  


uint64_t encrypt(uint64_t plaintext, uint64_t key) {
    return plaintext ^ key;
}

uint64_t decrypt(uint64_t ciphertext, uint64_t key) {
    return ciphertext ^ key;
}


void ECB_encrypt(uint64_t plaintext[], uint64_t ciphertext[], int n, uint64_t key) {
    for (int i = 0; i < n; i++)
        ciphertext[i] = encrypt(plaintext[i], key);
}


void CBC_encrypt(uint64_t plaintext[], uint64_t ciphertext[], int n, uint64_t key, uint64_t IV) {
    uint64_t prev = IV;
    for (int i = 0; i < n; i++) {
        uint64_t input = plaintext[i] ^ prev;
        ciphertext[i] = encrypt(input, key);
        prev = ciphertext[i];
    }
}


void ECB_decrypt(uint64_t ciphertext[], uint64_t plaintext[], int n, uint64_t key) {
    for (int i = 0; i < n; i++)
        plaintext[i] = decrypt(ciphertext[i], key);
}


void CBC_decrypt(uint64_t ciphertext[], uint64_t plaintext[], int n, uint64_t key, uint64_t IV) {
    uint64_t prev = IV;
    for (int i = 0; i < n; i++) {
        plaintext[i] = decrypt(ciphertext[i], key) ^ prev;
        prev = ciphertext[i];
    }
}

int main() {
    uint64_t plaintext[N]  = {0x1111, 0x2222, 0x3333, 0x4444};
    uint64_t ciphertext[N];
    uint64_t decrypted[N];
    uint64_t key = 0xAAAA;
    uint64_t IV  = 0x5555;

    printf("=== ECB Mode ===\n");
    ECB_encrypt(plaintext, ciphertext, N, key);

    
    ciphertext[0] ^= 0x1;  

    ECB_decrypt(ciphertext, decrypted, N, key);

    for (int i = 0; i < N; i++)
        printf("Block %d: %04llX\n", i+1, decrypted[i]);

    printf("\n=== CBC Mode ===\n");
    CBC_encrypt(plaintext, ciphertext, N, key, IV);

    
    ciphertext[0] ^= 0x1;

    CBC_decrypt(ciphertext, decrypted, N, key, IV);

    for (int i = 0; i < N; i++)
        printf("Block %d: %04llX\n", i+1, decrypted[i]);

    return 0;
}


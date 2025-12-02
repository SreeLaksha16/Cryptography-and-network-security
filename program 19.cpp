#include <stdio.h>
#include <stdint.h>
#include <string.h>

/* Simplified DES placeholder: XOR with key (educational only) */
uint64_t DES_encrypt(uint64_t block, uint64_t key) {
    return block ^ key;
}

/* 3DES encryption: EDE mode (Encrypt-Decrypt-Encrypt) */
uint64_t TripleDES_encrypt(uint64_t block, uint64_t k1, uint64_t k2, uint64_t k3) {
    uint64_t temp;
    temp = DES_encrypt(block, k1);        // 1st encrypt
    temp = DES_encrypt(temp, k2);         // 2nd encrypt (simplified: normally decrypt)
    temp = DES_encrypt(temp, k3);         // 3rd encrypt
    return temp;
}

/* XOR two 64-bit blocks */
uint64_t XOR(uint64_t a, uint64_t b) {
    return a ^ b;
}

/* CBC mode encryption: plaintext array of n blocks */
void CBC_encrypt(uint64_t plaintext[], uint64_t ciphertext[], int nblocks, 
                 uint64_t iv, uint64_t k1, uint64_t k2, uint64_t k3) {
    uint64_t prev = iv;
    for (int i = 0; i < nblocks; i++) {
        uint64_t input = XOR(plaintext[i], prev);
        ciphertext[i] = TripleDES_encrypt(input, k1, k2, k3);
        prev = ciphertext[i];
    }
}

int main() {
    uint64_t plaintext[2] = {0x0123456789ABCDEF, 0x1111111111111111};
    uint64_t ciphertext[2];
    uint64_t iv = 0x1234567890ABCDEF;

    uint64_t k1 = 0x133457799BBCDFF1;
    uint64_t k2 = 0x1122334455667788;
    uint64_t k3 = 0xAABB09182736CCDD;

    CBC_encrypt(plaintext, ciphertext, 2, iv, k1, k2, k3);

    printf("Ciphertext blocks:\n");
    for (int i = 0; i < 2; i++)
        printf("Block %d: %016llX\n", i+1, ciphertext[i]);

    return 0;
}


#include <stdio.h>
#include <stdint.h>
#include <string.h>


uint32_t left_shift(uint32_t val, int shift, int bits) {
    return ((val << shift) | (val >> (bits - shift))) & ((1 << bits) - 1);
}


void generate_keys(uint64_t key, uint64_t round_keys[16]) {
    
    uint32_t C = (key >> 28) & 0x0FFFFFFF;
    uint32_t D = key & 0x0FFFFFFF;
    int shifts[16] = {1,1,2,2,2,2,2,2,1,2,2,2,2,2,2,1};

    for (int i = 0; i < 16; i++) {
        C = left_shift(C, shifts[i], 28);
        D = left_shift(D, shifts[i], 28);
        round_keys[i] = ((uint64_t)C << 28) | D;
    }
}


uint32_t F(uint32_t R, uint64_t K) {
    
    return R ^ (uint32_t)(K & 0xFFFFFFFF);
}


uint64_t des_decrypt(uint64_t cipher, uint64_t round_keys[16]) {
    uint32_t L = (cipher >> 32) & 0xFFFFFFFF;
    uint32_t R = cipher & 0xFFFFFFFF;
    uint32_t temp;

   
    for (int i = 15; i >= 0; i--) {
        temp = L;
        L = R ^ F(L, round_keys[i]);
        R = temp;
    }

   
    return ((uint64_t)L << 32) | R;
}

int main() {
    uint64_t cipher = 0x0123456789ABCDEF;  
    uint64_t key = 0x133457799BBCDFF1;     
    uint64_t round_keys[16];

    generate_keys(key, round_keys);

    uint64_t plaintext = des_decrypt(cipher, round_keys);

    printf("Ciphertext : %016llX\n", cipher);
    printf("Plaintext  : %016llX\n", plaintext);

    return 0;
}


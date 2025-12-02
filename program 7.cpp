/* Save as freq_subst_embedded.c and compile in Dev-C++ (File -> New -> Source File).
   Make sure you save with .c extension and compile as C. */

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define ALPHABET "ETAOINSHRDLCUMWFGYPBVKJXQZ"
#define MAXSZ 8192

typedef struct { unsigned char ch; int count; } Pair;

int cmp_desc(const void *a, const void *b) {
    const Pair *pa = (const Pair *)a;
    const Pair *pb = (const Pair *)b;
    if (pb->count != pa->count) return pb->count - pa->count;
    return pa->ch - pb->ch;
}

int main(void) {
    /* Embedded ciphertext (your message) */
    const char cipher[] =
        "53‡‡†305))6*;4826)4‡.)4‡);806*;48†8¶60))85;;]8*;:"
        "‡*8†83(88)5*†;46(;88*96*?;8)*‡(;485);5*†2:*‡(;4956*2"
        "(5*—4)8¶8*;4069285);)6†8)4‡‡;1(‡9;48081;8:8‡1;48†85;"
        "4)485†528806*81(‡9;48;(88;4(‡?34;48)4‡;161;:188;‡?";

    /* Count frequencies for all 256 possible bytes */
    int freq[256] = {0};
    size_t len = strlen(cipher);
    for (size_t i = 0; i < len; ++i) {
        unsigned char uc = (unsigned char)cipher[i];
        if (!isspace(uc)) freq[uc]++;
    }

    /* Build pair list for characters that appear */
    Pair pairs[256];
    int pair_count = 0;
    for (int i = 0; i < 256; ++i) {
        if (freq[i] > 0) {
            pairs[pair_count].ch = (unsigned char)i;
            pairs[pair_count].count = freq[i];
            pair_count++;
        }
    }

    if (pair_count == 0) {
        printf("No non-space characters found.\n");
        return 0;
    }

    /* Sort by descending frequency */
    qsort(pairs, pair_count, sizeof(Pair), cmp_desc);

    /* Map most frequent -> ALPHABET[0], etc. */
    char map[256];
    for (int i = 0; i < 256; ++i) map[i] = 0;
    int eng_len = (int)strlen(ALPHABET);
    for (int i = 0; i < pair_count; ++i) {
        if (i < eng_len) map[pairs[i].ch] = ALPHABET[i];
        else map[pairs[i].ch] = '?';
    }

    /* Print most frequent symbols (top 30 or less) */
    printf("Most frequent symbols (symbol : count):\n");
    for (int i = 0; i < pair_count && i < 30; ++i) {
        unsigned char ch = pairs[i].ch;
        if (isprint(ch)) printf(" '%c' : %d\n", ch, pairs[i].count);
        else printf(" 0x%02X : %d\n", ch, pairs[i].count);
    }

    /* Print mapping used */
    printf("\nMapping used (cipher -> guess):\n");
    for (int i = 0; i < pair_count; ++i) {
        unsigned char ch = pairs[i].ch;
        if (isprint(ch)) printf(" '%c' -> %c\n", ch, map[ch]);
        else printf(" 0x%02X -> %c\n", ch, map[ch]);
    }

    /* Print suggested plaintext */
    printf("\nSuggested plaintext:\n\n");
    for (size_t i = 0; i < len; ++i) {
        unsigned char uc = (unsigned char)cipher[i];
        if (isspace(uc)) putchar((char)uc);
        else {
            char m = map[uc];
            if (m) putchar(tolower(m));
            else putchar('?');
        }
    }
    printf("\n\nNote: This is an automatic frequency guess. Manual refinement may be required.\n");
    return 0;
}


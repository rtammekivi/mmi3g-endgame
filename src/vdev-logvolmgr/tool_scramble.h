#ifndef TOOL_SCRAMBLE_H
#define TOOL_SCRAMBLE_H

#define SCRAMBLE_KEY_MAX 80

typedef struct scramble {
    int lfsr;
    int count;
    int noise;
    unsigned int seed;
    unsigned int word;
    int phase;
    unsigned int mask;
    int reserved[22];
    int key[SCRAMBLE_KEY_MAX];
    int key_len;
    int key_pos;
} scramble_t;

int tool_scramble_set_mask(scramble_t *s, unsigned int mask) __asm__("FUN_0805fae0");
int tool_scramble_init(scramble_t *s, const char *key) __asm__("FUN_0805fb00");
int tool_scramble_data(scramble_t *s, const char *in, int size, char *out) __asm__("FUN_0805fc20");
int tool_scramble_check(const char *path) __asm__("FUN_0805fd80");
int tool_scramble_file(const char *from, const char *to, int restore, const char *key) __asm__("FUN_0805fe20");

#endif

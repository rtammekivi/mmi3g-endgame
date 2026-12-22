#ifndef MD5_H
#define MD5_H

typedef unsigned char md5_byte_t;
typedef unsigned int md5_word_t;

typedef struct md5_state_s {
    md5_word_t count[2];
    md5_word_t abcd[4];
    md5_byte_t buf[64];
} md5_state_t;

void md5_init(md5_state_t *pms) __asm__("FUN_08047a80");
void md5_append(md5_state_t *pms, const md5_byte_t *data, int nbytes) __asm__("FUN_08047ac0");
void md5_finish(md5_state_t *pms, md5_byte_t digest[16]) __asm__("FUN_08047be0");

#endif

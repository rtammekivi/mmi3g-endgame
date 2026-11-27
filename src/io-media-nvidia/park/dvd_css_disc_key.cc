/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c memcmp=0x08045828 */
extern "C" {
void *memcpy(void *d, const void *s, unsigned int n);
int memcmp(const void *a, const void *b, unsigned int n);
}

struct css_player_key {
    int offset;
    unsigned char key[5];
};

extern const css_player_key css_player_keys[10] __asm__("d_082a8cd8");
extern const unsigned char css_tab1[] __asm__("d_082a8d50");
extern const unsigned char css_tab2[] __asm__("d_082a8e50");
extern const unsigned char css_tab3[] __asm__("d_082a8f50");
extern const unsigned char css_tab4[] __asm__("d_082a9150");

struct CNvCss;

int css_decrypt_disc_key(CNvCss *self, unsigned char *p_disc_key, const unsigned char *p_struct_disckey) __asm__("FUN_080ca600");
int dvd_descramble(CNvCss *self, unsigned char *p_sec, const unsigned char *p_key) __asm__("FUN_080ca6e0");
int css_decrypt_key(CNvCss *self, unsigned char *p_key, const unsigned char *p_crypt, unsigned char invert) __asm__("FUN_080ca8e0");

int css_decrypt_disc_key(CNvCss *self, unsigned char *p_disc_key, const unsigned char *p_struct_disckey)
{
    unsigned char p_verify[5];
    unsigned char k[5];
    unsigned int n;

    for (n = 0; n < 10; n++) {
        memcpy(k, p_struct_disckey + css_player_keys[n].offset, 5);
        css_decrypt_key(self, k, css_player_keys[n].key, 0);
        memcpy(p_verify, p_struct_disckey, 5);
        css_decrypt_key(self, p_verify, k, 0);
        if (memcmp(p_verify, k, 5) == 0)
            return css_decrypt_key(self, p_disc_key, k, 0xff);
    }
    return 0x8000000a;
}

int dvd_descramble(CNvCss *self, unsigned char *p_sec, const unsigned char *p_key)
{
    unsigned int i_lfsr1_lo, i_lfsr1_hi, i_lfsr0, i_combined;
    unsigned char o_lfsr0, o_lfsr1;
    unsigned char *p_end = p_sec + 0x800;

    i_lfsr1_lo = (p_sec[0x54] ^ p_key[0]) | 0x100;
    i_lfsr1_hi = p_sec[0x55] ^ p_key[1];
    i_lfsr0 = (((unsigned char)(p_sec[0x58] ^ p_key[4]) << 17) | ((unsigned char)(p_sec[0x57] ^ p_key[3]) << 9)
               | ((unsigned char)(p_sec[0x56] ^ p_key[2]) << 1)) + 8 - ((unsigned char)(p_sec[0x56] ^ p_key[2]) & 7);
    i_lfsr0 = (css_tab4[i_lfsr0 & 0xff] << 24) | (css_tab4[(i_lfsr0 >> 8) & 0xff] << 16)
              | (css_tab4[(i_lfsr0 >> 16) & 0xff] << 8) | css_tab4[(i_lfsr0 >> 24) & 0xff];

    i_combined = 0;
    for (p_sec += 0x80; p_sec != p_end; p_sec++) {
        o_lfsr1 = css_tab2[i_lfsr1_hi] ^ css_tab3[i_lfsr1_lo];
        i_lfsr1_hi = i_lfsr1_lo >> 1;
        i_lfsr1_lo = ((i_lfsr1_lo & 1) << 8) ^ o_lfsr1;
        o_lfsr1 = css_tab4[o_lfsr1];

        o_lfsr0 = ((((((i_lfsr0 >> 8) ^ i_lfsr0) >> 1) ^ i_lfsr0) >> 3) ^ i_lfsr0) >> 7;
        i_lfsr0 = (i_lfsr0 >> 8) | (o_lfsr0 << 24);

        i_combined += o_lfsr0 + (unsigned char)~o_lfsr1;
        *p_sec = css_tab1[*p_sec] ^ i_combined;
        i_combined >>= 8;
    }
    return 0;
}

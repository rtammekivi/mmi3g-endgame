/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
extern const unsigned char css_tab1[] __asm__("d_082a8d50");
extern const unsigned char css_tab2[] __asm__("d_082a8e50");
extern const unsigned char css_tab3[] __asm__("d_082a8f50");
extern const unsigned char css_tab4[] __asm__("d_082a9150");

struct CNvCss;

int dvd_descramble(CNvCss *self, unsigned char *p_sec, const unsigned char *p_key) __asm__("FUN_080ca6e0");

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

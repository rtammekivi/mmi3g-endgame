/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
extern const unsigned char css_tab1[] __asm__("d_082a8d50");
extern const unsigned char css_tab2[] __asm__("d_082a8e50");
extern const unsigned char css_tab3[] __asm__("d_082a8f50");
extern const unsigned char css_tab4[] __asm__("d_082a9150");
extern const unsigned char crypt_variants[] __asm__("d_082a9250");
extern const unsigned char crypt_secret[] __asm__("d_082a9270");
extern const unsigned char crypt_tab0[] __asm__("d_082a9278");
extern const unsigned char crypt_tab1[] __asm__("d_082a9378");
extern const unsigned char crypt_tab2[] __asm__("d_082a9478");
extern const unsigned char crypt_tab3[] __asm__("d_082a9578");
extern const unsigned char perm_challenge0[] __asm__("d_082c5274");
extern const unsigned char perm_challenge1[] __asm__("d_082c5280");
extern const unsigned char perm_variant0[] __asm__("d_082c528c");
extern const unsigned char perm_challenge2[] __asm__("d_082c52ac");
extern const unsigned char perm_variant1[] __asm__("d_082c52b8");

struct CNvCss;

int css_crypt_key1(CNvCss *self, int i_variant, const unsigned char *p_challenge, unsigned char *p_key) __asm__("FUN_080ca820");
int css_crypt_key2(CNvCss *self, int i_variant, const unsigned char *p_challenge, unsigned char *p_key) __asm__("FUN_080ca860");
int css_crypt_bus_key(CNvCss *self, int i_variant, const unsigned char *p_challenge, unsigned char *p_key) __asm__("FUN_080ca8a0");
int css_decrypt_key(CNvCss *self, unsigned char *p_key, const unsigned char *p_crypt, unsigned char invert) __asm__("FUN_080ca8e0");
int css_crypt_key(CNvCss *self, int i_variant, const unsigned char *p_scratch, unsigned char *p_key) __asm__("FUN_080caaa0");
void css_lfsr(CNvCss *self, unsigned char *p_bits, int i_index, const unsigned char *p_tmp) __asm__("FUN_080cacc0");

int css_crypt_key1(CNvCss *self, int i_variant, const unsigned char *p_challenge, unsigned char *p_key)
{
    unsigned char p_scratch[10];
    int i;

    for (i = 9; i >= 0; --i)
        p_scratch[i] = p_challenge[perm_challenge0[i]];
    return css_crypt_key(self, i_variant, p_scratch, p_key);
}

int css_crypt_key2(CNvCss *self, int i_variant, const unsigned char *p_challenge, unsigned char *p_key)
{
    unsigned char p_scratch[10];
    int i;

    for (i = 9; i >= 0; --i)
        p_scratch[i] = p_challenge[perm_challenge1[i]];
    return css_crypt_key(self, perm_variant0[i_variant], p_scratch, p_key);
}

int css_crypt_bus_key(CNvCss *self, int i_variant, const unsigned char *p_challenge, unsigned char *p_key)
{
    unsigned char p_scratch[10];
    int i;

    for (i = 9; i >= 0; --i)
        p_scratch[i] = p_challenge[perm_challenge2[i]];
    return css_crypt_key(self, perm_variant1[i_variant], p_scratch, p_key);
}

int css_decrypt_key(CNvCss *self, unsigned char *p_key, const unsigned char *p_crypt, unsigned char invert)
{
    unsigned int i_lfsr1_lo, i_lfsr1_hi, i_lfsr0, i_combined;
    unsigned char o_lfsr0, o_lfsr1;
    unsigned char k[5];
    unsigned int i;

    i_lfsr1_lo = p_crypt[0] | 0x100;
    i_lfsr1_hi = p_crypt[1];
    i_lfsr0 = ((p_crypt[4] << 17) | (p_crypt[3] << 9) | (p_crypt[2] << 1)) + 8 - (p_crypt[2] & 7);
    i_lfsr0 = (css_tab4[i_lfsr0 & 0xff] << 24) | (css_tab4[(i_lfsr0 >> 8) & 0xff] << 16)
              | (css_tab4[(i_lfsr0 >> 16) & 0xff] << 8) | css_tab4[(i_lfsr0 >> 24) & 0xff];

    i_combined = 0;
    for (i = 0; i < 5; ++i) {
        o_lfsr1 = css_tab2[i_lfsr1_hi] ^ css_tab3[i_lfsr1_lo];
        i_lfsr1_hi = i_lfsr1_lo >> 1;
        i_lfsr1_lo = ((i_lfsr1_lo & 1) << 8) ^ o_lfsr1;
        o_lfsr1 = css_tab4[o_lfsr1];

        o_lfsr0 = ((((((i_lfsr0 >> 8) ^ i_lfsr0) >> 1) ^ i_lfsr0) >> 3) ^ i_lfsr0) >> 7;
        i_lfsr0 = (i_lfsr0 >> 8) | (o_lfsr0 << 24);

        i_combined += (o_lfsr0 ^ invert) + o_lfsr1;
        k[i] = i_combined & 0xff;
        i_combined >>= 8;
    }

    p_key[4] = k[4] ^ css_tab1[p_key[4]] ^ p_key[3];
    p_key[3] = k[3] ^ css_tab1[p_key[3]] ^ p_key[2];
    p_key[2] = k[2] ^ css_tab1[p_key[2]] ^ p_key[1];
    p_key[1] = k[1] ^ css_tab1[p_key[1]] ^ p_key[0];
    p_key[0] = k[0] ^ css_tab1[p_key[0]] ^ p_key[4];

    p_key[4] = k[4] ^ css_tab1[p_key[4]] ^ p_key[3];
    p_key[3] = k[3] ^ css_tab1[p_key[3]] ^ p_key[2];
    p_key[2] = k[2] ^ css_tab1[p_key[2]] ^ p_key[1];
    p_key[1] = k[1] ^ css_tab1[p_key[1]] ^ p_key[0];
    p_key[0] = k[0] ^ css_tab1[p_key[0]];
    return 0;
}

int css_crypt_key(CNvCss *self, int i_variant, const unsigned char *p_scratch, unsigned char *p_key)
{
    unsigned char p_tmp1[5], p_tmp2[5];
    unsigned char p_bits[30];
    unsigned char i_cse, i_index, i_term;
    int i;

    for (i = 5; --i >= 0;)
        p_tmp1[i] = p_scratch[5 + i] ^ crypt_secret[i] ^ crypt_tab2[i];

    css_lfsr(self, &p_bits[29], 30, p_tmp1);

    i_cse = crypt_variants[i_variant] ^ crypt_tab2[i_variant];

    for (i = 5, i_term = 0; --i >= 0; i_term = p_scratch[i]) {
        i_index = p_bits[25 + i] ^ p_scratch[i];
        i_index = crypt_tab1[i_index] ^ ~crypt_tab2[i_index] ^ i_cse;
        p_tmp1[i] = crypt_tab2[i_index] ^ crypt_tab3[i_index] ^ i_term;
    }
    p_tmp1[4] ^= p_tmp1[0];

    for (i = 5, i_term = 0; --i >= 0; i_term = p_tmp1[i]) {
        i_index = p_bits[20 + i] ^ p_tmp1[i];
        i_index = crypt_tab1[i_index] ^ ~crypt_tab2[i_index] ^ i_cse;
        p_tmp2[i] = crypt_tab2[i_index] ^ crypt_tab3[i_index] ^ i_term;
    }
    p_tmp2[4] ^= p_tmp2[0];

    for (i = 5, i_term = 0; --i >= 0; i_term = p_tmp2[i]) {
        i_index = p_bits[15 + i] ^ p_tmp2[i];
        i_index = crypt_tab1[i_index] ^ ~crypt_tab2[i_index] ^ i_cse;
        i_index = crypt_tab2[i_index] ^ crypt_tab3[i_index] ^ i_term;
        p_tmp1[i] = crypt_tab0[i_index] ^ crypt_tab2[i_index];
    }
    p_tmp1[4] ^= p_tmp1[0];

    for (i = 5, i_term = 0; --i >= 0; i_term = p_tmp1[i]) {
        i_index = p_bits[10 + i] ^ p_tmp1[i];
        i_index = crypt_tab1[i_index] ^ ~crypt_tab2[i_index] ^ i_cse;
        i_index = crypt_tab2[i_index] ^ crypt_tab3[i_index] ^ i_term;
        p_tmp2[i] = crypt_tab0[i_index] ^ crypt_tab2[i_index];
    }
    p_tmp2[4] ^= p_tmp2[0];

    for (i = 5, i_term = 0; --i >= 0; i_term = p_tmp2[i]) {
        i_index = p_bits[5 + i] ^ p_tmp2[i];
        i_index = crypt_tab1[i_index] ^ ~crypt_tab2[i_index] ^ i_cse;
        p_tmp1[i] = crypt_tab2[i_index] ^ crypt_tab3[i_index] ^ i_term;
    }
    p_tmp1[4] ^= p_tmp1[0];

    for (i = 5, i_term = 0; --i >= 0; i_term = p_tmp1[i]) {
        i_index = p_bits[i] ^ p_tmp1[i];
        i_index = crypt_tab1[i_index] ^ ~crypt_tab2[i_index] ^ i_cse;
        p_key[i] = crypt_tab2[i_index] ^ crypt_tab3[i_index] ^ i_term;
    }
    return 0;
}

void css_lfsr(CNvCss *self, unsigned char *p_bits, int i_index, const unsigned char *p_tmp)
{
    unsigned int i_lfsr0, i_lfsr1;
    unsigned char i_lfsr0_o, i_lfsr1_o, i_combined, i_carry, i_val;
    unsigned int i_bit;

    i_lfsr0 = (p_tmp[0] << 17) | (p_tmp[1] << 9) | ((p_tmp[2] & ~7) << 1) | 8 | (p_tmp[2] & 7);
    i_lfsr1 = (p_tmp[3] << 9) | 0x100 | p_tmp[4];

    i_carry = 0;
    p_bits++;
    do {
        for (i_val = 0, i_bit = 0; i_bit < 8; ++i_bit) {
            i_lfsr0_o = ((i_lfsr0 >> 24) ^ (i_lfsr0 >> 21) ^ (i_lfsr0 >> 20) ^ (i_lfsr0 >> 12)) & 1;
            i_lfsr0 = (i_lfsr0 << 1) | i_lfsr0_o;

            i_lfsr1_o = ((i_lfsr1 >> 16) ^ (i_lfsr1 >> 2)) & 1;
            i_lfsr1 = (i_lfsr1 << 1) | i_lfsr1_o;

            i_combined = !i_lfsr1_o + i_carry + !i_lfsr0_o;
            i_carry = (i_combined >> 1) & 1;
            i_val |= (i_combined & 1) << i_bit;
        }
        *--p_bits = i_val;
    } while (--i_index);
}

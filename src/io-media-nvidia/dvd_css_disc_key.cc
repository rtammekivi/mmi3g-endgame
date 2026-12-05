/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-gcse */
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

struct CNvCss;

int css_decrypt_disc_key(CNvCss *self, unsigned char *p_disc_key, const unsigned char *p_struct_disckey) __asm__("FUN_080ca600");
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
            goto found;
    }
    return 0x8000000a;
found:
    return css_decrypt_key(self, p_disc_key, k, 0xff);
}

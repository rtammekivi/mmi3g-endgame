unsigned short be16_get(const unsigned char *p) __asm__("FUN_081ea024");
unsigned int be32_get(const unsigned char *p) __asm__("FUN_081ea03e");
unsigned short le16_get(const unsigned char *p) __asm__("FUN_081ea06c");
void le16_put(unsigned char *p, unsigned short v) __asm__("FUN_081ea08a");
void le32_put(unsigned char *p, unsigned int v) __asm__("FUN_081ea0a6");
void be16_put(unsigned char *p, unsigned short v) __asm__("FUN_081ea0d2");
void be32_put(unsigned char *p, unsigned int v) __asm__("FUN_081ea0ec");

/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void sdp_putUuid32(unsigned char *src, unsigned short len, unsigned char *dst) __asm__("FUN_081fa888");

int bt_os_memeq(const void *a, unsigned short alen, const void *b, unsigned short blen) __asm__("FUN_081d5c4c");
extern const unsigned char sdp_baseUuid[16] __asm__("d_08386e04");

int sdp_uuidCmp(unsigned char *a, unsigned short alen, unsigned char *b, unsigned short blen) __asm__("FUN_081fa8c8");

int sdp_uuidCmp(unsigned char *a, unsigned short alen, unsigned char *b, unsigned short blen)
{
    unsigned char buf[16];

    if (alen == blen)
        return bt_os_memeq(a, blen, b, blen);
    if (alen != 2 && alen != 4 && alen != 16)
        return 0;
    if (blen != 2 && blen != 4 && blen != 16)
        return 0;
    if (alen <= 15 && blen <= 15) {
        sdp_putUuid32(a, alen, buf);
        sdp_putUuid32(b, blen, buf + 4);
        return bt_os_memeq(buf, 4, buf + 4, 4);
    }
    bt_memcpy(buf, sdp_baseUuid, 16);
    if (alen == 16) {
        sdp_putUuid32(b, blen, buf);
        return bt_os_memeq(a, 16, buf, 16);
    }
    sdp_putUuid32(a, alen, buf);
    return bt_os_memeq(buf, 16, b, blen);
}

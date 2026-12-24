/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
unsigned short getTelegramChecksum(const unsigned char *data, int size) __asm__("FUN_09387b10");

unsigned short getTelegramChecksum(const unsigned char *data, int size)
{
    unsigned short checksum = 0;
    if (data) {
        int left;
        for (left = size - 1; left != -1; left--) {
            int bit;
            checksum ^= *data++ << 8;
            for (bit = 0; bit < 8; bit++) {
                if (checksum & 0x8000)
                    checksum = checksum << 1 ^ 0x1021;
                else
                    checksum <<= 1;
            }
        }
    }
    return checksum;
}

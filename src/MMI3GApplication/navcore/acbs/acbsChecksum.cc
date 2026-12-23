/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new */
enum { ChecksumPolynomial = 0x4c11db7, ChecksumStep = 199 };

const unsigned char *updateChecksum(int *checksum, const unsigned char *data, int size) __asm__("FUN_08e834cc");
int calcChecksum(int checksum, const unsigned char *data, int size) __asm__("FUN_08e83524");

const unsigned char *updateChecksum(int *checksum, const unsigned char *data, int size)
{
    int value = *checksum;
    while (size > 0) {
        unsigned word = *data++;
        word = (word << 8) + *data++;
        word = (word << 8) + *data++;
        word = (word << 8) + *data++;
        if (value < 0)
            value = value << 1 ^ ChecksumPolynomial;
        else
            value = value << 1;
        value += word;
        value += ChecksumStep;
        size -= 4;
    }
    *checksum = value;
    return data;
}

int calcChecksum(int checksum, const unsigned char *data, int size)
{
    updateChecksum(&checksum, data, size);
    return checksum;
}

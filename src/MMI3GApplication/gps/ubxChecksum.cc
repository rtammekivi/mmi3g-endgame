/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
void addToChecksum(const unsigned char *data, int length, unsigned char *sum, unsigned char *sumOfSums) __asm__("FUN_08e7c118");
int isChecksumValid(const unsigned char *message) __asm__("FUN_08e7c140");

static inline int isTooLong(short length)
{
    return (unsigned short)length > 256;
}

static inline void writeLength(unsigned char *target, short length)
{
    target[0] = length;
    target[1] = (unsigned short)length >> 8;
}

static inline void clearSums(unsigned char *sum, unsigned char *sumOfSums)
{
    *sum = 0;
    *sumOfSums = 0;
}

int isChecksumValid(const unsigned char *const message)
{
    const short *const length = (const short *)(message + 4);
    if (isTooLong(*length))
        return 0;
    unsigned char bytes[4];
    unsigned char *const sum = &bytes[2];
    unsigned char *const sumOfSums = &bytes[3];
    writeLength(bytes, *length);
    clearSums(sum, sumOfSums);
    addToChecksum(message + 2, 1, sum, sumOfSums);
    addToChecksum(message + 3, 1, sum, sumOfSums);
    addToChecksum(&bytes[0], 1, sum, sumOfSums);
    addToChecksum(&bytes[1], 1, sum, sumOfSums);
    addToChecksum(message + 8, *length, sum, sumOfSums);
    return *sum == message[6] && *sumOfSums == message[7];
}

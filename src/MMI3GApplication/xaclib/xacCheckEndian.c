/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -fno-builtin */

void *memcpy(void *, const void *, unsigned) __asm__("FUN_08049910");
void *memset(void *, int, unsigned) __asm__("FUN_0804b7cc");
int xacCheckEndian(void) __asm__("FUN_082721cc");

typedef struct {
    int m_reserved[4];
    int m_aligned;
    int m_unaligned;
    int m_rest[8];
} SXacEndianTest;

typedef union {
    unsigned char m_bytes[4];
    unsigned m_word;
} UXacWord;

static inline unsigned short swap16(short value)
{
    unsigned short swapped;
    __asm__("swap.b %0, %0;" : "=r"(swapped) : "0"(value));
    return swapped;
}

static inline unsigned swap32(unsigned value)
{
    __asm__("swap.b %0, %0" : "=r"(value) : "0"(value));
    __asm__("swap.w %0, %0" : "=r"(value) : "0"(value));
    __asm__("swap.b %0, %0" : "=r"(value) : "0"(value));
    return value;
}

static inline unsigned readLong(const void *data)
{
    return swap32(*(const unsigned *)data);
}

static inline unsigned readShorts(const void *data)
{
    const short *halves = data;
    return swap16(halves[0]) << 16 | swap16(halves[1]);
}

#define SET_BYTES(word, first, second, third, fourth) \
    {                                                 \
        unsigned char *bytes = (word).m_bytes;        \
        bytes[0] = first;                             \
        bytes[1] = second;                            \
        bytes[2] = third;                             \
        bytes[3] = fourth;                            \
    }

int xacCheckEndian(void)
{
    SXacEndianTest test;
    UXacWord word;
    unsigned aligned, unaligned;
    memset(&test, 0, sizeof test);
    memset(&word, 0, sizeof word);
    SET_BYTES(word, 100, 123, 130, 15)
    if (readLong(word.m_bytes) != 0x647b820f)
        return -1;
    SET_BYTES(word, 74, 3, 178, 203)
    aligned = readLong(word.m_bytes);
    memcpy(&test.m_aligned, &aligned, sizeof aligned);
    if (test.m_aligned != 0x4a03b2cb)
        return -1;
    SET_BYTES(word, 81, 195, 17, 15)
    if (readLong(word.m_bytes) != 0x51c3110f)
        return -1;
    SET_BYTES(word, 120, 153, 109, 165)
    unaligned = readShorts(word.m_bytes);
    memcpy(&test.m_unaligned, &unaligned, sizeof unaligned);
    if (test.m_unaligned != 0x78996da5)
        return -1;
    return 0;
}

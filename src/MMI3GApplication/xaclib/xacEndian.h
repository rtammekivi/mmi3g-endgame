#ifndef XACENDIAN_H
#define XACENDIAN_H

static inline unsigned short xacSwap16(short value)
{
    unsigned short swapped;
    __asm__("swap.b %0, %0;" : "=r"(swapped) : "0"(value));
    return swapped;
}

static inline unsigned xacSwap32(unsigned value)
{
    unsigned swapped;
    __asm__("swap.b %0, %0;"
            "swap.w %0, %0;"
            "swap.b %0, %0;"
            : "=r"(swapped)
            : "0"(value));
    return swapped;
}

#define XAC_BE16(value) xacSwap16(value)
#define XAC_BE32(value) xacSwap32(value)

#define XAC_SHORT(p) ((short)((p)[0] << 8 | (unsigned char)(p)[1]))
#define XAC_SIZE(p) ((unsigned char)(p)[0] << 8 | (unsigned char)(p)[1])

#endif

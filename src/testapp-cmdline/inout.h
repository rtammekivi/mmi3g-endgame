#ifndef INOUT_H
#define INOUT_H

static __inline__ uint8_t in8(uintptr_t port)
{
    return *(volatile uint8_t *)port;
}

static __inline__ uint16_t in16(uintptr_t port)
{
    return *(volatile uint16_t *)port;
}

static __inline__ uint32_t in32(uintptr_t port)
{
    return *(volatile uint32_t *)port;
}

static __inline__ void *in8s(void *buf, unsigned len, uintptr_t port)
{
    uint8_t *p = buf;

    while (len--)
        *p++ = *(volatile uint8_t *)port;
    return p;
}

static __inline__ void *in16s(void *buf, unsigned len, uintptr_t port)
{
    uint16_t *p = buf;

    while (len--)
        *p++ = *(volatile uint16_t *)port;
    return p;
}

static __inline__ void *in32s(void *buf, unsigned len, uintptr_t port)
{
    uint32_t *p = buf;

    while (len--)
        *p++ = *(volatile uint32_t *)port;
    return p;
}

static __inline__ void out8(uintptr_t port, uint8_t val)
{
    *(volatile uint8_t *)port = val;
}

static __inline__ void out16(uintptr_t port, uint16_t val)
{
    *(volatile uint16_t *)port = val;
}

static __inline__ void out32(uintptr_t port, uint32_t val)
{
    *(volatile uint32_t *)port = val;
}

static __inline__ void *out8s(const void *buf, unsigned len, uintptr_t port)
{
    const uint8_t *p = buf;

    while (len--)
        *(volatile uint8_t *)port = *p++;
    return (void *)p;
}

static __inline__ void *out16s(const void *buf, unsigned len, uintptr_t port)
{
    const uint16_t *p = buf;

    while (len--)
        *(volatile uint16_t *)port = *p++;
    return (void *)p;
}

static __inline__ void *out32s(const void *buf, unsigned len, uintptr_t port)
{
    const uint32_t *p = buf;

    while (len--)
        *(volatile uint32_t *)port = *p++;
    return (void *)p;
}

static __inline__ uint16_t inle16(uintptr_t port)
{
    return *(volatile uint16_t *)port;
}

static __inline__ uint32_t inle32(uintptr_t port)
{
    return *(volatile uint32_t *)port;
}

static __inline__ void outle16(uintptr_t port, uint16_t val)
{
    *(volatile uint16_t *)port = val;
}

static __inline__ void outle32(uintptr_t port, uint32_t val)
{
    *(volatile uint32_t *)port = val;
}

#endif

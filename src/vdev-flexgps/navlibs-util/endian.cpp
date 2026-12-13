#include <string.h>

void swap16(unsigned short *p)
{
    if (p) {
        unsigned short t = *p;
        unsigned char *s = (unsigned char *)&t;
        unsigned char *d = (unsigned char *)p;
        d[0] = s[1];
        d[1] = s[0];
    }
}

void swap32(unsigned long *p)
{
    if (p) {
        unsigned long t = *p;
        unsigned char *s = (unsigned char *)&t;
        unsigned char *d = (unsigned char *)p;
        d[0] = s[3];
        d[1] = s[2];
        d[2] = s[1];
        d[3] = s[0];
    }
}

unsigned long get32(const void *p)
{
    if (!p)
        return 0;
    unsigned long v;
    memcpy(&v, p, 4);
    return v;
}

unsigned short get16(const void *p)
{
    if (!p)
        return 0;
    unsigned short v;
    memcpy(&v, p, 2);
    return v;
}

long getLong(const void *p)
{
    if (!p)
        return 0;
    union { long l; double d; } v;
    memcpy(&v, p, 4);
    return v.l;
}

unsigned short getU16(const void *p)
{
    if (!p)
        return 0;
    unsigned short v;
    memcpy(&v, p, 2);
    return v;
}

unsigned long get32swap(const void *p)
{
    if (!p)
        return 0;
    unsigned long v;
    memcpy(&v, p, 4);
    swap32(&v);
    return v;
}

unsigned short get16swap(const void *p)
{
    if (!p)
        return 0;
    unsigned short v;
    memcpy(&v, p, 2);
    swap16(&v);
    return v;
}

void put16(void *p, unsigned short v)
{
    if (p)
        memcpy(p, &v, 2);
}

void put32(void *p, unsigned long v)
{
    if (p)
        memcpy(p, &v, 4);
}


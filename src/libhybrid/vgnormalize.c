typedef struct VGIVec {
    int x;
    int y;
} VGIVec;

typedef struct VGIScaled {
    int x;
    int y;
    int e;
} VGIScaled;

extern const int vgiNormTable[][3] __asm__("d_000496d8") __attribute__((visibility("hidden")));
extern const int vgiInvLengthTable[][3] __asm__("d_000497f8") __attribute__((visibility("hidden")));

VGIVec vgiNormalize(int x, int y)
{
    VGIVec o;
    int one = 0x4000;
    int d = x * x + y * y;
    int s;

    if (d == 0) {
        o.x = 0;
        o.y = one;
        return o;
    }
    if (d >= one << 14) {
        d >>= 14;
        s = 14;
    } else {
        d >>= 12;
        s = 13;
    }
    {
        const int *k = vgiNormTable[(d - one) >> 11];
        int r = k[0];

        r = (r * d + k[1]) >> 14;
        r = (r * d + k[2]) >> 14;
        {
            VGIVec t;
            register int a __asm__("r2") = r * x;
            register int n __asm__("r3") = -s;
            int b = r * y;

            t.x = a >> -n;
            t.y = b >> -n;
            o = t;
        }
    }
    return o;
}

int vgiInvLength(VGIScaled v)
{
    int one = 0x4000;
    int d = v.x * v.x + v.y * v.y;

    if (d == 0)
        return 0;
    if (d >= one << 14) {
        d >>= 14;
    } else {
        d >>= 12;
        v.e++;
    }
    {
        const int *k = vgiInvLengthTable[(d - one) >> 11];
        register int r __asm__("r7") = k[0];

        r = (r * d + k[1]) >> 14;
        r = (r * d + k[2]) >> 14;
        {
            int n = -v.e;

            r <<= n & ~(n >> 31);
            n = v.e;
            return r >> (n & ~(n >> 31));
        }
    }
}

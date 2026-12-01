/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
__asm__(".global FUN_08284fe0\n.set FUN_08284fe0, _ZN9CNvRandomC1Em");
__asm__(".global FUN_08285000\n.set FUN_08285000, _ZN9CNvRandom4SeedEm");
__asm__(".global FUN_08285180\n.set FUN_08285180, _ZN9CNvRandom4NextEj");

extern const unsigned long nv_random_mag01[2] __asm__("d_082c2390");

class CNvRandom {
public:
    CNvRandom(unsigned long s);
    void Seed(unsigned long s);
    unsigned long Int32();
    unsigned Next(unsigned n);
    double Real();
    unsigned long Next();

private:
    unsigned long mt[624];
    unsigned long mti;
};

CNvRandom::CNvRandom(unsigned long s)
{
    Seed(s);
}

void CNvRandom::Seed(unsigned long s)
{
    mt[0] = s;
    for (mti = 1; mti < 624; mti++)
        mt[mti] = 1812433253UL * (mt[mti - 1] ^ (mt[mti - 1] >> 30)) + mti;
}

unsigned long CNvRandom::Int32()
{
    unsigned long y;
    if (mti >= 624) {
        unsigned long kk;
        for (kk = 0; kk < 624 - 397; kk++) {
            y = (mt[kk] & 0x80000000UL) | (mt[kk + 1] & 0x7fffffffUL);
            mt[kk] = mt[kk + 397] ^ (y >> 1) ^ nv_random_mag01[y & 0x1UL];
        }
        for (; kk < 624 - 1; kk++) {
            y = (mt[kk] & 0x80000000UL) | (mt[kk + 1] & 0x7fffffffUL);
            mt[kk] = mt[kk + (397 - 624)] ^ (y >> 1) ^ nv_random_mag01[y & 0x1UL];
        }
        y = (mt[624 - 1] & 0x80000000UL) | (mt[0] & 0x7fffffffUL);
        mt[624 - 1] = mt[397 - 1] ^ (y >> 1) ^ nv_random_mag01[y & 0x1UL];
        mti = 0;
    }
    y = mt[mti++];
    y ^= (y >> 11);
    y ^= (y << 7) & 0x9d2c5680UL;
    y ^= (y << 15) & 0xefc60000UL;
    y ^= (y >> 18);
    return y;
}

unsigned CNvRandom::Next(unsigned n)
{
    return (unsigned)(Real() * n);
}

double CNvRandom::Real()
{
    return Int32() * (1.0 / 4294967296.0);
}

unsigned long CNvRandom::Next()
{
    return Int32();
}

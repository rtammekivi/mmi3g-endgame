static inline int is_prime(unsigned int n)
{
    unsigned int i;
    unsigned int q;

    if (n % 2 == 0)
        return 0;
    for (i = 3; i <= (q = n / i); i += 2) {
        if (n == q * i)
            return 0;
    }
    return 1;
}

unsigned int hash_prime(unsigned int n) __asm__("FUN_00016ee8");

unsigned int hash_prime(unsigned int n)
{
    unsigned int p = n * 11 + 22;

    p /= 10;
    p |= 3;
    while (p != 0) {
        if (is_prime(p) == 1)
            break;
        p += 4;
    }
    return p;
}

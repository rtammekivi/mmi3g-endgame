void otp(const unsigned char *key, unsigned char *out, const unsigned char *in, unsigned long len)
{
    unsigned short i;

    for (i = 0; i < len; i++)
        out[i] = key[i] ^ in[i];
}

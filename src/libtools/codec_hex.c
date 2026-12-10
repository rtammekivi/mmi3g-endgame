extern void *memcpy(void *d, const void *s, unsigned n);

int StarRec_HexCodecEncode(const unsigned char *in, unsigned n, char *out, unsigned *outlen)
{
    char tab[17] = "0123456789ABCDEF";
    int rc = 0;
    unsigned i;
    unsigned j = 0;
    if (in == 0)
        rc = 1;
    else if (outlen == 0)
        rc = 1;
    else if (out == 0)
        *outlen = n * 2 + 1;
    else if (n == 0) {
        if (*outlen != 0)
            *out = 0;
        else
            rc = 4;
    } else if (*outlen < n * 2 + 1)
        rc = 4;
    else {
        for (i = 0; i < n; i++) {
            out[j++] = tab[in[i] >> 4];
            out[j++] = tab[in[i] & 15];
        }
        out[j] = 0;
    }
    return rc;
}

int StarRec_HexCodecDecode(const unsigned char *in, unsigned n, unsigned char *out, unsigned *outlen)
{
    int rc = 0;
    unsigned i = 0;
    int v;
    if (in == 0 || outlen == 0 || (n & 1))
        rc = 1;
    else if (out == 0)
        *outlen = n >> 1;
    else if (*outlen < n >> 1)
        rc = 4;
    else if (n > 0) {
        do {
            v = in[i];
            if (((v & 0xdf) - 65) <= 5u)
                v = (in[i] & 15) + 9;
            else if ((unsigned char)(v - 48) > 9) {
                i = n;
                rc = 3;
            } else
                v = in[i] & 15;
            if (rc == 0) {
                *out = v << 4;
                i++;
                v = in[i];
                if (((v & 0xdf) - 65) <= 5u)
                    v = (in[i] & 15) + 9;
                else if ((unsigned char)(v - 48) > 9) {
                    i = n;
                    rc = 3;
                } else
                    v = in[i] & 15;
                if (rc == 0) {
                    *out |= v;
                    i++;
                }
            }
            out++;
        } while (i < n);
    }
    return rc;
}

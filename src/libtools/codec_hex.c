int StarRec_HexCodecEncode(const unsigned char *in, const unsigned int n, char *out, unsigned int *outlen)
{
    char digits[17] = "0123456789ABCDEF";
    int rc = 0;
    unsigned int i;
    unsigned int j = 0;
    const unsigned char *p;

    if (in == 0)
        rc = 1;
    else if (outlen == 0)
        rc = 1;
    else if (out == 0)
        *outlen = n * 2 + 1;
    else if (n != 0) {
        p = in;
        if (n * 2 + 1 > *outlen)
            rc = 4;
        else {
            for (i = 0; i < n; i++) {
                out[j++] = digits[p[i] >> 4];
                out[j++] = digits[p[i] & 15];
            }
            out[j] = 0;
        }
    } else if (*outlen != 0)
        *out = 0;
    else
        rc = 4;
    return rc;
}

int StarRec_HexCodecDecode(const unsigned char *in, const unsigned int n, unsigned char *out, unsigned int *outlen)
{
    int rc = 0;
    unsigned int i = 0;

    if (in == 0)
        rc = 1;
    else if (outlen == 0)
        rc = 1;
    else if ((n & 1) != 0)
        rc = 1;
    else if (out == 0)
        *outlen = n >> 1;
    else if (*outlen < n >> 1)
        rc = 4;
    else {
        while (i < n) {
            if ((unsigned)((in[i] & 0xdf) - 'A') <= 5) {
                *out = ((in[i++] & 15) + 9) << 4;
            } else if ((unsigned char)(in[i] - '0') <= 9) {
                *out = (in[i++] & 15) << 4;
            } else {
                i = n;
                rc = 3;
            }
            if (rc == 0) {
                if ((unsigned)((in[i] & 0xdf) - 'A') <= 5) {
                    *out |= (in[i++] & 15) + 9;
                } else if ((unsigned char)(in[i] - '0') <= 9) {
                    *out |= in[i++] & 15;
                } else {
                    i = n;
                    rc = 3;
                }
                out++;
            }
        }
    }
    return rc;
}

extern void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n);

int StarRec_NoneCodecEncode(const char *in, const unsigned int n, char *out, unsigned int *outlen)
{
    int rc = 0;

    if (in == 0)
        rc = 1;
    else if (outlen == 0)
        rc = 1;
    else if (out == 0)
        *outlen = n + 1;
    else if (n != 0) {
        if (n + 1 > *outlen)
            rc = 4;
        else {
            StarRec_PAL_memcpy(out, in, n);
            out[n] = 0;
        }
    } else if (*outlen != 0)
        *out = 0;
    else
        rc = 4;
    return rc;
}

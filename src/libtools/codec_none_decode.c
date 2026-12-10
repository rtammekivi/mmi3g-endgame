extern void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n);

int StarRec_NoneCodecDecode(const char *in, unsigned int n, char *out, unsigned int *outlen)
{
    int rc = 0;

    if (in == 0)
        rc = 1;
    else if (outlen == 0)
        rc = 1;
    else if (out == 0)
        *outlen = n;
    else if (*outlen >= n)
        StarRec_PAL_memcpy(out, in, n);
    else
        rc = 4;
    return rc;
}

extern const char b64_tab[] __asm__("s_000796cc") __attribute__((visibility("hidden")));
extern const signed char b64_dec[] __asm__("s_000795cc") __attribute__((visibility("hidden")));

int StarRec_Base64Encode(const unsigned char *in, unsigned int n, char *out, unsigned int *outlen)
{
    int rc = 0;
    int done = 0;
    unsigned int pos = 0;
    unsigned int need;
    unsigned int i;
    unsigned char b;
    unsigned int c;

    if (in == 0 || outlen == 0 || n == 0)
        rc = 1;
    else {
        need = (n * 8 + 5) / 6 + 1;
        i = n;
        if (out == 0)
            *outlen = need;
        else if (need > *outlen)
            rc = 1;
        else {
            while (i-- != 0 && done == 0) {
                b = *in++;
                out[pos] = b64_tab[b >> 2];
                pos++;
                b = (b << 4) & 48;
                if (i-- == 0) {
                    out[pos] = b64_tab[b];
                    pos++;
                    done = 1;
                } else {
                    c = *in++;
                    out[pos] = b64_tab[b | (c >> 4)];
                    pos++;
                    b = (c & 15) << 2;
                    if (i-- == 0) {
                        out[pos] = b64_tab[b];
                        pos++;
                        done = 1;
                    } else {
                        c = *in++;
                        b |= c >> 6;
                        out[pos] = b64_tab[b];
                        pos++;
                        out[pos] = b64_tab[c & 63];
                        pos++;
                    }
                }
            }
            out[pos] = 0;
        }
    }
    return rc;
}


int StarRec_Base64Decode(const unsigned char *in, unsigned int n, unsigned char *out, unsigned int *outlen)
{
    int rc = 0;
    unsigned int cnt = 0;
    unsigned int i = 0;
    unsigned int need;
    const unsigned char *p;
    signed char a, b;

    if (in == 0 || outlen == 0 || n == 0)
        rc = 1;
    else {
        need = n * 6 / 8;
        if (out == 0)
            *outlen = need;
        else if (need > *outlen)
            rc = 1;
        else {
            p = in;
            while ((i < n) & (rc == 0)) {
                a = b64_dec[p[i]];
                i++;
                if (a < 0)
                    rc = 3;
                else if (i < n) {
                    b = b64_dec[p[i]];
                    i++;
                    if (b < 0)
                        rc = 3;
                    else {
                        *out++ = (unsigned char)a << 2 | (unsigned char)b >> 4;
                        cnt++;
                        if (i < n) {
                            a = b64_dec[p[i]];
                            i++;
                            if (a < 0)
                                rc = 3;
                            else {
                                *out++ = (unsigned char)b << 4 | (unsigned char)a >> 2;
                                cnt++;
                                if (i < n) {
                                    b = b64_dec[p[i]];
                                    i++;
                                    if (b < 0)
                                        rc = 3;
                                    else {
                                        *out++ = (unsigned char)a << 6 | b;
                                        cnt++;
                                    }
                                }
                            }
                        }
                    }
                }
                *outlen = cnt;
            }
        }
    }
    return rc;
}

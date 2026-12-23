typedef struct AnsDecoder {
    unsigned char *p;
    unsigned char *in;
    unsigned short *out;
    unsigned short *outPos;
    unsigned int outSize;
    unsigned int bits;
    int nbits;
    int left;
    int symbols;
    int history;
    int shift;
    int index;
    int value;
    int mode;
    int width;
    int *buf;
    int *offset;
    int *base;
    const unsigned int *mask;
    int underflow;
    unsigned int resume;
    int pending;
    int modePending;
    int countBits;
} AnsDecoder;

extern void *internStarRec_PAL_realloc(void *p, unsigned n);
extern int StarRec_PAL_GetEndianess(void);
__attribute__((visibility("hidden"))) int ans_get_bits(AnsDecoder *h, int n, int *out) __asm__("FUN_000345f8");

int StarRec_ANS_Decoder_Decode(AnsDecoder *h, const unsigned char *src, int n, unsigned short **out,
                               unsigned int *count)
{
    int *buf;
    int offset;
    int done = 0;
    int rc = 0;
    _Bool stop = 0;
    int i;

    if (h == 0)
        rc = 1;
    else if (src == 0)
        rc = 1;
    else if (h->buf == 0)
        rc = 1;
    else if (h->outSize == 0)
        rc = 1;
    else if (n == 0)
        rc = 1;
    else if ((n & 1) != 0)
        rc = 1;
    else if (out == 0)
        rc = 1;
    else if (count == 0)
        rc = 1;
    else if (*count != 0)
        rc = 1;
    else if (h->symbols <= 0 && !(h->resume == 2 && h->mode == 5))
        rc = 1;
    else {
        h->p = h->in;
        h->outPos = h->out;
        buf = h->buf;
        offset = *h->offset;
        h->left = n;
        for (i = 0; i < n; i++)
            h->p[i] = src[i];
        if (h->modePending == 1) {
            if (ans_get_bits(h, 2, &h->mode) != 0)
                rc = 3;
            else
                h->modePending = 0;
        }
        if (rc == 0) {
            while ((h->mode != 4) & !stop) {
                switch (h->mode) {
                case 8:
                    for (i = 0; i < h->symbols; i++)
                        buf[i] = 0;
                    h->index = i;
                    done = 1;
                    break;
                case 0:
                    if (h->resume <= 1) {
                        h->width = 0;
                        if (ans_get_bits(h, 3, &h->width) != 0)
                            rc = 3;
                        if (h->underflow != 0) {
                            h->resume = 1;
                            stop = 1;
                        }
                    }
                    if ((rc == 0) & !stop) {
                        if (h->index == 0 && h->resume != 2)
                            h->value = 0;
                        for (i = h->index; i < h->symbols; i++) {
                            if (ans_get_bits(h, h->width + 1, &h->value) != 0) {
                                rc = 3;
                                i = h->symbols;
                            } else if (h->underflow != 0) {
                                h->index = i;
                                i = h->symbols;
                            } else if (h->value & 1) {
                                buf[i] = ~(h->value >> 1) + offset;
                            } else {
                                buf[i] = (h->value >> 1) + offset;
                            }
                        }
                        if (h->underflow != 0) {
                            h->resume = 2;
                            stop = 1;
                        } else {
                            done = 1;
                            h->index = i;
                            h->resume = 0;
                        }
                    }
                    break;
                case 1:
                    if (h->resume <= 1) {
                        h->width = 0;
                        if (ans_get_bits(h, 3, &h->width) != 0)
                            rc = 3;
                        if (h->underflow != 0) {
                            h->resume = 1;
                            stop = 1;
                        }
                    }
                    if ((rc == 0) & !stop) {
                        if (h->index == 0 && h->resume != 2)
                            h->value = 0;
                        for (i = h->index; i < h->symbols; i++) {
                            if (ans_get_bits(h, h->width + 1, &h->value) != 0) {
                                rc = 3;
                                i = h->symbols;
                            } else if (h->underflow != 0) {
                                h->index = i;
                                i = h->symbols;
                            } else if (h->value & 1) {
                                buf[i] = ~(h->value >> 1) + buf[i - 1];
                            } else {
                                buf[i] = (h->value >> 1) + buf[i - 1];
                            }
                        }
                        if (h->underflow != 0) {
                            h->resume = 2;
                            stop = 1;
                        } else {
                            h->index = i;
                            done = 1;
                            h->resume = 0;
                        }
                    }
                    break;
                case 2:
                    if (h->resume <= 1) {
                        h->width = 0;
                        if (ans_get_bits(h, 3, &h->width) != 0)
                            rc = 3;
                        if (h->underflow != 0) {
                            h->resume = 1;
                            stop = 1;
                        }
                    }
                    if ((rc == 0) & !stop) {
                        if (h->index == 0 && h->resume != 2)
                            h->value = 0;
                        for (i = h->index; i < h->symbols; i++) {
                            if (ans_get_bits(h, h->width + 1, &h->value) != 0) {
                                rc = 3;
                                i = h->symbols;
                            } else if (h->underflow != 0) {
                                h->index = i;
                                i = h->symbols;
                            } else if (h->value & 1) {
                                buf[i] = ~(h->value >> 1) + (2 * buf[i - 1] - buf[i - 2]);
                            } else {
                                buf[i] = (h->value >> 1) + (2 * buf[i - 1] - buf[i - 2]);
                            }
                        }
                        if (h->underflow != 0) {
                            h->resume = 2;
                            stop = 1;
                        } else {
                            h->index = i;
                            done = 1;
                            h->resume = 0;
                        }
                    }
                    break;
                case 3:
                    if (h->resume <= 1) {
                        h->width = 0;
                        if (ans_get_bits(h, 3, &h->width) != 0)
                            rc = 3;
                        if (h->underflow != 0) {
                            h->resume = 1;
                            stop = 1;
                        }
                    }
                    if ((rc == 0) & !stop) {
                        if (h->index == 0 && h->resume != 2)
                            h->value = 0;
                        for (i = h->index; i < h->symbols; i++) {
                            if (ans_get_bits(h, h->width + 1, &h->value) != 0) {
                                rc = 3;
                                i = h->symbols;
                            } else if (h->underflow != 0) {
                                h->index = i;
                                i = h->symbols;
                            } else if (h->value & 1) {
                                buf[i] = ~(h->value >> 1) + 3 * (buf[i - 1] - buf[i - 2]) + buf[i - 3];
                            } else {
                                buf[i] = (h->value >> 1) + 3 * (buf[i - 1] - buf[i - 2]) + buf[i - 3];
                            }
                        }
                        if (h->underflow != 0) {
                            h->resume = 2;
                            stop = 1;
                        } else {
                            h->index = i;
                            done = 1;
                            h->resume = 0;
                        }
                    }
                    break;
                case 5:
                    if (h->resume <= 1) {
                        if (ans_get_bits(h, 2, &h->countBits) != 0)
                            rc = 3;
                        if (h->underflow != 0) {
                            h->resume = 1;
                            stop = 1;
                        } else {
                            h->resume = 0;
                        }
                    }
                    if ((rc == 0) & !stop) {
                        if (ans_get_bits(h, h->countBits, &h->symbols) != 0)
                            rc = 3;
                        if (h->underflow != 0) {
                            h->resume = 2;
                            stop = 1;
                        } else {
                            h->resume = 0;
                            h->countBits = 0;
                        }
                    }
                    break;
                case 6:
                    if (ans_get_bits(h, 2, &h->shift) != 0) {
                        rc = 3;
                    } else if (h->underflow != 0) {
                        h->resume = 1;
                        stop = 1;
                    } else {
                        h->resume = 0;
                    }
                    break;
                case 4:
                case 7:
                    rc = 3;
                    break;
                default:
                    rc = 3;
                    break;
                }
                if (rc == 0) {
                    if (done == 1 && h->index == h->symbols) {
                        unsigned short *first;

                        for (i = -h->history; i < 0; i++)
                            buf[i] = buf[h->symbols + i];
                        if (h->shift != 0) {
                            for (i = 0; i < h->symbols; i++)
                                buf[i] = buf[i] << h->shift;
                        }
                        if (h->outSize <= *count) {
                            unsigned short *grown;

                            h->outSize += h->symbols;
                            grown = internStarRec_PAL_realloc(h->out, h->outSize * 2);
                            if (grown == 0) {
                                rc = 2;
                                h->mode = 4;
                            } else {
                                h->out = grown;
                                h->outPos = grown + *count;
                            }
                        }
                        first = h->outPos;
                        for (i = 0; i < h->symbols; i++) {
                            if (h->buf[i] > 0x7fff)
                                *h->outPos++ = 0x7fff;
                            else
                                *h->outPos++ = h->buf[i];
                        }
                        if (StarRec_PAL_GetEndianess() == 1) {
                            unsigned short *p = first;

                            for (i = 0; i < h->symbols; i++) {
                                *p = (*p & 0xff) << 8 | (*p & 0xff00) >> 8;
                                p++;
                            }
                        }
                        *count += h->symbols;
                        done = 0;
                        stop = 0;
                        h->index = 0;
                    }
                    if (h->resume == 0) {
                        if (ans_get_bits(h, 2, &h->mode) != 0) {
                            h->mode = 4;
                            rc = 3;
                        }
                        if (h->underflow != 0) {
                            stop = 1;
                            h->modePending = 1;
                        } else {
                            h->resume = 0;
                        }
                    }
                } else {
                    h->mode = 4;
                }
            }
            *out = h->out;
        }
    }
    return rc;
}

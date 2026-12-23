typedef struct CaseEntry {
    char from[8];
    char to[4];
    int flags;
} CaseEntry;

typedef struct CaseHash {
    int *first;
    unsigned int size;
    CaseEntry *entries;
} CaseHash;

extern const char ascii_lower[] __asm__("d_0007efd4") __attribute__((visibility("hidden")));

int UTF8_Lower_Hashed(CaseHash *h, const unsigned char *s, char *out, int room)
{
    unsigned int code;
    const unsigned char *p;
    int n;
    unsigned char c;
    int k;
    int i;

    if (h == 0 || s == 0 || out == 0 || room <= 0)
        return 0x501;
    while (*s != 0) {
        n = -7;
        code = 0;
        switch (*s >> 4) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            if (room-- <= 1)
                return 0x581;
            *out++ = ascii_lower[*s++];
            continue;
        case 8:
        case 9:
        case 10:
        case 11:
            return 0x583;
        case 12:
        case 13:
            n = 2;
            if (s[0] <= 0xc1)
                return 0x583;
            break;
        case 14:
            n = 3;
            if (s[0] == 0xe0 && s[1] <= 0x9f)
                return 0x583;
            break;
        case 15:
            n = 4;
            if (s[0] == 0xf0 && s[1] <= 0x8f)
                return 0x583;
            break;
        }
        for (k = n - 1; k >= 0; k--) {
            if (k != 0 && (s[k] & 0xc0) != 0x80)
                return 0x583;
            code = (code << 8) + s[k];
        }
        i = h->first[code % h->size];
        if (i >= 0) {
            do {
                for (k = 0; s[k] == (p = (const unsigned char *)(i * sizeof(CaseEntry) + (int)h->entries))[k]; k++) {
                    if (k == n - 1) {
                        p = h->entries[i].to;
                        if (*p == 0)
                            goto copy;
                        for (k = 0; k <= 3; k++) {
                            c = h->entries[i].to[k];
                            if (c == 0)
                                break;
                            if (room-- <= 1)
                                return 0x581;
                            *out++ = c;
                        }
                        goto next;
                    }
                }
            } while (h->entries[i++].flags & 0x20);
        }
    copy:
        for (k = 0; k < n; k++) {
            if (room-- <= 1)
                return 0x581;
            *out++ = s[k];
        }
    next:
        s += n;
    }
    if (room <= 0)
        return 0x581;
    *out = 0;
    return 0;
}

/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

int Tts_Compare(const void *a, const void *b, int size) __asm__("FUN_080d1a54");

int Spellm_UpdateList(struct Spellm *spellm, int all)
{
    unsigned char map[201];
    const unsigned char *p = spellm->f92;
    int limit = 4;
    int small;
    const unsigned char *header;
    int index = 0;
    const unsigned char *table;
    int num;
    int total;
    int size;
    int pos;
    int first;
    int hash;
    int i;
    int kind;
    const unsigned char *end;
    int found;
    int off;
    int k;
    int n;
    int row;

    do {
        unsigned int sum = 0;
        int factor;
        int count;
        int check;
        int version;
        int tries;
        int add;
        int i;

        if (p == 0)
            return 6;
        tries = 0;
        for (;;) {
            if (Tts_Compare(p, "SPM_V", 5) == 0)
                break;
            if (tries == limit)
                return 6;
            p += 2;
            tries++;
        }
        limit = 2;
        if ((char)p[4] != 'V' || p[5] != 1 || p[6] > 2)
            return 6;
        small = 0;
        if (p[6] == 0)
            small = 1;
        spellm->f0 = p[5] << 8;
        spellm->f0 = (spellm->f0 | p[6]) << 8;
        spellm->f0 |= p[7];
        if (Tts_Compare(p + 8, "\r\n\r\n", 4) != 0)
            return 6;
        count = small ? p[12] | p[13] << 8 : Tts_ReadInt(p + 12);
        check = small ? p[14] : Tts_ReadInt(p + 16);
        off = small ? 15 : 20;
        for (factor = 0, i = off; i < count + off; i++) {
            int c = p[i];
            int term;

            factor &= 0xff;
            if (small)
                term = c;
            else
                term = ++factor * c;
            sum = (sum + term) & 0xffffff;
        }
        if (small)
            sum = (unsigned char)sum;
        if (check != sum)
            return 6;
        add = __builtin_expect(small, 0) ? p[15] : Tts_ReadInt(p + 20);
        table = p + off + add;
        header = small ? p + 16 : p + 24;
        found = 0;
        spellm->f4 = Tts_ReadInt(header);
        version = (spellm->f4 - 1) & 0x7fffffff;
        if (index == spellm->f172 || (version & -spellm->f172) == -spellm->f172)
            found = 1;
        if (spellm->f4 < 0) {
            if (tries < 2)
                return 6;
            p += Tts_ReadInt(p - 4);
        } else if (!found) {
            return 16;
        }
        index++;
    } while (!found);
    spellm->f8 = Tts_ReadInt(header + 4);
    spellm->startLang = Tts_ReadInt(header + 8);
    spellm->f16 = small ? 0 : Tts_ReadInt(header + 12);
    spellm->f76 = small ? header[12] + header[13] : Tts_ReadInt(header + 16);
    if ((unsigned int)spellm->f0 > 0x10101) {
        const unsigned char *list = header + Tts_ReadInt(header + 20) * 12;
        const unsigned char *q;

        list += spellm->f76 * 4 + 24;
        q = list + Tts_ReadInt(list) + 4;
        q += Tts_ReadInt(q) + 4;
        spellm->f28[0] = Tts_ReadInt(q);
        q += 4;
        spellm->f28[1] = (int)q;
        q += spellm->f28[0] * 4;
        spellm->numLangs = Tts_ReadInt(q);
        q += 4;
        spellm->langs = (char *)q;
    } else {
        spellm->numLangs = 0;
        spellm->f28[0] = 0;
    }
    if (all)
        return 0;
    num = small ? 0 : Tts_ReadInt(header + 20);
    total = spellm->f76 + num;
    size = (total + 1) << 1;
    spellm->f80 = 3;
    while (size > spellm->f80)
        spellm->f80 = spellm->f80 * 2 + 1;
    size = spellm->f80 + 1;
    spellm->f84 = internStarRec_PAL_malloc(size * 4);
    if (spellm->f84 == 0)
        return 4;
    Tts_Fill(spellm->f84, 0, size * 4);
    spellm->f88 = internStarRec_PAL_malloc((total + 1) * 16);
    if (spellm->f88 == 0)
        return 4;
    Tts_Fill(spellm->f88, 0, (total + 1) * 16);
    pos = 1;
    first = 0;
    if (spellm->f76 + 5 > 128)
        return 5;
    for (hash = 0; hash < 128; hash++)
        ((int *)spellm->r224)[hash] = 63;
    for (hash = 0; hash < size; hash++) {
        for (i = 0; i < total; i++) {
            int unit;
            int letters;
            int ids[2] = {0, 0};

            letters = header[12];
            k = spellm->f40 & 2 ? total - i - 1 : i;
            if (small) {
                if (k < letters)
                    unit = k + 65;
                else
                    unit = header[k - letters + 14];
                ((int *)spellm->r224)[k] = unit;
            } else if (k >= num) {
                unit = ids[0] = Tts_ReadInt(header + (k - num) * 4 + 24);
                ((int *)spellm->r224)[k - num] = ids[0];
            } else {
                int flags = spellm->f40;

                if (flags & 1) {
                    const unsigned char *q = header + (spellm->f76 + k * 3) * 4;

                    unit = Tts_ReadInt(q + 24);
                    ids[0] = Tts_ReadInt(q + 28);
                    ids[1] = Tts_ReadInt(q + 32);
                    if (ids[1] != 0 && (flags & 4) == 0)
                        unit = hash + 1;
                    if (spellm->f40 & 8)
                        ids[1] = 0;
                } else {
                    unit = hash + 1;
                }
            }
            if ((spellm->f80 & unit) == hash) {
                int m;
                int j;
                int link;

                if (small)
                    link = k;
                else
                    link = spellm->f76 + 1;
                if (!first) {
                    ((int *)spellm->f84)[hash] = pos;
                    first = 1;
                }
                ((int *)spellm->f88)[pos] = unit;
                pos++;
                for (m = 0; m < 2; m++) {
                    for (j = 0; !small && j < spellm->f76; j++) {
                        if (ids[m] == Tts_ReadInt(header + j * 4 + 24)) {
                            link = j;
                            break;
                        }
                    }
                    ((int *)spellm->f88)[pos++] = link;
                    link = 0x7fffffff;
                }
            }
        }
        pos += first;
        first = 0;
    }
    if ((unsigned int)spellm->f0 > 0x10100) {
        const unsigned char *q = header + Tts_ReadInt(header + 20) * 12;

        q += spellm->f76 * 4 + 24;
        for (kind = 0; kind < 2; kind++) {
            int len = Tts_ReadInt(q);
            unsigned char *out;
            int c;
            int m;

            end = q + len + 4;
            q += 4;
            if (len != 0) {
                (&spellm->replace)[kind] = internStarRec_PAL_malloc(1024);
                (&spellm->f212)[kind] = out = internStarRec_PAL_malloc(len + 1024);
                if ((&spellm->replace)[kind] == 0 || out == 0)
                    return 4;
                for (c = 255; c >= 0; c--) {
                    (&spellm->replace)[kind][c] = out;
                    while (len != 0 && q[2] == c) {
                        int diff;
                        int size = q[0];
                        int j;

                        j = 0;
                        diff = size - q[1];
                        if (diff - 2 > 14)
                            return 6;
                        len -= size;
                        for (; j < size; j++) {
                            *out = *q++ - (j < 2);
                            if (j != 2)
                                out++;
                        }
                    }
                    *out++ = 3;
                    *out++ = 0;
                    *out++ = c;
                }
                if (q != end)
                    return 6;
            }
        }
    }
    spellm->f76++;
    n = spellm->f76 + 1;
    spellm->f96 = internStarRec_PAL_malloc(n * n * 3);
    if (spellm->f96 == 0)
        return 4;
    for (row = 0; row <= 200; row++)
        map[row] = row;
    for (row = 0; row < n; row++) {
        int j;

        for (j = 0; j < n; j++) {
            int dst = (row * n + j) * 3;
            int skip = 0;
            int src = dst - row * 3;

            if (row > n - 3) {
                if (row == n - 1)
                    src -= (n - 1) * 3;
                else
                    skip = 1;
            }
            if (j > n - 3) {
                if (j == n - 1)
                    src -= 3;
                else
                    skip = 1;
            }
            ((unsigned char *)spellm->f96)[dst++] = skip ? 0 : map[table[src++]];
            ((unsigned char *)spellm->f96)[dst++] = skip ? 0 : map[table[src++]];
            ((unsigned char *)spellm->f96)[dst] = skip ? 0 : map[table[src]];
        }
    }
    spellm->f100[0] = spellm->f76 * 3 + 3;
    return 0;
}

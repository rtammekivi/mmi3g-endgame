/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

struct SpellmWords {
    int maxWords;
    int maxSymbols;
    char *params;
    unsigned int *symbols;
    int *starts;
    int *offsets;
    char *extraSymbols;
    int numExtraSymbols;
};

#define WORDS(spellm)       ((struct SpellmWords *)&(spellm)->f820[2])
#define INDEX(unit)         ((unit) & 0xffffff)
#define LENGTH(unit)        ((unit) >> 24)
#define UNIT(length, index) (((length) << 24) + (index))

extern const char s_081623e8[];

int StarRec_Crc32Calc(const void *data, int size);
int deflateInit2_(struct SpellmInflate *stream, int level, int method, int windowBits, int memLevel, int strategy,
    const char *version, int size);
int deflate(struct SpellmInflate *stream, int flush);
int deflateEnd(struct SpellmInflate *stream);
void *Spellm_Alloc(void *opaque, unsigned int num, unsigned int size) __asm__("FUN_080cd678");
void Spellm_FreeBlock(void *opaque, void *p) __asm__("FUN_080cd6b4");
void Spellm_Sort(struct Spellm *spellm, unsigned int *units, int num, int forward) __asm__("FUN_080cd5c0");
void Spellm_SortSymbols(struct Spellm *spellm, int from, int to, int *items, int *tmp) __asm__("FUN_080cd6cc");
int Spellm_BiCompressFinish(
    struct Spellm *spellm, char **data, int *size, int compress, int maxSuffixes, int version) __asm__("FUN_080cda00");

#define PUT_BYTE(value)                                    \
    do {                                                   \
        unsigned char byte = (value);                      \
        if (pos == room) {                                 \
            char *grown;                                   \
            room = pos * 4 / 3 + 100;                      \
            grown = internStarRec_PAL_realloc(data, room); \
            if (grown == 0)                                \
                goto noMemory;                             \
            data = grown;                                  \
        }                                                  \
        data[pos++] = byte;                                \
    } while (0)

#define PUT_SHORT(value)               \
    do {                               \
        unsigned short half = (value); \
        PUT_BYTE(half);                \
        PUT_BYTE(half >> 8);           \
    } while (0)

#define PUT_INT(value)                \
    do {                              \
        unsigned int whole = (value); \
        PUT_SHORT(whole);             \
        PUT_SHORT(whole >> 16);       \
    } while (0)

static inline const unsigned int *GetText(struct SpellmWords *words, unsigned int unit)
{
    return words->symbols + words->starts[INDEX(unit)];
}

static inline int GetLength(struct SpellmWords *words, unsigned int unit)
{
    return words->starts[INDEX(unit) + 1] - words->starts[INDEX(unit)];
}

#define COMMON_PREFIX(n, words, units, i)                            \
    do {                                                             \
        int at = (i);                                                \
                                                                     \
        n = 0;                                                       \
        if (at != 0) {                                               \
            int numA = LENGTH((units)[at - 1]);                      \
            int numB = LENGTH((units)[at]);                          \
            const unsigned int *a = GetText(words, (units)[at - 1]); \
            const unsigned int *b = GetText(words, (units)[at]);     \
                                                                     \
            while (n < numA && n < numB && a[n] == b[n])             \
                n++;                                                 \
        }                                                            \
    } while (0)

#define COMMON_SUFFIX(n, words, units, i)                                \
    do {                                                                 \
        int at = (i);                                                    \
                                                                         \
        n = 0;                                                           \
        if (at != 0) {                                                   \
            int numA = LENGTH((units)[at - 1]);                          \
            int numB = LENGTH((units)[at]);                              \
            const unsigned int *a = GetText(words, (units)[at - 1]);     \
            const unsigned int *b = GetText(words, (units)[at]);         \
            int lastA = GetLength(words, (units)[at - 1]) - 1;           \
            int lastB = GetLength(words, (units)[at]) - 1;               \
                                                                         \
            while (n < numA && n < numB && a[lastA - n] == b[lastB - n]) \
                n++;                                                     \
        }                                                                \
    } while (0)

static inline int Build(
    struct Spellm *spellm, char **out, int *outSize, int compress, int limit, int *count, int version)
{
    int limits[8];
    int ret = 0;
    unsigned int *units = 0;
    unsigned int *suffixes = 0;
    int block;
    unsigned short *rows = 0;
    int numUnits;
    int numSuffixes;
    int numSymbols;
    int room = 0;
    int maxLength = 0;
    int sizes;
    int size;
    char *data = 0;
    char *packed = 0;
    int start;
    int packing = 0;
    int dataStart;
    int *map = 0;
    int *counts = 0;
    int mode;
    int maxOffset = 0;
    unsigned char *levels = 0;
    unsigned char *duplicates = 0;
    int numParams;
    int pos = 0;
    int j;
    int n;
    int *items;
    int *tmp;
    int i;

    if (spellm->f740)
        goto aborted;
    if (compress)
        packing = 1;
    numUnits = spellm->f820[1];
    numParams = spellm->f820[0];
    if (!packing || numParams == 0)
        version = 0;
    units = internStarRec_PAL_malloc(numUnits * 4);
    suffixes = internStarRec_PAL_malloc(numUnits * 4);
    if (units == 0 || suffixes == 0)
        goto noMemory;
    for (i = 0; i < numUnits; i++) {
        int length = spellm->starts[INDEX(i) + 1] - spellm->starts[INDEX(i)];

        if (length > maxLength)
            maxLength = length;
        units[i] = UNIT(length, INDEX(i));
    }
    Spellm_Sort(spellm, units, numUnits, 1);
    if (spellm->f740)
        goto aborted;
    if (compress) {
        int k;

        duplicates = internStarRec_PAL_malloc(numUnits);
        if (duplicates == 0)
            goto noMemory;
        for (i = 0; i < numUnits; i++) {
            int duplicate = 0;
            const unsigned int *text = GetText(WORDS(spellm), units[i]);
            int length = LENGTH(units[i]);
            int j;

            for (j = i - 1; j >= 0; j--) {
                const unsigned int *other = GetText(WORDS(spellm), units[j]);

                if (length != LENGTH(units[j]))
                    break;
                k = 0;
                while (k < length && text[k] == other[k])
                    k++;
                if (k < length)
                    break;
            }
            for (k = j + 1; k < i; k++) {
                int same = 1;
                int n;

                for (n = 0; n < numParams; n++) {
                    int p = INDEX(units[k]) * numParams + n;
                    int q = INDEX(units[i]) * numParams + n;
                    int a = WORDS(spellm)->params[p];
                    int b = WORDS(spellm)->params[q];

                    if (b != a)
                        same = 0;
                }
                if (same) {
                    duplicate = 1;
                    break;
                }
            }
            duplicates[INDEX(units[i])] = duplicate;
        }
        if (spellm->f740)
            goto aborted;
        j = 0;
        for (i = 0; i < numUnits; i++) {
            if (!duplicates[i]) {
                int to;

                for (k = 0; k < numParams; k++)
                    spellm->f836[j * numParams + k] = spellm->f836[i * numParams + k];
                for (k = WORDS(spellm)->starts[i], to = WORDS(spellm)->starts[j]; k < WORDS(spellm)->starts[i + 1];
                    k++, to++)
                    WORDS(spellm)->symbols[to] = WORDS(spellm)->symbols[k];
                WORDS(spellm)->offsets[j] = WORDS(spellm)->offsets[i];
                j++;
                WORDS(spellm)->starts[j] = to;
            }
        }
        numUnits = j;
        spellm->f820[1] = j;
        if (spellm->f740)
            goto aborted;
        for (i = 0; i < numUnits; i++) {
            int length = spellm->starts[INDEX(i) + 1] - spellm->starts[INDEX(i)];

            if (length > maxLength)
                maxLength = length;
            units[i] = UNIT(length, INDEX(i));
        }
        Spellm_Sort(spellm, units, numUnits, 1);
        if (spellm->f740)
            goto aborted;
    }
    if (spellm->f820[1] > 5000000) {
        ret = 11;
        goto failed;
    }
    for (i = 0; i < numUnits; i++) {
        int common;
        int next = 0;

        COMMON_PREFIX(common, WORDS(spellm), units, i);
        if (i < numUnits - 1)
            COMMON_PREFIX(next, WORDS(spellm), units, i + 1);
        if (next > common)
            common = next;
        suffixes[i] = UNIT(LENGTH(units[i]) - common, INDEX(units[i]));
    }
    Spellm_Sort(spellm, suffixes, numUnits, 0);
    if (spellm->f740)
        goto aborted;
    if (!compress) {
        int last = 0;

        for (i = 0; i < numUnits; i++) {
            int common = 0;

            if (i < numUnits - 1)
                COMMON_SUFFIX(common, WORDS(spellm), suffixes, i + 1);
            if (last < common)
                last = common;
            if (last > 30)
                last = 30;
            suffixes[i] = UNIT(last, INDEX(suffixes[i]));
            last = common;
        }
    } else {
        int level;

        levels = internStarRec_PAL_malloc(numUnits);
        if (levels == 0)
            goto noMemory;
        for (level = 30; level >= 0; level--) {
            for (i = 0; i < numUnits - 1; i++) {
                COMMON_SUFFIX(levels[i], WORDS(spellm), suffixes, i + 1);
                if (levels[i] > 30)
                    levels[i] = 30;
            }
            for (i = 0; i < numUnits - 1; i++) {
                if (spellm->f740)
                    goto aborted;
                if (levels[i] == level) {
                    int current = levels[i];
                    int before = 0;
                    int after = 0;
                    int num;

                    if (i != 0)
                        before = levels[i - 1];
                    for (n = i;; n++) {
                        if (n == numUnits - 1) {
                            after = 0;
                            break;
                        }
                        after = levels[n];
                        if (after != current)
                            break;
                    }
                    num = n - i + 1;
                    if (after > level || before > level)
                        num++;
                    if (after > level) {
                        num--;
                        after = 0;
                    }
                    if (before > level) {
                        num--;
                        before = 0;
                    }
                    if (after > before)
                        before = after;
                    if ((num - 1) * (current - before) < limit) {
                        int k;

                        for (k = i; k < n; k++)
                            levels[k] = before;
                    }
                }
            }
            for (i = 0; i < numUnits; i++) {
                int after = 0;
                int before = 0;

                if (i != 0)
                    before = levels[i - 1];
                if (i < numUnits - 1)
                    after = levels[i];
                if (after > before)
                    before = after;
                suffixes[i] = UNIT(before, INDEX(suffixes[i]));
            }
            Spellm_Sort(spellm, suffixes, numUnits, 0);
        }
        internStarRec_PAL_free(levels);
        levels = 0;
    }
    suffixes[numUnits - 1] = INDEX(suffixes[numUnits - 1]);
    if (spellm->f740)
        goto aborted;
    Spellm_Sort(spellm, suffixes, numUnits, 0);
    numSuffixes = 1;
    numSymbols = 0;
    for (i = 1; i < numUnits; i++) {
        int length = LENGTH(suffixes[i]);
        int common;

        COMMON_SUFFIX(common, WORDS(spellm), suffixes, i);
        if (common != length) {
            numSymbols += length - common;
            suffixes[numSuffixes++] = suffixes[i];
        }
    }
    if (numSuffixes > 30000) {
        ret = 15;
        goto failed;
    }
    rows = internStarRec_PAL_malloc(numUnits * 2);
    if (rows == 0)
        goto noMemory;
    for (i = 0; i < numUnits; i++) {
        int lo = -1;
        int hi = numSuffixes;
        int common = -1;
        int commonHi = -1;
        const unsigned int *text = GetText(WORDS(spellm), units[i]);
        int length = GetLength(WORDS(spellm), units[i]);

        while (hi - lo > 1) {
            int mid = (lo + hi) >> 1;
            int less;
            int size = LENGTH(suffixes[mid]);
            const unsigned int *other = GetText(WORDS(spellm), suffixes[mid]);
            int num = GetLength(WORDS(spellm), suffixes[mid]);

            n = 0;
            for (;;) {
                if (n == size) {
                    less = 0;
                    break;
                }
                if (n == length) {
                    less = 1;
                    n = 0;
                    break;
                }
                if (text[length - 1 - n] != other[num - 1 - n]) {
                    less = text[length - 1 - n] < other[num - 1 - n];
                    n = 0;
                    break;
                }
                n++;
            }
            if (less) {
                hi = mid;
                commonHi = n;
            } else {
                lo = mid;
                common = n;
            }
        }
        if (commonHi > common) {
            lo = hi;
            common = commonHi;
        }
        if (common == 0) {
            for (;;) {
                int size = LENGTH(suffixes[lo]);
                const unsigned int *other = GetText(WORDS(spellm), suffixes[lo]);
                int num = GetLength(WORDS(spellm), suffixes[lo]);

                for (common = 0; common < size; common++) {
                    if (other[num - 1 - common] != text[length - 1 - common])
                        break;
                }
                if (common == size)
                    break;
                lo--;
            }
        }
        units[i] = UNIT(length - common, INDEX(units[i]));
        rows[INDEX(units[i])] = common ? lo : 0;
    }
    if (spellm->f740)
        goto aborted;
    Spellm_Sort(spellm, units, numUnits, 1);
    if (compress > 0 && spellm->f820[0] != 0 && packing != 0) {
        int j;

        items = internStarRec_PAL_malloc(numUnits * 4);
        tmp = internStarRec_PAL_malloc(numUnits * 4);
        if (items == 0 || tmp == 0)
            goto noItems;
        for (j = 0; j < numUnits; j++)
            items[j] = units[j];
        Spellm_SortSymbols(spellm, 0, numUnits - 1, items, tmp);
        for (j = 0; j < numUnits; j++)
            units[j] = items[j];
        internStarRec_PAL_free(items);
        internStarRec_PAL_free(tmp);
    }
    if (compress > 0) {
        int changed = spellm->f820[0] != 0 && packing != 0;

        while (changed) {
            int last = 0;

            changed = 0;
            for (i = 1; i < numUnits; i++) {
                int length = LENGTH(units[i]);
                int lengthBefore = LENGTH(units[i - 1]);
                int sum = 0;
                int offset = INDEX(units[i]) * numParams;
                int common;
                volatile int at;

                COMMON_PREFIX(common, WORDS(spellm), units, i);
                if (spellm->f740)
                    goto aborted;
                at = offset;
                for (j = 0; j < numParams; j++)
                    sum += (unsigned char)WORDS(spellm)->params[at + j];
                if (lengthBefore == length && length == common && last > sum) {
                    unsigned int unit = units[i];

                    units[i] = units[i - 1];
                    units[i - 1] = unit;
                    sum = last;
                    changed++;
                }
                last = sum;
            }
        }
    }
    {
        int histogram[8];
        int offsets[8];

        for (i = 0; i < 8; i++)
            histogram[i] = 0;
        counts = internStarRec_PAL_malloc(numSuffixes * 4);
        if (counts == 0)
            goto noMemory;
        map = internStarRec_PAL_malloc(numSuffixes * 4);
        if (map == 0)
            goto noMemory;
        for (i = 0; i < numSuffixes; i++)
            counts[i] = 0;
        for (i = 0; i < numUnits; i++)
            counts[rows[i]]++;
        for (i = 0; i < numSuffixes; i++) {
            int num = counts[i];

            if (i == 0)
                num = 7;
            else if (num <= 2)
                num = 1;
            else if (num <= 5)
                num = 2;
            else if (num <= 9)
                num = 3;
            else if (num <= 14)
                num = 4;
            else if (num <= 20)
                num = 5;
            else if (num <= 27)
                num = 6;
            else
                num = 7;
            counts[i] = num;
            histogram[num]++;
        }
        limits[7] = 0;
        offsets[7] = 0;
        for (i = 6; i > 0; i--)
            offsets[i] = limits[i] = limits[i + 1] + histogram[i + 1];
        for (i = 0; i < numSuffixes; i++)
            map[i] = offsets[counts[i]]++;
        for (i = 0; i < numUnits; i++)
            rows[i] = map[rows[i]];
    }
    mode = 1;
    for (i = 0; i < numUnits; i++) {
        int offset = spellm->f848[i];

        if (offset != 0) {
            if (offset > maxOffset)
                maxOffset = offset;
            mode = 2;
        }
    }
    if (spellm->f740)
        goto aborted;
    start = pos;
    PUT_BYTE('S');
    PUT_BYTE('P');
    PUT_BYTE('M');
    PUT_BYTE('C');
    PUT_BYTE('V');
    PUT_BYTE(2);
    PUT_BYTE(version ? 1 : 0);
    PUT_BYTE(0);
    PUT_INT(1);
    PUT_INT(1);
    PUT_INT(76);
    PUT_INT(76);
    PUT_INT(StarRec_Crc32Calc(data + start, pos - start));

    start = pos;
    {
        int lang = spellm->biCompressLang;

        if (lang == 0 && spellm->f92)
            lang = spellm->startLang;
        PUT_INT(lang);
    }
    PUT_INT(WORDS(spellm)->numExtraSymbols);
    for (i = 0; i < WORDS(spellm)->numExtraSymbols; i++) {
        for (j = 0; j < 8; j++)
            PUT_BYTE(WORDS(spellm)->extraSymbols[i * 8 + j]);
    }
    PUT_INT(spellm->f92 ? spellm->f40 : 0);
    PUT_INT(spellm->f92 ? 2 : 1);
    PUT_INT(spellm->f92 ? 4 : 106);
    PUT_INT(numUnits);
    PUT_INT(maxLength);
    PUT_INT(numSuffixes);
    PUT_INT(numSymbols);
    PUT_INT(spellm->f820[0]);
    PUT_INT(mode);
    PUT_INT(maxOffset);
    for (i = 1; i < 8; i++)
        PUT_INT(limits[i]);
    PUT_INT(2);
    sizes = pos;
    PUT_INT(0);
    {
        char text[8];

        block = start;
        PUT_INT(0);
        PUT_INT(0);
        PUT_INT(StarRec_Crc32Calc(data + start, pos - start));
        if (version == 0)
            dataStart = pos;
        for (i = 1; i < numSuffixes; i++) {
            int length = LENGTH(suffixes[i]);
            int num = GetLength(WORDS(spellm), suffixes[i]);
            const unsigned int *symbols = GetText(WORDS(spellm), suffixes[i]);
            int common;

            COMMON_SUFFIX(common, WORDS(spellm), suffixes, i);
            for (j = common; j < length; j++) {
                int last = j == length - 1;

                if (last)
                    last = counts[i];
                PUT_BYTE((last << 5) + j);
                {
                    char *q = text;
                    char *p = text;

                    if (Utf8_Write(symbols[num - 1 - j], &q) != 0)
                        return 5;
                    for (; p != q; p++)
                        PUT_BYTE(*p);
                }
            }
        }
        {
            int pass;

            for (pass = 0; pass <= version; pass++) {
                int last = pass == version;
                int first = pass == 0;
                int leaf = 0;
                int before = -2;
                int num = spellm->f820[0];

                if (last && version)
                    dataStart = pos;
                for (i = 0; i < numUnits; i++) {
                    int index = INDEX(units[i]);
                    unsigned short row = rows[index];
                    int same;
                    int length = LENGTH(units[i]);
                    int offset = maxOffset - WORDS(spellm)->offsets[index];
                    const unsigned int *symbols = GetText(WORDS(spellm), units[i]);
                    int common;

                    COMMON_PREFIX(common, WORDS(spellm), units, i);

                    if ((short)row < 0)
                        return 5;
                    same = 0;
                    if (((common == before && leaf) || (common == before + 1 && !leaf)) && length == common &&
                        offset == 0)
                        same = 1;
                    if (same)
                        row |= 0x8000;
                    if (first)
                        PUT_SHORT(row);
                    if (first && !same) {
                        if (length - common > 15 || common > 15 || (length - common == 15 && common == 15) ||
                            offset != 0) {
                            PUT_BYTE(255);
                            PUT_BYTE(common);
                            PUT_BYTE(length - common);
                            if (mode == 2) {
                                char *q = text;
                                char *p = text;

                                if (Utf8_Write(offset, &q) != 0)
                                    return 5;
                                for (; p != q; p++)
                                    PUT_BYTE(*p);
                            }
                        } else {
                            PUT_BYTE(((length - common) << 4) + common);
                        }
                        for (j = common; j < length; j++) {
                            char *q = text;
                            char *p = text;

                            if (Utf8_Write(symbols[j], &q) != 0)
                                return 5;
                            for (; p != q; p++)
                                PUT_BYTE(*p);
                        }
                    }
                    if (last) {
                        for (j = 0; j < num; j++) {
                            int value = 0;

                            if (i != 0)
                                value = (unsigned char)spellm->f836[INDEX(units[i - 1]) * num + j];
                            PUT_BYTE(spellm->f836[index * num + j] - value);
                        }
                    }
                    leaf = length == common;
                    before = common;
                }
            }
        }
        size = pos;
        if (spellm->f740)
            goto aborted;
        if (packing) {
            int num = pos - dataStart;
            int error;
            int j;
            struct SpellmInflate stream;

            packed = internStarRec_PAL_malloc(num);
            if (packed == 0)
                goto noMemory;
            for (j = 0; j < num; j++)
                packed[j] = data[j + dataStart];
            pos = dataStart;
            stream.next_in = packed;
            stream.avail_in = num;
            stream.total_in = 0;
            stream.next_out = data + pos;
            stream.avail_out = num;
            stream.total_out = 0;
            stream.zalloc = Spellm_Alloc;
            stream.zfree = Spellm_FreeBlock;
            stream.opaque = 0;
            error = deflateInit2_(&stream, 9, 8, 15, 9, 0, s_081623e8, sizeof(stream));
            if (error == -4)
                goto noMemory;
            if (error != 0)
                return 5;
            error = deflate(&stream, 4);
            if (error == 0) {
                for (j = 0; j < num; j++)
                    data[pos++] = packed[j];
                packing = 0;
            } else if (error == 1) {
                pos += stream.total_out;
            } else {
                return 5;
            }
            if (deflateEnd(&stream) != 0)
                return 5;
        }
        PUT_INT(0);
        PUT_INT(0);
        PUT_INT(0);
        PUT_INT(0);
        PUT_INT(0);
        {
            int end;
            int total;
            int stored;

            start = block;
            end = pos;
            stored = end - sizes - 16;
            total = size - sizes - 16;
            pos = sizes;
            PUT_INT(packing * 2);
            PUT_INT(stored);
            PUT_INT(total);
            PUT_INT(StarRec_Crc32Calc(data + start, pos - start));
            *out = data;
            *outSize = end;
            *count = numSuffixes;
        }
        goto done;
    }

noItems:
    internStarRec_PAL_free(items);
    internStarRec_PAL_free(tmp);
noMemory:
    ret = 4;
    goto failed;
aborted:
    ret = 10;
    internStarRec_PAL_free(levels);
failed:
    internStarRec_PAL_free(data);
done:
    internStarRec_PAL_free(units);
    internStarRec_PAL_free(suffixes);
    internStarRec_PAL_free(rows);
    internStarRec_PAL_free(packed);
    internStarRec_PAL_free(map);
    internStarRec_PAL_free(counts);
    internStarRec_PAL_free(duplicates);
    return ret;
}

int Spellm_BiCompressFinish(struct Spellm *spellm, char **data, int *size, int compress, int maxSuffixes, int version)
{
    int ret = 0;
    char *buffer = 0;
    int bufferSize;
    int numSuffixes;
    int lo = 0;
    int hi = 1000;

    if (!compress)
        hi = 1;
    if (spellm == 0)
        return 1;
    if (maxSuffixes < 1000 || maxSuffixes > 30000 || version < 0 || version > 1)
        return 3;
    if (data == 0 || size == 0 || compress < 0 || compress > 1)
        return 3;
    if (spellm->f820[1] == 0)
        return 2;
    for (;;) {
        int limit;
        int max;

        internStarRec_PAL_free(buffer);
        buffer = 0;
        max = lo * 2;
        limit = (hi + lo) / 2;
        if (limit > max)
            limit = max;
        if (limit <= lo)
            limit = lo + 1;
        if (limit > hi)
            limit = hi;
        ret = Build(spellm, &buffer, &bufferSize, compress, limit, &numSuffixes, version);
        if (ret != 0) {
            if (ret != 15)
                break;
            if (!compress || limit == hi) {
                ret = 5;
                break;
            }
            lo = limit;
        } else if (numSuffixes <= maxSuffixes || limit == hi) {
            hi = limit;
            if (limit - 1 == lo) {
                *size = bufferSize;
                *data = buffer;
                break;
            }
        } else {
            lo = limit;
        }
    }
    TtsBuffers_FreeUnits(spellm);
    return ret;
}

/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

struct SpellmNode {
    int from;
    int unit;
    int cost;
    int f12;
    int f16;
    int next;
};

#define MIN(a, b) ((a) < (b) ? (a) : (b))

extern const char s_081623e8[];

int StarRec_Crc32Calc(const void *data, int size);
int StarRec_Crc32Update(int crc, const void *data, int size);
int inflateInit_(struct SpellmInflate *stream, const char *version, int size);
int inflate(struct SpellmInflate *stream, int flush);
void *Spellm_Alloc(void *opaque, unsigned int num, unsigned int size) __asm__("FUN_080cd678");
void Spellm_FreeBlock(void *opaque, void *p) __asm__("FUN_080cd6b4");
int TtsUtil_1827(struct Spellm *spellm, int num) __asm__("FUN_080d2e18");
void TtsData_FindPhone(struct Spellm *spellm, int key, unsigned short *first, unsigned short *second) __asm__(
    "FUN_080cd632");
int TtsData_ReadPhone(struct Spellm *spellm, const char **text, unsigned short *first, unsigned short *second,
    int *code) __asm__("FUN_080d2624");
int Spellm_ScoreRow(struct Spellm *spellm, struct SpellmBuffers *buffers, int row, int symbol) __asm__("FUN_080d2e8c");
int Spellm_AddMatch(struct Spellm *spellm, int *word, short score, short total, int symbol, const char *params) __asm__(
    "FUN_080d4f70");
int Spellm_Load(struct Spellm *spellm, const char *data, int size) __asm__("FUN_080d5784");

static inline int CompareLanguages(int first, int second, int *differ)
{
    int text[7];
    int other[7];
    int version, variant;
    int otherVersion, otherVariant;
    int ret;
    int i;

    ret = Spellm_UnpackLanguage(first, text, &version, &variant);
    if (ret != 0)
        return ret;
    ret = Spellm_UnpackLanguage(second, other, &otherVersion, &otherVariant);
    if (ret != 0)
        return ret;
    if (version != otherVersion || variant != otherVariant) {
        *differ = 1;
        return 0;
    }
    for (i = 0; i < 7; i++) {
        if (text[i] != other[i]) {
            *differ = 1;
            return 0;
        }
        if (text[i] == 0) {
            *differ = 0;
            return 0;
        }
    }
    return 5;
}

static inline int CheckTag(struct Spellm *spellm, const char *tag)
{
    int version = 0;
    int lang = 0;
    int length;
    int c;
    int i;
    int j;

    for (length = 0; length < 8 && tag[length] != 0; length++)
        ;
    if (length < 4 || length > 7)
        return 14;
    for (i = 0; i < length; i++) {
        c = (unsigned char)tag[i];
        if (c >= 'a' && c <= 'z')
            c -= 'a' - 'A';
        if (i < 4) {
            if (c < 'A' || c > 'Z')
                return 14;
            lang = (lang << 5) + c - 'A' + 1;
        } else {
            version <<= 4;
            if (c >= 'A' && c <= 'F')
                version += c - 'A' + 10;
            else if (c >= '0' && c <= '9')
                version += c - '0';
            else
                return 14;
        }
    }
    for (j = 0; j < spellm->f28[0]; j++) {
        unsigned int id = Tts_ReadInt((char *)spellm->f28[1] + j * 4);
        int max = id >> 20;

        if (lang == (id & 0xfffff) && (max == 0 || (version != 0 && version <= max)))
            return 0;
    }
    return 14;
}

static inline int MatchNode(struct Spellm *spellm, struct SpellmBuffers *buffers, int start, int length, int node,
    const char *params, int weight, unsigned int penalty)
{
    int row;
    int stride;
    int sentinel;
    unsigned char *table;
    unsigned char *prevCosts;
    unsigned char *costs;
    unsigned short *prev;
    unsigned short *cur = 0;
    unsigned short *rows;
    unsigned short *text;
    int num;
    int width;
    struct SpellmRules *rules;
    int k;
    short *first;
    short *last;
    int max;
    int limit;
    unsigned int best;
    int stop;
    int *done;
    int i;
    int j;
    int m;
    int from;
    int cost;
    unsigned short *cell;
    struct SpellmNode *entry;
    unsigned short skip;
    unsigned short stay;
    unsigned short same;
    int score;
    int ret;

    if (spellm->f108 > 5000000)
        return 5;
    text = spellm->f132;
    sentinel = spellm->f76 - 1;
    rows = spellm->f144;
    num = spellm->rules.num;
    table = spellm->f96;
    stride = spellm->f184 + 1;
    width = spellm->f100[0];
    limit = *(unsigned short *)&spellm->f64 - penalty;
    done = &spellm->f100[1];
    rules = &spellm->rules;
    max = sentinel * 3;
    first = spellm->f188;
    last = spellm->f192;
    text[length] = spellm->f76;
    row = start;
    if (start < *done) {
        *done = start - 1;
        buffers->complete = 0;
    } else if (start > *done) {
        row = *done + 1;
    } else if (buffers->complete != 0 && length == start) {
        goto rate;
    } else {
        *done = *done - 1;
        buffers->complete = 0;
    }
    if (row == 0) {
        *done = row;
        buffers->complete = length == 0;
        prev = rows;
        prev[0] = row;
        if (length == 0) {
            for (i = 1; i <= num; i++)
                prev[i] = 15001;
        } else {
            prevCosts = table + width * text[0];
            cell = prev + 1;
            for (i = 0; i < num; cell++, i++) {
                entry = &((struct SpellmNode *)rules->list)[i];
                cost = entry->cost;
                from = entry->from;
                if (from == 1) {
                    if (cost > max)
                        *cell = 0;
                    else
                        *cell = prevCosts[cost + 1];
                } else {
                    int n;

                    *cell = 15001;
                    m = first[from];
                    k = last[from];
                    for (n = m; n <= k; n++) {
                        if (cost > max)
                            stay = prev[n + 1];
                        else
                            stay = prev[n + 1] + prevCosts[cost + 1];
                        if (stay < *cell)
                            *cell = stay;
                    }
                }
            }
        }
        row++;
        buffers->rowBest[0] = 0;
    }
    for (stop = length; row <= stop; row++) {
        if (limit < buffers->rowBest[row - 1] + buffers->best[node])
            goto out;
        *done = row;
        buffers->complete = row == stop;
        prevCosts = table + width * text[row - 1];
        prev = rows + stride * (row - 1);
        cur = rows + stride * row;
        *cur = prev[0] + prevCosts[width - 1];
        costs = table + width * text[row];
        cell = cur;
        for (i = 0, best = *cur; i < num; i++) {
            entry = &((struct SpellmNode *)rules->list)[i];
            cost = entry->cost;
            from = entry->from;
            if (from == 1) {
                if (cost > max) {
                    stay = cur[0];
                    same = 15001;
                    skip = same;
                } else {
                    skip = prev[0] + prevCosts[cost];
                    stay = cur[0] + costs[cost + 1];
                    same = prev[i + 1] + prevCosts[cost + 2];
                }
            } else {
                m = first[from] + 1;
                k = last[from];
                same = prev[i + 1] + prevCosts[cost + 2];
                skip = prev[m] + prevCosts[cost];
                stay = cur[m] + costs[cost + 1];
                while (m++ <= k) {
                    skip = MIN(skip, (unsigned short)(prev[m] + prevCosts[cost]));
                    stay = MIN(stay, (unsigned short)(cur[m] + costs[cost + 1]));
                }
            }
            cell++;
            if (row == stop)
                stay = 15001;
            if (skip >= stay) {
                if (stay <= same) {
                    *cell = stay;
                } else {
                    *cell = same;
                    if (*cell < best)
                        best = *cell;
                }
            } else {
                if (skip < same)
                    *cell = skip;
                else
                    *cell = same;
                if (*cell < best)
                    best = *cell;
            }
        }
        buffers->rowBest[row] = best;
    }
rate:
    if (limit >= buffers->rowBest[*done] + buffers->best[node]) {
        score = 15001;
        prev = rows + stride * *done;
        if (node >= buffers->numRows) {
            int chain[65];
            int parent = node;
            int pos = 64;
            int n;

            while (parent != 65) {
                chain[pos--] = buffers->symbols[parent];
                parent = buffers->parents[parent];
            }
            n = 0;
            for (pos++; pos < 65; pos++) {
                if (buffers->type != 0) {
                    n++;
                    if (Spellm_ScoreRow(spellm, buffers, n, chain[pos]) != 0)
                        return 5;
                } else {
                    unsigned short units[2];

                    TtsData_FindPhone(spellm, chain[pos], &units[0], &units[1]);
                    for (j = 0; j < 2; j++) {
                        if (units[j] < 0x7fff) {
                            n++;
                            if (Spellm_ScoreRow(spellm, buffers, n, units[j]) != 0)
                                return 5;
                        }
                    }
                }
            }
            cur = buffers->rows + n * (num + 1);
        } else {
            cur = buffers->rows + node * (num + 1);
        }
        for (j = 0; j <= num; j++) {
            int sum = *prev++ + *cur++;

            if (sum < score)
                score = sum;
        }
        if (limit >= score) {
            int word[210];
            int n;
            int parent = node;

            if (buffers->type != 0) {
                for (n = 0; n < length; n++)
                    word[n] = ((int *)spellm->r224)[text[n]];
                for (; parent != 65; parent = buffers->parents[parent])
                    word[n++] = ((int *)spellm->r224)[buffers->symbols[parent]];
            } else {
                for (n = 0; ((int *)spellm->f136)[n] != 0; n++)
                    word[n] = ((int *)spellm->f136)[n];
                for (; parent != 65; parent = buffers->parents[parent])
                    word[n++] = buffers->symbols[parent];
            }
            word[n] = 0;
            if (spellm->f48 != 0 && weight != 0) {
                unsigned int extra = (unsigned int)(spellm->f48 * weight) >> 10;

                if (extra > 15000)
                    extra = 15000;
                score += (unsigned short)extra;
                if (limit < score)
                    goto out;
                penalty += score;
                ret = Spellm_AddMatch(spellm, word, penalty, score, weight, params);
            } else {
                penalty += score;
                ret = Spellm_AddMatch(spellm, word, penalty, score, weight, params);
            }
            if (ret != 0)
                return ret;
        }
    }
out:
    spellm->f108++;
    return 0;
}

#define FAIL(error)                          \
    do {                                     \
        if (Spellm_CloseStream(spellm) != 0) \
            return 5;                        \
        return error;                        \
    } while (0)

#define READ(value)                                                \
    if (stream->pos == pos) {                                      \
        unsigned char c;                                           \
        if (size-- == 0)                                           \
            return 0;                                              \
        c = *data;                                                 \
        if (stream->first != 0) {                                  \
            stream->first = 0;                                     \
            stream->crc = StarRec_Crc32Calc(&c, 1);                \
        } else {                                                   \
            stream->crc = StarRec_Crc32Update(stream->crc, &c, 1); \
        }                                                          \
        value += (unsigned char)*data++;                           \
        stream->pos++;                                             \
    }                                                              \
    pos++

#define EXPECT(expected)              \
    do {                              \
        int hit = stream->pos == pos; \
        int value = 0;                \
        READ(value);                  \
        if (hit && value != expected) \
            FAIL(3);                  \
    } while (0)

#define SKIP_INT()                              \
    do {                                        \
        int n = 0;                              \
        while (1) {                             \
            int hit = stream->pos == pos;       \
            unsigned int value = 0;             \
            READ(value);                        \
            if (hit && value != (value & 0xff)) \
                FAIL(3);                        \
            if (++n < 4)                        \
                continue;                       \
            break;                              \
        }                                       \
    } while (0)

#define READ_BYTE(field, shift) \
    do {                        \
        byte = 0;               \
        READ(byte);             \
        field += byte << shift; \
    } while (0)

#define READ_INT(field)       \
    do {                      \
        unsigned char byte;   \
                              \
        READ_BYTE(field, 0);  \
        READ_BYTE(field, 8);  \
        READ_BYTE(field, 16); \
        READ_BYTE(field, 24); \
    } while (0)

#define CHECK_CRC()                                  \
    do {                                             \
        if (stream->pos == pos) {                    \
            stream->savedCrc = stream->crc;          \
            stream->fileCrc = 0;                     \
        }                                            \
        READ_INT(stream->fileCrc);                   \
        if (stream->pos == pos) {                    \
            if (stream->fileCrc != stream->savedCrc) \
                FAIL(3);                             \
        }                                            \
        if (stream->pos == pos)                      \
            stream->first = 1;                       \
    } while (0)

int Spellm_Load(struct Spellm *spellm, const char *data, int size)
{
    struct SpellmBuffers *buffers;
    struct SpellmStream *stream;
    const char *end;
    const char *start = data;
    int i;
    int j;
    int lastLength = 0;
    int pos;
    int ret;
    int created;

    if (spellm == 0)
        return 1;
    ret = Spellm_CheckReady(spellm);
    if (ret != 0)
        return ret;
    if (data == 0 || size <= 0)
        FAIL(3);
    *(int *)spellm->f116 = 0;
    if (spellm->rules.num == 0)
        FAIL(2);
    end = data + size;
    created = spellm->stream == 0;
    if (created) {
        spellm->stream = internStarRec_PAL_malloc(sizeof(struct SpellmStream));
        if (spellm->stream == 0)
            return 4;
        Tts_Fill(spellm->stream, 0, sizeof(struct SpellmStream));
    }
    stream = spellm->stream;
    buffers = &stream->buffers;
    if (created) {
        int n;

        stream->paramsIn = 0;
        buffers->complete = 0;
        buffers->symbols = 0;
        buffers->best = 0;
        buffers->parents = 0;
        buffers->rows = 0;
        for (n = 0; n < 201; n++)
            buffers->rowBest[n] = 0;
    }
    if (stream->started == 0) {
        pos = 0;
        if (stream->pos == 0)
            stream->first = 1;
        EXPECT('S');
        EXPECT('P');
        EXPECT('M');
        EXPECT('C');
        EXPECT('V');
        EXPECT(2);
        READ(stream->compressed);
        EXPECT(0);
        if ((unsigned int)stream->compressed > 1)
            FAIL(3);
        SKIP_INT();
        SKIP_INT();
        SKIP_INT();
        SKIP_INT();
        CHECK_CRC();
        READ_INT(stream->lang);
        if (stream->pos == pos && stream->lang != 0) {
            int id = spellm->startLang;
            int differ;

            i = 0;
            for (;;) {
                ret = CompareLanguages(stream->lang, id, &differ);
                if (ret != 0)
                    return ret;
                if (differ == 0)
                    break;
                if (i == spellm->numLangs)
                    FAIL(14);
                id = Tts_ReadInt(spellm->langs + i * 4);
                i++;
            }
        }
        READ_INT(stream->numTags);
        for (i = 0; i < stream->numTags; i++) {
            for (j = 0; j < 8; j++) {
                READ(stream->tag[j]);
            }
            if (stream->pos == pos) {
                ret = CheckTag(spellm, stream->tag);
                if (ret != 0)
                    FAIL(ret);
                for (j = 0; j < 8; j++)
                    stream->tag[j] = 0;
            }
        }
        READ_INT(stream->f52);
        READ_INT(buffers->type);
        if (buffers->type != 1 && buffers->type != 2)
            FAIL(3);
        READ_INT(stream->f56);
        READ_INT(stream->numWords);
        if (stream->pos == pos && spellm->f876 != 0 && spellm->f108 + stream->numWords > spellm->f880)
            FAIL(14);
        READ_INT(stream->maxLength);
        if (stream->maxLength >= spellm->f160)
            FAIL(3);
        READ_INT(stream->numNodes);
        READ_INT(stream->maxText);
        READ_INT(stream->numParams);
        READ_INT(stream->f80);
        READ_INT(stream->maxScore);
        if (stream->f80 != 1 && stream->f80 != 2)
            FAIL(3);
        for (i = 1; i < 8; i++) {
            READ_INT(stream->offsets[i]);
        }
        SKIP_INT();
        READ_INT(stream->packing);
        READ_INT(stream->size);
        READ_INT(stream->unpackedSize);
        CHECK_CRC();
        spellm->crc = stream->fileCrc;
        spellm->f872 = spellm->f872 != 0 ? 2 : 1;
        buffers->type--;
        if (buffers->type != 0 ? stream->f56 != 4 : stream->f56 != 106)
            FAIL(3);
        ret = TtsUtil_1827(spellm, stream->numParams);
        if (ret != 0)
            FAIL(ret);
        *(int *)spellm->f136 = 0;
        buffers->numRows = stream->numNodes;
        if ((unsigned int)((buffers->numRows * 2 + 130) * (spellm->rules.num + 1)) > spellm->f220)
            buffers->numRows = spellm->f220 / (spellm->rules.num * 2 + 2) - 65;
        if (buffers->numRows <= 0)
            buffers->numRows = 1;
        buffers->rows = internStarRec_PAL_malloc((buffers->numRows * 2 + 130) * (spellm->rules.num + 1));
        buffers->best = internStarRec_PAL_malloc(stream->numNodes * 2 + 130);
        buffers->symbols = internStarRec_PAL_malloc(stream->maxText * 4 + 264);
        buffers->parents = internStarRec_PAL_malloc(stream->maxText * 4 + 264);
        if (buffers->rows == 0 || buffers->best == 0 || buffers->symbols == 0 || buffers->parents == 0)
            FAIL(4);
        stream->nextNode = stream->numNodes + 65;
        ret = Spellm_ScoreRow(spellm, buffers, 0, -1);
        if (ret != 0)
            FAIL(ret);
        stream->offsets[7]++;
        ret = Spellm_ScoreRow(spellm, buffers, 65, -1);
        if (ret != 0)
            FAIL(ret);
        buffers->parents[0] = buffers->parents[65] = 0;
        stream->nodes[0] = 65;
        stream->lengths[1] = 1;
        stream->read = stream->data;
        stream->write = stream->data;
        stream->started = 1;
    }
    {
        unsigned short *text = spellm->f132;
        int *word = spellm->f136;
        int recordSize = stream->maxLength * 4 + stream->numParams + 10;
        int needed = recordSize * 5;
        int isLast = stream->numRead + (end - data) >= stream->size - 20;
        int lastNode;
        int lastWord;
        int avail;

        if (stream->compressed != 0 && !isLast)
            FAIL(17);
        if (needed > 47500)
            FAIL(5);
        for (;;) {
            avail = stream->write - stream->read;
            lastNode = 0;
            lastWord = 0;
            if (avail < needed) {
                int ret;
                int atEnd = data == end;
                int allRead = stream->numRead == stream->size;
                int allUnpacked = stream->numUnpacked == stream->unpackedSize + 20;
                int done;

                if (stream->data != stream->read) {
                    for (i = 0; i < avail; i++)
                        stream->data[i] = stream->read[i];
                    stream->read = stream->data;
                    stream->write = (char *)stream->read + avail;
                }
                if (stream->open == 0 && stream->packing != 0) {
                    if (stream->packing == 2) {
                        stream->zstream.next_in = 0;
                        stream->zstream.avail_in = 0;
                        stream->zstream.total_in = 0;
                        stream->zstream.next_out = stream->write;
                        stream->zstream.avail_out = stream->data + sizeof(stream->data) - stream->write;
                        stream->zstream.total_out = 0;
                        stream->zstream.zalloc = Spellm_Alloc;
                        stream->zstream.zfree = Spellm_FreeBlock;
                        stream->zstream.opaque = 0;
                        ret = inflateInit_(&stream->zstream, s_081623e8, sizeof(stream->zstream));
                        if (ret == -4)
                            FAIL(4);
                        if (ret != 0)
                            FAIL(5);
                        if (stream->compressed != 0) {
                            int paramSize = stream->numParams * stream->numWords;
                            int packed = paramSize - stream->unpackedSize + stream->size - 20;

                            stream->zstream.avail_in = packed;
                            stream->numUnpacked += paramSize - packed;
                            stream->zstream.next_in = end - packed - 20;
                            stream->paramsIn = stream->zstream.next_out;
                            stream->paramsEnd = stream->zstream.next_out;
                        }
                    } else {
                        FAIL(3);
                    }
                    stream->open = 1;
                }
                if (stream->compressed != 0 && stream->paramsIn == 0) {
                    int num = stream->numParams * stream->numWords;

                    stream->paramsEnd = end - 20;
                    stream->paramsIn = stream->paramsEnd - num;
                }
                if (allUnpacked)
                    FAIL(0);
                if (atEnd && !allRead)
                    return 0;
                done = allRead != 0;
                if ((done & 1) || (char)atEnd == 0) {
                    int used;
                    int have = stream->write - stream->read;

                    used = data - start;

                    if (stream->compressed == 0 && stream->packing != 0 && stream->numRead < stream->size - 20) {
                        stream->zstream.next_in = data;
                        stream->zstream.avail_in = end - data;
                        stream->zstream.next_out = stream->write;
                        stream->zstream.avail_out = stream->data + sizeof(stream->data) - stream->write;
                        ret = inflate(&stream->zstream, 2);
                        stream->numRead += stream->zstream.next_in - data;
                        data = stream->zstream.next_in;
                        stream->numUnpacked += stream->zstream.next_out - stream->write;
                        stream->write = stream->zstream.next_out;
                        if (ret == -4)
                            FAIL(4);
                        if (ret != 0 && ret != 1)
                            FAIL(5);
                    } else if (used >= have && isLast) {
                        int num = end - data;

                        data -= have;
                        stream->read = data;
                        stream->numUnpacked += num;
                        stream->numRead += num;
                        data = end;
                        stream->write = (char *)data;
                    } else {
                        int num = end - data;
                        int n;

                        n = stream->data + sizeof(stream->data) - stream->write;
                        if (n < num)
                            num = n;
                        for (n = 0; n < num; n++)
                            *stream->write++ = *data++;
                        stream->numUnpacked += num;
                        stream->numRead += num;
                    }
                    avail = stream->write - stream->read;
                }
            }
            if (stream->numUnpacked >= stream->unpackedSize) {
                lastNode = stream->maxText;
                lastWord = stream->numWords;
            } else if (stream->node < stream->maxText) {
                lastNode = stream->node + avail / recordSize;
                if (lastNode > stream->maxText)
                    lastNode = stream->maxText;
            } else {
                lastWord = stream->word + avail / recordSize;
                if (lastWord > stream->numWords)
                    lastWord = stream->numWords;
            }
            while (stream->node < lastNode) {
                int code;
                int symbol;
                int row;
                int node;
                int num;
                unsigned short units[2];

                code = (unsigned char)*stream->read++;
                if (buffers->type == 0) {
                    if (TtsData_ReadPhone(spellm, &stream->read, &units[0], &units[1], &symbol) == 0)
                        FAIL(5);
                } else {
                    symbol = (unsigned char)*stream->read++;
                    units[0] = symbol;
                    units[1] = 0x7fff;
                }
                stream->lengths[(code & 31) + 2] = stream->lengths[(code & 31) + 1];
                row = stream->lengths[(code & 31) + 2] - 1;
                for (j = 0; j < 2; j++) {
                    if (units[j] != 0x7fff) {
                        row = stream->lengths[(code & 31) + 2]++;
                        ret = Spellm_ScoreRow(spellm, buffers, row, units[j]);
                        if (ret != 0)
                            FAIL(ret);
                    }
                }
                if ((code & 0xe0) != 0) {
                    node = stream->offsets[code >> 5]++ + 65;
                    num = spellm->rules.num;
                    buffers->best[node] = buffers->best[row];
                    if (node < buffers->numRows + 65) {
                        int n;

                        for (n = 0; n <= num; n++)
                            buffers->rows[node * (num + 1) + n] = buffers->rows[row * (num + 1) + n];
                    }
                } else {
                    node = stream->nextNode++;
                }
                stream->nodes[(code & 31) + 1] = node;
                buffers->symbols[node] = symbol;
                buffers->parents[node] = stream->nodes[(code & 31)];
                stream->node++;
            }
            while (stream->word < lastWord) {
                int node;
                int last;
                int first;
                int weight;
                int length;
                unsigned int penalty;

                weight = stream->maxScore;
                node = (unsigned char)stream->read[0] + ((unsigned char)stream->read[1] << 8);
                stream->read += 2;
                if (node > 32767) {
                    node -= 32768;
                    if (stream->f1324 != 0) {
                        first = last = stream->f1328;
                    } else {
                        first = last = stream->f1328 + 1;
                        stream->f1324 = 1;
                    }
                } else {
                    int packed = (unsigned char)*stream->read++;

                    if (packed == 255) {
                        first = (unsigned char)*stream->read++;
                        last = (unsigned char)*stream->read++;
                        if (stream->f80 == 2) {
                            unsigned int delta;

                            if (Utf8_Read(&stream->read, &delta) == 0)
                                FAIL(5);
                            weight -= delta;
                        }
                    } else {
                        first = packed & 15;
                        last = packed >> 4;
                    }
                    stream->f1324 = last == 0;
                    last += first;
                    for (j = first; j < last; j++) {
                        unsigned short units[2];
                        int symbol;
                        int u;

                        stream->lengths[j + 1] = stream->lengths[j];
                        if (buffers->type == 0) {
                            if (TtsData_ReadPhone(spellm, &stream->read, &units[0], &units[1], &symbol) == 0)
                                FAIL(5);
                            word[j] = symbol;
                            for (u = 0; u < 2; u++) {
                                if (units[u] != 0x7fff && stream->lengths[j + 1] < spellm->f160 - 1)
                                    text[stream->lengths[j + 1]++] = units[u];
                            }
                        } else {
                            symbol = (unsigned char)*stream->read++;
                            word[j] = symbol;
                            if (stream->lengths[j + 1] < spellm->f160 - 1)
                                text[stream->lengths[j + 1]++] = symbol;
                        }
                    }
                    word[last] = 0;
                }
                if (stream->compressed != 0) {
                    int ret;
                    int num = stream->paramsEnd - stream->paramsIn;

                    if (stream->numParams > num) {
                        for (j = 0; j < num; j++)
                            stream->data[j] = stream->paramsIn[j];
                        stream->paramsIn = stream->data;
                        stream->zstream.next_out = stream->data + num;
                        stream->zstream.avail_out = sizeof(stream->data) - num;
                        ret = inflate(&stream->zstream, 2);
                        if (ret == -4)
                            FAIL(4);
                        if (ret != 0 && ret != 1)
                            FAIL(5);
                        stream->paramsEnd = stream->zstream.next_out;
                    }
                    for (j = 0; j < stream->numParams; j++) {
                        int value = (unsigned char)*stream->paramsIn++;

                        value += stream->base[j];
                        stream->params[j] = value;
                        stream->base[j] = value;
                    }
                } else {
                    for (j = 0; j < stream->numParams; j++) {
                        int value = (unsigned char)*stream->read++;

                        value += stream->base[j];
                        stream->params[j] = value;
                        stream->base[j] = value;
                    }
                }
                length = stream->lengths[first];
                penalty = 0;
                if (spellm->f876 != 0)
                    penalty = ((unsigned short *)spellm->f876)[spellm->f108];
                if (penalty <= 15000) {
                    if (lastLength < length)
                        length = lastLength;
                    lastLength = stream->lengths[last];
                    ret = MatchNode(spellm, buffers, length, lastLength, node + 65, stream->params, weight, penalty);
                    if (ret != 0)
                        FAIL(ret);
                } else {
                    if (length < lastLength)
                        lastLength = length;
                    spellm->f108++;
                }
                stream->f1328 = first;
                stream->word++;
            }
            if (lastWord == stream->numWords)
                stream->read = stream->write;
        }
    }
}

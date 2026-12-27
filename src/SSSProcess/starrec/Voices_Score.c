/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct Voice {
    int *f0;
    int *offsets;
    int *means;
    int id;
    struct Voice *next;
};

struct VoiceBest {
    int num;
    short *ids;
    int *scores;
    int voice;
    int voiceNum;
    short *voiceIds;
    int *voiceScores;
};

struct Voices {
    int nvectors;
    int nmatrices;
    int size;
    int block;
    short *products;
    int f20;
    int *limits;
    int f28;
    int *penalties;
    int scale;
    int f40;
    short *vectors;
    int vectorScale;
    int vectorShift;
    short *shared;
    signed char *matrices;
    int f64;
    int matrixShift;
    int *index;
    int *order;
    int f80[11];
    struct Voice *voices;
    int count;
    short *ids;
    short *voiceIds;
    int *scores;
    int *voiceScores;
    int score;
    int baseScore;
    struct VoiceBest best;
};

void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int size);
int Candidates_GetBest(struct Voices *voices, int max, int *num, short *ids, int *scores) __asm__("FUN_080cc8ae");
int LogProbs_Normalize(int n, int *probs) __asm__("FUN_080cc964");
int Voices_Score(struct Voices *voices, const int *in) __asm__("FUN_080cca24");

#define ROUND_SHIFT(value, shift) \
    ((value) >= 0 ? ((value) + (1 << ((shift) - 1))) >> (shift) : -((-(value) + (1 << ((shift) - 1))) >> (shift)))

#define UNSCALE(dest, op, value, scale)                             \
    do {                                                            \
        if ((scale) == 32768)                                       \
            dest op value;                                          \
        else if ((scale) <= 32767)                                  \
            dest op (value) * (32768 / (scale));                    \
        else if ((value) >= 0)                                      \
            dest op ((value) + (scale) / 65536) / ((scale) / 32768);\
        else                                                        \
            dest op ((value) - (scale) / 65536) / ((scale) / 32768);\
    } while (0)

static inline int Voices_Dot(const short *a, const short *b, int n)
{
    int sum = 0;

    while (n > 0) {
        sum += *a++ * *b++;
        n--;
    }
    return sum;
}

static inline int Voices_DotMatrix(const signed char *a, const short *b, int n)
{
    int sum = 0;

    while (n > 0) {
        sum += *a++ * *b++;
        n--;
    }
    return sum;
}

static inline int Voices_DotWide(const int *a, const int *b, int n)
{
    int sum = 0;

    while (n > 0) {
        sum += *a++ * *b++;
        n--;
    }
    return sum;
}

static inline int Voices_ScoreAll(struct Voices *voices, const int *in)
{
    short vector[128];
    int count = 0;
    int nvectors = voices->nvectors;
    int nmatrices = voices->nmatrices;
    int size = voices->size;
    short *ids = voices->ids;
    int *scores = voices->scores;
    const short *input = 0;
    const short *means = 0;
    const short *shared = 0;
    const signed char *matrices = 0;
    int best;
    int limit;
    int score;
    int square;
    int nblocks;
    int b;
    int block;
    int pos;
    int offset;
    int *index;
    int previous;
    int vectorShift = voices->vectorShift + 9;
    int matrixShift = voices->matrixShift + 5;
    short *product;
    int j;
    int value;
    int i;
    int row;
    int id;
    int candidate;
    int *order;
    int max;
    int sum;
    int mean;
    int n;

    for (row = 0; row < size; row++)
        vector[row] = in[row];
    product = voices->products;
    for (row = 0; row < size; row++) {
        value = vector[row];
        if (nmatrices == nvectors)
            *product++ = ROUND_SHIFT(value, 4);
        for (j = 0; j <= row; j++) {
            int scaled = value * in[j];

            *product++ = ROUND_SHIFT(scaled, 13);
        }
    }
    order = voices->order;
    count = 0;
    if (order == 0) {
        for (id = 0; id < nvectors; id++) {
            if (voices->limits[id] <= 0x1ffff) {
                scores[count] = voices->penalties[id];
                ids[count++] = id;
            }
        }
    } else {
        for (i = 0; i < nvectors; i++) {
            id = order[i];
            if (voices->limits[id] <= 0x1ffff) {
                scores[count] = voices->penalties[id];
                ids[count++] = id;
            }
        }
    }
    index = voices->index;
    block = voices->block;
    pos = 0;
    offset = 0;
    nblocks = (size + block - 1) / block;
    nvectors = count;
    limit = nblocks * 75451 + 75451;
    score = 0;
    for (b = 1; b <= nblocks; b++) {
        product = voices->products + offset;
        if (index == 0) {
            shared = voices->shared + offset * nmatrices;
        } else {
            matrices = voices->matrices + offset * nmatrices;
            input = vector + pos;
            means = voices->vectors + pos * voices->nvectors;
        }
        if (pos + block > size)
            block = size - pos;
        pos += block;
        n = pos * (pos + 1) / 2 - offset;
        if (index == 0)
            n += pos;
        offset += n;
        best = 0x7fffff;
        if (index == 0) {
            for (i = 0; i < nvectors; i++) {
                candidate = ids[i];
                sum = Voices_Dot(shared + candidate * n, product, n);
                if (sum >> matrixShift > 256)
                    sum = scores[i] = 0x7fffff;
                else
                    sum = scores[i] += sum << (15 - matrixShift);
                if (best > sum)
                    best = sum;
            }
        } else {
            previous = -1;
            square = 0;
            for (i = 0; i < nvectors; i++) {
                id = ids[i];
                mean = Voices_Dot(means + id * block, input, block);
                if (previous != index[id]) {
                    previous = index[id];
                    square = Voices_DotMatrix(matrices + previous * n, product, n);
                }
                if ((mean >> vectorShift) + (square >> matrixShift) > 255)
                    sum = scores[i] = 0x7fffff;
                else
                    sum = scores[i] += (square << (15 - matrixShift)) + mean;
                if (best > sum)
                    best = sum;
            }
        }
        max = best + limit;
        limit = (nblocks - b) * 75451 + 75451;
        count = 0;
        for (i = 0; i < nvectors; i++) {
            id = ids[i];
            sum = scores[i];
            if (sum <= max) {
                ids[count] = id;
                scores[count] = sum - best;
                count++;
            }
        }
        nvectors = count;
        score += best;
    }
    voices->score = score;
    voices->count = nvectors;
    return 0;
}

static inline int Voices_ScoreVoice(struct Voices *voices, const int *in, struct Voice *voice)
{
    int count = voices->count;
    int size = voices->size;
    int *offsets = voice->offsets;
    int *means = voice->means;
    short *ids = voices->ids;
    short *voiceIds = voices->voiceIds;
    int *scores = voices->scores;
    int *voiceScores = voices->voiceScores;
    int vectorScale = voices->vectorScale << 9;
    int best = 0x7fffff;
    int scale = voices->scale;
    int i;
    int id;
    int value;
    int sum;

    for (i = 0; i < count; i++) {
        ids[i] = voiceIds[i];
        id = ids[i];
        UNSCALE(value, =, offsets[id], scale);
        sum = Voices_DotWide(means + id * size, in, size);
        UNSCALE(value, +=, sum, vectorScale);
        scores[i] = voiceScores[i] - value;
        if (best > scores[i])
            best = scores[i];
    }
    for (i = 0; i < count; i++)
        scores[i] -= best;
    if (best < 0)
        voices->score = voices->baseScore + best;
    else
        voices->score = voices->baseScore - best;
    return 0;
}

int Voices_Score(struct Voices *voices, const int *in)
{
    int scores[10];
    int voiceScores[10];
    short ids[10];
    short voiceIds[10];
    int num;
    struct VoiceBest *best = &voices->best;
    int voiceNum = -1;
    int score;
    int id = -100;
    struct Voice *voice;
    int value;
    int i;

    Voices_ScoreAll(voices, in);
    Candidates_GetBest(voices, 10, &num, ids, scores);
    score = LogProbs_Normalize(num, scores);
    score += voices->score;
    best->num = num;
    for (i = 0; i < num; i++) {
        best->ids[i] = ids[i];
        best->scores[i] = scores[i];
    }
    voice = voices->voices;
    if (voice != 0) {
        StarRec_PAL_memcpy(voices->voiceScores, voices->scores, voices->count * 4);
        StarRec_PAL_memcpy(voices->voiceIds, voices->ids, voices->count * 2);
        voices->baseScore = voices->score;
        do {
            Voices_ScoreVoice(voices, in, voice);
            Candidates_GetBest(voices, 10, &num, ids, scores);
            value = LogProbs_Normalize(num, scores);
            value += voices->score;
            if (value < score) {
                score = value;
                id = voice->id;
                voiceNum = num;
                for (i = 0; i < num; i++) {
                    voiceIds[i] = ids[i];
                    voiceScores[i] = scores[i];
                }
            }
            voice = voice->next;
        } while (voice != 0);
    }
    best->voice = id;
    if (id < -99) {
        best->voiceNum = best->num;
        for (i = 0; i < best->num; i++) {
            best->voiceIds[i] = best->ids[i];
            best->voiceScores[i] = best->scores[i];
        }
    } else {
        best->voiceNum = voiceNum;
        for (i = 0; i < best->voiceNum; i++) {
            best->voiceIds[i] = voiceIds[i];
            best->voiceScores[i] = voiceScores[i];
        }
    }
    return 0;
}

/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
struct Phone {
    int f0;
    int id;
};

struct Range {
    int first;
    int f4;
};

struct PairScore {
    int phone;
    int nextPhone;
    int f4;
    int nextF4;
    int score;
};

struct SrecModels {
    int limit;
    int scores[62];
    struct Phone *phones;
    char *silent;
    int *offsets;
    int f264;
    struct Range *ranges;
    int f272;
    int *ids;
    int *extra;
    int f284[2];
    struct PairScore *cache;
    struct PairScore *idCache;
    int f300;
    int firstPhone;
    int f308;
    unsigned int *tones;
};

extern const int triple_kinds[] __asm__("d_0817b250");
extern const int triple_classes[] __asm__("d_0817b274");

int Srec_LimitScore(int score) __asm__("FUN_0810dc28");
int Srec_GetTripleScore(struct SrecModels *models, int phone, int nextPhone, int class, int nextClass, int f4,
                        int nextF4) __asm__("FUN_0810dc48");

static inline int CompareTones(unsigned int a, unsigned int b)
{
    int kind = a != 0 && b != 0;

    if (a != b)
        kind *= 2;
    return kind;
}

int Srec_GetTripleScore(struct SrecModels *models, int phone, int nextPhone, int class, int nextClass, int f4,
                        int nextF4)
{
    int column;
    struct Phone *phones = models->phones;
    int row;
    int kind;
    unsigned int tone;
    unsigned int nextTone;
    int same;
    int value;
    int nextValue;
    struct PairScore *entry;
    struct PairScore *pair;
    int id;
    int nextId;
    int offset;
    int index;
    int score;
    int first;
    int last;
    int mid;
    int *ids;

    column = nextClass > 12 ? 0 : triple_classes[nextClass];
    row = class > 12 ? 0 : triple_classes[class];
    kind = triple_kinds[row * 3 + column];
    if (kind > 3 && models->tones != 0) {
        value = phones[phone].f0 - models->firstPhone;
        tone = class == 10 ? models->tones[value] : 0x2d00;
        nextValue = phones[nextPhone].f0 - models->firstPhone;
        nextTone = nextClass == 10 ? models->tones[nextValue] >> 8 : 0x2d;
        same = CompareTones(tone & 0xff, nextTone & 0xff);
        if (nextClass == 10)
            kind += same * 3;
        else
            kind += same;
        kind += CompareTones(tone & 0xff00, nextTone & 0xff00);
    }
    if ((0x1c7000eu >> kind) & 1)
        return models->scores[kind];
    if (class == 10 && nextClass == 10) {
        if (models->phones[phone].id == models->phones[nextPhone].id)
            return models->scores[kind];
        return Srec_LimitScore(models->limit);
    }
    entry = &models->cache[(phone + nextPhone) & 15];
    if (entry->phone == phone && entry->nextPhone == nextPhone && entry->f4 == f4 && entry->nextF4 == nextF4)
        return entry->score;
    entry->phone = phone;
    entry->nextPhone = nextPhone;
    entry->f4 = f4;
    entry->nextF4 = nextF4;
    id = models->phones[phone].id;
    nextId = models->phones[nextPhone].id;
    offset = models->offsets != 0 ? models->offsets[nextPhone] : 0;
    pair = &models->idCache[(id + nextId) & 15];
    if (pair->phone == id && pair->nextPhone == nextId) {
        entry->score = pair->score + offset;
        if (f4 != -1 && nextF4 != -1) {
            if (models->silent[nextPhone] == 1) {
                if (f4 != nextF4)
                    entry->score = Srec_LimitScore(models->limit);
            }
        }
        return entry->score;
    }
    pair->phone = id;
    pair->nextPhone = nextId;
    first = models->ranges[nextId].first;
    last = models->ranges[nextId + 1].first - 1;
    ids = models->ids;
    mid = first;
    index = -1;
    while (first <= last) {
        if (ids[mid] == id) {
            index = mid;
            break;
        }
        if (ids[mid] > id)
            last = mid - 1;
        else
            first = mid + 1;
        mid = (unsigned int)(first + last) >> 1;
    }
    if (index >= 0) {
        score = models->scores[kind];
        if (score == 0xfff && models->extra != 0)
            score = models->extra[index];
        pair->score = score;
        entry->score = score + offset;
        if (f4 != -1 && nextF4 != -1) {
            if (models->silent[nextPhone] == 1) {
                if (f4 != nextF4)
                    entry->score = Srec_LimitScore(models->limit);
            }
        }
        return entry->score;
    }
    pair->score = Srec_LimitScore(models->limit);
    entry->score = pair->score;
    return entry->score;
}

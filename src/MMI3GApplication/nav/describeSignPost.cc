/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN13SOrderedFieldC1Ev=0x082c32d2 strcpy=0x08048cd0 qsort=0x08049718 _Ctype=0x09a610f0 */
struct CRGSignPostCalculator;

struct SSignPostField {
    int m_type;
    SSignPostField *m_next;
    char m_text[224];
};

struct SSignPostGroup {
    int m_0[3];
    SSignPostGroup *m_next;
};

struct SSignPost {
    int m_0[4];
    SSignPostGroup *m_groups;
};

struct SOrderedField {
    SOrderedField();

    int m_placement;
    const void *m_position;
    const SSignPostField *m_field;
};

struct SSignPostText {
    char m_isIcon;
    unsigned char m_kind;
    char m_2[2];
    int m_4;
    char m_text[224];
};

struct SSignPostDescription {
    int m_0;
    char m_number[224];
    char m_hasDigit;
    char m_e5;
    short m_count;
    SSignPostText m_texts[4];
};

extern "C" char *strcpy(char *target, const char *source);
extern "C" void qsort(void *base, unsigned count, unsigned size, int (*compare)(const SOrderedField *, const SOrderedField *));
extern const unsigned short *_Ctype;

int compareFields(const SOrderedField *left, const SOrderedField *right) __asm__("FUN_082c3884");
int signPostFieldText(void *self, const SSignPostField *field, char *text) __asm__("FUN_082c34a0");
void orderField(CRGSignPostCalculator *self, const SSignPostGroup *group, SOrderedField *target) __asm__("FUN_082c35b8");
void describeSignPost(CRGSignPostCalculator *self, const SSignPost *signPost, SSignPostDescription *description, unsigned char kind) __asm__("FUN_082c360c");

static inline int isDigit(char c)
{
    return _Ctype[c] & 32;
}

void describeSignPost(CRGSignPostCalculator *self, const SSignPost *signPost, SSignPostDescription *description, unsigned char kind)
{
    SOrderedField fields[10];
    unsigned count = 0;
    for (const SSignPostGroup *group = signPost->m_groups; group; group = group->m_next) {
        orderField(self, group, &fields[count++]);
        if (count > 9)
            break;
    }
    qsort(fields, count, sizeof fields[0], compareFields);
    description->m_number[0] = 0;
    description->m_hasDigit = 0;
    description->m_0 = 0;
    description->m_count = 0;
    for (unsigned i = 0; i < count; i++) {
        const SSignPostField *item = fields[i].m_field;
        if (__builtin_expect(!item, 1) || fields[i].m_placement > 98)
            continue;
        if (item->m_type == 1 || item->m_type == 2) {
            if (!description->m_number[0]) {
                strcpy(description->m_number, item->m_text);
                description->m_hasDigit = isDigit(description->m_number[0]) || isDigit(description->m_number[1]);
            }
            continue;
        }
        if (description->m_count <= 3 && signPostFieldText(self, item, description->m_texts[description->m_count].m_text)) {
            description->m_texts[description->m_count].m_isIcon = 0;
            description->m_texts[description->m_count].m_4 = 0;
            description->m_texts[description->m_count].m_kind = kind;
            description->m_count++;
        }
    }
}

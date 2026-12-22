/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: strlen=0x0804cc08 strcpy=0x08048cd0 strcat=0x0804a8ec qsort=0x08049718 _ZN10SSignEntryC1Ev=0x082c3aa2 */
extern "C" unsigned int strlen(const char *text);
extern "C" char *strcpy(char *to, const char *from);
extern "C" char *strcat(char *to, const char *from);
extern "C" void qsort(void *items, unsigned int count, unsigned int size, int (*compare)(const void *left, const void *right));
struct SSignEntry {
    SSignEntry();
    int m_index;
    int m_group;
    int m_order;
    int m_length;
};
struct SSignRecord {
    char m_0[44];
    char m_text[224];
};
struct CSignPosts {
    char m_0[124];
    int m_group;
    int m_order;
    int m_way;
    int m_88;
    char m_texts[4];
};

void clearSignPosts(CSignPosts *self) __asm__("FUN_082c3b04");
int readNameIds(int way, int kind, int size, short *count, int *ids, int *kinds) __asm__("FUN_08274558");
int readName(int id, SSignRecord *record) __asm__("FUN_082799ec");
const char *parseGroup(CSignPosts *self, const char *text) __asm__("FUN_082c3b70");
int compareEntries(const void *left, const void *right) __asm__("FUN_082c3abc");
char *allocateText(int count, void *texts, int length) __asm__("FUN_082c3c10");
int addSignText(CSignPosts *self, const char *text) __asm__("FUN_082c3f98");

int readSignPosts(CSignPosts *self, int way) __asm__("FUN_082c422c");

int readSignPosts(CSignPosts *self, int way)
{
    clearSignPosts(self);
    int ids[256];
    int kinds[256];
    short count;
    if (readNameIds(way, 2, 256, &count, ids, kinds))
        return 0;
    self->m_way = way;
    SSignEntry entries[40];
    SSignRecord record;
    int used = 0;
    int i;
    for (i = 0; i < count; i++) {
        if (kinds[i] == 5 && !readName(ids[i], &record)) {
            entries[used].m_index = i;
            int size = strlen(record.m_text);
            entries[used].m_length = size;
            if (*record.m_text == '#' && parseGroup(self, record.m_text + 1)) {
                entries[used].m_group = self->m_group;
                entries[used].m_order = self->m_order;
            }
            if (++used > 39)
                break;
        }
    }
    qsort(entries, used, 16, compareEntries);
    int longest = 0;
    int length = 0;
    int last = -1;
    for (i = 0; i < used; i++) {
        if (entries[i].m_order < 0) {
            length = entries[i].m_length;
        } else if (entries[i].m_group == last) {
            length += entries[i].m_length;
        } else {
            length = entries[i].m_length;
            last = entries[i].m_group;
        }
        if (length > longest)
            longest = length;
    }
    char *text = allocateText(1, self->m_texts, 0);
    *text = 0;
    last = -1;
    for (i = 0; i < used; i++) {
        if (!readName(ids[entries[i].m_index], &record)) {
            if (entries[i].m_group >= 0 && (last < 0 || last == entries[i].m_group)) {
                const char *part = parseGroup(self, record.m_text + 1);
                if (part) {
                    if (entries[i].m_group != last) {
                        strcpy(text, part);
                        last = entries[i].m_group;
                    } else {
                        strcat(text, part);
                    }
                }
            } else if (last >= 0) {
                if (!addSignText(self, text))
                    return 0;
                *text = 0;
                i--;
                last = -1;
            } else if (!addSignText(self, record.m_text)) {
                return 0;
            }
        }
    }
    return 1;
}

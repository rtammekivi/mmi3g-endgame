/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: strncpy=0x0804b1ac strchr=0x0804ce00 strtol=0x0804a400 strtoul=0x08049dfc */
#include "navSignPosts.h"

struct SSignPostNode {
    int m_kind;
    SSignPostNode *m_next;
    char m_text[4];
};

struct SSignPostNumber {
    int m_kind;
    SSignPostNumber *m_next;
    int m_value;
};

struct SSignPostEntry {
    short m_x;
    short m_y;
    short m_count;
    void *m_fields;
    SSignPostEntry *m_next;
};

struct SSignPostCoord {
    int m_x;
    int m_y;
};

struct SSignPost {
    int m_0;
    int m_numCoords;
    SSignPostCoord *m_coords;
    int m_numEntries;
    SSignPostEntry *m_entries;
};

struct CSignPostPool {
    char m_bytes[32768];
    char *m_next;
};
struct CRGSignPostParser {
    int m_state;
    int m_4;
    int m_8;
    SSignPost *m_signPost;
    char m_10[100];
    SSignPostEntry *m_entry;
    SSignPostNode *m_field;
    int m_version;
    int m_size;
    int m_84;
    int m_88;
    CSignPostPool m_pool;
};


extern const char mstateSSubentry[] __asm__("s_0946771c");
extern const char qPlatformMostdevCollectNavsubsystemSrcNavcoreZfPrivate[] __asm__("s_09467734");
extern const char mstateSPosition[] __asm__("s_09467794");
extern const char mstateSCoord[] __asm__("s_094677ac");
extern const char coordMcurrentsignpostCoordsMcurrentsignpostNumcoords[] __asm__("s_094677c0");

void initPool(CSignPostPool *pool) __asm__("FUN_082c3aec");
void parseFailed(CRGSignPostParser *self, const char *text) __asm__("FUN_082c3b44");
void *allocate(unsigned int size, CSignPostPool *pool, int extra) __asm__("FUN_082c3c10");
void initField(void *field, int kind) __asm__("FUN_082c3a6a");
void initEntry(SSignPostEntry *entry, short x, short y) __asm__("FUN_082c3a7e");
void initCoord(SSignPostCoord *coord, int x, int y) __asm__("FUN_082c3a58");
int assertFailed(const char *condition, const char *file, int level, int line) __asm__("FUN_08e787bc");

const char *parseHeader(CRGSignPostParser *const self, const char *text) __asm__("FUN_082c3b70");
void *takeFromPool(CSignPostPool *const pool, unsigned int size) __asm__("FUN_082c3be4");
const char *parseNumberField(CRGSignPostParser *const self, const char *text, int kind) __asm__("FUN_082c3c2c");
const char *parseTextField(CRGSignPostParser *const self, const char *text, int kind) __asm__("FUN_082c3cd4");
const char *parsePosition(CRGSignPostParser *const self, const char *text) __asm__("FUN_082c3dd8");
const char *parseCoord(CRGSignPostParser *const self, const char *text) __asm__("FUN_082c3eb0");

const char *parseHeader(CRGSignPostParser *const self, const char *text)
{
    char *end;
    int version = strtoul(text, &end, 10);
    if (*end != ',') {
        parseFailed(self, end);
        return 0;
    }
    int size = strtoul(end + 1, &end, 10);
    if (*end != ',') {
        parseFailed(self, end);
        return 0;
    }
    self->m_version = version;
    self->m_size = size;
    return end + 1;
}

void *takeFromPool(CSignPostPool *const pool, unsigned int size)
{
    char *taken = pool->m_next;
    pool->m_next = taken + ((size + 7) & ~7);
    if ((unsigned int)(pool->m_next - pool->m_bytes) > 32768)
        return 0;
    return taken;
}

const char *parseNumberField(CRGSignPostParser *const self, const char *text, int kind)
{
    if (self->m_state != 3)
        assertFailed(mstateSSubentry, qPlatformMostdevCollectNavsubsystemSrcNavcoreZfPrivate, 0, 394);
    char *end;
    int value = strtol(text, &end, 10);
    SSignPostNumber *field = (SSignPostNumber *)allocate(12, &self->m_pool, 0);
    if (field)
        initField(field, kind);
    field->m_value = value;
    if (self->m_entry->m_count == 0)
        self->m_entry->m_fields = field;
    else
        self->m_field->m_next = (SSignPostNode *)field;
    self->m_field = (SSignPostNode *)field;
    self->m_entry->m_count++;
    return end + 1;
}

const char *parseTextField(CRGSignPostParser *const self, const char *text, int kind)
{
    if (self->m_state != 3)
        assertFailed(mstateSSubentry, qPlatformMostdevCollectNavsubsystemSrcNavcoreZfPrivate, 0, 359);
    const char *end = strchr(text, ',');
    while (end && end[-1] == '\\')
        end = strchr(end + 1, ',');
    if (!end) {
        parseFailed(self, text);
        return 0;
    }
    int length = end - text;
    SSignPostNode *field = (SSignPostNode *)allocate(12, &self->m_pool, length);
    if (field)
        initField(field, kind);
    strncpy(field->m_text, text, length);
    field->m_text[length] = 0;
    if (self->m_entry->m_count == 0)
        self->m_entry->m_fields = field;
    else
        self->m_field->m_next = (SSignPostNode *)field;
    self->m_field = (SSignPostNode *)field;
    self->m_entry->m_count++;
    return end + 1;
}

const char *parsePosition(CRGSignPostParser *const self, const char *text)
{
    if (self->m_state != 2)
        assertFailed(mstateSPosition, qPlatformMostdevCollectNavsubsystemSrcNavcoreZfPrivate, 0, 322);
    char *end;
    int x = strtol(text, &end, 10);
    if (*end != ',') {
        parseFailed(self, end);
        return 0;
    }
    int y = strtol(end + 1, &end, 10);
    if (*end != ',') {
        parseFailed(self, end);
        return 0;
    }
    SSignPostEntry *entry = (SSignPostEntry *)allocate(16, &self->m_pool, 0);
    if (entry)
        initEntry(entry, x, y);
    if (self->m_signPost->m_numEntries == 0)
        self->m_signPost->m_entries = entry;
    else
        self->m_entry->m_next = entry;
    self->m_entry = entry;
    self->m_signPost->m_numEntries++;
    return end + 1;
}

const char *parseCoord(CRGSignPostParser *const self, const char *text)
{
    if (self->m_state != 1)
        assertFailed(mstateSCoord, qPlatformMostdevCollectNavsubsystemSrcNavcoreZfPrivate, 0, 287);
    char *end;
    int x = strtol(text, &end, 10);
    if (*end != ',') {
        parseFailed(self, end);
        return 0;
    }
    int y = strtol(end + 1, &end, 10);
    if (*end != ',') {
        parseFailed(self, end);
        return 0;
    }
    SSignPostCoord *coord = (SSignPostCoord *)allocate(8, &self->m_pool, 0);
    if (coord)
        initCoord(coord, x, y);
    if (self->m_signPost->m_numCoords == 0)
        self->m_signPost->m_coords = coord;
    else if (coord != self->m_signPost->m_coords + self->m_signPost->m_numCoords)
        assertFailed(coordMcurrentsignpostCoordsMcurrentsignpostNumcoords, qPlatformMostdevCollectNavsubsystemSrcNavcoreZfPrivate, 0, 312);
    self->m_signPost->m_numCoords++;
    return end + 1;
}

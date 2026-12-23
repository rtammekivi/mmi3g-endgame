/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memset=0x0804b7cc fopen=0x0804b778 fprintf=0x0804a7f0 fclose=0x0804b98c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN16SGCollisionEntryD1Ev=0x092a0b4c */
#include "CHBString.h"

extern "C" void *memset(void *to, int value, unsigned size);
extern "C" int fprintf(void *file, const char *format, ...);
extern "C" void *fopen(const char *name, const char *mode);
extern "C" int fclose(void *file);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char collisionFile[] __asm__("s_09a01090");
extern const char modeWrite[] __asm__("s_09a01054");
extern const char textElementType[] __asm__("s_09a01058");
extern const char textLine[] __asm__("s_09a01070");

class CGMapName;

struct SGCollisionRect {
    void clear() __asm__("FUN_092a0b74");

    int m_left;
    int m_top;
    int m_right;
    int m_bottom;
    SGCollisionRect *m_next;
};

struct SGCollisionEntry {
    SGCollisionEntry() : m_rects(0) {}
    ~SGCollisionEntry();
    void *operator new(unsigned size)
    {
        void *memory = ::operator new(size);
        if (memory)
            memset(memory, 0, size);
        return memory;
    }
    void operator delete(void *memory) { ::operator delete(memory); }

    int m_left;
    int m_top;
    int m_right;
    int m_bottom;
    SGCollisionEntry *m_next;
    SGCollisionEntry *m_previous;
    int m_type;
    int m_layer;
    short m_element;
    CGMapName *m_name;
    SGCollisionRect *m_rects;
};

class CGMapCollisionEntries {
public:
    virtual ~CGMapCollisionEntries();
    void begin(int type, CGMapName *name, int isBlocking, short element, int layer) __asm__("FUN_092a0e3c");
    void addRect(int left, int top, int right, int bottom) __asm__("FUN_092a0ec0");
    void end() __asm__("FUN_092a0f94");
    void remove(const CGMapName *name) __asm__("FUN_092a13c4");
    void removeType(int type) __asm__("FUN_092a1420");
    void dump(const CHBString &fileName) __asm__("FUN_092a0d04");

private:
    void unlink(SGCollisionEntry *entry) __asm__("FUN_092a1394");

    SGCollisionEntry *m_entries;
    SGCollisionEntry *m_current;
};

void CGMapCollisionEntries::begin(int type, CGMapName *name, int, short element, int layer)
{
    if (m_current)
        hbAssertFailed(335, collisionFile);
    SGCollisionEntry *entry = (SGCollisionEntry *)SGCollisionEntry::operator new(sizeof(SGCollisionEntry));
    m_current = entry;
    if (entry) {
        entry->m_rects = 0;
        m_current->m_name = name;
        m_current->m_type = type;
        m_current->m_element = element;
        m_current->m_layer = layer;
    }
}

void CGMapCollisionEntries::addRect(int left, int top, int right, int bottom)
{
    if (!m_current)
        hbAssertFailed(353, collisionFile);
    if (m_current) {
        SGCollisionRect *rect = (SGCollisionRect *)::operator new(sizeof(SGCollisionRect));
        if (rect) {
            rect->clear();
            rect->m_left = left;
            rect->m_right = right;
            rect->m_top = top;
            rect->m_bottom = bottom;
            if (!m_current->m_rects) {
                m_current->m_left = rect->m_left;
                m_current->m_right = rect->m_right;
                m_current->m_top = rect->m_top;
                m_current->m_bottom = rect->m_bottom;
                m_current->m_rects = rect;
            } else {
                SGCollisionRect *last = m_current->m_rects;
                while (last->m_next)
                    last = last->m_next;
                last->m_next = rect;
                if (m_current->m_left > rect->m_left)
                    m_current->m_left = rect->m_left;
                if (m_current->m_right < rect->m_right)
                    m_current->m_right = rect->m_right;
                if (m_current->m_top > rect->m_top)
                    m_current->m_top = rect->m_top;
                if (m_current->m_bottom < rect->m_bottom)
                    m_current->m_bottom = rect->m_bottom;
            }
        }
    }
}

void CGMapCollisionEntries::end()
{
    if (!m_current)
        return;
    m_current->m_next = 0;
    m_current->m_previous = 0;
    SGCollisionEntry *first = m_entries;
    if (!first) {
        m_entries = m_current;
        m_current = 0;
    } else {
        SGCollisionEntry *entry = first;
        while (entry) {
            if (entry->m_bottom > m_current->m_bottom) {
                if (!entry->m_next) {
                    entry->m_next = m_current;
                    m_current->m_previous = entry;
                    m_current = 0;
                    break;
                }
                entry = entry->m_next;
            } else {
                if (!entry->m_previous) {
                    m_entries = m_current;
                    m_current->m_next = entry;
                    entry->m_previous = m_current;
                    m_current = 0;
                } else {
                    m_current->m_previous = entry->m_previous;
                    m_current->m_next = entry;
                    entry->m_previous->m_next = m_current;
                    entry->m_previous = m_current;
                    m_current = 0;
                }
                break;
            }
        }
    }
    if (m_current)
        hbAssertFailed(454, collisionFile);
}

void CGMapCollisionEntries::remove(const CGMapName *name)
{
    SGCollisionEntry *next;
    for (SGCollisionEntry *entry = m_entries; entry; entry = next) {
        next = entry->m_next;
        if (name == entry->m_name) {
            unlink(entry);
            delete entry;
        }
    }
}

void CGMapCollisionEntries::removeType(int type)
{
    SGCollisionEntry *next;
    for (SGCollisionEntry *entry = m_entries; entry; entry = next) {
        next = entry->m_next;
        if (entry->m_type == type) {
            unlink(entry);
            delete entry;
        }
    }
}

void CGMapCollisionEntries::dump(const CHBString &fileName)
{
    void *file = fopen(fileName.c_str(), modeWrite);
    if (file) {
        for (SGCollisionEntry *entry = m_entries; entry; entry = entry->m_next) {
            fprintf(file, textElementType, entry->m_type);
            for (SGCollisionRect *rect = entry->m_rects; rect; rect = rect->m_next) {
                fprintf(file, textLine, rect->m_left, -rect->m_top, rect->m_right, -rect->m_top);
                fprintf(file, textLine, rect->m_right, -rect->m_top, rect->m_right, -rect->m_bottom);
                fprintf(file, textLine, rect->m_right, -rect->m_bottom, rect->m_left, -rect->m_bottom);
                fprintf(file, textLine, rect->m_left, -rect->m_bottom, rect->m_left, -rect->m_top);
            }
        }
        fclose(file);
    }
}

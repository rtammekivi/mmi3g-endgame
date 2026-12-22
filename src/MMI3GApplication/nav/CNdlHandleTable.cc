/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN15CNdlHandleTableC1Ev=0x08236ef4 _ZTV15CNdlHandleTable=0x09426024 memcpy=0x08049910 */
#pragma interface

extern "C" void *memcpy(void *to, const void *from, unsigned int size);

extern const char s_indexCheck[] __asm__("s_09426040");
extern const char s_handleTableFile[] __asm__("s_09426054");

int assertFailed(const char *text, const char *file, const char *function, int line) __asm__("FUN_08e787bc");

struct CNdlHandleKey {
    void clear() __asm__("FUN_08e8c0c4");
    int getState() __asm__("FUN_08e8c0dc");
    int getSize(int *size) __asm__("FUN_08e8c21c");

    char m_data[20];
};

class CNdlHandleTable {
public:
    CNdlHandleTable();
    virtual ~CNdlHandleTable();

    bool hasSize() __asm__("FUN_08235f72");
    void clear() __asm__("FUN_08236f54");
    void updateSizes() __asm__("FUN_0823700c");
    void set(int index, const CNdlHandleKey *key) __asm__("FUN_08236fa0");

private:
    CNdlHandleKey m_keys[40];
    unsigned long long m_sizes[41];
    int m_count;
    unsigned long long m_total;
};

CNdlHandleTable::CNdlHandleTable() : m_count(0), m_total(0)
{
    for (int i = 0; i < 40; i++) {
        m_keys[i].clear();
        m_sizes[i] = 0;
    }
}

bool CNdlHandleTable::hasSize()
{
    return m_sizes[m_count] > 0;
}

void CNdlHandleTable::clear()
{
    m_count = 0;
    for (int i = 0; i < 40; i++) {
        m_keys[i].clear();
        m_sizes[i] = 0;
    }
}

void CNdlHandleTable::set(int index, const CNdlHandleKey *key)
{
    if (index >= 40)
        assertFailed(s_indexCheck, s_handleTableFile, 0, 69);
    if (index < 40) {
        memcpy(&m_keys[index], key, sizeof(m_keys[index]));
        if (index >= m_count)
            m_count = index + 1;
    }
}

void CNdlHandleTable::updateSizes()
{
    long long total = 0;
    int i;
    for (i = 0; m_keys[i].getState() == 2 && i < 40; i++) {
        int size;
        m_sizes[i] = total;
        m_keys[i].getSize(&size);
        total += size;
    }
    m_sizes[i] = total;
}

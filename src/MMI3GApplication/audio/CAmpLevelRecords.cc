/* cflags: -gcc=3.4 -Os -fcheck-new -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZN9CAmpLevelC1EiPKv=0x0809c8cc */
extern const char levelLimits[] __asm__("d_09a6ba08");

class CAmpLevel {
public:
    CAmpLevel(int value, const void *limits);

private:
    int m_0[6];
};

class CAmpLevelList {
public:
    CAmpLevel *&operator[](int index) __asm__("FUN_0807193c");
    void append(CAmpLevel *const &level) __asm__("FUN_0805f580");

private:
    int m_0[4];
};

class CAmpLevelSet {
public:
    void clear(int count) __asm__("FUN_0809e120");
    void add(CAmpLevel *level) __asm__("FUN_0809e178");
};

class CAmpLevelFlags {
public:
    void resize(int count, int value) __asm__("FUN_0809b69c");

private:
    int m_0[3];
};

class CAmpLevelRecords {
public:
    void setCount(unsigned count) __asm__("FUN_08374f24");

private:
    int m_0[59];
    CAmpLevelSet m_getItems;
    char m_237[59];
    CAmpLevelSet m_statusItems;
    char m_297[39];
    CAmpLevelSet m_setItems;
    char m_337[39];
    CAmpLevelFlags m_changes;
    CAmpLevelFlags m_valid;
    int m_400[6];
    unsigned char m_count;
    unsigned char m_width;
    unsigned char m_used;
    int m_428[3];
    CAmpLevelList m_bass;
    CAmpLevelList m_middle;
    CAmpLevelList m_treble;
};

void CAmpLevelRecords::setCount(unsigned count)
{
    if (count <= m_used || count > m_count)
        return;
    int i;
    for (i = m_used; i < (int)count; i++) {
        CAmpLevel *bass = new CAmpLevel(-128, levelLimits);
        m_bass.append(bass);
        CAmpLevel *middle = new CAmpLevel(-128, levelLimits);
        m_middle.append(middle);
        CAmpLevel *treble = new CAmpLevel(-128, levelLimits);
        m_treble.append(treble);
    }
    m_setItems.clear(count * m_width);
    for (i = m_used; i < (int)count; i++) {
        m_setItems.add(m_bass[i]);
        m_setItems.add(m_middle[i]);
        m_setItems.add(m_treble[i]);
    }
    m_getItems.clear(count * m_width);
    for (i = m_used; i < (int)count; i++) {
        m_getItems.add(m_bass[i]);
        m_getItems.add(m_middle[i]);
        m_getItems.add(m_treble[i]);
    }
    m_statusItems.clear(count * m_width);
    for (i = m_used; i < (int)count; i++) {
        m_statusItems.add(m_bass[i]);
        m_statusItems.add(m_middle[i]);
        m_statusItems.add(m_treble[i]);
    }
    m_used = count;
    m_valid.resize(count * m_width, 0);
    m_changes.resize(count * m_width, 0);
}

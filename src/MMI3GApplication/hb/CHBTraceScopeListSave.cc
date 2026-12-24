/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CHBBinDataC1Ei=0x0807dc60 _ZN10CHBBinDataD1Ev=0x0807d524 */
#include "CHBTraceScopeManager.h"

class CHBOutputStream {
private:
    int m_0;
};

class CHBInputStream {
private:
    int m_0;
};

class CHBBinData : public CHBInputStream, public CHBOutputStream {
public:
    CHBBinData(int capacity);
    ~CHBBinData();

private:
    int m_8[4];
};

CHBOutputStream &operator<<(CHBOutputStream &stream, const unsigned char &value) __asm__("FUN_0805e97e");

class CHBTracePersistence {
public:
    virtual ~CHBTracePersistence();
    virtual void read(const char *name, CHBBinData &data);
    virtual void write(const char *name, const CHBBinData &data);
};

int CHBTraceScopeList::save(CHBTracePersistence *persistence, const char *name)
{
    int scopes = m_count;
    CHBBinData data(scopes * 3 + 1);
    data << (unsigned char)isEnabled();
    for (short i = 0; i < scopes; i++) {
        const CHBTraceScope *scope = at(i);
        if (scope)
            data << (unsigned char)scope->m_text << (unsigned char)scope->m_binary << (unsigned char)scope->m_mode;
    }
    persistence->write(name, data);
    m_saved = 1;
    return 1;
}

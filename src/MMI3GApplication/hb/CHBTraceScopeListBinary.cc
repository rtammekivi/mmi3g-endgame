/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-cse-follow-jumps -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CHBReadBufC1Ej=0x0807dc60 _ZN10CHBReadBufD1Ev=0x0807d524 */
#include "CHBTrace.h"
#include "CHBTraceScopeManager.h"

extern const CHBTraceInfo s_tracePersistence __asm__("d_09a6b8e0");
extern const char s_empty[] __asm__("s_093d7de0");
extern const char s_mismatch[] __asm__("s_093d7e08");
void hbLog(int channel, int level, const char *format, ...) __asm__("FUN_08082e60");

class CHBReadBuf {
public:
    CHBReadBuf(unsigned capacity);
    ~CHBReadBuf();
    CHBReadBuf &operator>>(unsigned char &value) __asm__("FUN_0805e960");
    unsigned size() const { return m_size; }
    void rewind() { m_position = 0; }

private:
    int m_0[4];
    unsigned m_size;
    unsigned m_position;
};

class CHBTracePersistence {
public:
    virtual ~CHBTracePersistence();
    virtual void read(const char *name, CHBReadBuf &data);
};

int CHBTraceScopeList::load(CHBTracePersistence *persistence, const char *name)
{
    CHBTrace trace(&s_tracePersistence);
    const unsigned scopes = (unsigned short)m_count;
    unsigned expected = (unsigned short)scopes * 3 + 1;
    CHBReadBuf data(expected);
    persistence->read(name, data);
    m_saved = 0;
    if (data.size() == expected) {
        data.rewind();
        unsigned char enabled = 0;
        data >> enabled;
        m_enabled = enabled == 1;
        for (unsigned i = 0; i < scopes; i++) {
            unsigned char text = 0;
            unsigned char binary = 0;
            unsigned char mode = 0;
            data >> text >> binary >> mode;
            setScope(i, text, binary, mode);
        }
        m_saved = 1;
    } else if (data.size() == 0) {
        hbLog(0, 5, s_empty, name);
        trace.info(s_empty, name);
    } else {
        unsigned found = (data.size() - 1) / 3;
        hbLog(0, 3, s_mismatch, name, scopes, found);
        trace.error(s_mismatch, name, scopes, found);
        m_saved = 0;
    }
    return m_saved;
}

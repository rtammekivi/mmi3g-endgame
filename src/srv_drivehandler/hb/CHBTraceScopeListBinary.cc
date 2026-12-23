/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-cse-follow-jumps -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08050968 _ZN8CHBTraceD1Ev=0x0805091c _ZN10CHBReadBufC1Ej=0x08054680 _ZN10CHBReadBufD1Ev=0x08054264 */
#include "CHBTrace.h"
#include "CHBTraceScopeManager.h"

extern const CHBTraceInfo s_tracePersistence __asm__("d_080807b0");
void hbLog(int channel, int level, const char *format, ...) __asm__("FUN_08059664");

class CHBReadBuf {
public:
    CHBReadBuf(unsigned capacity);
    ~CHBReadBuf();
    CHBReadBuf &operator>>(unsigned char &value) __asm__("FUN_0805242c");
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
        hbLog(0, 5, "Binary persistence for '%s' is empty.", name);
        trace.info("Binary persistence for '%s' is empty.", name);
    } else {
        unsigned found = (data.size() - 1) / 3;
        hbLog(0, 3, "Binary persistence for '%s' does not match: expected %d scopes, but found %d.", name, scopes, found);
        trace.error("Binary persistence for '%s' does not match: expected %d scopes, but found %d.", name, scopes, found);
        m_saved = 0;
    }
    return m_saved;
}

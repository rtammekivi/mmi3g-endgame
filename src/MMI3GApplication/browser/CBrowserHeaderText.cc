/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

extern const char s_unknown[] __asm__("s_094ec9e4");
extern const char s_newline[] __asm__("d_094ec9ec");
extern const char s_separator[] __asm__("s_094ec9f0");

class CBrowserHeaderFields {
public:
    int count() const __asm__("FUN_08f6f30c");
    CHBString name(int i) const __asm__("FUN_08f6f3c4");
    CHBString value(int i) const __asm__("FUN_08f6f374");

private:
    int m_0;
};

class CBrowserHeaderText {
public:
    void update() __asm__("FUN_083acda0");
    CHBString text() __asm__("FUN_083bbdb4");

private:
    int m_0;
    int m_changed;
    CHBString m_text;
    CHBString m_status;
    CBrowserHeaderFields m_fields;
};

void CBrowserHeaderText::update()
{
    if (m_changed) {
        if (m_status.isEmpty())
            m_text = CHBString(s_unknown);
        else
            m_text = m_status;
        for (int i = 0; i < m_fields.count(); i++) {
            m_text += s_newline;
            m_text += m_fields.name(i);
            m_text += s_separator;
            m_text += m_fields.value(i);
        }
        m_changed = 0;
    }
}

CHBString CBrowserHeaderText::text()
{
    update();
    return m_text;
}

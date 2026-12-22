/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringC1ERKS_=0x08609b84 _ZN9CSWStringC1Ev=0x08609ac0 _ZN9CSWStringD1Ev=0x08609ae0 */
/* asmtree-syms: */
#include "CASWDLSvmDtcInfo.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_file[] __asm__("s_095c7694");
extern const char s_first[] __asm__("s_095c76ac");
extern const char s_second[] __asm__("s_095c76b0");
extern const char s_device[] __asm__("s_095c76b4");
extern const char s_module[] __asm__("s_095c76b8");

unsigned char CASWDLSvmDtcInfo::kind() const
{
    int kind;
    if (m_isHardware)
        kind = 1;
    else
        kind = 0;
    int more = kind;
    if (m_isSoftware)
        more = kind + 2;
    kind = more;
    return m_isVersion ? kind + 4 : kind;
}

CSWString CASWDLSvmDtcInfo::text() const
{
    if (!isValid())
        hbAssertFailed(86, s_file);
    CSWString text;
    int flags = kind();
    CSWString type(m_isFirst ? s_first : s_second);
    if ((flags >> 2) & 1) {
        type = CSWString(m_version.empty() ? s_device : s_module);
        if (m_expected)
            hbAssertFailed(100, s_file);
        if (m_found)
            hbAssertFailed(101, s_file);
    }
    (text << type << separator()).setWidth(0) << m_expected << separator() << m_found << separator() << flags;
    unsigned available = 38 - text.length();
    CSWString name(m_name);
    CSWString version(m_version);
    if (available < (unsigned)(m_name.length() + m_version.length())) {
        int half = available >> 1;
        name = m_name.middle(0, half + (available & 1));
        version = m_version.middle(0, half);
    }
    return name + separator() + version + separator() + text;
}

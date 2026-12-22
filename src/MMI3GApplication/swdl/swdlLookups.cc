/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN12CASWDLStringC1ERK9CHBString=0x08609b1c _ZN16CSwdlFlashAccessC1Eiiii=0x086e2e40 _ZN16CSwdlFlashAccessD1Ev=0x086e3144 _ZN12CSwdlNameSetC1Eii=0x0860f394 _ZN12CSwdlNameSetD1Ev=0x0860caa4 _ZN12CSwdlKeyDataC1Ev=0x086de010 _ZN12CSwdlKeyDataD1Ev=0x086de0a0 */
#define CASWDLSTRING_FROM_TEXT
#include "CASWDLString.h"
#include "CHBTrace.h"
#include "libcImports.h"

extern const CHBTraceInfo s_moduleTrace __asm__("d_09ce5658");
extern const CHBTraceInfo s_emergencyTrace __asm__("d_09ce571c");
extern const CHBTraceInfo s_persistentTrace __asm__("d_09ce5704");
extern const CHBTraceInfo s_imageTrace __asm__("d_09ce5534");
extern const char s_compare[] __asm__("s_095cb6b4");
extern const char s_noModule[] __asm__("s_095cb6cc");
extern const char s_emergencyTodo[] __asm__("s_095cc794");
extern const char s_emergencyDone[] __asm__("s_095cc7a0");
extern const char s_noName[] __asm__("d_095cc778");
extern const char s_updateData[] __asm__("s_095cc3ac");
extern const char s_infoFile[] __asm__("s_095cc090");
extern const char s_sharedMemory[] __asm__("s_095ce95c");
extern const char s_tmp[] __asm__("s_095ce968");
extern const char s_label[] __asm__("s_095c9ee8");
extern const char s_name[] __asm__("s_095c9ef0");
extern const char s_versionsFile[] __asm__("s_095c9e0c");
extern const char s_imageAdded[] __asm__("s_095ca194");
extern const char s_imageIgnored[] __asm__("s_095ca1b0");

int differs(const CASWDLString &a, const CASWDLString &b) __asm__("FUN_08609cf4");

struct CModuleList {
    CHBString &operator[](int index) __asm__("FUN_0806c590");
    int count() const { return m_count; }
    int m_count;
    int m_4[3];
};

struct CSwdlModules {
    int indexOf(const CHBString &name) __asm__("FUN_086d6c34");
    int m_0[32];
    CModuleList m_modules;
};

int CSwdlModules::indexOf(const CHBString &name)
{
    CHBTrace trace(&s_moduleTrace);
    for (signed char i = 0; i < m_modules.count(); i++) {
        if (trace.isEnabled(64)) {
            const char *module = m_modules[i].c_str();
            const char *wanted = name.c_str();
            int isEqual = m_modules[i] == name;
            trace.debug(s_compare, module, wanted, isEqual);
        }
        if (m_modules[i] == name) {
            return i;
        }
    }
    trace.error(s_noModule);
    return -1;
}

struct CSwdlVersionItem {
    CASWDLString m_name;
    int m_c;
    int m_10;
    int m_state;
    int m_18;
};

struct CSwdlVersionItems {
    CSwdlVersionItem *at(int index) __asm__("FUN_086abd98");
    int count() __asm__("FUN_086aba9c");
};

struct CSwdlDeviceData {
    int m_0[12];
    CSwdlVersionItems m_items;
};

struct CSwdlEmergency {
    int isNeeded() __asm__("FUN_086dc290");
    CHBString firstNeeded() __asm__("FUN_086dc3cc");
    int m_0[11];
    CSwdlDeviceData *m_data;
    int m_30[2];
    CModuleList m_names;
};

int CSwdlEmergency::isNeeded()
{
    CHBTrace trace(&s_emergencyTrace);
    CSwdlVersionItems &items = m_data->m_items;
    for (signed char i = 0; i < m_names.m_count; i++) {
        for (signed char j = 0; j < items.count(); j++) {
            int isFound = 0;
            {
                CHBString &text = m_names[i];
                CASWDLString name(text);
                if (differs(items.at(j)->m_name, name) && items.at(j)->m_state == 5)
                    isFound = 1;
            }
            if (isFound) {
                trace.info(s_emergencyTodo);
                return 1;
            }
        }
    }
    trace.info(s_emergencyDone);
    return 0;
}

CHBString CSwdlEmergency::firstNeeded()
{
    CSwdlVersionItems &items = m_data->m_items;
    for (signed char i = 0; i < m_names.m_count; i++) {
        for (signed char j = 0; j < items.count(); j++) {
            int isFound = 0;
            {
                CASWDLString name(m_names[i]);
                if (differs(items.at(j)->m_name, name) && (items.at(j)->m_state == 5 || items.at(j)->m_state == 2))
                    isFound = 1;
            }
            if (isFound)
                return m_names[i];
        }
    }
    return CHBString(s_noName);
}

class CSwdlFlashAccess {
public:
    CSwdlFlashAccess(int exclusive, int flash, int lock, int watch);
    ~CSwdlFlashAccess();
    int m_0[5];
};

int startsWith(const CASWDLString &text, const CASWDLString &start, int from) __asm__("FUN_086e35b0");
void normalize(CASWDLString &name) __asm__("FUN_08686554");
int accessFile(const char *name, int, int mode) __asm__("FUN_086e8cf8");

struct CSwdlFileOutZip {
    int exists(const CASWDLString &name, int mode) __asm__("FUN_086e732c");
};

struct CSwdlFileOut {
    int exists(const CASWDLString &name, int mode) __asm__("FUN_086e7424");
};

int CSwdlFileOutZip::exists(const CASWDLString &name, int mode)
{
    int isVolatile = 0;
    int isFound = startsWith(name, CASWDLString(s_sharedMemory), 0) || startsWith(name, CASWDLString(s_tmp), 0);
    if (isFound)
        isVolatile = 1;
    CSwdlFlashAccess access(isVolatile, isVolatile ^ 1, 0, 0);
    CASWDLString path(name);
    normalize(path);
    return accessFile(path.c_str(), 0, mode) == 0;
}

int CSwdlFileOut::exists(const CASWDLString &name, int mode)
{
    int isVolatile = 0;
    int isFound = startsWith(name, CASWDLString(s_sharedMemory), 0) || startsWith(name, CASWDLString(s_tmp), 0);
    if (isFound)
        isVolatile = 1;
    CSwdlFlashAccess access(isVolatile, isVolatile ^ 1, 0, 0);
    CASWDLString path(name);
    normalize(path);
    return accessFile(path.c_str(), 0, mode) == 0;
}

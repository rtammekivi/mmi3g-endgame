/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CAMUserDataExportnwEj=0x0807e738 _ZN17CAMUserDataExportC1ERK9CHBStringRKtP17CAMPresCtrlExport=0x087ec558 */
#pragma interface
#include "CHBTrace.h"
#include "CHBString.h"

class CAMPresCtrlExport;
class CAMUserDataExport {
public:
    static void *operator new(unsigned size) throw();
    CAMUserDataExport(const CHBString &name, const unsigned short &n, CAMPresCtrlExport *owner);
    virtual ~CAMUserDataExport();
    void exportUserData() __asm__("FUN_087ebc10");
    void importUserData() __asm__("FUN_087ecf30");
    char m_data[0x1a8 - 4];
};
extern const char msgCreateExportFile[] __asm__("s_09631578");
extern const char msgImportFile[] __asm__("s_096315b8");

class CAMPresCtrlExport {
public:
    void requestCreateExportFile(const CHBString &name, const unsigned short &n) __asm__("FUN_087e8018");
    void requestImportFile(const CHBString &name, const unsigned short &n) __asm__("FUN_087e80e0");
    char m_pad[0x598];
    CAMUserDataExport *m_export;
};
void CAMPresCtrlExport::requestCreateExportFile(const CHBString &name, const unsigned short &n)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfaf64);
    if (trace.isEnabled(64))
        trace.debug(msgCreateExportFile, name.c_str(), n);
    if (m_export) {
        delete m_export;
        m_export = 0;
    }
    m_export = new CAMUserDataExport(name, n, this);
    m_export->exportUserData();
}

void CAMPresCtrlExport::requestImportFile(const CHBString &name, const unsigned short &n)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfaf58);
    if (trace.isEnabled(64))
        trace.debug(msgImportFile, name.c_str(), n);
    if (m_export) {
        delete m_export;
        m_export = 0;
    }
    m_export = new CAMUserDataExport(name, n, this);
    m_export->importUserData();
}

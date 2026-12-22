/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CSPHNavSDSCtrl.h"

extern const CHBTraceInfo traceSdsCtrl __asm__("d_09ce13b4");
extern const char sFileFromDBIDGet[] __asm__("s_09574ea0");
extern const char sEmpty[] __asm__("s_09574f1c");

void CSPHNavSDSCtrl::requestSdsFileFromDBIDGet(const int &coding, const CHBList<long> &dbid, const CHBString &language,
                                               const CHBString &fileName, const int &columns)
{
    CHBTrace trace(&traceSdsCtrl);
    CHBString columnText;
    convertColumns(columns, columnText);
    if (trace.isEnabled(64))
        trace.debug(sFileFromDBIDGet, coding, dbid.count(), language.c_str(), fileName.c_str(), columns, columnText.c_str());
    m_proxy->requestFileFromDBIDGet(this, CHBString(sEmpty), dbid, language, fileName, columnText);
}

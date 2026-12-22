/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CMediaDetectorC2EPKc=0x08fb6ff0 _ZN14CMediaDetectorD2Ev=0x08fb705c _ZN18CBrowserMediumListC1Ei=0x08821344 _ZN18CBrowserMediumListD1Ev=0x088213b4 _ZdlPv=0x0807e414 _ZTV16CBrowserMediaMgr=0x09657ad0 _ZN16CBrowserMediaMgrC1EP21CBrowserMediaListener=0x08822f6c _ZN16CBrowserMediaMgrD0Ev=0x0882141c */
#pragma interface
#include "CBrowserMediaMgr.h"

extern const char sourceFile[] __asm__("s_09657dd8");
extern const char nameMediaDetector[] __asm__("s_096581a0");
extern const char ruleBoardBook[] __asm__("s_09657f04");
extern const char textEmpty[] __asm__("d_09657b8c");
extern const char nameHdd[] __asm__("s_096581b0");
extern const char nameCd[] __asm__("d_096581b4");
extern const char nameDvd[] __asm__("s_096581b8");
extern const char nameUsb[] __asm__("s_096581bc");
extern const char nameSdLeft[] __asm__("s_096581c0");
extern const char nameSdRight[] __asm__("s_096581c8");
extern const CHBString mountDvd __asm__("d_09cfc8b8");
extern const CHBString mountSdRight __asm__("d_09cfc8bc");
extern const CHBString mountSdLeft __asm__("d_09cfc8c0");
extern const CHBString mountUsb __asm__("d_09cfc8c4");
extern const CHBString mountCd __asm__("d_09cfc8c8");
extern const CHBTraceInfo traceConstructor __asm__("d_09cfc9bc");
extern const CHBTraceInfo traceDestructor __asm__("d_09cfc9b0");

CBrowserMediaMgr::CBrowserMediaMgr(CBrowserMediaListener *listener)
    : CMediaDetector(nameMediaDetector), m_media(10), m_currentId(-1), m_listener(listener)
{
    CHBTrace trace(&traceConstructor);
    if (m_listener == 0)
        hbAssertFailed(87, sourceFile);
    int hddId = addMedium(CHBString(nameHdd), 0, CHBString(textEmpty), mountDvd);
    addMedium(CHBString(nameCd), 1, CHBString(ruleBoardBook), mountCd);
    addMedium(CHBString(nameDvd), 2, CHBString(ruleBoardBook), mountDvd);
    addMedium(CHBString(nameUsb), 3, CHBString(ruleBoardBook), mountUsb);
    addMedium(CHBString(nameSdLeft), 4, CHBString(ruleBoardBook), mountSdLeft);
    addMedium(CHBString(nameSdRight), 5, CHBString(ruleBoardBook), mountSdRight);
    m_hddId = hddId;
    dumpMediaList(m_media);
    m_currentId = hddId;
}

CBrowserMediaMgr::~CBrowserMediaMgr()
{
    CHBTrace trace(&traceDestructor);
    m_listener = 0;
}

/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN23CBrowserScrollbarConfigC1ERKS_=0x08f66b20 _ZN23CBrowserScrollbarConfigD1Ev=0x08f66b5c _ZN24CHBBrowserHScrollbarAudiC1EP13CHBEZPlusWaveiiRK23CBrowserScrollbarConfig=0x083c86a4 _ZN24CHBBrowserVScrollbarAudiC1EP13CHBEZPlusWaveiiRK23CBrowserScrollbarConfig=0x083c7d24 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 */
#include "CHBBrowserHScrollbarAudi.h"
#include "CHBBrowserVScrollbarAudi.h"

extern const char s_createV[] __asm__("s_094f4f90");
extern const char s_createH[] __asm__("s_094f4fe0");

extern const CHBTraceInfo traceCreate __asm__("d_09cd9c58");

CBrowserScrollbar *createVScrollbar(CHBEZPlusWave *wave, int screenWidth, int screenHeight,
                                    const CBrowserScrollbarConfig &config) __asm__("FUN_083c7798");

CBrowserScrollbar *createVScrollbar(CHBEZPlusWave *wave, int screenWidth, int screenHeight,
                                    const CBrowserScrollbarConfig &config)
{
    CHBTrace trace(&traceCreate);
    trace.info(s_createV, wave, screenWidth, screenHeight);
    CBrowserScrollbarConfig copy(config);
    return new CHBBrowserVScrollbarAudi(wave, screenWidth, screenHeight, copy);
}

CBrowserScrollbar *createHScrollbar(CHBEZPlusWave *wave, int screenWidth, int screenHeight,
                                    const CBrowserScrollbarConfig &config) __asm__("FUN_083c7848");

CBrowserScrollbar *createHScrollbar(CHBEZPlusWave *wave, int screenWidth, int screenHeight,
                                    const CBrowserScrollbarConfig &config)
{
    CHBTrace trace(&traceCreate);
    trace.info(s_createH, wave, screenWidth, screenHeight);
    CBrowserScrollbarConfig copy(config);
    return new CHBBrowserHScrollbarAudi(wave, screenWidth, screenHeight, copy);
}

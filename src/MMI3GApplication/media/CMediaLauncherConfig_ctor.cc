/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZTV20CMediaLauncherConfig=0x095924b8 _ZN20CMediaLauncherConfigC1Ev=0x085dcb84 _ZN20CMediaDetectorConfigC2Ev=0x083d2cd0 _ZN20CMediaDetectorConfigD2Ev=0x083d2c94 */
#include "CGMediaDetectorWorker.h"

#pragma interface

class CMediaLauncherConfig : public CMediaDetectorConfig {
public:
    CMediaLauncherConfig();
    virtual ~CMediaLauncherConfig();
    void addRule(const CHBString &rule) { m_rules.append(rule); }
    void setChangeRule(const CHBString &rule) __asm__("FUN_085dcb54");
};

extern const char sDiscInserted[] __asm__("s_095924f0");
extern const char sDvd[] __asm__("s_09592500");
extern const char sCd[] __asm__("s_09592504");
extern const char sUsbStick[] __asm__("s_09592508");
extern const char sSdCardLeft[] __asm__("s_09592514");
extern const char sSdCardRight[] __asm__("s_09592524");
extern const char sSwUpdate[] __asm__("s_09592534");
extern const char sNotSwUpdate[] __asm__("s_09592540");
extern const char sBoardBook[] __asm__("s_09592550");
extern const char sNotBoardBook[] __asm__("s_0959255c");
extern const char sNaviUpdate[] __asm__("s_0959256c");
extern const char sNotNaviUpdate[] __asm__("s_09592578");
extern const char sEjected[] __asm__("s_09592588");

CMediaLauncherConfig::CMediaLauncherConfig()
{
    addRule(CHBString(sDiscInserted));
    addRule(CHBString(sDvd));
    addRule(CHBString(sCd));
    addRule(CHBString(sUsbStick));
    addRule(CHBString(sSdCardLeft));
    addRule(CHBString(sSdCardRight));
    addRule(CHBString(sSwUpdate));
    addRule(CHBString(sNotSwUpdate));
    addRule(CHBString(sBoardBook));
    addRule(CHBString(sNotBoardBook));
    addRule(CHBString(sNaviUpdate));
    addRule(CHBString(sNotNaviUpdate));
    setChangeRule(CHBString(sEjected));
}

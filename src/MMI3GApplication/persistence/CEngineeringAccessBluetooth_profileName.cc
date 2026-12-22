/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 */
#include "CEngineeringAccess.h"

extern const char sTelephonyHeadset[] __asm__("s_096d6cd0");
extern const char sPhonebook[] __asm__("s_096d6ce4");
extern const char sObjectPushClient[] __asm__("s_096d6cf0");
extern const char sSyncMl[] __asm__("s_096d6d04");
extern const char sDialUpClient[] __asm__("s_096d6d0c");
extern const char sDialUpServer[] __asm__("s_096d6d18");
extern const char sHid[] __asm__("s_096d6d24");
extern const char sBip[] __asm__("s_096d6d28");
extern const char sFtp[] __asm__("s_096d6d2c");
extern const char sPan[] __asm__("s_096d6d30");
extern const char sObjectPushServer[] __asm__("s_096d6d34");
extern const char sSpp[] __asm__("s_096d6d48");
extern const char sAvrcpTarget[] __asm__("s_096d6d4c");
extern const char sAvrcpController[] __asm__("s_096d6d5c");
extern const char sHandsfree[] __asm__("s_096d6d70");
extern const char sSimAccess[] __asm__("s_096d6d74");
extern const char sHandset[] __asm__("s_096d6d7c");
extern const char sAudioSource[] __asm__("s_096d6d84");
extern const char sAudioSink[] __asm__("s_096d6d94");
extern const char sTelephonyHandsfree[] __asm__("s_096d6da0");
extern const char sDefault[] __asm__("s_096d6db4");

CHBString CEngineeringAccessBluetooth::profileName(const int &profile)
{
    switch (profile) {
    case 0x8:
        return CHBString(sTelephonyHeadset);
    case 0x20:
        return CHBString(sPhonebook);
    case 0x40:
        return CHBString(sObjectPushClient);
    case 0x80:
        return CHBString(sSyncMl);
    case 0x100:
        return CHBString(sDialUpClient);
    case 0x200:
        return CHBString(sDialUpServer);
    case 0x1000:
        return CHBString(sHid);
    case 0x2000:
        return CHBString(sBip);
    case 0x4000:
        return CHBString(sFtp);
    case 0x8000:
        return CHBString(sPan);
    case 0x10000:
        return CHBString(sObjectPushServer);
    case 0x20000:
        return CHBString(sSpp);
    case 0x40000:
        return CHBString(sAvrcpTarget);
    case 0x80000:
        return CHBString(sAvrcpController);
    case 0x2:
        return CHBString(sHandsfree);
    case 0x4:
        return CHBString(sSimAccess);
    case 0x10:
        return CHBString(sHandset);
    case 0x400:
        return CHBString(sAudioSource);
    case 0x800:
        return CHBString(sAudioSink);
    case 0x100000:
        return CHBString(sTelephonyHandsfree);
    default:
        return CHBString(sDefault);
    }
}

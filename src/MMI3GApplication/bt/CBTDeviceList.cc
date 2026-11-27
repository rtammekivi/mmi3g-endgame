/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
void hbFatal(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

const char *btServiceClassName(int id) __asm__("FUN_08f6d1b0");

extern const char sourceFile[] __asm__("s_09931190");
extern const char scA2dp[] __asm__("s_099311a4");
extern const char scAvrcp[] __asm__("s_099311ac");
extern const char scUnknown[] __asm__("s_099311b8");
extern const char scHeadset[] __asm__("s_099311c4");
extern const char scDun[] __asm__("s_099311d0");
extern const char scSimAccess[] __asm__("s_099311d8");
extern const char scTelephony[] __asm__("s_099311e8");
extern const char scPhonebook[] __asm__("s_099311f8");
extern const char scRemoteControl[] __asm__("s_09931208");
extern const char scObjectPush[] __asm__("s_0993121c");
extern const char unexpectedEnum[] __asm__("s_0993122c");
extern const char invalidName[] __asm__("s_09931244");

enum CBTServiceClass {
    SC_Unknown = 43,
    SC_AVRCP = 44,
    SC_Headset = 45,
    SC_DUN = 46,
    SC_A2DP = 47,
    SC_Telephony = 80,
    SC_Phonebook = 81,
    SC_SimAccess = 197,
    SC_RemoteControl = 199,
    SC_ObjectPush = 244,
};

const char *btServiceClassName(int id)
{
    switch (id) {
    case SC_A2DP:
        return scA2dp;
    case SC_AVRCP:
        return scAvrcp;
    case SC_Unknown:
        return scUnknown;
    case SC_Headset:
        return scHeadset;
    case SC_DUN:
        return scDun;
    case SC_SimAccess:
        return scSimAccess;
    case SC_Telephony:
        return scTelephony;
    case SC_Phonebook:
        return scPhonebook;
    case SC_RemoteControl:
        return scRemoteControl;
    case SC_ObjectPush:
        return scObjectPush;
    }
    hbFatal(67, sourceFile, unexpectedEnum);
    return invalidName;
}

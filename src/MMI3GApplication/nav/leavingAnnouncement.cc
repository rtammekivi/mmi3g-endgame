/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"

extern "C" void *memset(void *s, int c, unsigned int n) __asm__("FUN_0804b7cc");

struct SAnnouncement {
    int m_kind;
    int m_4[78];
};

struct SDatabaseManager {
    char m_0[236];
    short m_isCdMissing;
    char m_238[134];
    int m_cd;
};

struct SSpeechState {
    int m_0[9];
    unsigned int m_flags;
};

struct SProfile;

extern char isPedestrian __asm__("d_09a5b281");
extern char isOffroad __asm__("d_09cb86f1");
extern bool isSpeechPending __asm__("d_09cb3f5c");
extern SSpeechState speechState __asm__("d_09cb8d9c");

extern const char s_leaving[] __asm__("s_094611a4");
extern const char s_arrows[] __asm__("s_094611c8");

void startSpeech() __asm__("FUN_082a4740");
SProfile *currentProfile() __asm__("FUN_0829b208");
int isSpeechAllowed(SProfile *profile) __asm__("FUN_0829b44c");
SDatabaseManager *databaseManager() __asm__("FUN_082b6af0");
int timeNow() __asm__("FUN_082ad058");
int lastCdTime() __asm__("FUN_082b6b20");
int announceNavCd(unsigned int flags, int cd) __asm__("FUN_082a65b0");
int say(int announcement, void *data) __asm__("FUN_082a6490");
void setAnnounced(int isAnnounced) __asm__("FUN_082b4134");
int zfsage_strassennetzverlassen(unsigned int flags) __asm__("FUN_082a6654");

int zfsage_strassennetzverlassen(unsigned int flags)
{
    int result = 0;
    rgTrace(&traceInfo, s_leaving);
    startSpeech();
    if (isSpeechAllowed(currentProfile()) && (flags & 1)) {
        if (databaseManager()->m_isCdMissing && timeNow() - lastCdTime() > 6000) {
            result = announceNavCd(flags, databaseManager()->m_cd);
        } else {
            SAnnouncement data;
            int announcement = 12;
            memset(&data, 0, sizeof(data));
            rgTrace(&traceInfo, s_arrows);
            if (isPedestrian) {
                announcement = 19;
                if (isOffroad)
                    data.m_kind = 2;
                else
                    data.m_kind = 1;
            }
            result = say(announcement, &data);
            speechState.m_flags |= 4;
        }
        setAnnounced(1);
        isSpeechPending = false;
    }
    return result;
}

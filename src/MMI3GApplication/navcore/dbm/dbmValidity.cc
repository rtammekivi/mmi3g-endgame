/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "dbmDatabase.h"
#include "dbmTrace.h"


struct SFeRegistration;

extern SFeRegistration *s_registration __asm__("d_09a5bebc");
extern char s_registry[] __asm__("d_09d23610");
extern const char s_openLock[] __asm__("d_098975c0");
extern const char s_closeLock[] __asm__("d_098975cc");
extern const char s_dummyRequest[] __asm__("s_09896948");

void openIndex() __asm__("FUN_08eb9f58");
void closeIndex() __asm__("FUN_08eb9f74");
int prepareIndex(int mode) __asm__("FUN_08eba048");
SFeRegistration *registerFes(char *registry) __asm__("FUN_0827d974");
void unregisterFes(SFeRegistration *registration) __asm__("FUN_0827d928");
void openUsers() __asm__("FUN_08ea9b40");

void validateDatabase(int isValid)
{
    if (isValid) {
        openIndex();
        prepareIndex(1);
        s_registration = registerFes(s_registry);
        lockDatabase(s_openLock);
        s_isDbmValid = 1;
        s_currentState = (SDbmState *)&s_dbmData->m_generation;
        unlockDatabase(s_openLock, 996);
        dbmTrace(0, s_dummyRequest, areaOfTwid(0));
        openUsers();
    } else {
        stopListeners();
        lockDatabase(s_closeLock);
        s_currentState = &s_noState;
        s_isDbmValid = isValid;
        unlockDatabase(s_closeLock, 1017);
        unregisterFes(s_registration);
        s_registration = 0;
        closeIndex();
    }
}

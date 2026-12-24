/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: strcmp=0x0804bcd4 */
#include "mmiMostOrder.h"

enum { TRIPS = 8, SPACE_FLAGS = 324, UPDATE_ERROR = 14, EVENT_SIZE = 20 };

extern const short *characterTypes __asm__("d_09a610f0");
extern const char s_mainPage[] __asm__("s_09a212a8");
extern const char s_update[] __asm__("s_09a212ec");
extern const char s_errorText[] __asm__("s_09a212fc");
extern const char s_notLoaded[] __asm__("s_09a21304");

int strcmp(const char *first, const char *second);
int *getEventData(void *data, int size) __asm__("FUN_0938cdb0");
const char *mostSendText(SMostOwner *owner, int value, int id, int kind, const char *text) __asm__("FUN_08ef5d3c");
int registerXacInterface(void) __asm__("FUN_0827ce48");
void readCountries(void) __asm__("FUN_09390b74");
int selectDefaultCountry(void) __asm__("FUN_09390be8");

int mostHandleUpdatePage(SMostOwner *owner, SMostEvent *event, SMostEvent *answer) __asm__("FUN_09398844");
int mostRestartAfterUpdate(SMostOwner *owner, SMostEvent *event) __asm__("FUN_09398914");
int copyWord(char *target, int size, const char *source) __asm__("FUN_093989f4");
int findWord(const char *list, const char *word, int value) __asm__("FUN_09398a88");

int mostHandleUpdatePage(SMostOwner *owner, SMostEvent *event, SMostEvent *answer)
{
    event->m_size = EVENT_SIZE;
    int *data = getEventData(event->m_24, EVENT_SIZE);
    int result = mostCheckAnswer(owner, answer);
    switch (result) {
    default:
        return -4;
    case 0:
        *data = 1;
        openPage(owner, 0, s_mainPage);
        return 0;
    case 1:
    case 2:
    case 3:
        return 1;
    }
}

int mostRestartAfterUpdate(SMostOwner *owner, SMostEvent *event)
{
    event->m_size = EVENT_SIZE;
    int *data = getEventData(event->m_24, EVENT_SIZE);
    if (!data[0]) {
        navTrace(&mostWarning, s_update, s_errorText);
        mostSendText(owner, UPDATE_ERROR, data[3], -1, s_notLoaded);
    }
    for (int i = 0; i < TRIPS; i++) {
        mostResetTrip(&mostGlobals.m_memory->m_trips[i], 1);
        mostGlobals.m_memory->m_tripStates[i] = 0;
    }
    mostGlobals.m_memory->m_434628 = 0;
    mostGlobals.m_memory->m_state = 0;
    mostGlobals.m_memory->m_434636 = 0;
    registerXacInterface();
    readCountries();
    selectDefaultCountry();
    return 0;
}

int copyWord(char *target, int size, const char *source)
{
    int i;
    if (*source == '"') {
        source++;
        for (i = 0; i < size && source[i] && source[i] != '"'; i++)
            target[i] = source[i];
    } else {
        for (i = 0; i < size && source[i] && source[i] != ',' && !(characterTypes[source[i]] & SPACE_FLAGS); i++)
            target[i] = source[i];
    }
    if (i == size)
        target[--i] = 0;
    else
        target[i] = 0;
    return i;
}

int findWord(const char *list, const char *word, int value)
{
    char text[50];
    int length;
    int isValid = list && word;
    if (isValid) {
    while ((length = copyWord(text, sizeof(text), list)) > 0) {
        list += length;
        if (!strcmp(text, word))
            return value;
        while (*list) {
            if (*list == ',') {
                list++;
                while (characterTypes[*list] & SPACE_FLAGS)
                    list++;
                break;
            }
            if (characterTypes[*list] & SPACE_FLAGS)
                return 0;
            list++;
        }
    }
    }
    return 0;
}

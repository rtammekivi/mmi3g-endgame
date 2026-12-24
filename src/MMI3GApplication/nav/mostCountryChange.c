/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
#include "mmiMostOrder.h"

enum { ENTRY_COUNTRY = 1 };

extern const char s_line[] __asm__("s_09a20a5c");
extern const char s_unknownCountry[] __asm__("s_09a20da8");

const char *mostFindDestinationEntry(const SMostDestination *destination, int kind, const SMostLocationEntry **entry,
    const SMostLocationEntry **addition) __asm__("FUN_08ef2b90");
void mostSetCountry(SMostDestination *destination, const char *text, int value) __asm__("FUN_08ef2bac");
int mostStartAreaLoad(SMostOwner *owner, SMostEvent *event, const char *name) __asm__("FUN_08ef99fc");
const char *getCountryName(int language) __asm__("FUN_09390ad8");
int getCountryCode(void) __asm__("FUN_09390b04");
int selectDefaultCountry(void) __asm__("FUN_09390be8");
int selectCountryCode(int country) __asm__("FUN_09390c04");
int findCountryLanguage(const char *name) __asm__("FUN_09390c50");
int selectCountry(const char *name, int language) __asm__("FUN_09390d78");

int mostUpdateCountry(SMostOwner *owner, SMostEvent *event, const SMostLocation *location, const char *page, int mode)
    __asm__("FUN_09397948");

int mostUpdateCountry(SMostOwner *owner, SMostEvent *event, const SMostLocation *location, const char *page, int mode)
{
    const SMostLocationEntry *entry;
    int isChanged = 0;
    SMostContext *context = owner->m_context;
    const char *name = mostFindEntry(location, ENTRY_COUNTRY, &entry, 0);
    if (name) {
        if (findCountryLanguage(name)) {
            mostSetCountry(&context->m_destination, name, getCountryCode());
        } else {
            if (selectCountry(name, 0) < 0) {
                navTrace(&mostError, s_unknownCountry, name);
                return -1;
            }
            isChanged = 1;
            mostSetCountry(&context->m_destination, name, getCountryCode());
        }
    } else if (mostFindDestinationEntry(&context->m_destination, ENTRY_COUNTRY, &entry, 0)) {
        selectCountryCode(entry->m_value);
    } else {
        isChanged = 1;
        selectDefaultCountry();
        name = getCountryName(1);
        mostSetCountry(&context->m_destination, name, getCountryCode());
    }
    if (mode > 0)
        isChanged = 1;
    if (mode < 0) {
        isChanged = 0;
    } else if (isChanged) {
        if (mostStartAreaLoad(owner, event, page)) {
            navTrace(&mostError, s_line, 851, 0);
            return -1;
        }
    }
    return isChanged;
}

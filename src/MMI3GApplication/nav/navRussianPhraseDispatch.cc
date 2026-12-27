/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "navRussianPhrases.h"

typedef void (*PhraseFunction)(CRussianPhrase *phrase, CRussianText *text);

union PhraseMethodValue {
    long long m_value;
    struct {
        unsigned m_slot;
        int m_delta;
    } m_pair;
    struct {
        PhraseFunction m_function;
        int m_delta;
    } m_call;
};

long long placePhraseMethod(int phrase) __asm__("FUN_082cf95c");
long long maneuverPhraseMethod(int phrase) __asm__("FUN_082d13d0");
void unknownPlacePhrase(CRussianPhrase *phrase, CRussianText *text) __asm__("FUN_082cf9b8");
void unknownManeuverPhrase(CRussianPhrase *phrase, CRussianText *text) __asm__("FUN_082d1410");
void appendPlacePhrase(CRussianPhrase *phrase, CRussianText *text) __asm__("FUN_082cf9f0");
void appendManeuverPhrase(CRussianPhrase *phrase, CRussianText *text) __asm__("FUN_082d1448");

void appendPlacePhrase(CRussianPhrase *phrase, CRussianText *text)
{
    PhraseMethodValue method;
    method.m_value = placePhraseMethod(phrase->m_phrase);
    if (method.m_pair.m_slot) {
        PhraseFunction function;
        int virtualMask = 1;
        if ((method.m_pair.m_slot & virtualMask) != 0)
            function = *(PhraseFunction *)(*(const char **)((const char *)phrase + method.m_pair.m_delta) + method.m_pair.m_slot - 1);
        else
            function = method.m_call.m_function;
        function((CRussianPhrase *)((char *)phrase + method.m_pair.m_delta), text);
    } else {
        unknownPlacePhrase(phrase, text);
    }
}

void appendManeuverPhrase(CRussianPhrase *phrase, CRussianText *text)
{
    PhraseMethodValue method;
    method.m_value = maneuverPhraseMethod(phrase->m_phrase);
    if (method.m_pair.m_slot) {
        PhraseFunction function;
        int virtualMask = 1;
        if ((method.m_pair.m_slot & virtualMask) != 0)
            function = *(PhraseFunction *)(*(const char **)((const char *)phrase + method.m_pair.m_delta) + method.m_pair.m_slot - 1);
        else
            function = method.m_call.m_function;
        function((CRussianPhrase *)((char *)phrase + method.m_pair.m_delta), text);
    } else {
        unknownManeuverPhrase(phrase, text);
    }
}

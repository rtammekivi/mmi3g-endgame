/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "navRussianPhrases.h"

extern const char s_noPhrase[] __asm__("d_09469134");

extern const char wstawitNawigazionnyjDiskNavcd[] __asm__("s_0946910c");
extern const char wblisi[] __asm__("s_094696cc");
extern const char wskoreWyesdNaKrugoWoeDwiShenie[] __asm__("s_0946a104");
extern const char proechatKrugoWogoDwiShenijaIiSatem[] __asm__("s_0946a2c0");
extern const char teperProechatKrugoWogoDwiShenijaIiSatem[] __asm__("s_0946a2fc");
extern const char wyesdNaKrugoWoeDwiShenie[] __asm__("s_0946a33c");
extern const char sesd[] __asm__("s_0946a474");
extern const char priWyesdeSesd[] __asm__("s_0946a47c");
extern const char wyesdeSesd[] __asm__("s_0946a494");
extern const char teperSesd[] __asm__("s_0946a4a8");
extern const char sesd2[] __asm__("s_0946a4b4");
extern const char sledowatPooParallelnojSoedinitelNojDoroGep[] __asm__("s_0946a4bc");
extern const char wskoreSledowat[] __asm__("s_0946a4f8");
extern const char sledowat[] __asm__("s_0946a510");
extern const char teperSledowat[] __asm__("s_0946a520");
extern const char sledowat2[] __asm__("s_0946a538");
extern const char poworot[] __asm__("s_0946a55c");
extern const char poworot2[] __asm__("s_0946a568");
extern const char priWyesdePoworot[] __asm__("s_0946a574");
extern const char priWyesdeEchatPrjamo[] __asm__("s_0946a58c");

void unknownRoadPhrase(CRussianPhrase *phrase, CRussianText *text) __asm__("FUN_082cf9b8");
void unknownManeuverPhrase(CRussianPhrase *phrase, CRussianText *text) __asm__("FUN_082d1410");
void initManeuverPhrase(CRussianPhrase *phrase, void *owner, int kind) __asm__("FUN_082d0444");
void destroyManeuverPhrase(CRussianPhrase *phrase) __asm__("FUN_082cf108");
void appendManeuverPhrase(CRussianPhrase *phrase, CRussianText *text) __asm__("FUN_082d1448");

void appendDiskPhrase(CRussianPhrase *phrase, CRussianText *text) __asm__("FUN_082cf14c");
void appendNearbyPhrase(CRussianPhrase *phrase, CRussianText *text) __asm__("FUN_082cf5c4");
void appendRoundaboutPhrase(CRussianPhrase *phrase, CRussianText *text) __asm__("FUN_082d0890");
void appendExitPhrase(CRussianPhrase *phrase, CRussianText *text) __asm__("FUN_082d0cc8");
void appendFollowPhrase(CRussianPhrase *phrase, CRussianText *text) __asm__("FUN_082d0d84");
void appendTurnPhrase(CRussianPhrase *phrase, CRussianText *text) __asm__("FUN_082d0eb4");
void appendExitTurnPhrase(CRussianPhrase *phrase, CRussianText *text) __asm__("FUN_082d0f1c");

void appendDiskPhrase(CRussianPhrase *phrase, CRussianText *text)
{
    switch (phrase->m_phrase) {
    case 69:
        putText(text, wstawitNawigazionnyjDiskNavcd);
        break;
    case 70: {
        CRussianPhrase maneuver;
        initManeuverPhrase(&maneuver, phrase->m_owner, 143);
        appendManeuverPhrase(&maneuver, text);
        destroyManeuverPhrase(&maneuver);
        break;
    }
    case 71:
        putText(text, s_noPhrase);
        break;
    default:
        unknownRoadPhrase(phrase, text);
    }
}

void appendNearbyPhrase(CRussianPhrase *phrase, CRussianText *text)
{
    switch (phrase->m_phrase) {
    case 15: {
        CRussianPhrase maneuver;
        initManeuverPhrase(&maneuver, phrase->m_owner, 95);
        appendManeuverPhrase(&maneuver, text);
        destroyManeuverPhrase(&maneuver);
        break;
    }
    case 16:
        putText(text, wblisi);
        break;
    case 20: {
        CRussianPhrase maneuver;
        initManeuverPhrase(&maneuver, phrase->m_owner, 94);
        appendManeuverPhrase(&maneuver, text);
        destroyManeuverPhrase(&maneuver);
        break;
    }
    case 17:
    case 18:
    case 19:
        putText(text, s_noPhrase);
        break;
    default:
        unknownRoadPhrase(phrase, text);
    }
}

void appendRoundaboutPhrase(CRussianPhrase *phrase, CRussianText *text)
{
    switch (phrase->m_phrase) {
    case 82:
        putText(text, wskoreWyesdNaKrugoWoeDwiShenie);
        break;
    case 83:
    case 84:
        putText(text, proechatKrugoWogoDwiShenijaIiSatem);
        break;
    case 85:
    case 86:
        putText(text, teperProechatKrugoWogoDwiShenijaIiSatem);
        break;
    case 87:
        putText(text, wyesdNaKrugoWoeDwiShenie);
        break;
    default:
        unknownManeuverPhrase(phrase, text);
    }
}

void appendExitPhrase(CRussianPhrase *phrase, CRussianText *text)
{
    switch (phrase->m_phrase) {
    case 31:
        putText(text, sesd);
        break;
    case 38:
        putText(text, priWyesdeSesd);
        break;
    case 33:
        putText(text, wyesdeSesd);
        break;
    case 34:
        putText(text, teperSesd);
        break;
    case 39:
        putText(text, priWyesdeSesd);
        break;
    case 35:
        putText(text, wyesdeSesd);
        break;
    case 36:
        putText(text, sesd2);
        break;
    case 37:
        putText(text, sledowatPooParallelnojSoedinitelNojDoroGep);
        break;
    default:
        unknownManeuverPhrase(phrase, text);
    }
}

void appendFollowPhrase(CRussianPhrase *phrase, CRussianText *text)
{
    switch (phrase->m_phrase) {
    case 23:
    case 24:
        putText(text, wskoreSledowat);
        break;
    case 25:
    case 26:
        putText(text, sledowat);
        break;
    case 27:
    case 28:
        putText(text, teperSledowat);
        break;
    case 29:
    case 30:
        putText(text, sledowat2);
        break;
    default:
        unknownManeuverPhrase(phrase, text);
    }
}

void appendTurnPhrase(CRussianPhrase *phrase, CRussianText *text)
{
    switch (phrase->m_phrase) {
    case 12:
        putText(text, poworot);
        break;
    case 13:
        putText(text, poworot2);
        break;
    case 14:
        putText(text, poworot);
        break;
    default:
        unknownManeuverPhrase(phrase, text);
    }
}

void appendExitTurnPhrase(CRussianPhrase *phrase, CRussianText *text)
{
    switch (phrase->m_phrase) {
    case 10:
        putText(text, priWyesdePoworot);
        break;
    case 11:
        putText(text, priWyesdeEchatPrjamo);
        break;
    default:
        unknownManeuverPhrase(phrase, text);
    }
}

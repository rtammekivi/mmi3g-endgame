/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
#include "navSpeechTokens.h"

struct SArticle
{
    unsigned int m_forms;
    const char *m_text;
};

extern const SArticle s_plainArticles[] __asm__("d_09475918");
extern const SArticle s_rightArticles[] __asm__("d_094758c0");
extern const SArticle s_leftArticles[] __asm__("d_094758e0");
extern const SArticle s_straightArticles[] __asm__("d_09475900");

extern const char al[] __asm__("s_09475454");
extern const char ar[] __asm__("s_09475458");
extern const char aa[] __asm__("s_0947545c");
extern const char inThe[] __asm__("s_09475460");
extern const char streetOn[] __asm__("s_09475468");
extern const char the[] __asm__("s_09475474");
extern const char select[] __asm__("s_09475478");
extern const char ther[] __asm__("s_09475480");
extern const char aThe[] __asm__("s_09475488");
extern const char half[] __asm__("s_09475490");
extern const char sharp[] __asm__("s_09475498");
extern const char middle[] __asm__("s_094754a0");
extern const char direct[] __asm__("s_094754a8");
extern const char noMatching[] __asm__("s_094754b0");
extern const char theHmsRlHandSDIllegal[] __asm__("s_094754bc");
extern const char theHmsRlHandIllegal[] __asm__("s_094754e0");

int appendBritishOrdinal(CSpeechText *text, int value, int isSplit) __asm__("FUN_082def98");

int appendBritishArticle(CSpeechText *text, const SSpeechParameters *parameters, int mode, int isPlain, int form) __asm__("FUN_082df18c");

int appendBritishArticle(CSpeechText *text, const SSpeechParameters *parameters, int mode, int isPlain, int form)
{
    int sharpness = ((!isPlain || mode == 2) != 0) ? 0 : turnSharpness(parameters);
    int side = 0;
    if (form)
        side = turnSide(parameters);
    const char *name;
    int value;
    switch (mode) {
    case 0:
        break;
    case 1:
        switch (sharpness) {
        case 0:
            if (side == 2)
                appendText(text, al);
            else if (side == 1)
                appendText(text, ar);
            else
                appendText(text, aa);
            break;
        case 4:
            appendText(text, inThe);
            appendBritishOrdinal(text, laneOf(parameters), 1);
            appendText(text, streetOn);
            goto article;
        case 1:
        case 2:
        case 3:
            appendText(text, the);
            break;
        default:
            name = select;
            value = sharpness;
            goto illegal;
        }
        break;
    case 2:
    article:
        if (side == 1)
            appendText(text, ther);
        else
            appendText(text, the);
        break;
    default:
        name = aThe;
        value = mode;
        goto illegal;
    }
    switch (sharpness) {
    case 0:
    case 4:
        break;
    case 1:
        appendText(text, half);
        break;
    case 2:
        appendText(text, sharp);
        break;
    case 3:
        appendText(text, middle);
        break;
    default:
        name = select;
        value = sharpness;
        goto illegal;
    }
    const SArticle *article;
    switch (side) {
    case 0:
        article = s_plainArticles;
        break;
    case 1:
        article = s_rightArticles;
        break;
    case 2:
        article = s_leftArticles;
        break;
    case 3:
        article = s_straightArticles;
        break;
    default:
        name = direct;
        value = side;
        goto illegal;
    }
    int bit = 1 << form;
    while (article->m_forms && article->m_text) {
        if (article->m_forms & bit)
            return appendText(text, article->m_text);
        article++;
    }
    do {
    } while (article->m_text);
    name = noMatching;
    value = form * 100 + side;
illegal:
    rgTrace(s_errorTrace, theHmsRlHandSDIllegal, name, value);
    speechError(2, theHmsRlHandIllegal);
    return 0;
}

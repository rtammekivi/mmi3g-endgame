/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
#include "navSpeechTokens.h"

struct SArticle
{
    unsigned int m_forms;
    const char *m_text;
};

extern const SArticle s_plainArticles[] __asm__("d_0946d854");
extern const SArticle s_rightArticles[] __asm__("d_0946d7fc");
extern const SArticle s_leftArticles[] __asm__("d_0946d81c");
extern const SArticle s_straightArticles[] __asm__("d_0946d83c");

extern const char al[] __asm__("s_0946d388");
extern const char ar[] __asm__("s_0946d38c");
extern const char aa[] __asm__("s_0946d390");
extern const char ontoThe[] __asm__("s_0946d394");
extern const char streetOn[] __asm__("s_0946d3a0");
extern const char the[] __asm__("s_0946d3ac");
extern const char select[] __asm__("s_0946d3b0");
extern const char ther[] __asm__("s_0946d3b8");
extern const char aThe[] __asm__("s_0946d3c0");
extern const char slight[] __asm__("s_0946d3c8");
extern const char sharp[] __asm__("s_0946d3d0");
extern const char direct[] __asm__("s_0946d3d8");
extern const char noMatching[] __asm__("s_0946d3e0");
extern const char theHmsRlHandSDIllegal[] __asm__("s_0946d3ec");
extern const char theHmsRlHandIllegal[] __asm__("s_0946d410");

int appendAmericanOrdinal(CSpeechText *text, int value, int isSplit) __asm__("FUN_082d5ec8");

int appendAmericanArticle(CSpeechText *text, const SSpeechParameters *parameters, int mode, int isPlain, int form) __asm__("FUN_082d60ec");

int appendAmericanArticle(CSpeechText *text, const SSpeechParameters *parameters, int mode, int isPlain, int form)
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
            appendText(text, ontoThe);
            appendAmericanOrdinal(text, laneOf(parameters), 0);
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
        appendText(text, slight);
        break;
    case 2:
        appendText(text, sharp);
        break;
    case 3:
        appendText(text, slight);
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

/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CFeatureNodeRefC1EP12CFeatureNode=0x08e5ac24 _ZN15CFeatureNodeRefD1Ev=0x08e5a73c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN16CFeatureIteratorC1EP8CFeature=0x08e5b420 _ZN16CFeatureIteratorD1Ev=0x08e6ee88 atexit=0x0804bfac __tcf_0=0x08e5b3e4 .text.FUN_08e5b3e4=0x08e5b3e4 _ZGVZN11CLinearizer8sentenceEvE11punctuation=0x09d113f4 _ZZN11CLinearizer8sentenceEvE11punctuation=0x09d11410 */
#include "CHBString.h"
#include "grammarFeatures.h"

extern const char linearizerFile[] __asm__("s_0986d598");
extern const char noText[] __asm__("s_0986d5a8");
extern const char blankText[] __asm__("s_0986d5ac");
extern const char punctuationText[] __asm__("s_0986d5b0");
extern const char fullStopText[] __asm__("s_0986d5b4");
extern CGrammarSymbol *const phraseFeature __asm__("d_09d115a4");
extern CGrammarSymbol *const wordFeature __asm__("d_09d1159c");

class CFeatureEntry {
public:
    int m_0[3];
    CGrammarSymbol *m_name;
};

class CFeatureEntryPosition {
public:
    CFeatureEntry *entry() const __asm__("FUN_08e70fec");

    int m_0;
    CFeature *m_feature;
    int m_8;
};

class CFeatureIterator {
public:
    CFeatureIterator(CFeature *feature);
    ~CFeatureIterator();
    int isAtEnd() const __asm__("FUN_08e5b20a");
    void next() __asm__("FUN_08e6f114");

    int m_0[7];
    CFeatureEntryPosition m_position;
};

class CFeatureList;
CFeatureList *featureList(CFeatureNode *node) __asm__("FUN_08e5b228");
CFeatureNode *wordNode(CFeatureNode *node) __asm__("FUN_08e5b2dc");
const CHBString *wordText(CFeatureNode *node) __asm__("FUN_08e740e8");
void startList(CFeatureListIterator *iterator, CFeatureList *list) __asm__("FUN_08e66630");

class CParseResult {
public:
    CFeature *root() __asm__("FUN_08e5db66");
};

CFeature *mainFeature(CFeature *root) __asm__("FUN_08e5b098");

int CFeatureListIterator::isAtEnd() const
{
    if (!m_list)
        hbAssertFailed(37, linearizerFile);
    int count = m_list->m_count;
    return m_index == count;
}

class CLinearizer {
public:
    CHBString sentence() __asm__("FUN_08e5b5c0");

private:
    void append(const CHBString *text) __asm__("FUN_08e5b300");
    void append(CFeature *feature) __asm__("FUN_08e5b460");

    CParseResult *m_result;
    CHBString m_text;
};

void CLinearizer::append(const CHBString *text)
{
    CHBString word(text ? *text : CHBString(noText));
    int isJoined = 0;
    int length = m_text.length();
    if (length > 0 && m_text.charAt(length - 1) == '+') {
        m_text.truncate(length - 1);
        isJoined = 1;
    }
    if (word.charAt(0) == '+')
        word = word.mid(word.length() - 1);
    else if (!isJoined) {
        if (length > 0)
            m_text.append(blankText);
    }
    m_text.append(word);
}

void CLinearizer::append(CFeature *feature)
{
    if (!feature)
        return;
    CFeature *phrase = feature->find(phraseFeature, 0);
    if (phrase) {
        CFeatureList *list = featureList(phrase->value().get());
        CFeatureListIterator words;
        startList(&words, list);
        while (!words.isAtEnd()) {
            append((CFeature *)words.current()->isComplex());
            words.next();
        }
    } else {
        CFeatureIterator features(feature);
        while (!features.isAtEnd() && features.m_position.entry()) {
            if (wordFeature == features.m_position.entry()->m_name) {
                CFeatureNode *word = wordNode(features.m_position.m_feature->value().get());
                append(wordText(word));
            } else
                append(features.m_position.m_feature);
            features.next();
        }
    }
}

CHBString CLinearizer::sentence()
{
    static CHBString punctuation(punctuationText);
    m_text = noText;
    CFeature *feature = mainFeature(m_result->root());
    if (!feature)
        hbAssertFailed(126, linearizerFile);
    append(feature);
    if (m_text.length() != 0) {
        CHBString last = m_text.mid(1);
        if (punctuation.find(last) == punctuation.end())
            m_text.append(fullStopText);
    }
    return m_text;
}

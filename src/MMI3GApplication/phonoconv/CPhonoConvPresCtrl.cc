/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN18CHBCharacterStringC1ERK12CHBCharacter=0x080784cc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringD2Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo traceCPhonoConvPresCtrlRequestKanjiToPinYin __asm__("d_09cffa0c");
extern const char s_09689cf0[];
extern const char s_096879a0[];
extern const char s_09689cf4[];
extern const char s_09689cfc[];
extern const char s_09689d40[];
extern const char s_09689d6c[];

extern const CHBString noText __asm__("d_09a6b4c0");
extern const char *const pinYinTable[] __asm__("d_09a3bb98");
extern "C" char *copyText(char *to, const char *from) __asm__("FUN_08048cd0");
extern "C" int textLength(const char *text) __asm__("FUN_0804cc08");
int characterAt(const CHBStringIterator &at) __asm__("FUN_080778b4");

struct CHBCharacter {
    CHBCharacter() : end(0) {}

    int code;
    int end;
};

class CHBCharacterString : public CHBString {
public:
    CHBCharacterString(const CHBCharacter &character);
};

class CPinYinConverter {
public:
    static CPinYinConverter *instance() __asm__("FUN_0889021c");
    void kanjiToPinYin(const CHBString &kanji, CHBString &withTones, CHBString &withoutTones, CHBString &initials)
        __asm__("FUN_08890248");
};

class CPhonoConvService {
public:
    virtual ~CPhonoConvService();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void responseKanjiToPinYin(const CHBString &kanji, const CHBString &withTones,
                                       const CHBString &withoutTones, const CHBString &initials);
};

class CPresCtrl {
public:
    virtual ~CPresCtrl();

private:
    int m_4[4];
};

class CPhonoConvPresCtrl : public CPresCtrl, public CPhonoConvService {
public:
    void requestKanjiToPinYin(const CHBString &kanji) __asm__("FUN_08890534");
};

void CPinYinConverter::kanjiToPinYin(const CHBString &kanji, CHBString &withTones, CHBString &withoutTones,
                                     CHBString &initials)
{
    withTones = noText;
    withoutTones = noText;
    initials = noText;
    char syllable[12];
    CHBCharacter character;
    int previous = 0;
    CHBStringIterator at;
    at = kanji.begin();
    while (at != kanji.end()) {
        character.code = characterAt(at);
        if (character.code == 0x3007) {
            if (previous == 2) {
                withTones += s_09689cf0;
                withoutTones += s_09689cf0;
                initials += s_09689cf0;
            }
            previous = 1;
            withTones += s_096879a0;
            withoutTones += s_09689cf4;
            initials += s_09689cfc;
        } else if ((unsigned)(character.code - 0x4e00) <= 0x51a5) {
            if (previous == 2) {
                withTones += s_09689cf0;
                withoutTones += s_09689cf0;
                initials += s_09689cf0;
            }
            previous = 1;
            const char *text = pinYinTable[character.code - 0x4e00];
            withTones += text;
            copyText(syllable, text);
            int length = textLength(syllable);
            if (length > 0)
                syllable[--length] = 0;
            withoutTones += syllable;
            syllable[1] = 0;
            initials += syllable;
        } else {
            if (previous == 1) {
                withTones += s_09689cf0;
                withoutTones += s_09689cf0;
                initials += s_09689cf0;
            }
            CHBCharacterString other(character);
            withTones += other;
            withoutTones += other;
            initials += other;
            previous = 2;
        }
        at++;
    }
}

void CPhonoConvPresCtrl::requestKanjiToPinYin(const CHBString &kanji)
{
    CHBTrace trace(&traceCPhonoConvPresCtrlRequestKanjiToPinYin);
    if (trace.isEnabled(64))
        trace.debug(s_09689d40, kanji.c_str());
    CHBString withTones;
    CHBString withoutTones;
    CHBString initials;
    CPinYinConverter::instance()->kanjiToPinYin(kanji, withTones, withoutTones, initials);
    if (trace.isEnabled(64))
        trace.debug(s_09689d6c, kanji.c_str(),
                    withTones.c_str(), withoutTones.c_str(), initials.c_str());
    responseKanjiToPinYin(kanji, withTones, withoutTones, initials);
}

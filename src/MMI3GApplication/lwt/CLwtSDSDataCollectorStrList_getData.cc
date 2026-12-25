/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: strstr=0x0804ae2c strncmp=0x0804b0cc strlen=0x0804cc08 _ZN14CISLitLocationC1Eit=0x08c9e3b0 _Ctype=0x09a610f0 */
#include "CLwtSDSDataCollectorStrList.h"
#include "lwtTracing.h"

extern "C" char *strstr(const char *text, const char *part);
extern "C" int strncmp(const char *a, const char *b, unsigned size);
extern "C" unsigned strlen(const char *text);
extern "C" const short *const _Ctype;

extern const char seekFailedText[] __asm__("s_09921d24");
extern const char cannotDecodeText[] __asm__("s_09921d80");
extern const char quotedFormat[] __asm__("s_09921dc4");
extern const char anyLanguageText[] __asm__("s_09921dcc");
extern const char languageFormat[] __asm__("s_09921dd0");
extern const char unsupportedText[] __asm__("s_09921dd8");
extern const char resultText[] __asm__("s_09921e28");

static inline int isSpace(char character) { return _Ctype[character] & 32; }

int CLwtSDSDataCollectorStrList::getData(int type, char *buffer, int size)
{
    enum { PrefixSize = 8, LanguageSeparator = -75, PhonemeFlags = 372 };
    int length = -1;
    if (m_iterator && m_item) {
        int isPositioned = 0;
        unsigned long long identifier = decodeIdentifier(m_item, UnusedBits);
        if (identifier) {
            CISLitLocation location(identifier >> 16, identifier);
            if (m_iterator->position(&location, 0, 0))
                isPositioned = 1;
            else
                lwtTrace(lwtTraceInfo, seekFailedText, m_item, location.getBlock(), location.getIndex());
        } else {
            lwtTrace(lwtTraceInfo, cannotDecodeText, m_item);
        }
        if (isPositioned) {
            if (buffer && m_iterator) {
                char text[BufferSize];
                switch (type) {
                case ColumnIdentifier:
                    length = copyLitText(buffer, m_item, size);
                    break;
                case ColumnText:
                    if (m_isLatin1) {
                        length = navPrint(buffer, size, quotedFormat, m_iterator->getDisplayText());
                        buffer[length] = 0;
                        if (convertToUtf8(buffer, size, text, sizeof(text)))
                            length = strlen(buffer);
                    } else {
                        length = navPrint(buffer, size, quotedFormat, m_iterator->getDisplayText());
                        buffer[length] = 0;
                    }
                    break;
                case ColumnPhoneme:
                    if (m_iterator->getRawText(sizeof(text), text)) {
                        char language[PrefixSize];
                        unsigned prefix = 0;
                        const char *from = text;
                        while (prefix < PrefixSize - 1 && *from && !isSpace(*from))
                            language[prefix++] = *from++;
                        language[prefix] = 0;
                        if (prefix > 1) {
                            char *to = text;
                            while (*from) {
                                *to++ = *from++;
                                if (from[-1] == LanguageSeparator)
                                    from += prefix;
                            }
                            *to = 0;
                        }
                        if (m_languageAmount == 0) {
                            if (prefix == 0 || !strstr(language, anyLanguageText))
                                language[0] = 0;
                        } else if (m_languageAmount > 1) {
                            for (unsigned i = 0; i < m_languageAmount; i++) {
                                if (!strncmp(language, m_languages[i], prefix)) {
                                    copyLitText(language, m_languages[i], sizeof(language));
                                    break;
                                }
                            }
                        } else {
                            copyLitText(language, m_languages[0], sizeof(language));
                        }
                        buffer[0] = '"';
                        length = 1;
                        if (language[0])
                            length += navPrint(buffer + 1, size - 1, languageFormat, language);
                        length += formatPhoneme(buffer + length, size - length, text, PhonemeFlags, 0);
                        buffer[length++] = '"';
                        buffer[length] = 0;
                    }
                    break;
                default:
                    length = 0;
                    lwtTrace(lwtTraceInfo, unsupportedText, type);
                    break;
                }
            }
        }
    }
    if (length)
        lwtTrace(lwtTraceInfo, resultText, m_item, type, buffer);
    return length;
}

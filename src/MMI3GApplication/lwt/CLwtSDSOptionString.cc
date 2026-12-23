/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN19CLwtSDSOptionStringC1EPKccci=0x08f204fc strncmp=0x0804b0cc strlen=0x0804cc08 */
#include "CLwtSDSOptionString.h"
#include "CISLitText.h"
#include "lwtTracing.h"

extern "C" int strncmp(const char *first, const char *second, unsigned size);
extern "C" unsigned strlen(const char *text);

extern const char optionNotAdded[] __asm__("s_09921980");
extern const char numberFormat[] __asm__("s_099219a8");

CLwtSDSOptionString::CLwtSDSOptionString(const char *text, char separator, char assignment, int isUnique)
{
    m_length = copyLitText(m_text, text, TextSize);
    if ((m_length < TextSize - 1) & (separator != Plain))
        m_text[m_length++] = separator;
    m_text[m_length] = 0;
    m_amount = 0;
    m_separator = assignment;
    m_assignment = separator;
    m_isUnique = isUnique;
}

CLwtSDSOptionString &CLwtSDSOptionString::append(const char *text)
{
    if (text) {
        if (m_length && m_isUnique) {
            const char *position = m_text;
            while (*position && *position != m_assignment)
                position++;
            do {
                position++;
                const char *option = position;
                while (*position != m_separator && *position)
                    position++;
                if (option != position && !strncmp(option, text, position - option))
                    return *this;
            } while (*position);
        }
        if (m_separator != Plain && m_length && m_text[m_length - 1] != m_assignment)
            m_text[m_length++] = m_separator;
        if (strlen(text) + m_length + 1 < TextSize) {
            m_length += copyLitText(m_text + m_length, text, TextSize - m_length);
            m_text[m_length] = 0;
            m_amount++;
        } else {
            lwtTrace(lwtTraceInfo, optionNotAdded, *text);
        }
    }
    return *this;
}

CLwtSDSOptionString &CLwtSDSOptionString::append(int number)
{
    char text[20];
    text[0] = 0;
    int length = navPrint(text, sizeof text, numberFormat, number);
    if (length <= 0)
        length = 0;
    text[length] = 0;
    return append(text);
}

/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memset=0x0804b7cc strchr=0x0804ce00 strlen=0x0804cc08 _ZN14CISLitLocationC1Ev=0x0822c3c6 */
#include "CISLitSearch.h"

extern "C" void *memset(void *target, int value, unsigned size);
extern "C" char *strchr(const char *text, int character);
extern "C" unsigned strlen(const char *text);
extern const short *_Ctype __asm__("d_09a610f0");

enum { CharacterDigit = 0x20 };

static inline int isDigit(char character) { return _Ctype[character] & CharacterDigit; }

static inline int isMissing(const void *data) { return data == 0; }

static inline int isFull(int amount, int maximum) { return amount >= maximum; }

static inline int isEqual(int first, int second) { return first == second; }

static inline int isLess(int first, int second) { return first < second; }

int CISLitSearch::getNumberCharacters(int hasSides, int maximum, short *characters)
{
    int isPossible[256];
    if (!characters)
        return 0;
    CISLitSearchEntry &entry = getCurrent();
    entry.m_text[m_position] = 0;
    const char *suffix = entry.m_text;
    int number = 0;
    while (isDigit(*suffix)) {
        number = number * 10 + *suffix - '0';
        suffix++;
    }
    memset(isPossible, 0, sizeof(isPossible));
    if (!strchr(entry.m_text, '.')) {
        for (CISLitDatabaseIterator *iterator = getFirstRange(&m_iterator); iterator; iterator = getNextRange(&m_iterator))
            iterator->collectCharacters(number, suffix, isPossible);
    }
    int amount = 0;
    if (isPossible[0]) {
        if (amount < maximum)
            characters[amount++] = 0;
    }
    int character;
    for (character = '0'; character <= '9'; character++) {
        if (isPossible[character]) {
            if (amount < maximum)
                characters[amount++] = character;
        }
    }
    for (character = 'A'; character <= 'Z'; character++) {
        if (isPossible[character]) {
            if (amount < maximum)
                characters[amount++] = character;
        }
    }
    if (hasSides && isStreetSearch()) {
        int index = m_buffer.findSide(entry.m_text, -1, 0);
        while (index < m_buffer.getAmount()) {
            CISLitLocation location;
            char name[120];
            if (m_buffer.getEntry(index, name, &location)) {
                if (m_position <= (int)strlen(name) && !compareLitText(entry.m_text, name, m_position)) {
                    character = (unsigned char)name[m_position];
                    if (amount < maximum && !isPossible[character]) {
                        characters[amount++] = character;
                        isPossible[character] = 1;
                    }
                }
            }
            int previous = index;
            index = m_buffer.findSide(entry.m_text, index, 0);
            if (index <= previous)
                break;
        }
    }
    return amount;
}

int CISLitSearch::getTextCharacters(short *characters, int maximum, int isComplete)
{
    if (isMissing(characters) | isFull(0, maximum))
        return 0;
    const CISLitSearchEntry &entry = getCurrent();
    int amount = 0;
    for (int i = m_textIndex; i < m_textIndex + m_lastIndex && i < m_indexBuffer.getSize() && amount < maximum; i++) {
        char data[152];
        short decoded[20];
        const char *text = m_indexBuffer.getText(i, sizeof(data), data);
        decoded[0] = 0;
        int length = 0;
        if (m_tree) {
            const unsigned char *rest = m_tree->match(entry.m_text, text, decoded, m_position);
            if (rest) {
                if (decoded[0])
                    length = 1;
                else
                    length = m_tree->decode(rest, 20, decoded, 1);
                if (length > 1) {
                    if (!isComplete)
                        length = 1;
                }
            }
        } else if (!compareLitText(entry.m_text, text, m_position)) {
            unsigned character = (unsigned char)text[m_position];
            decoded[0] = character;
            if (character > 127) {
                if (getTreeEncoding()) {
                    const unsigned char *position = (const unsigned char *)text + m_position;
                    decoded[0] = decodeUtf8(&position);
                }
            }
            length = 1;
        }
        for (int j = 0; isLess(j, length) & isLess(amount, maximum); j++) {
            int index = amount - j - 1;
            int first = index > 8 ? index - 8 : 0;
            while (index >= first && !isEqual((unsigned short)characters[index], (unsigned short)decoded[j]))
                index--;
            if (index < 0 || !isEqual((unsigned short)characters[index], (unsigned short)decoded[j]))
                characters[amount++] = decoded[j];
        }
    }
    return amount;
}

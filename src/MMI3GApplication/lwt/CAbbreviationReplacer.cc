/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: strlen=0x0804cc08 memcpy=0x08049910 */
extern "C" {
unsigned strlen(const char *text);
void *memcpy(void *target, const void *source, unsigned size);
}

class CAbbreviationEntry {
public:
    const char *getAbbreviation(unsigned index) const __asm__("FUN_09385740");
    int isPrefix() const __asm__("FUN_09386f08");
    int isPostfix() const __asm__("FUN_09386f18");
    int isStandalone() const __asm__("FUN_09386f28");
    unsigned getSize(unsigned index) const __asm__("FUN_0938578c");
    const char *getText(unsigned index) const __asm__("FUN_093857ae");
};

class CAbbreviationReplacer {
public:
    int shorten(const char *text, char *target, unsigned targetSize, unsigned index, unsigned start, unsigned end,
                const CAbbreviationEntry *entry) const __asm__("FUN_09386f38");
    int expand(const char *text, char *target, unsigned targetSize, unsigned index, unsigned start, unsigned end,
               const CAbbreviationEntry *entry) const __asm__("FUN_093870a4");
};

int CAbbreviationReplacer::shorten(const char *text, char *target, unsigned targetSize, unsigned index, unsigned start,
                                   unsigned end, const CAbbreviationEntry *entry) const
{
    int isReplaced = 0;
    int isUsable = text && target;
    if (isUsable) {
        const char *word = entry->getAbbreviation(index);
        unsigned length = strlen(text);
        isReplaced = 1;
        if (entry->isPrefix()) {
            if (start != 0)
                isReplaced = 0;
        }
        if (entry->isPostfix()) {
            if (end < length)
                isReplaced = 0;
        }
        if (entry->isStandalone()) {
            if (start != 0) {
                char c = text[start - 1];
                if (c != ' ')
                    if (c != '\t')
                        isReplaced = 0;
            }
            if (end != length) {
                char c = text[end];
                if (c != ' ')
                    if (c != '\t')
                        isReplaced = 0;
            }
        }
        if (isReplaced) {
            if (word) {
                isReplaced = 0;
                if (text[end] == '.')
                    end++;
                unsigned wordLength = entry->getSize(index);
                if (word[wordLength - 1] == '.')
                    wordLength--;
                unsigned newLength = length - (end - start) + wordLength;
                if (newLength < targetSize) {
                    memcpy(target, text, start);
                    char *out = target + start;
                    memcpy(out, word, wordLength);
                    out += wordLength;
                    const char *rest = text + end;
                    memcpy(out, rest, strlen(rest));
                    target[newLength] = 0;
                    isReplaced = 1;
                }
                return isReplaced;
            }
        }
        isReplaced = 0;
    }
    return isReplaced;
}

int CAbbreviationReplacer::expand(const char *text, char *target, unsigned targetSize, unsigned index, unsigned start,
                                  unsigned end, const CAbbreviationEntry *entry) const
{
    int isReplaced = 0;
    int isUsable = text && target;
    if (isUsable) {
        unsigned length = strlen(text);
        unsigned pos = 0;
        isReplaced = 1;
        entry->getText(index);
        if (entry->isPrefix()) {
            if (start != 0)
                isReplaced = 0;
        }
        if (entry->isPostfix()) {
            if (end < length)
                isReplaced = 0;
        }
        if (entry->isStandalone()) {
            if (start != 0) {
                char c = text[start - 1];
                if (c != ' ')
                    if (c != '\t')
                        isReplaced = 0;
            }
            if (end != length) {
                char c = text[end];
                if (c != ' ')
                    if (c != '\t')
                        isReplaced = 0;
            }
        }
        while (entry->getSize(pos) >= end - start)
            pos++;
        pos += index;
        const char *word = entry->getText(pos);
        if (isReplaced) {
            if (word) {
                isReplaced = 0;
                unsigned wordLength = entry->getSize(pos);
                unsigned newLength = length - (end - start) + wordLength;
                if (newLength < targetSize) {
                    memcpy(target, text, start);
                    char *out = target + start;
                    memcpy(out, word, wordLength);
                    out += wordLength;
                    const char *rest = text + end;
                    memcpy(out, rest, strlen(rest));
                    target[newLength] = 0;
                    isReplaced = 1;
                }
                return isReplaced;
            }
        }
        isReplaced = 0;
    }
    return isReplaced;
}

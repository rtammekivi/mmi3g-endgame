/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin-strlen */
/* asmtree-syms: memset=0x0804b7cc strlen=0x0804cc08 strncpy=0x0804b1ac memcpy=0x08049910 */

void *memset(void *target, int value, unsigned size);
unsigned strlen(const char *text);
void *memcpy(void *target, const void *source, unsigned size);
char *strncpy(char *target, const char *source, unsigned size);

struct CAbbreviationEntry;

int getRule(const struct CAbbreviationEntry *entry, const char *text) __asm__("FUN_09385760");
int replaceWord(const struct CAbbreviationEntry *entry, const char *text, char *target, int size, unsigned index, int start, int end) __asm__("FUN_093858a0");

enum { TextAmount = 8, TextSize = 128 };

struct SAbbreviationWord {
    const char *m_text;
    unsigned char m_lastCharacter;
    int m_lastIndex;
    int m_next;
    int m_previous;
    struct CAbbreviationEntry *m_entry;
};

struct CInputExpander {
    int m_0;
    struct SAbbreviationWord *m_words;
    int m_wordAmount;
    char m_texts[TextAmount][TextSize];
    unsigned m_textAmount;
    int m_1040;
};

struct SWordCandidate {
    int m_word;
    int m_start;
    int m_length;
};

struct SWordMatch {
    int m_word;
    int m_start;
    int m_end;
    int m_12[3];
};

unsigned expandWords(struct CInputExpander *expander, const char *text) __asm__("FUN_093851a0");

unsigned expandWords(struct CInputExpander *expander, const char *text)
{
    enum { CandidateAmount = 30, MatchAmount = 10 };

    struct SWordCandidate candidates[CandidateAmount];
    struct SWordMatch matches[MatchAmount];
    int i;
    int length;
    int candidateAmount = 0;
    int matchAmount = 0;
    if (!expander->m_words)
        return 0;
    for (i = 0; i < expander->m_wordAmount; i++) {
        if (!expander->m_words[i].m_text)
            return 0;
    }
    if (!text || (length = strlen(text)) >= TextSize)
        return 0;
    for (i = 0; i < CandidateAmount; i++)
        candidates[i].m_word = -1;
    memset(matches, 0, sizeof(matches));
    int index = 0;
    unsigned char current = *expander->m_words[0].m_text;
    for (i = 0; i <= length; i++) {
        unsigned char character = text[i];
        if (character >= *expander->m_words[0].m_text && character <= (unsigned char)*expander->m_words[expander->m_wordAmount - 1].m_text) {
            while (current < character && index < expander->m_wordAmount - 1) {
                index += expander->m_words[index].m_next;
                current = *expander->m_words[index].m_text;
            }
            while (current > character && index > 0) {
                index -= expander->m_words[index].m_previous;
                index -= expander->m_words[index].m_previous - 1;
                current = *expander->m_words[index].m_text;
            }
        }
        if (character == current) {
            for (int word = index; candidateAmount < CandidateAmount && word < expander->m_wordAmount && *expander->m_words[word].m_text == current; word++) {
                int last = expander->m_words[word].m_lastIndex + i;
                if (last < length && text[last] == expander->m_words[word].m_lastCharacter) {
                    candidates[candidateAmount].m_word = word;
                    candidates[candidateAmount].m_start = i;
                    candidates[candidateAmount].m_length = 0;
                    candidateAmount++;
                }
            }
        }
        for (int j = 0; j < candidateAmount; j++) {
            unsigned char next = expander->m_words[candidates[j].m_word].m_text[candidates[j].m_length];
            if (next && next == character) {
                candidates[j].m_length++;
            } else {
                if (!next) {
                    struct CAbbreviationEntry *entry = expander->m_words[candidates[j].m_word].m_entry;
                    for (int k = 0; k < matchAmount; k++) {
                        if (matchAmount > 0 && expander->m_words[matches[k].m_word].m_entry == entry && matches[k].m_start == candidates[j].m_start) {
                            memcpy(&matches[k], &matches[matchAmount], sizeof(struct SWordMatch));
                            matchAmount--;
                        }
                    }
                    if (matchAmount < MatchAmount) {
                        matches[matchAmount].m_word = candidates[j].m_word;
                        matches[matchAmount].m_start = candidates[j].m_start;
                        matches[matchAmount].m_end = matches[matchAmount].m_start + candidates[j].m_length;
                        matchAmount++;
                    }
                }
                candidates[j].m_word = candidates[candidateAmount - 1].m_word;
                candidates[j].m_start = candidates[candidateAmount - 1].m_start;
                candidates[j].m_length = candidates[candidateAmount - 1].m_length;
                candidateAmount--;
                j--;
            }
        }
    }
    strncpy(expander->m_texts[0], text, TextSize);
    expander->m_textAmount = 1;
    for (i = 0; i < matchAmount; i++) {
        const struct SAbbreviationWord *word = &expander->m_words[matches[i].m_word];
        if (getRule(word->m_entry, word->m_text)) {
            for (unsigned replacement = 0; expander->m_textAmount < TextAmount && replaceWord(word->m_entry, text, expander->m_texts[expander->m_textAmount], TextSize, replacement, matches[i].m_start, matches[i].m_end); replacement++)
                expander->m_textAmount++;
        }
    }
    return expander->m_textAmount;
}

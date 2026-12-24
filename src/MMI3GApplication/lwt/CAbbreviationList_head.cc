/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: strcmp=0x0804bcd4 sscanf=0x0804b4d8 */
struct FILE;

extern "C" {
int strcmp(const char *left, const char *right);
int sscanf(const char *text, const char *format, ...);
}

extern const char g_numberFormat[] __asm__("d_09a1c9c8");
extern const char g_optionVector[] __asm__("s_09a1c9cc");
extern const char g_defaultText[] __asm__("s_09a1c9d4");
extern const char g_prefix[] __asm__("s_09a1c9e0");
extern const char g_postfix[] __asm__("s_09a1c9e8");
extern const char g_standalone[] __asm__("s_09a1c9f0");
extern const char g_column[] __asm__("s_09a1c9fc");
extern const char g_scope[] __asm__("s_09a1ca04");
extern const char g_options[] __asm__("s_09a1ca0c");
extern const char g_abbreviations[] __asm__("s_09a1ca14");

static inline int isBlank(int character)
{
    return character == ' ' || character == '\t';
}

static inline int isBefore(int character, int end)
{
    return character && character != end;
}

class CAbbreviationList {
public:
    int readHead(FILE *file) __asm__("FUN_09384d68");
    const char *readOptions(const char *text, unsigned *values) __asm__("FUN_09384674");

private:
    enum { LineSize = 1024, WordSize = 128, ColumnAmount = 3, VectorAmount = 4 };

    enum { UnknownColumn, ScopeColumn, OptionColumn, TextColumn };

    enum { UnknownVector = -1, DefaultVector, PrefixVector, PostfixVector, StandaloneVector };

    int readDirective(FILE *file, char *text, int size) __asm__("FUN_09384cb0");
    const char *copyWord(const char *text, char *word, int size) __asm__("FUN_09384598");

    int m_0[70];
    unsigned m_columnAmount;
    int m_columns[ColumnAmount];
    unsigned m_vectorAmount;
    int m_vectors[VectorAmount];
    unsigned m_defaults[VectorAmount];
};

const char *CAbbreviationList::readOptions(const char *text, unsigned *values)
{
    const char *result = text;
    int isUsable = text && values;
    if (isUsable) {
        if (*text == '(') {
            const char *position = text + 1;
            unsigned i = 0;
            for (; isBefore(*position, ')') && i < m_vectorAmount; i++) {
                if (m_vectors[i] != UnknownVector)
                    sscanf(position, g_numberFormat, &values[m_vectors[i]]);
                while (isBefore(*position, ',') && *position != ')')
                    position++;
                if (*position == ',')
                    position++;
            }
            while (isBefore(*position, ';'))
                position++;
            if (*position == ';') {
                position++;
                while (isBlank(*position))
                    position++;
                result = position;
            }
        }
    }
    return result;
}

int CAbbreviationList::readHead(FILE *file)
{
    char line[LineSize];
    char word[WordSize];
    m_columnAmount = 0;
    m_vectorAmount = 0;
    while (readDirective(file, line, LineSize)) {
        word[0] = 0;
        const char *text = copyWord(line, word, WordSize);
        if (text && word[0]) {
            if (strcmp(word, g_optionVector) == 0) {
                text = copyWord(text, word, WordSize);
                if (text && word[0]) {
                    unsigned index = m_vectorAmount;
                    m_vectors[index] = UnknownVector;
                    if (strcmp(word, g_defaultText) == 0)
                        m_vectors[index] = DefaultVector;
                    else if (strcmp(word, g_prefix) == 0)
                        m_vectors[index] = PrefixVector;
                    else if (strcmp(word, g_postfix) == 0)
                        m_vectors[index] = PostfixVector;
                    else if (strcmp(word, g_standalone) == 0)
                        m_vectors[index] = StandaloneVector;
                    if (m_vectors[index] != UnknownVector) {
                        text = copyWord(text, word, WordSize);
                        sscanf(word, g_numberFormat, &m_defaults[index]);
                    }
                    m_vectorAmount++;
                }
            } else if (strcmp(word, g_column) == 0) {
                text = copyWord(text, word, WordSize);
                if ((text && word[0] && m_columnAmount == 0) || m_columns[m_columnAmount - 1] != TextColumn) {
                    if (strcmp(word, g_scope) == 0)
                        m_columns[m_columnAmount] = ScopeColumn;
                    else if (strcmp(word, g_options) == 0)
                        m_columns[m_columnAmount] = OptionColumn;
                    else if (strcmp(word, g_abbreviations) == 0)
                        m_columns[m_columnAmount] = TextColumn;
                    else
                        m_columns[m_columnAmount] = UnknownColumn;
                    m_columnAmount++;
                }
            }
        }
        do {
            text = copyWord(text, word, WordSize);
        } while (text);
    }
    return 1;
}

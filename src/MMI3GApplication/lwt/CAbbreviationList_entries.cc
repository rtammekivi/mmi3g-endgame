/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
struct FILE;

static inline int isBlank(int character)
{
    return character == ' ' || character == '\t';
}

static inline int isBefore(int character, int end)
{
    return character && character != end;
}

class CWordMap {
private:
    int m_0;
};

class CAbbreviationEntry {
public:
    void setMap(const CWordMap *map) __asm__("FUN_093840d4");
    void setPrefix(int isPrefix) __asm__("FUN_093840f6");
    void setPostfix(int isPostfix) __asm__("FUN_09384106");
    void setStandalone(int isStandalone) __asm__("FUN_09384116");
    void addText(const char *text) __asm__("FUN_093856ac");
    void addRule(const char *text, int value) __asm__("FUN_093856f4");
    const char *getText(unsigned index) const __asm__("FUN_093857ae");
    void removeText(unsigned index) __asm__("FUN_09385854");

private:
    int m_0[23];
};

class CAbbreviationList {
public:
    unsigned readEntries(FILE *file, CAbbreviationEntry *entries, unsigned amount) const __asm__("FUN_093849f0");

private:
    enum { LineSize = 1024, ColumnAmount = 3, OptionAmount = 9, WordAmount = 768 };

    enum { UnknownColumn, ScopeColumn, OptionColumn, TextColumn };

    enum { DefaultVector, PrefixVector, PostfixVector, StandaloneVector, VectorAmount };

    enum { Expanding, Abbreviating };

    int readLine(FILE *file, char *text, int size) const __asm__("FUN_09384928");
    void setDefaults(int *values) const __asm__("FUN_09384618");
    const char *readOptions(const char *text, int *values) const __asm__("FUN_09384674");
    const char *readText(const char *text, char **target, int *size) const __asm__("FUN_09384794");

    int m_0[65];
    int m_direction;
    int m_264[2];
    char *m_text;
    int m_size;
    unsigned m_columnAmount;
    int m_columns[ColumnAmount];
    int m_options[OptionAmount];
    int m_words[WordAmount];
    int m_wordAmount;
    CAbbreviationEntry m_entries[64];
    int m_index[64];
    CWordMap m_abbreviations;
    CWordMap m_expansions;
};

const char *CAbbreviationList::readText(const char *text, char **target, int *size) const
{
    const char *result;
    int isUsable = text && target;
    if (isUsable) {
        char *out = *target;
        if (*text == '"') {
            result = text + 1;
            for (; *size && *result && *result != '"' && *result != '\n'; (*size)--)
                *out++ = *result++;
            if (*result == '"') {
                result++;
                if (*result)
                    result++;
                while (isBlank(*result))
                    result++;
            }
            *out = 0;
            if (*size)
                *target = out + 1;
        } else {
            result = 0;
        }
    } else {
        result = 0;
    }
    return result;
}

unsigned CAbbreviationList::readEntries(FILE *file, CAbbreviationEntry *entries, unsigned amount) const
{
    char line[LineSize];
    int values[VectorAmount];
    unsigned count = 0;
    if (entries) {
        char *buffer = m_text;
        int size = m_size;
        while (count < amount && readLine(file, line, LineSize)) {
            const char *position = line;
            setDefaults(values);
            for (unsigned i = 0; i < m_columnAmount; i++) {
                int column = m_columns[i];
                if (column == ScopeColumn) {
                    while (isBefore(*position, ';'))
                        position++;
                    int step;
                    if (*position)
                        step = 1;
                    else
                        step = 0;
                    position += step;
                    while (*position && isBlank(*position))
                        position++;
                } else if (column == OptionColumn) {
                    position = readOptions(position, values);
                    entries[count].setPrefix(values[PrefixVector] != 0);
                    entries[count].setPostfix(values[PostfixVector] != 0);
                    entries[count].setStandalone(values[StandaloneVector] != 0);
                } else if (column == TextColumn) {
                    int index = 0;
                    const char *text = buffer;
                    if (m_direction == Expanding)
                        entries[count].setMap(&m_expansions);
                    else if (m_direction == Abbreviating)
                        entries[count].setMap(&m_abbreviations);
                    while (size && (position = readText(position, &buffer, &size))) {
                        switch (m_direction) {
                        case Expanding:
                            if (index == values[DefaultVector]) {
                                entries[count].addText(text);
                                entries[count].addRule(text, 0);
                            } else {
                                entries[count].addRule(text, 1);
                            }
                            break;
                        case Abbreviating:
                            entries[count].addText(text);
                            entries[count].addRule(text, 1);
                            break;
                        }
                        index++;
                        text = buffer;
                    }
                    if (m_direction == Abbreviating) {
                        entries[count].getText(0);
                        entries[count].removeText(0);
                    }
                }
            }
            count++;
        }
    }
    return count;
}

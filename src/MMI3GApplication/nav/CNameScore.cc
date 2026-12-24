/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: strlen=0x0804cc08 strncmp=0x0804b0cc */

extern "C" {
unsigned strlen(const char *text);
int strncmp(const char *left, const char *right, unsigned size);
}

struct SNameText {
    enum { TextSize = 224 };

    int m_name;
    int m_4[10];
    char m_text[TextSize];
};

int readWayNames(int way, int kind, int size, short *count, int *names, int *kinds) __asm__("FUN_08274558");
int readFullName(int name, char *text) __asm__("FUN_08279de8");

static inline int isBefore(int character, int end)
{
    return character && character != end;
}

struct SWantedName {
    const char *m_text;
    int m_length;
};

class CNameScore {
public:
    int getScore(int way, int isFirst) __asm__("FUN_0938b5c4");

private:
    enum { NameAmount = 32, NameKind = 3 };

    enum { Unknown = -1, Same = 0, SameStart = 200, SimilarStart = 250, SamePart = 300 };

    SWantedName m_first;
    int m_isShort;
    int m_isPartial;
    int m_16[27];
    int m_124;
    int m_name;
    int m_132[2];
    SWantedName m_second;
};

int CNameScore::getScore(int way, int isFirst)
{
    SNameText name;
    short count;
    int names[NameAmount];
    int kinds[NameAmount];
    int score = Unknown;
    const char *text = isFirst ? m_first.m_text : m_second.m_text;
    int length = isFirst ? m_first.m_length : m_second.m_length;
    const char *other = isFirst ? m_second.m_text : m_first.m_text;
    int otherLength = isFirst ? m_second.m_length : m_first.m_length;
    if (readWayNames(way, NameKind, NameAmount, &count, names, kinds))
        count = 0;
    for (short i = 0; (i < count) & (score == Unknown); i++) {
        name.m_name = names[i];
        if (readFullName(name.m_name, name.m_text) == 0) {
            int size = strlen(name.m_text);
            if (size == length && strncmp(name.m_text, text, length) == 0) {
                score = Same;
            } else if (strncmp(name.m_text, other, otherLength) != 0) {
                int wanted = 0;
                int found = 0;
                while (wanted < length && text[wanted] != ',')
                    wanted++;
                while (isBefore(name.m_text[found], ','))
                    found++;
                int isWholeName = wanted == length && found < size;
                if (isWholeName) {
                    if (strncmp(name.m_text, text, found) == 0) {
                        score = SameStart;
                        continue;
                    }
                } else {
                    int isWholeText = wanted < length && found == size;
                    if (isWholeText) {
                        if (strncmp(name.m_text, text, wanted) == 0) {
                            score = SameStart;
                            continue;
                        }
                    } else {
                        if (strncmp(name.m_text, text, wanted) == 0) {
                            score = SimilarStart;
                            continue;
                        }
                    }
                }
                if (score == Unknown && (m_isShort || m_isPartial) && strncmp(name.m_text, text, length) == 0)
                    score = SamePart;
            }
        }
    }
    if (score != Unknown) {
        if (isFirst)
            m_name = name.m_name;
    }
    return score;
}

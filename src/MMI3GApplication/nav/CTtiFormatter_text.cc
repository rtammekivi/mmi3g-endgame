/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer */
/* asmtree-syms: memcpy=0x08049910 strcpy=0x08048cd0 strlen=0x0804cc08 sprintf=0x0804bf58 _ZN12CTtiNameListC1Ev=0x0828a71c _ZN12CTtiNameListD1Ev=0x0828a020 */
#pragma interface

inline void *operator new(unsigned, void *place) { return place; }

extern "C" void *memcpy(void *to, const void *from, unsigned size);
extern "C" char *strcpy(char *to, const char *from);
extern "C" unsigned strlen(const char *text);
extern "C" int sprintf(char *text, const char *format, ...);

void rgTrace(void *ctx, const char *format, ...) __asm__("FUN_08e832b0");
extern char tmcTrace[] __asm__("d_09cb7b44");
extern const char sDefaultVariant[2] __asm__("s_0945baed");
extern const char sPhonemes[] __asm__("s_0945baf0");
extern const char sText[] __asm__("s_0945baf8");
extern const char sVariant[] __asm__("s_0945bb00");
extern const char sTextId[] __asm__("s_0945bb0c");
extern const char sEastward[] __asm__("s_0945bb18");
extern const char sNorthward[] __asm__("s_0945bb1c");
extern const char sWestward[] __asm__("s_0945bb20");
extern const char sSouthward[] __asm__("s_0945bb24");
extern const char sName[] __asm__("s_0945bb28");
extern const char sIntersection[] __asm__("s_0945bb38");

enum { TTI_WAY_NAME = 1, TTI_VARIANT = 0x3004, TTI_INTERSECTION = 0x3002, TTI_TEXT = 0x3000, TTI_PHONEMES = 0x3001 };

class CTtiItemList {
public:
    int append(int kind, const char *text) __asm__("FUN_08e9e688");
    int append(int kind) __asm__("FUN_08e9e750");
};

class CTtiForm {
public:
    int read(const void *query) __asm__("FUN_0828af0c");

private:
    int m_0[14];
};

class CTtiText {
public:
    void clear() __asm__("FUN_0828a580");
    CTtiText &assign(const char *text) __asm__("FUN_0828a630");
    int isEqual(const char *text) const __asm__("FUN_0828a788");

    char m_text[224];
};

struct STtiAnswer {
    int m_name;
    int m_4;
    int m_otherName;
    int m_12;
    int m_areaName;
    int m_20[7];
};

struct SWayName {
    int isNumbered() const { return m_isNumbered; }

    int m_kind;
    unsigned m_4 : 16;
    unsigned m_direction : 3;
    unsigned m_isNumbered : 1;
    unsigned m_20 : 4;
    char m_text[224];
    char m_231;
    int m_id;
    int m_236[2];
};

struct SNameLanguages {
    int m_0[2];
};

class CTtiNameList {
public:
    CTtiNameList();
    ~CTtiNameList();
    void add(const int *name) __asm__("FUN_0828a06c");
    unsigned count() const __asm__("FUN_0828a090");
    int at(unsigned index) const __asm__("FUN_0828a0a0");

private:
    int m_0[5];
};

int querySegment(int id, int direction, STtiAnswer *answer) __asm__("FUN_0829bd80");
int readWayNames(int id, SWayName *names, SWayName *otherNames) __asm__("FUN_08edce28");
void appendText(char *to, const char *from, int size) __asm__("FUN_08edb6e4");
int wayMessage(int kind) __asm__("FUN_08289bb8");
int currentLanguage() __asm__("FUN_08edb268");
void selectLanguages(SNameLanguages *languages, int count, int language) __asm__("FUN_08edcf18");
int formatWayName(const SNameLanguages *languages, char *text, int size, int id, int separator, int selection,
                  STtiAnswer *answer) __asm__("FUN_08edd728");
int isNameId(int id) __asm__("FUN_08282790");
int readWayKind(int name, int *kind) __asm__("FUN_0829b9fc");
int areaMessage(int kind) __asm__("FUN_08289c84");
int readName(int id, CTtiText *text) __asm__("FUN_0829b950");

class CTtiFormatter {
public:
    int appendText(int textId, int kind, CTtiItemList *items) __asm__("FUN_0828a7b4");
    int readVariant(int textId, char *variant) __asm__("FUN_08289db8");
    int appendName(const char *name, const SWayName *way, CTtiItemList *items) __asm__("FUN_0828a114");
    int isIntersection(int textId) __asm__("FUN_0828a0c0");

private:
    char m_name[44];
    unsigned m_options;
    CTtiText m_text;
    CTtiForm m_form;
};

int CTtiFormatter::appendText(int textId, int kind, CTtiItemList *items)
{
    char name[12];
    char variant[2];
    STtiAnswer answer;
    int words[5];
    SWayName names[2];
    CTtiText text;
    char fullName[256];
    int message;
    int i;

    memcpy(variant, sDefaultVariant, sizeof(variant));
    if (kind == TTI_PHONEMES) {
        sprintf(name, sPhonemes, m_name);
        if (textId && !querySegment(textId, 0, &answer))
            m_form.read(&answer.m_12);
    } else if (kind == TTI_TEXT) {
        sprintf(name, sText, m_name);
        readVariant(textId, variant);
        rgTrace(tmcTrace, sVariant, name, variant);
    }
    rgTrace(tmcTrace, sTextId, name, textId);
    int count;
    count = 0;
    int isAppended[2] = { 0, 0 };
    SNameLanguages languages;
    int wayKind;
    int nameCount;
    unsigned index;
    int entry;
    nameCount = readWayNames(textId, names, names + 1);
    for (i = 0; i < nameCount; i++) {
        isAppended[i] = 0;
        if (names[i].isNumbered()) {
            strcpy(text.m_text, names[i].m_text);
            switch (names[i].m_direction) {
            case 1:
                ::appendText(text.m_text, sEastward, 223);
                break;
            case 2:
                ::appendText(text.m_text, sNorthward, 223);
                break;
            case 3:
                ::appendText(text.m_text, sWestward, 223);
                break;
            case 4:
                ::appendText(text.m_text, sSouthward, 223);
                break;
            }
            items->append(TTI_WAY_NAME, text.m_text);
            message = wayMessage(names[i].m_kind);
            items->append(message);
            rgTrace(tmcTrace, sName, name, message, text.m_text);
            count += appendName(name, &names[i], items);
            if (kind == TTI_TEXT && !m_text.m_text[0])
                m_text.assign(text.m_text);
            if (strlen(variant))
                items->append(TTI_VARIANT, variant);
            items->append(kind);
            isAppended[i] = 1;
        }
    }
    selectLanguages(&languages, 3, currentLanguage());
    if (!formatWayName(&languages, fullName, sizeof(fullName), textId, 0, 0, &answer)) {
        CTtiNameList *list = new (words) CTtiNameList;
        if (isNameId(answer.m_areaName))
            list->add(&answer.m_areaName);
        if (isNameId(answer.m_name))
            list->add(&answer.m_name);
        if (isNameId(answer.m_otherName))
            list->add(&answer.m_otherName);
        for (index = 0; index < list->count(); index++) {
            entry = list->at(index);
            int isFound = 0;
            for (int i = 0; i < nameCount; i++) {
                if (isAppended[i] == 1) {
                    if (entry == names[i].m_id) {
                        isFound = 1;
                    } else {
                        text.clear();
                        if (readName(entry, &text) && text.isEqual(names[i].m_text)) {
                            isFound = 1;
                            break;
                        }
                    }
                }
            }
            if (!isFound) {
                message = 0x200a;
                items->append(TTI_WAY_NAME, fullName);
                if (isNameId(answer.m_name) && !readWayKind(answer.m_name, &wayKind))
                    message = areaMessage(wayKind);
                items->append(message);
                rgTrace(tmcTrace, sName, name, message, fullName);
                if (kind == TTI_TEXT && !m_text.m_text[0])
                    m_text.assign(fullName);
                if (isIntersection(textId)) {
                    items->append(TTI_INTERSECTION);
                    rgTrace(tmcTrace, sIntersection, name);
                }
                if (strlen(variant))
                    items->append(TTI_VARIANT, variant);
                items->append(kind);
                count++;
            }
        }
        list->~CTtiNameList();
    }
    return count;
}

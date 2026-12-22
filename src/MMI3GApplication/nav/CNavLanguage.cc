/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: strcmp=0x0804bcd4 strcpy=0x08048cd0 memset=0x0804b7cc _Znwj=0x0807e738 */
extern "C" int strcmp(const char *left, const char *right);
extern "C" char *strcpy(char *to, const char *from);
extern "C" void *memset(void *to, int value, unsigned int size);
void *operator new(unsigned int size);

class CNavLanguage {
public:
    virtual ~CNavLanguage();
};

struct SRussianLanguage {
    const void *m_methods;
    void *m_streets;
    void *m_numbers;
    void *m_phrases;
    void *m_units;
    char m_kind[4];
    char m_name[4];
    char m_text[4];
    char m_20[146];
    char m_b2[4];
    char m_b6[508];
    char m_2b2[4];
    char m_2b6[146];
    char m_348[4];
    char m_34c[508];
};

struct SLanguageName {
    char m_name[4];
    char m_text[4];
};


extern const int s_languageMethods[] __asm__("d_0947bbe8");
extern const int s_russianMethods[] __asm__("d_09468998");

extern const char rus[] __asm__("s_094689a0");
extern const char russisch[] __asm__("s_094689a4");
extern const char emptyText[] __asm__("s_0947bc40");

void setText(char *to, const char *text) __asm__("FUN_082cdcbc");
void initKind(void *self, int kind, short variant) __asm__("FUN_082ee832");
void clearText(char *text) __asm__("FUN_082cd780");
void clearShortText(char *text) __asm__("FUN_082ccd64");
void initStreets(void *self, int kind) __asm__("FUN_082ccc38");
void initNumbers(void *self) __asm__("FUN_082cfac8");
void initPhrases(void *self, int kind, int variant) __asm__("FUN_082d0444");
void initUnits(void *self, int kind, int variant) __asm__("FUN_082cf128");
const char *languageName(CNavLanguage *language) __asm__("FUN_082cc8c0");

void initRussian(SRussianLanguage *self, const char *name, const char *text, int kind, short variant) __asm__("FUN_082cc960");
void selectLanguage(CNavLanguage **self, const char *name) __asm__("FUN_082cca08");
void initLanguageName(SLanguageName *self, const char *name, const char *text) __asm__("FUN_082eea10");
void initLanguage(SRussianLanguage *const self, const char *name, const char *text, int kind, short variant) __asm__("FUN_082eea6c");

void initRussian(SRussianLanguage *self, const char *name, const char *text, int kind, short variant)
{
    initLanguage(self, name, text, kind, variant);
    self->m_methods = s_russianMethods;
    void *streets = operator new(692);
    if (streets)
        initStreets(streets, kind);
    self->m_streets = streets;
    void *numbers = operator new(36);
    if (numbers)
        initNumbers(numbers);
    self->m_numbers = numbers;
    void *phrases = operator new(12);
    if (phrases)
        initPhrases(phrases, kind, 0);
    self->m_phrases = phrases;
    void *units = operator new(12);
    if (units)
        initUnits(units, kind, 0);
    self->m_units = units;
}

void selectLanguage(CNavLanguage **self, const char *name)
{
    if (name) {
        int isNew = 1;
        if (*self) {
            if (strcmp(languageName(*self), name) == 0)
                isNew = 0;
            else {
                delete *self;
                *self = 0;
            }
        }
        if (strcmp(name, rus) == 0 && isNew) {
            void *language = operator new(1352);
            if (language)
                initRussian((SRussianLanguage *)language, name, russisch, 3, 0);
            *self = (CNavLanguage *)language;
        }
    }
}

void initLanguageName(SLanguageName *self, const char *name, const char *text)
{
    memset(self->m_name, 0, 4);
    setText(self->m_text, text);
    if (name)
        strcpy(self->m_name, name);
    else
        strcpy(self->m_name, emptyText);
}

void initLanguage(SRussianLanguage *const self, const char *name, const char *text, int kind, short variant)
{
    self->m_methods = s_languageMethods;
    self->m_streets = 0;
    self->m_numbers = 0;
    self->m_phrases = 0;
    self->m_units = 0;
    initKind(self->m_kind, kind, variant);
    initLanguageName((SLanguageName *)self->m_name, name, text);
    clearText(self->m_b2);
    clearShortText(self->m_2b2);
    clearText(self->m_348);
}

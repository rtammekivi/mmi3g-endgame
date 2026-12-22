#ifndef NAVRUSSIANSPEECH_H
#define NAVRUSSIANSPEECH_H

struct CRussianText {
    char m_text[150];

    int isEmpty() const { return m_text[0] == 0; }
};

struct CRussianSentence {
    char m_text[512];
};

enum ERussianNumberPart {
    RUSSIAN_ONES = 1,
    RUSSIAN_TENS = 2,
    RUSSIAN_HUNDREDS = 4
};

struct CRussianNumber {
    const void *m_methods;
    short m_hundreds;
    short m_tens;
    short m_ones;
    int m_isLast;
    int m_gender;
    unsigned char m_parts;
    int m_isOutOfRange;
    short m_isFeminine;
    int m_isGenitive;
};

struct SRussianDistance {
    int m_isValid;
    int m_value;
    int m_unit;
};

struct SRussianTime {
    int m_isValid;
    int m_format;
    unsigned char m_minute;
    unsigned char m_hour;
};

struct SRussianStreet {
    int m_isValid;
    int m_roadClass;
    int m_kind;
    CRussianText m_name;
    unsigned short m_number;
    CRussianText m_before;
    CRussianText m_after;
    int m_isUnnumbered;
};

struct SSpeechRequest {
    int m_destination;
    int m_roadClass;
    unsigned short m_number;
    unsigned char m_kind : 3;
    char m_name[229];
    char m_hasNumber;
    signed char m_beforeLength;
    char m_f2[3];
    signed char m_afterStart;
    char m_f6[2];
    int m_direction;
    int m_curve;
    short m_curveNumber;
    short m_exitNumber;
    int m_104;
    int m_distanceUnit;
    int m_distance;
    int m_110;
    const char *m_text;
    int m_118[3];
    int m_timeFormat;
    const char *m_time;
    int m_12c[3];
    short m_138;
};

struct CRussianSpeech {
    int m_isFinal;
    unsigned char m_token;
    unsigned int m_usedParts;
    int m_10;
    CRussianText m_text;
    SRussianDistance m_distance;
    SRussianTime m_time;
    int m_direction;
    short m_exitNumber;
    int m_destination;
    SRussianStreet m_street;
    short m_2a4;
    int m_curve;
    short m_curveNumber;
    int m_voice;

    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void appendDistance(void *text, CRussianNumber *number);
    virtual void unitText(CRussianNumber *number, CRussianText *text);
    virtual void hourText(CRussianNumber *number, CRussianText *text);
    virtual void minuteText(CRussianNumber *number, CRussianText *text);
    virtual void appendTime(CRussianText *text, CRussianText *hour, CRussianText *hourUnit, CRussianText *minute, CRussianText *minuteUnit);
    virtual void appendArrival(CRussianText *text, CRussianNumber *hour, CRussianNumber *minute);
    virtual void appendExit(CRussianText *text, CRussianNumber *number);
    virtual void prepareStreet();
    virtual void appendStreet(CRussianText *text, CRussianNumber *number);
};

extern "C" char *strcpy(char *to, const char *from);
extern "C" void *memset(void *to, int value, unsigned int size);

const char *textOf(const void *text) __asm__("FUN_082ccc94");
char *bufferOf(void *text) __asm__("FUN_082ccca4");
void initText(CRussianText *text) __asm__("FUN_082ccd64");
void initTextWith(CRussianText *text, const char *words) __asm__("FUN_082cdcbc");
int putText(CRussianText *text, const char *words) __asm__("FUN_082cd150");
int assignText(CRussianText *text, const char *words) __asm__("FUN_082ccd78");
int copyText(char *text, const CRussianText *source) __asm__("FUN_082cdc18");
int formatText(char *buffer, const char *format, ...) __asm__("FUN_08e85900");
void initNumber(CRussianNumber *number, int isFinal, int value, int gender) __asm__("FUN_082cfa98");
void destroyNumber(CRussianNumber *number) __asm__("FUN_082ccc18");
void setNumber(CRussianNumber *number, int value) __asm__("FUN_082d0274");
void numberText(CRussianNumber *number, CRussianText *text) __asm__("FUN_082d0370");
void unknownToken(CRussianSpeech *speech, CRussianText *text) __asm__("FUN_082ce200");
unsigned int textLength(const char *text) __asm__("FUN_0804cc08");
void assertFailed(int level, const char *file, int line) __asm__("FUN_08e8ba78");

extern const char s_noText[] __asm__("d_09468c70");
extern const char s_emptyText[] __asm__("d_09469028");

#endif

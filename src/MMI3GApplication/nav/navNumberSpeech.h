#ifndef NAVNUMBERSPEECH_H
#define NAVNUMBERSPEECH_H

typedef struct CSpeechText {
    void *m_buffer;
    short m_isFinal;
    short m_isNumberJoined;
} CSpeechText;

enum ENumberForm {
    NUMBER_CARDINAL,
    NUMBER_ORDINAL,
    NUMBER_SPELLED
};

inline bool hasForm(unsigned int forms, int form)
{
    return (forms >> form) & 1;
}

int appendText(CSpeechText *text, const char *words) __asm__("FUN_082ac340");
int appendDigits(CSpeechText *text, short value, const char *const *digits, const char *const *finalDigits) __asm__("FUN_082ac384");
void speechRangeError(CSpeechText *text, const char *language, const char *function, int value) __asm__("FUN_082aca90");

#endif

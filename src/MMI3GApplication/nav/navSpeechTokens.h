#ifndef NAVSPEECHTOKENS_H
#define NAVSPEECHTOKENS_H

#include "navNumberSpeech.h"

typedef struct SSpeechRoad {
    int m_class;
    unsigned int m_flags;
} SSpeechRoad;

typedef struct SSpeechDirection {
    int m_0;
    int m_4;
    signed char m_angle;
    char m_isMirrored;
    char m_a[10];
    const char *m_text;
} SSpeechDirection;

typedef struct SSpeechParameters {
    char m_0[252];
    SSpeechDirection m_direction;
    char m_114[28];
    unsigned short m_usedPhrases;
} SSpeechParameters;

inline int hasPhrase(unsigned int phrases, int phrase)
{
    return (phrases >> phrase) & 1;
}

extern int s_errorTrace[] __asm__("d_09cb7b54");

void rgTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");
void speechError(int level, const char *text) __asm__("FUN_082aba08");
int hasSpeechError() __asm__("FUN_082aba40");
int roadNumber(const SSpeechRoad *road) __asm__("FUN_082abfd0");
const SSpeechRoad *roadOf(const SSpeechParameters *parameters) __asm__("FUN_082ac480");
int appendRoadSuffix(CSpeechText *text, const char *suffix) __asm__("FUN_082ac4a8");
const char *roadPrefixOf(const SSpeechRoad *road) __asm__("FUN_082abf08");
int appendRoadPrefix(CSpeechText *text, const SSpeechParameters *parameters, const char *separator) __asm__("FUN_082ac504");
void readTime(CSpeechText *text, const SSpeechParameters *parameters, short *hour, short *minute, short *second) __asm__("FUN_082ac614");
unsigned int targetKindOf(const SSpeechParameters *parameters) __asm__("FUN_082ac758");
const char *roadSuffixOf(const SSpeechRoad *road, int kind) __asm__("FUN_082ac808");
int turnSide(const SSpeechParameters *parameters) __asm__("FUN_082ac8d4");
unsigned int turnSharpness(const SSpeechParameters *parameters) __asm__("FUN_082ac8f8");
int laneOf(const SSpeechParameters *parameters) __asm__("FUN_082ac91c");
int countOf(const SSpeechParameters *parameters) __asm__("FUN_082ac940");
int unitOf(const SSpeechParameters *parameters) __asm__("FUN_082ac964");
int isWholeDistance(const SSpeechParameters *parameters) __asm__("FUN_082ac988");
unsigned int distanceOf(const SSpeechParameters *parameters) __asm__("FUN_082ac9c0");
unsigned int phrasesOf(const SSpeechParameters *parameters) __asm__("FUN_082ac9e4");
void unknownRoad() __asm__("FUN_082aca2c");
void unknownValue(CSpeechText *text, const char *language, const char *token, int value) __asm__("FUN_082aca48");
int isExpressway(int roadClass) __asm__("FUN_08edbf54");
int isFederalRoad(int roadClass) __asm__("FUN_08edbf6c");
int isNationalRoad(int roadClass) __asm__("FUN_08edbfb4");
int isInternationalRoad(int roadClass) __asm__("FUN_08edbfcc");
int isMotorway(int roadClass) __asm__("FUN_08edbfe4");
int isInterstate(int roadClass) __asm__("FUN_08edbf9c");
int isHighway(int roadClass) __asm__("FUN_08edbf84");

#endif

#ifndef MMIMOSTTRIP_H
#define MMIMOSTTRIP_H

#include "mmiMostJob.h"

typedef struct SMostTripText {
    short m_kind;
    short m_type;
    char m_4[8];
    char m_text[32];
    int m_value;
} SMostTripText;

typedef struct SMostNewTrip {
    int m_0;
    char m_options[692];
    SMostTripText m_text;
    char m_744[16];
    int m_kind;
    int m_source;
    const char *m_name;
    STmcPosition m_position;
    int m_hasPosition;
    STmcPosition m_firstCorner;
    STmcPosition m_secondCorner;
    int m_segment;
    int m_error;
    int m_target;
    int m_via;
    int m_selection;
    char m_832[140];
} SMostNewTrip;

typedef struct SMostChunks {
    short m_amount;
    unsigned short m_chunks[19];
} SMostChunks;

typedef struct SMostDetailPage SMostDetailPage;

enum { OFF_MAP = -2, AREA_AMOUNT = 16, ANY_NAME = 0x3ffff };

extern const char s_file[] __asm__("s_09a23288");
extern const char s_line[] __asm__("s_09a23338");
extern const char s_offMap[] __asm__("s_09a233a4");
extern const char s_initNames[] __asm__("s_09a233ac");
extern const char s_noTarget[] __asm__("s_09a233b8");
extern const SMostDetailPage detailPage __asm__("s_09a239f4");

SMostNewTrip *getEventData(void *data, int size) __asm__("FUN_0938cdb0");
int showDetail(SMostOwner *owner, const SMostDetailPage *page) __asm__("FUN_0938d238");
int openShortNames(void *list, const unsigned short *names, int count) __asm__("FUN_08f480b0");
void getDestination(STmcPosition *position, int *id, short *chunk, SMostChunks *chunks, int *time) __asm__("FUN_08ebcd60");
int xacNameId(unsigned kind, int area, int number) __asm__("FUN_082828dc");
void mostClearDestination(SMostDestination *destination) __asm__("FUN_08ef2aa0");
int mostAddEntry(SMostDestination *destination, const char *text, int value, int kind) __asm__("FUN_08ef2e78");
int mostSetPosition(SMostDestination *destination, const STmcPosition *position, const STmcPosition *first,
    const STmcPosition *second) __asm__("FUN_08ef2e94");
int mostAddSegment(SMostOwner *owner, SMostEvent *event) __asm__("FUN_0939e750");

#endif

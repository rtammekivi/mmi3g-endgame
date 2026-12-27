#ifndef MMIMOSTORDER_H
#define MMIMOSTORDER_H

#include "mmiMost.h"

typedef struct SMostText {
    unsigned short m_size;
    unsigned short m_previous;
    char m_4;
    unsigned char m_flags;
    short m_kind;
    int m_value;
    char m_text[128];
} SMostText;

typedef struct SMostTextList {
    int m_amount;
    int m_flags;
    char m_data[896];
} SMostTextList;

typedef int (*FMostNextText)(SMostText *text, void *iterator, int step);

typedef struct SMostTextIterator {
    char m_prefix[128];
    int m_length;
    SMostText m_texts[2];
    int m_context;
    int m_state;
    int m_current;
    int m_size;
    FMostNextText m_next;
} SMostTextIterator;

typedef struct SMostState {
    int m_state;
    int m_value;
} SMostState;

typedef struct SMostLanguageId {
    int m_high;
    int m_low;
    int m_country;
} SMostLanguageId;

typedef struct SMostOrder {
    int m_id;
    int m_type;
    union {
        SMostState m_state;
        SMostTextList m_texts;
        int m_values[8];
        struct {
            SMostLanguageId m_language;
            int m_languageResult;
            char m_languageName[4];
        };
        struct {
            int m_speaker;
            int m_speakerResult;
        };
        char m_data[1240];
        struct {
            char m_1232[1232];
            int m_tracking;
        };
        struct {
            int m_unused;
            SMostLocation m_location;
        };
        struct {
            SMostLocation m_goal;
            int m_goalId;
        };
    };
} SMostOrder;

typedef struct SMostVersion {
    int m_type;
    char m_major[16];
    char m_full[16];
    int m_flags;
} SMostVersion;

typedef struct SMostVersions {
    char m_disc[128];
    char m_updateDisc[128];
    SMostVersion m_map;
    SMostVersion m_navigation;
    SMostVersion m_unit;
    SMostVersion m_modem;
    SMostVersion m_update;
    char m_456[116];
    int m_572;
    int m_isUpdate;
} SMostVersions;

typedef struct SMostContext {
    int m_0;
    char m_4[2984];
    char m_2988[3906];
    short m_streetAmount;
    char m_6896[48];
    int m_searchState;
    int m_6948;
    SMostDestination m_destination;
    SMostLocation m_location;
    int m_9272;
    int m_9276;
    STmcPosition m_startPosition;
    int m_startSegment;
    int m_isTracked;
    char m_9300[16];
    short m_stationAmount;
    short m_stations[18];
    short m_9354;
    short m_9356;
    int m_9360;
    int m_9364;
    int m_state;
    int m_nextState;
    int m_nextValue;
    int m_9380;
    int m_diskState;
    int m_diskValue;
    SMostVersions m_versions;
    SMostVersion m_oldNavigation;
    SMostVersion m_oldMap;
    SMostVersion m_oldUpdate;
    SMostVersion m_oldUpdateMap;
    void *m_updates;
    void *m_results;
    void *m_requests;
    SMostOrder *m_order;
    char m_10148[1620];
} SMostContext;

typedef struct SMostPage {
    const char *m_name;
    char m_4[5032];
} SMostPage;

typedef struct SMostOwner {
    int m_0[2];
    SMostPage m_pages[5];
    short m_25188;
    short m_page;
    char m_25192[1172];
    SMostContext *m_context;
} SMostOwner;

int openPage(SMostOwner *owner, short page, const char *name) __asm__("FUN_0938df84");

void mostClearText(SMostText *text) __asm__("FUN_08ef518c");
void mostCopyText(SMostText *text, const SMostText *source, int size) __asm__("FUN_08ef51dc");
int mostInitIterator(SMostTextIterator *iterator, FMostNextText next, int context, const char *prefix, FMostNextText step)
    __asm__("FUN_08ef5260");
int mostFindText(char *data, int size, int amount, const char *name, int (*read)(const char *data, SMostText *text))
    __asm__("FUN_08ef56b8");
int mostFillTexts(SMostTextList *list, char *data, int size, int amount, int first, int maximum, int direction,
    int (*read)(const char *data, SMostText *text)) __asm__("FUN_08ef577c");
int mostClearTexts(SMostTextList *list) __asm__("FUN_08ef59a0");
SMostText *mostAddText(SMostTextList *list, const char *name, int kind, int value, SMostText *previous) __asm__("FUN_08ef59d8");
SMostText *mostAddPosition(SMostTextList *list, const STmcPosition *position, SMostText *previous) __asm__("FUN_08ef5ad4");

int mostSendResult(SMostOwner *owner) __asm__("FUN_08ef5bf4");
void mostCancelResult(void) __asm__("FUN_08ef5c90");
SMostOrder *mostOpenResult(SMostOwner *owner) __asm__("FUN_08ef5ca8");
int mostSendRequest(SMostOwner *owner, SMostOrder *request) __asm__("FUN_08ef5e74");
void mostCancelRequest(void) __asm__("FUN_08ef5ee8");
SMostOrder *mostOpenRequest(SMostOwner *owner) __asm__("FUN_08ef5f00");
void mostSetState(SMostOwner *owner, int id, int state, int value) __asm__("FUN_08ef6008");

int mostCheckAnswer(SMostOwner *owner, SMostEvent *event) __asm__("FUN_08ef1e40");

#endif

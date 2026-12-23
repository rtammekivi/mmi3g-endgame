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

typedef struct SMostOrder {
    int m_id;
    int m_type;
    union {
        SMostState m_state;
        SMostTextList m_texts;
        int m_values[4];
        char m_data[1240];
        struct {
            int m_unused;
            SMostLocation m_location;
        };
    };
} SMostOrder;

typedef struct SMostContext {
    int m_0;
    char m_4[2984];
    char m_2988[3964];
    SMostDestination m_destination;
    SMostLocation m_location;
    char m_9272[96];
    int m_state;
    int m_nextState;
    int m_nextValue;
    int m_9380;
    int m_diskState;
    int m_diskValue;
    char m_9392[296];
    char m_9688[40];
    char m_9728[404];
    int m_10132;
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

void mostClearText(SMostText *text) __asm__("FUN_08ef518c");
void mostCopyText(SMostText *text, const SMostText *source, int size) __asm__("FUN_08ef51dc");
int mostInitIterator(SMostTextIterator *iterator, FMostNextText next, int context, const char *prefix, FMostNextText step)
    __asm__("FUN_08ef5260");
int mostFindText(char *data, int size, int amount, const char *name, int (*read)(const char *data, SMostText *text))
    __asm__("FUN_08ef56b8");
int mostFillTexts(SMostTextList *list, char *data, int size, int amount, int first, int maximum, int direction,
    int (*read)(const char *data, SMostText *text)) __asm__("FUN_08ef577c");
void mostClearTexts(SMostTextList *list) __asm__("FUN_08ef59a0");
SMostText *mostAddText(SMostTextList *list, const char *name, int kind, int value, SMostText *previous) __asm__("FUN_08ef59d8");
SMostText *mostAddPosition(SMostTextList *list, const STmcPosition *position, SMostText *previous) __asm__("FUN_08ef5ad4");

int mostSendResult(SMostOwner *owner) __asm__("FUN_08ef5bf4");
void mostCancelResult(void) __asm__("FUN_08ef5c90");
SMostOrder *mostOpenResult(SMostOwner *owner) __asm__("FUN_08ef5ca8");
int mostSendRequest(SMostOwner *owner, SMostOrder *request) __asm__("FUN_08ef5e74");
void mostCancelRequest(void) __asm__("FUN_08ef5ee8");
SMostOrder *mostOpenRequest(SMostOwner *owner) __asm__("FUN_08ef5f00");
void mostSetState(SMostOwner *owner, int id, int state, int value) __asm__("FUN_08ef6008");

#endif

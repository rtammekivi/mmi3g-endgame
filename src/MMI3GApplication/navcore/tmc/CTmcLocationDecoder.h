#ifndef CTMCLOCATIONDECODER_H
#define CTMCLOCATIONDECODER_H

#include "tmcMostDecoder.h"

struct TmcLocationJob : TmcJob {
    int m_remaining;
    int m_messageId;
    int m_reserved;
    int m_index;
    int m_part;
    char m_text[256];
};

struct TmcAffectedLocation {
    short m_location;
    short m_flags;
};

struct TmcAffectedLocations {
    int m_messageId;
    int m_reserved;
    int m_count;
    TmcAffectedLocation m_entries[32];
};

struct TmcAffectedLocationsJob : TmcJob {
    TmcAffectedLocations m_affected;
    int m_data[34];
};

class CTmcLocationDecoder {
public:
    CTmcLocationDecoder();
    virtual int visitText(const char *text, void *request);
    const char *copyText(char *text, unsigned size, const char *source) __asm__("FUN_0825dd7c");
    int sendLocation(TmcLocationJob *job, int *remaining, int *count, const char *text, int part) __asm__("FUN_0825ddb0");
    bool getLocation(const TmcMessage *message, int type, int request, long messageId) __asm__("FUN_0825deb0");
    bool getPosition(const TmcMessage *message, int type, int request, int messageId) __asm__("FUN_0825dfc8");
    int addAffectedLocation(TmcAffectedLocations *affected, int location, unsigned flags) __asm__("FUN_0825e288");
    bool getAffectedLocations(const TmcMessage *message, int type, int request, long messageId) __asm__("FUN_0825e360");

private:
    TmcJobQueue *m_queue;
};

#endif

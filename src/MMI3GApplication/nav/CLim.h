#ifndef CLIM_H
#define CLIM_H

extern "C" {
#include "navDataQueue.h"
}

struct SLimTrace {
    int m_0[4];
};

struct SLaneConfig {
    int m_0[6];
    int m_blockSize;
};

struct SLimResult {
    unsigned m_number;
    int m_type;
    char m_8[1240];
};

struct SLimRequest {
    unsigned m_number;
    int m_type;
    char m_8[1608];
};

struct SLimMostRequest {
    unsigned m_number;
    int m_type;
    char m_8[1288];
};

struct SLwtRequest {
    SNavDataQueue *m_queue;
    int m_4;
    unsigned short m_job;
};

struct SLwtMessage {
    int m_size;
    unsigned short m_job;
    unsigned short m_type;
};

struct SLwtStatus {
    int m_kind;
    union {
        int m_data;
        short m_job;
    };
    int m_isReady;
    int m_version;
    char m_isSlow;

    unsigned short getJob() const { return m_job; }
};

class CLimJobId {
public:
    unsigned getNumber() const __asm__("FUN_08efa0a6");
    int getType() const __asm__("FUN_08efa0b6");

private:
    unsigned m_number;
    int m_type;
};

struct SLimLwtRequest {
    SNavDataQueue *m_queue;
    int m_4;
    unsigned short m_job;
    short m_type;
    int m_kind;
};

struct SLimError {
    unsigned m_number;
    int m_state;
    int m_result;
    int m_type;
    char m_text[256];
};

inline void setError(SLimError *error, unsigned number, int type)
{
    error->m_number = number;
    error->m_state = -1;
    error->m_result = -1;
    error->m_type = type;
}

struct SLimJob {
    int m_0[2];
    CLimJobId m_id;
    char m_16[3760];
    SLimLwtRequest *m_request;
    int m_3780;
    int m_requestSize;
    int m_messageSize;
    SLwtMessage *m_message;
};

class CLimJobTable {
public:
    CLimJobTable();
    SLimJob *find(unsigned short job) __asm__("FUN_08f05114");

private:
    char m_jobs[30412];
};

class CRequestItem;

class CLimIterator {
public:
    ~CLimIterator();
    CRequestItem *operator*() const __asm__("FUN_08211ab4");
    CLimIterator &operator++() __asm__("FUN_0820ed24");
    int operator!=(const CLimIterator &other) const __asm__("FUN_08211210");
    CLimIterator &operator=(const CLimIterator &other) __asm__("FUN_08efd278");

private:
    int m_0[2];
};

class CLimTracer;

class CLimItems {
public:
    CRequestItem *getItem(int index) const __asm__("FUN_08211a7c");

private:
    int m_0;
};

class CLimList {
public:
    CLimList();
    CLimList &operator=(const CLimList &other) __asm__("FUN_08ea14b8");
    int read(const char *data, int size) __asm__("FUN_08ea13f4");
    CLimIterator begin() const __asm__("FUN_0821119c");
    CLimIterator end() const __asm__("FUN_082111c4");
    int getCount() const __asm__("FUN_08206160");
    void trace(CLimTracer &tracer) const __asm__("FUN_08ea0c24");
    CRequestItem *getItem(int index) const { return m_items.getItem(index); }

private:
    int m_0;
    CLimItems m_items;
    int m_8[517];
};

class CGtmText {
public:
    CGtmText();
    const char *getText() const __asm__("FUN_08e9d294");

private:
    int m_0[66];
};

struct SLimEntry {
    char m_text[128];
    int m_kind;
    int m_value;
};

class CLimFilter {
public:
    CLimFilter();
    CLimFilter &operator=(const CLimFilter &other) __asm__("FUN_08efd1e8");
    int getState() const __asm__("FUN_08efa0e6");
    int hasName() const __asm__("FUN_08efdbc4");
    void reset() __asm__("FUN_08efd1c0");
    int has(int kind) const __asm__("FUN_08efd294");
    int hasEmpty(int kind) const __asm__("FUN_08efd314");
    int readListId(const char *text, int separator) const __asm__("FUN_08efcfa0");
    int isListId(const char *text, int id) const __asm__("FUN_08efd3dc");
    int getPosition(int *x, int *y, int kind, int isAnyAllowed) const __asm__("FUN_08efd4a8");
    void rewind() __asm__("FUN_08efd5a4");
    int findText(const char *name, int size, CGtmText *text) const __asm__("FUN_08efd5fc");
    int findNumber(const char *name, int *number) const __asm__("FUN_08efd6f8");
    int hasListId(int id) const __asm__("FUN_08efd97c");
    int isCategory(int kind) const __asm__("FUN_08efd39c");
    int hasCategory() const __asm__("FUN_08efdac0");
    void updateState() __asm__("FUN_08efdc0c");
    void setList(const int *list, unsigned number, int type) __asm__("FUN_08efdd08");
    void setEntries(const SLimEntry *entries, unsigned number, int type) __asm__("FUN_08efddb4");
    int getText(int kind, char *text, int size) const __asm__("FUN_08efdf04");
    int next(int *kind, char *text, int size) __asm__("FUN_08efe050");
    int getLastKind() const __asm__("FUN_08efe1bc");

private:
    unsigned m_number;
    int m_type;
    SLimEntry m_entries[8];
    unsigned short m_amount;
    unsigned short m_current;
    CLimList m_list;
    CLimIterator m_iterator;
    int m_state;
    int m_isStart;
    int m_isForward;
    int m_isSorted;
    int m_isList;
};

class CLwtSender {
public:
    CLwtSender(unsigned short size);
    void connect(SNavDataQueue *reader, SNavDataQueue *results, SNavDataQueue *writer, SNavDataQueue *status)
        __asm__("FUN_08efc780");
    void setVersion(int version) __asm__("FUN_08efc798");

private:
    SNavDataQueue *m_reader;
    SNavDataQueue *m_results;
    SNavDataQueue *m_writer;
    SNavDataQueue *m_status;
    int m_timeout;
    int m_isPassive;
    int m_version;
    int m_smallSize;
    int m_largeSize;
};

struct SLimSearch {
    int m_x;
    int m_y;
    int m_8;
    int m_kind;
    int m_16;
    short m_20;
    char m_names[3][120];
    int m_384[4];
    char m_text[2][256];
    int m_isNear;
    char m_916[2][120];
    int m_1156[2];
    int m_first;
    int m_last;
    int m_area;
    int m_1176[1017];
    int m_5244;
    int m_isExact;
    int m_5252[3];
};

struct SLimPoiRequest {
    SNavDataQueue *m_queue;
    int m_4;
    unsigned short m_job;
    short m_type;
    int m_12;
    int m_kind;
    int m_20[7];
    int m_flags;
    int m_52[478];
    int m_area;
};

class CLimPoiSearcher {
public:
    SLimPoiRequest *createNear(const SLimSearch *search) __asm__("FUN_08efc7dc");
    SLimPoiRequest *create(const SLimSearch *search) __asm__("FUN_08efc994");
    int send(int size) __asm__("FUN_08efcbe8");
    int getPoiDetails(const SLimSearch *search) __asm__("FUN_08efcc04");
    int startPoiGeoIndexSearch(const SLimSearch *search) __asm__("FUN_08efccb4");
    int startSearch(const SLimSearch *search) __asm__("FUN_08efcd3c");
    int startGetTypeList(const SLimSearch *search) __asm__("FUN_08efcdcc");
    int startPhoneSearch(const SLimSearch *search) __asm__("FUN_08efce44");

private:
    SNavDataQueue *m_writer;
    int m_4[6];
    int m_size;
    int m_nearSize;
};

class CLimDescriptions {
public:
    CLimDescriptions();
    ~CLimDescriptions();
    void set(const void *data) __asm__("FUN_0938c1d8");
    const char *next() __asm__("FUN_0938c200");
    const char *nextEntry() __asm__("FUN_0938c22e");
    void init(char *data, int size) __asm__("FUN_0938c02e");
    char *reserve(unsigned short *space) __asm__("FUN_0938c114");
    int commit(unsigned short length, int kind, int value) __asm__("FUN_0938c154");
    int getAmount() const __asm__("FUN_08efe2bc");

private:
    int m_0[6];
};

class CLimFunction {
public:
    CLimFunction(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);
    virtual ~CLimFunction();
    virtual int run(SLimMostRequest *request, CLimFilter *filter);
    virtual int handle3();
    virtual int handleMessage(SLimJob *job);
    virtual void cancel(unsigned number);
    virtual int handle6();
    virtual int handle7();
    virtual int handle8();
    virtual int handle9();
    virtual int accepts(const CLimFilter *filter);
    virtual int convert(SLimMostRequest *most, SLimResult *result);

    SLimError *reserveResult(int size) __asm__("FUN_08f04f4c");
    void commitResult(int size) __asm__("FUN_08f04f6c");
    int sendRequest(SLimJob *job) __asm__("FUN_08f04120");

protected:
    SNavDataQueue *m_writer;
    SNavDataQueue *m_results;
    int m_12;
    int m_16;
    CLimPoiSearcher *m_searcher;
    int m_24;
    int m_size;
};

class CLim {
public:
    CLim();
    CLimFunction *getFunction(unsigned type) __asm__("FUN_08efa214");
    int getSize(const SLimResult *result) __asm__("FUN_08efa2fc");
    int handleResult(SLimResult *result) __asm__("FUN_08efa310");
    int handleLwtMessage() __asm__("FUN_08efa3a0");
    void cancelJob(SLwtStatus *status) __asm__("FUN_08efa4bc");
    void handleLwtStatus() __asm__("FUN_08efa508");
    int work() __asm__("FUN_08efa6c4");
    void cancelRequest(unsigned number, int type) __asm__("FUN_08efa7a4");
    void emptyLwtRequestQueue(int isCanceling) __asm__("FUN_08efa83c");
    void emptyRequestQueue(int isCanceling) __asm__("FUN_08efa90c");
    void convertFromMost(SLimMostRequest *request) __asm__("FUN_08efaa3c");
    void convertRequest(SLimRequest *request) __asm__("FUN_08efae8c");
    int getRequest() __asm__("FUN_08efb1f8");
    void convertToMostStart() __asm__("FUN_08efb2fc");
    int handleRequest() __asm__("FUN_08efb394");

private:
    CLimFunction *m_functions[14];
    CLimJobTable m_jobs;
    CLimFilter m_filter;
    int m_isPartial;
    int m_isMost;
    CLwtSender m_sender;
    SLimRequest m_request;
    char m_unused[1248];
    SLimMostRequest m_mostRequest;
    SNavDataQueue *m_requestQueue;
    SNavDataQueue *m_resultQueue;
    SNavDataQueue *m_reader;
    SNavDataQueue *m_writer;
    SNavDataQueue m_resultRing;
    int m_resultOwner;
    char m_resultStorage[0xa000];
    SNavDataQueue m_statusRing;
    int m_statusOwner;
    char m_statusStorage[1024];
    int m_isStarting;
    int m_isReady;
    int m_isConnected;
    int m_isWaiting;
    int m_hasRequest;
    int m_isMediumNeeded;
};

extern SLimTrace limTrace __asm__("d_09d46a54");
extern SLaneConfig laneConfig __asm__("d_098749e8");

void navTrace(SLimTrace *trace, int level, const char *format, ...) __asm__("FUN_08f060a4");
int navQueue_count(const SNavDataQueue *queue) __asm__("FUN_081fb74a");
int navLocaleId() __asm__("FUN_08e8be80");

#endif

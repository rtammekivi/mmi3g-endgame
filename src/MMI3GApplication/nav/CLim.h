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

struct SLimEntry {
    char m_text[128];
    int m_kind;
    int m_value;
};

struct SLimEntries {
    SLimEntry m_entries[8];
};

struct SLimListOptions {
    int m_getOption;
    int m_c;
    int m_sortOption;
    int m_limit;
};

struct SLimTripOptions {
    int m_x;
    int m_y;
    char m_name[128];
    int m_kind;
    int m_flags;
};

struct SLimBestMatchRequest {
    int m_0;
    int m_4;
    int m_8;
    int m_c;
    int m_10;
    int m_14;
};

struct SLimRequest {
    unsigned m_number;
    int m_type;
    union {
        char m_8[1608];
        SLimEntries m_entries;
        struct {
            int m_kind;
            SLimEntries m_entries;
            int m_44c[2];
            int m_limit;
        } m_names;
        struct {
            int m_8;
            SLimListOptions m_options;
            SLimEntries m_entries;
        } m_list;
        struct {
            SLimEntries m_entries;
            int m_448[2];
            int m_x;
            int m_y;
            char m_name[128];
            int m_kind;
            int m_flags;
        } m_trip;
        struct {
            SLimEntries m_entries;
            int m_448[2];
            char m_texts[2][256];
        } m_sds;
        struct {
            int m_0;
            int m_4;
            int m_8;
            int m_c;
            int m_10;
            int m_14;
            SLimEntries m_entries;
        } m_bestMatch;
        struct {
            int m_handle;
            int m_destination;
        } m_route;
    };
};

struct SLimMostRequest {
    unsigned m_number;
    int m_type;
    union {
        char m_8[1288];
        int m_names[1];
        struct {
            SLimListOptions m_options;
            int m_names[1];
        } m_list;
        struct {
            int m_limit;
            int m_names[1];
        } m_count;
        struct {
            SLimTripOptions m_trip;
            int m_names[1];
        } m_trip;
        struct {
            char m_options[256];
            int m_names[1];
        } m_sdsPrepare;
        struct {
            char m_ids[256];
            char m_options[256];
            int m_names[1];
        } m_sdsInfo;
        struct {
            char m_8[904];
            char m_from[128];
            char m_to[128];
            char m_options[128];
        } m_sdsTranslate;
        struct {
            SLimBestMatchRequest m_options;
            int m_names[1];
        } m_bestMatch;
        struct {
            int m_handle;
            int m_destination;
        } m_route;
    };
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

class CRequestItem;

class CLimIterator {
public:
    CLimIterator(const CLimIterator &other);
    ~CLimIterator();
    CRequestItem *operator*() const __asm__("FUN_08211ab4");
    CLimIterator &operator++() __asm__("FUN_0820ed24");
    CLimIterator operator++(int) __asm__("FUN_08efc3d4");
    int operator!=(const CLimIterator &other) const __asm__("FUN_08211210");
    int operator==(const CLimIterator &other) const __asm__("FUN_082111ec");
    CLimIterator &operator=(const CLimIterator &other) __asm__("FUN_08efd278");

private:
    int m_0;
    int m_4;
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
    ~CLimList();
    CLimList &operator=(const CLimList &other) __asm__("FUN_08ea14b8");
    int read(const char *data, int size) __asm__("FUN_08ea13f4");
    CLimIterator begin() const __asm__("FUN_0821119c");
    CLimIterator end() const __asm__("FUN_082111c4");
    int getCount() const __asm__("FUN_08206160");
    int getSize() const __asm__("FUN_08ea0cd8");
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

class CLimFilter {
public:
    CLimFilter();
    ~CLimFilter();
    CLimFilter &operator=(const CLimFilter &other) __asm__("FUN_08efd1e8");
    unsigned getNumber() const __asm__("FUN_08efa0a6");
    int getType() const __asm__("FUN_08efa0b6");
    void setNumber(unsigned number) __asm__("FUN_08efa0c6");
    void setType(int type) __asm__("FUN_08efa0d6");
    int getState() const __asm__("FUN_08efa0e6");
    int isStart() const __asm__("FUN_08f0331e");
    int isForward() const __asm__("FUN_08f0330a");
    int getCategory(int kind) const __asm__("FUN_08efd450");
    void setState(int state) __asm__("FUN_08f04f90");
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
    int isList() const __asm__("FUN_08effb94");
    int hasList() const __asm__("FUN_08efbfec");
    const CLimList &getList() const __asm__("FUN_08efc000");
    int readName(char *name, int size, unsigned index) const __asm__("FUN_08efd78c");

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

class CISLitColumns;

struct SLimLwtOptions {
    int m_0;
    int m_4;
    union {
        struct {
            int m_8;
            int m_12;
            int m_16;
            int m_20;
            int m_24;
            int m_28;
            int m_32;
            int m_36;
            int m_40[28];
        };
        struct {
            char m_code[16];
            int m_codeKind;
        };
        struct {
            char m_text[120];
            char m_format[24];
        };
        struct {
            int m_trip;
            int m_pointAmount;
            int m_points[32];
            int m_first;
            int m_last;
        };
    };
    char m_name[112];
};

struct SLimLwtData {
    int m_0[4];
    int m_kind;
    int m_state;
    int m_24[3];
    char m_names[19][120];
    char m_text[2140];
    unsigned m_flags;
    unsigned m_nameFlags;
    char m_town[120];
    SLimLwtOptions m_options;
    char m_path[256];
    int m_x;
    int m_y;
    int m_5112;
    int m_number;

    CISLitColumns *getColumns() { return (CISLitColumns *)&m_state; }
};

struct SLimJob {
    unsigned short m_id;
    int m_state;
    CLimFilter m_filter;
    union {
        int m_values[64];
        char m_text[256];
    };
    int m_3468[64];
    int m_kind;
    int m_isExact;
    int m_hasName;
    int m_isNear;
    int m_type;
    short m_level;
    int m_isContinued;
    unsigned short m_lastColumn;
    int m_isSorted;
    int m_isTyped;
    int m_filterValue;
    int m_order;
    unsigned m_childState;
    SLimLwtRequest *m_request;
    SLimLwtData *m_data;
    int m_requestSize;
    int m_messageSize;
    SLwtMessage *m_message;

    SLimJob();
    void reset(int hasData) __asm__("FUN_08f05050");
    int getColumn(const CISLitColumns *columns, const char *text, int kind, int lastKind) __asm__("FUN_08f0513c");
    int readFilter(int isEmptyAllowed) __asm__("FUN_08f053b8");
    int readChild(CISLitColumns *columns) __asm__("FUN_08f0564c");
    int readType(const char **text, int separator) __asm__("FUN_08f0586c");
    int readList() __asm__("FUN_08f058e0");
    int setFilter(const CLimFilter *filter, int isRead, int isEmptyAllowed) __asm__("FUN_08f05dc4");
};

class CLimJobTable {
public:
    CLimJobTable();
    ~CLimJobTable();
    SLimJob *find(unsigned short job) __asm__("FUN_08f05114");
    SLimJob *takeFree() __asm__("FUN_08f050d4");

private:
    enum { JobAmount = 8 };

    SLimJob m_jobs[JobAmount];
    int m_first;
    int m_last;
    int m_unused[9];
};

struct SLimRoad {
    int m_0;
    unsigned short m_4;
};

struct SLimPosition {
    int m_x;
    int m_y;
};

struct SLimPoiMessage {
    SLwtMessage m_header;
    int m_error;
    int m_category;
    SLimPosition m_position;
    int m_24;
    int m_distance;
    short m_angle;
    char m_name[120];
    char m_text[256];
    char m_town[120];
    char m_street[120];
    char m_house[120];
    SLimRoad m_road;
    int m_region;
    int m_isValid;
    int m_hasParts;
    char m_parts[4];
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

struct SLimList {
    int m_amount;
    int m_4;
    char m_data[896];
};

struct SLimListResult {
    unsigned m_number;
    int m_type;
    SLimList m_list;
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
    union {
        struct {
            short m_1156;
            int m_type;
            int m_first;
            int m_last;
            int m_area;
            int m_limit;
            int m_skipRoute;
            int m_1184;
            int m_filterValue;
        };
        struct {
            char m_columns[34][120];
            int m_nearArea;
            int m_nearLimit;
            int m_nearSkipRoute;
        };
    };
    int m_isExact;
    int m_5252[2];
    SLimJob *m_job;
};

struct SLimCriterionEntry {
    int m_0[3];
};

struct SLimPoiRequest {
    SNavDataQueue *m_queue;
    int m_4;
    unsigned short m_job;
    short m_type;
    int m_12;
    int m_kind;
    int m_x;
    int m_y;
    int m_nearArea;
    int m_limit;
    int m_skipRoute;
    short m_40;
    int m_language;
    int m_flags;
    int m_52;
    char m_names[3][120];
    SLimCriterionEntry m_criteria[64];
    short m_criterionAmount;
    int m_1188;
    int m_isNear;
    char m_1196[2][120];
    int m_1436[3];
    char m_text[2][256];
    int m_1960;
    union {
        struct {
            int m_area;
            int m_last;
            int m_filterValue;
            int m_state;
        };
        struct {
            int m_1964;
            char m_columns[34][120];
        };
    };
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
    int startGetCategories(const SLimSearch *search) __asm__("FUN_08efc7cc");
    int startPhoneSearch(const SLimSearch *search) __asm__("FUN_08efce44");

private:
    SNavDataQueue *m_writer;
    SNavDataQueue *m_results;
    int m_8;
    int m_12;
    int m_area;
    int m_isPassive;
    int m_24;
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
    int add(const char *text, int kind, int value, int isLast) __asm__("FUN_0938c050");
    int getAmount() const __asm__("FUN_08efe2bc");

private:
    int m_0[6];
};

class CLimFunction {
public:
    CLimFunction(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);
    virtual ~CLimFunction();
    virtual int run(SLimMostRequest *request, CLimFilter *filter) __asm__("FUN_08f04024");
    virtual int startJob(SLimMostRequest *request, SLimJob *job);
    virtual int handleMessage(SLimJob *job);
    virtual void cancel(unsigned number);
    virtual int handle6();
    virtual int startContinuedJob(SLimMostRequest *request, SLimJob *job, const CISLitColumns *columns);
    virtual int handle8();
    virtual int handle9();
    virtual int accepts(const CLimFilter *filter) __asm__("FUN_08f04dc8");
    virtual int convert(SLimMostRequest *most, SLimResult *result);
    virtual int acceptsKind(int kind);
    virtual int isEmptyAllowed();
    virtual int createRequest(SLimJob *job) __asm__("FUN_08f03fa0");

    SLimError *reserveResult(int size) __asm__("FUN_08f04f4c");
    void commitResult(int size) __asm__("FUN_08f04f6c");
    int sendRequest(SLimJob *job) __asm__("FUN_08f04120");
    void releaseRequest() __asm__("FUN_08f03ffc");

    void setPositions(SLimJob *job, const void *request) __asm__("FUN_08f0051c");
    int getKind(int index) __asm__("FUN_08f04ec8");
    int readFilter(const SLimJob *job, SLimSearch *search) __asm__("FUN_08f04848");
    int readNearFilter(const SLimJob *job, SLimSearch *search, const CISLitColumns *columns) __asm__("FUN_08f04a70");
    int readList(const SLimJob *job, SLimSearch *search) __asm__("FUN_08f045f0");
    int writeEntries(const CISLitColumns *columns, SLimEntry *entries, int hasCountry, int isFull, int isCenterAllowed)
        __asm__("FUN_08f041bc");
    void readEntries(CLimFilter *filter, SLimEntry *entries) __asm__("FUN_08f04428");
    int cutNumber(char *text) __asm__("FUN_08f04490");
    int updateState(SLimSearch *search, const char *text) __asm__("FUN_08f04504");

protected:
    SNavDataQueue *m_writer;
    SNavDataQueue *m_results;
    int m_12;
    CLimJobTable *m_jobs;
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
    const int &isWaiting() const { return m_isWaiting; }
    const int &isMediumNeeded() const { return m_isMediumNeeded; }
    void cancelRequest(unsigned number, int type) __asm__("FUN_08efa7a4");
    void emptyLwtRequestQueue(int isCanceling) __asm__("FUN_08efa83c");
    void emptyRequestQueue(int isCanceling) __asm__("FUN_08efa90c");
    void convertFromMost(SLimMostRequest *request) __asm__("FUN_08efaa3c");
    void convertRequest(SLimRequest *request) __asm__("FUN_08efae8c");
    int getRequest() __asm__("FUN_08efb1f8");
    void createFunctions() __asm__("FUN_08efb584");
    void convertToMostStart() __asm__("FUN_08efb2fc");
    int handleRequest() __asm__("FUN_08efb394");

private:
    int isAccepted(CLimFunction *function) const { return function && function->accepts(&m_filter); }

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

int sendLimRequest(const SLimRequest *request) __asm__("FUN_09393f04");
extern SLimTrace limTrace __asm__("d_09d46a54");
extern const SLaneConfig laneConfig __asm__("d_098749e8");

void navTrace(SLimTrace *trace, int level, const char *format, ...) __asm__("FUN_08f060a4");
int navQueue_count(const SNavDataQueue *queue) __asm__("FUN_081fb74a");
int copyLitText(char *target, const char *source, int size) __asm__("FUN_08cd01ec");
void sortNames(SLimJob *job, int isExact, int isSorted) __asm__("FUN_08f05ea0");
void fillLwtData(SLimJob *job, SLimLwtData *data) __asm__("FUN_08f05fd0");
int isMostRouting() __asm__("FUN_08f00438");
int navLocaleId() __asm__("FUN_08e8be80");

#endif

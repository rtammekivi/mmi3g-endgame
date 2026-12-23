#ifndef CLWTPOISEARCHRESULTBASE_H
#define CLWTPOISEARCHRESULTBASE_H

#pragma interface

class CNavDataQueue;

class CLwtPoiResultHandle;

class CISLitColumns;

struct SLwtPoiFilter {
    SLwtPoiFilter() __asm__("FUN_08efcea8");
    int getCriterion() const __asm__("FUN_08f2d050");
    int getValue() const __asm__("FUN_08f2d434");

    int m_values[3];
};

struct SLwtPoiMessage {
    enum { TextSize = 120, OptionSize = 256 };

    CNavDataQueue *m_queue;
    int m_4;
    unsigned short m_job;
    unsigned short m_handle;
    int m_kind;
    int m_command;
    int m_x;
    int m_y;
    int m_width;
    int m_length;
    int m_maximum;
    short m_language;
    int m_mode;
    int m_flags;
    int m_country;
    char m_name[TextSize];
    char m_street[TextSize];
    char m_city[TextSize];
    SLwtPoiFilter m_filters[64];
    unsigned short m_filterAmount;
    int m_1188;
    int m_1192;
    char m_phone[TextSize];
    char m_detail[TextSize];
    int m_1436;
    int m_1440;
    int m_1444;
    char m_selection[OptionSize];
    char m_options[OptionSize];
    int m_1960;
    int m_1964;
    int m_1968;
    int m_1972;
    int m_1976;
};

struct SLwtPoiRequest {
    enum { NameSize = 120, NameAmount = 33, SearchCategory = 1, SearchNames = 2, FilterAmount = 64 };

    CNavDataQueue *getQueue() const __asm__("FUN_08f16f24");
    CNavDataQueue *getStatusQueue() const __asm__("FUN_08f25a3c");
    unsigned short getHandle() const __asm__("FUN_08f25a4c");
    unsigned short getJob() const __asm__("FUN_08f264ac");
    int hasNames() const __asm__("FUN_08f16f34");
    SLwtPoiRequest();
    void copyMessage(const SLwtPoiMessage *message, int search) __asm__("FUN_08f1e16c");
    void setCategory(const SLwtPoiMessage *message) __asm__("FUN_08f1e2b8");
    void setNames(const SLwtPoiMessage *message) __asm__("FUN_08f1e31c");
    int isEqual(const SLwtPoiRequest &other) const __asm__("FUN_08f1e368");
    int isOtherCountry(const SLwtPoiRequest &other) const __asm__("FUN_08f1c640");
    int getX() const __asm__("FUN_08f1c658");
    int getY() const __asm__("FUN_08f1c668");
    int getFlags() const __asm__("FUN_08f1c678");
    void finish() __asm__("FUN_08f1e150");
    void copyColumns(CISLitColumns *columns) const __asm__("FUN_08f1e480");
    const char *getText() const { return !m_1728 ? m_name : m_detail; }
    int getCategoryType() const { return m_search == SearchCategory ? m_categoryType : 0; }
    int getTypeX() const { return m_search == SearchCategory ? m_typeX : 0; }
    int getTypeY() const { return m_search == SearchCategory ? m_typeY : 0; }
    int getTypeNumber() const { return m_search == SearchCategory ? m_typeNumber : 0; }
    int getCategoryKind() const { return m_search == SearchCategory ? m_categoryKind : 0; }

    unsigned short m_handle;
    unsigned short m_job;
    CNavDataQueue *m_queue;
    int m_8;
    int m_search;
    int m_x;
    int m_y;
    int m_width;
    int m_length;
    int m_maximum;
    int m_flags;
    int m_mode;
    int m_country;
    short m_language;
    char m_name[128];
    char m_street[NameSize];
    char m_city[NameSize];
    char m_422[2];
    SLwtPoiFilter m_filters[FilterAmount];
    unsigned short m_filterAmount;
    int m_1192;
    int m_1196;
    int m_1200;
    int m_1204;
    char m_selection[256];
    char m_options[256];
    int m_isWide;
    int m_hasPosition;
    int m_1728;
    char m_phone[NameSize];
    char m_detail[NameSize];
    union {
        struct {
            int m_categoryKind;
            int m_categoryType;
            int m_typeX;
            int m_typeY;
            int m_typeNumber;
        };
        char m_names[NameAmount][NameSize];
        char m_columns[4080];
    };
};

struct SLwtPoiResultMessage {
    SLwtPoiResultMessage(CNavDataQueue *queue, unsigned short handle, unsigned short job);

    void *operator new(unsigned, void *place) throw() { return place; }

    CNavDataQueue *m_queue;
    unsigned short m_handle;
    unsigned short m_job;
    int m_error;
};

class CLwtPoiSearchResultBase {
public:
    CLwtPoiSearchResultBase();
    CLwtPoiSearchResultBase(CNavDataQueue *queue);
    virtual ~CLwtPoiSearchResultBase();
    virtual void setRequest(const SLwtPoiRequest &request) __asm__("FUN_08f265b4");
    virtual int isFinished(const SLwtPoiRequest &request, int isActive) __asm__("FUN_08f16f98");
    virtual int handleResult(const CLwtPoiResultHandle &handle) = 0;

    void *getResultMsg(const SLwtPoiRequest &request, int size, int type) __asm__("FUN_08f265d0");
    void sendMessage(const SLwtPoiRequest &request, int size) __asm__("FUN_08f26664");

    SLwtPoiRequest m_request;
    CNavDataQueue *m_replyQueue;
};

#endif

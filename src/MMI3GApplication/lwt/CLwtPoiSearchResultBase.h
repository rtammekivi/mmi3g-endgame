#ifndef CLWTPOISEARCHRESULTBASE_H
#define CLWTPOISEARCHRESULTBASE_H

#pragma interface

class CNavDataQueue;

class CLwtPoiResultHandle;

struct SLwtPoiRequest {
    enum { NameSize = 120, NameAmount = 33, SearchCategory = 1 };

    CNavDataQueue *getQueue() const __asm__("FUN_08f16f24");
    int hasNames() const __asm__("FUN_08f16f34");
    int getCategoryKind() const { return m_search == SearchCategory ? m_categoryKind : 0; }

    unsigned short m_handle;
    unsigned short m_job;
    CNavDataQueue *m_queue;
    int m_8;
    int m_search;
    int m_16[7];
    int m_country;
    char m_48[1160];
    char m_selection[256];
    char m_options[260];
    int m_hasPosition;
    char m_1728[244];
    union {
        int m_categoryKind;
        char m_names[NameAmount][NameSize];
    };
    char m_5932[120];
};

class CLwtPoiSearchResultBase {
public:
    CLwtPoiSearchResultBase();
    virtual ~CLwtPoiSearchResultBase();
    virtual void setRequest(const SLwtPoiRequest &request) __asm__("FUN_08f265b4");
    virtual int isFinished() __asm__("FUN_08f16f98");
    virtual int handleResult(CLwtPoiResultHandle *handle) = 0;

    void *getResultMsg(const SLwtPoiRequest &request, int size, int type) __asm__("FUN_08f265d0");
    void sendMessage(const SLwtPoiRequest &request, int size) __asm__("FUN_08f26664");

    SLwtPoiRequest m_request;
    int m_handle;
};

#endif

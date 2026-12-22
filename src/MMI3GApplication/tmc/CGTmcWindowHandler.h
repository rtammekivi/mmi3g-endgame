#ifndef CGTMCWINDOWHANDLER_H
#define CGTMCWINDOWHANDLER_H

#pragma interface

#include "tmcEvents.h"
#include "CGTmcCentralBuilder.h"
#include "CSGTmcWindowClientClientBase.h"
#include "CTmcStorage.h"
#include "CTmcWindowItem.h"

class CTmcWindowPane {
public:
    CTmcWindowPane(int size, int offset, const CTmcIdList &messageIds);
    int size() const __asm__("FUN_080dfffc");
    int offset() const __asm__("FUN_080e000c");
    const CTmcIdList &messageIds() const __asm__("FUN_080e001c");

private:
    int m_size;
    int m_offset;
    CTmcIdList m_messageIds;
};

class CTmcWindowPanes {
public:
    CTmcWindowPanes();
    ~CTmcWindowPanes();
    int count() const { return m_count; }
    CTmcWindowPane &operator[](int index) __asm__("FUN_080e0bc4");
    void append(const CTmcWindowPane &pane) __asm__("FUN_080e15e4");
    void remove(int first, int last) __asm__("FUN_080e0efc");

private:
    int m_count;
    int m_data[8];
};

class CTmcWindowItems {
public:
    CTmcWindowItems(int capacity);
    ~CTmcWindowItems();
    void append(const CTmcWindowItem &item) __asm__("FUN_080e1978");

private:
    int m_data[17];
};

class CGTmcWindowHandler : public CTmcStorageBase,
                           public CSGTmcWindowClientClientBase,
                           public CTmcDataListener {
public:
    static void *operator new(unsigned size) throw();
    CGTmcWindowHandler(const CHBString &name, CTmcTask *task, int id, int index, CGTmcDataHandler *dataHandler, int size,
                       CPTmcConfig *config);
    virtual ~CGTmcWindowHandler();
    virtual int insertAll(const CTmcIdList &storageIds, int context);
    virtual int insert(const int &storageId, int context) __asm__("FUN_080e0136");
    virtual void items(int first, int count, CTmcEntryList &result, int context) __asm__("FUN_080e01ee");
    virtual int eraseAll(const CTmcIdList &storageIds) __asm__("FUN_080e0b40");
    virtual int eraseId(const int &storageId) __asm__("FUN_080e039e");
    virtual bool erase(int position) __asm__("FUN_080e032a");
    virtual int update(int context) __asm__("FUN_080e016a");
    virtual void clear() __asm__("FUN_080e029c");
    virtual void setSource(CTmcSource *source, int position) __asm__("FUN_080e00d8");
    virtual void onChanged(int changed) __asm__("FUN_080e11b0");
    virtual void onActiveUpdate(const int &active, const int &state);
    virtual void onRegistered();
    virtual void onSetWindow(int size, int offset, const CTmcIdList &messageIds) __asm__("FUN_080e160c");
    virtual void onWindowPane() __asm__("FUN_080e0f80");
    virtual void onMessages(const CTmcEventList &events, const CTmcIdList &storageIds) __asm__("FUN_080e0a9c");
    virtual void onDetails(const CTmcEventList &events, const CTmcIdList &storageIds) __asm__("FUN_080e19a0");
    virtual void setDataHandler(CGTmcDataHandler *dataHandler);
    int initialize() __asm__("FUN_080e0040");

private:
    int updateOffset() __asm__("FUN_080e0a04");
    void setWindow(int size, int offset, const CTmcIdList &messageIds) __asm__("FUN_080e0d50");
    void collectStorageIds(CTmcIdList &storageIds, const CTmcMessageRequest &request) __asm__("FUN_080e1040");

    CTmcMessageRequests m_visible;
    CTmcMessageRequests m_requested;
    int m_offset;
    int m_size;
    CTmcStorageBase *m_storage;
    int m_index;
    CGTmcDataHandler *m_dataHandler;
    int m_isChanged;
    CTmcSharedMemory *m_memory;
    CTmcWindowPanes m_panes;
    int m_context;
    CTmcIdList m_messageIds;
    int m_paneOffset;
    int m_isDetailed;
    CPTmcConfig *m_config;
    CTmcEventCodeList m_eventCodes;
};

#endif

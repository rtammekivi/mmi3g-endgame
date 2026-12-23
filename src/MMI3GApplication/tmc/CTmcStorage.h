#ifndef CTMCSTORAGE_H
#define CTMCSTORAGE_H

#pragma interface

#include "CHBString.h"

class CTmcSource {
public:
    virtual ~CTmcSource();
    virtual void erased(int storageId, const CHBString &key);
    virtual void inserted(int storageId, const CHBString &key);
};

class CTmcKey {
public:
    CTmcKey(CTmcSource *source, int storageId);
    CTmcKey(int key, int messageId);
    virtual ~CTmcKey();
    virtual int state(int context);
    virtual void v12();
    virtual int update(int context, int mode);
    virtual int position();
    virtual int priority();
    virtual int index();
    virtual int key();
    const int &storageId() const __asm__("FUN_080d465c");
    const int &messageId() const __asm__("FUN_080d466e");
    void setIndex(int index) __asm__("FUN_080d4680");
    CHBString toString() const __asm__("FUN_080fae7c");

private:
    int m_data[7];
};

class CTmcStorageId {
public:
    CTmcStorageId(int storageId, int index);
    virtual ~CTmcStorageId();
    int storageId() const __asm__("FUN_080f9028");
    int index() const __asm__("FUN_080f9038");

private:
    int m_storageId;
    int m_index;
};

class CTmcIndexEntry {
public:
    CTmcIndexEntry(int storageId, int messageId, int key);
    virtual ~CTmcIndexEntry();
    CTmcIndexEntry &operator=(const CTmcIndexEntry &other) __asm__("FUN_080fa66c");
    int storageId() const __asm__("FUN_080fa62c");
    int messageId() const __asm__("FUN_080fa63c");
    int key() const __asm__("FUN_080fa64c");
    void setKey(int key) __asm__("FUN_080fa65c");
    CHBString toString() const __asm__("FUN_080fa5c0");

private:
    int m_storageId;
    int m_messageId;
    int m_key;
};

class CTmcMessageIds {
public:
    CTmcMessageIds(int messageId, int storageId, int details);
    int isSame(const CTmcMessageIds &other) const __asm__("FUN_080f80d8");
    int position() const __asm__("FUN_080f80fa");
    int details() const __asm__("FUN_080f810a");

protected:
    int m_position;
    int m_isChanged;
    int m_storageId;
    int m_messageId;
    int m_details;
};

class CTmcMessage : public CTmcMessageIds {
public:
    CTmcMessage();
    CTmcMessage(CTmcSource *source, int messageId, int storageId, int state);
    ~CTmcMessage();
    CTmcMessage &operator=(const CTmcMessage &other) __asm__("FUN_080f8290");
    int isValid() const __asm__("FUN_080f811a");
    int differs(const CTmcMessage &other) const __asm__("FUN_080f821c");
    int add(int count) __asm__("FUN_080f8278");

private:
    int m_areaCode;
    int m_hasLocationText;
    int m_firstReceived;
    int m_lastReceived;
    unsigned short m_country;
    unsigned short m_kind;
};

class CTmcListEntry {
public:
    CTmcListEntry(int messageId, int storageId, CTmcSource *source, int context);

private:
    int m_data[5];
};

class CTmcEntryList {
public:
    int count() const { return m_count; }
    void append(const CTmcMessage &message) __asm__("FUN_080d3dd0");
    void append(const CTmcListEntry &entry) __asm__("FUN_080d3dd0");

private:
    int m_count;
};

class CTmcEventInfo {
public:
    void setState(int state) __asm__("FUN_080d42b6");
    void setPriority(int priority) __asm__("FUN_080d42c8");
    void setPosition(int position) __asm__("FUN_080d42da");
};

class CTmcIdList;

class CHBStringList {
public:
    void append(const CHBString &text) __asm__("FUN_08064d54");
};

class CTmcKeyList {
public:
    CTmcKeyList(int ordered);
    ~CTmcKeyList();
    int count() const { return m_count; }
    CTmcKey *&slot(int i) __asm__("FUN_0805f3e4");
    CTmcKey *const &at(int i) const __asm__("FUN_0807193c");
    int find(const CTmcKey &key) const __asm__("FUN_08559d28");
    int insert(CTmcKey *key) __asm__("FUN_08559f10");
    void erase(int first, int last) __asm__("FUN_080772e0");
    void resize(int count, CTmcKey *const &value = 0) __asm__("FUN_080774b0");

private:
    int m_count;
    int m_capacity;
    CTmcKey **m_data;
    int m_growth;
    int m_ordered;
    int m_reserved;
};

class CTmcStorageIdList {
public:
    CTmcStorageIdList(int ordered);
    ~CTmcStorageIdList();
    int count() const { return m_count; }
    CTmcStorageId *const &at(int i) const __asm__("FUN_0807193c");
    int find(const CTmcStorageId &id) const __asm__("FUN_080da524");
    int insert(CTmcStorageId *id) __asm__("FUN_080daab8");
    void erase(int first, int last) __asm__("FUN_080772e0");
    void resize(int count, CTmcStorageId *const &value = 0) __asm__("FUN_080774b0");

private:
    int m_count;
    int m_capacity;
    CTmcStorageId **m_data;
    int m_growth;
    int m_ordered;
    int m_reserved;
};

class CTmcIndexList {
public:
    CTmcIndexList(int capacity);
    ~CTmcIndexList();
    int count() const { return m_count; }
    CTmcIndexEntry &at(int i) __asm__("FUN_080d8e6c");
    void append(const CTmcIndexEntry &entry) __asm__("FUN_080dbd00");
    void erase(int first, int last) __asm__("FUN_080da270");
    void clear() __asm__("FUN_080db454");

private:
    int m_count;
    int m_capacity;
    CTmcIndexEntry *m_data;
    CTmcIndexEntry m_default;
};

class CTmcFreeList {
public:
    CTmcFreeList(int capacity);
    ~CTmcFreeList();
    int count() const { return m_count; }
    const int &first() const __asm__("FUN_080d91c8");
    void removeFirst() __asm__("FUN_080d91e0");
    void append(const int &index) __asm__("FUN_0806dfe8");
    void resize(int count, const int &value = 0) __asm__("FUN_0806de7c");

private:
    int m_count;
    int m_capacity;
    int *m_data;
    int m_growth;
};

class CTmcLog {
public:
    CTmcLog();
    ~CTmcLog();
    int isEnabled() const __asm__("FUN_080fa6a8");
    void write(const CHBString &text) __asm__("FUN_080fa6f0");

private:
    int m_enabled;
};

class CTmcStorageBase {
public:
    CTmcStorageBase();
    virtual ~CTmcStorageBase();
    virtual int count();
    virtual int insertAll(const CTmcIdList &storageIds, int context);
    virtual int insert(const int &storageId, int context);
    virtual void items(int first, int count, CTmcEntryList &result, int context);
    virtual void collect(CTmcMessage &current, CTmcEntryList &result, int context);
    virtual int retainAll(CTmcIdList &storageIds);
    virtual int eraseAll(const CTmcIdList &storageIds);
    virtual int eraseId(const int &storageId);
    virtual int storageIdAt(int position);
    virtual bool erase(int position);
    virtual int find(int storageId);
    virtual int update(int context);
    virtual void clear();
    virtual int position();
    virtual void setSource(CTmcSource *source, int position);
    virtual int stateAt(int position);
    virtual int positionOf(int messageId, int &position);
    virtual void dump(CHBStringList &lines);
    virtual int fill(int storageId, int context, CTmcEventInfo &info);
    virtual int isAssigned();
    virtual void setAssigned(int assigned);
    virtual void onChanged(int changed);
    virtual void setContext(int context);

protected:
    int m_first;
    int m_second;
};

class CTmcStorage : public CTmcStorageBase {
public:
    CTmcStorage(int indexed, int mode);
    virtual ~CTmcStorage();
    virtual int count();
    virtual int insertAll(const CTmcIdList &storageIds, int context);
    virtual int insert(const int &storageId, int context);
    virtual void items(int first, int count, CTmcEntryList &result, int context);
    virtual void collect(CTmcMessage &current, CTmcEntryList &result, int context);
    virtual int retainAll(CTmcIdList &storageIds);
    virtual int eraseAll(const CTmcIdList &storageIds);
    virtual int eraseId(const int &storageId);
    virtual int storageIdAt(int position);
    virtual bool erase(int position);
    virtual int find(int storageId);
    virtual int update(int context);
    virtual void clear();
    virtual int position();
    virtual void setSource(CTmcSource *source, int position);
    virtual int stateAt(int position);
    virtual int positionOf(int messageId, int &position);
    virtual void dump(CHBStringList &lines);
    virtual int fill(int storageId, int context, CTmcEventInfo &info);
    void sort() __asm__("FUN_08559d88");

private:
    int insertIndexed(const int &storageId, int context) __asm__("FUN_0855a79c");

    CTmcSource *m_source;
    int m_position;
    int m_mode;
    CTmcKeyList m_keys;
    CTmcStorageIdList *m_storageIds;
    CTmcIndexList *m_indexList;
    CTmcFreeList *m_free;
    CTmcLog m_log;
};

#endif

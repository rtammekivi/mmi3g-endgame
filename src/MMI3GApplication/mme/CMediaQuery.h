#ifndef CMEDIAQUERY_H
#define CMEDIAQUERY_H

#include "CHBTrace.h"
#include "CHBString.h"

class CHBVariantList;

class CHBVariant64 {
public:
    CHBVariant64();
    CHBVariant64(int value);
    CHBVariant64(unsigned value);
    CHBVariant64(long long value);
    CHBVariant64(unsigned long long value);
    CHBVariant64(const CHBVariantList &list);
    CHBVariant64(const CHBString &value, int type);
    ~CHBVariant64();
    CHBVariant64 &operator=(const CHBVariant64 &value) __asm__("FUN_0832900c");
    void operator=(const CHBVariantList &list) __asm__("FUN_083297a8");
    void set(const CHBString &value, int type) __asm__("FUN_0832966c");
    CHBString toString() const __asm__("FUN_08329238");
    long long toInt64() const __asm__("FUN_0832914c");
    unsigned long long toUInt64() const __asm__("FUN_083290cc");
    int toInt() const __asm__("FUN_08329088");
    unsigned toUInt() const __asm__("FUN_083290aa");

private:
    int m_0[2];
};

class CHBVariantList {
public:
    ~CHBVariantList();

private:
    int m_0[2];
};

class CHBVariantListData {
public:
    void clear() __asm__("FUN_08328390");
};

class CHBVariantListHandle {
public:
    CHBVariantListData *get() __asm__("FUN_083321a4");
    CHBVariantListData *data() const { return m_data; }

private:
    CHBVariantListData *m_data;
};

class CHBVariantListBuilder {
public:
    CHBVariantListBuilder(int a, int b);
    ~CHBVariantListBuilder();
    CHBVariantListBuilder &append(const CHBVariant64 &value) __asm__("FUN_0833243c");
    CHBVariantList list() const __asm__("FUN_08334150");
    void clear() __asm__("FUN_087d5d6c");

private:
    int m_0[3];
    CHBVariantListHandle m_list;
};

class CMediaDMSListener;

class CMediaResultSet;

class CMediaDMSFacade {
public:
    virtual void facadeSlot0();
    virtual void facadeSlot1();
    virtual CMediaResultSet *selectQuery(CMediaDMSListener *listener, const CHBString &sql, int start, int count,
                                         int a, int b, const CHBVariant64 *arguments, int c);
    virtual int execute(CMediaDMSListener *listener, const CHBString &sql, int a, const CHBVariant64 *arguments, int b);
    virtual void facadeSlot4();
    virtual void facadeSlot5();
    virtual void facadeSlot6();
    virtual void facadeSlot7();
    virtual void facadeSlot8();
    virtual void facadeSlot9();
    virtual void facadeSlot10();
    virtual void disconnect(int a, int b);
    virtual void facadeSlot12();
    virtual int affectedRows();
};

struct CMediaSourceKey {
    CMediaSourceKey();
    long long m_id;
    int mediaId;
};

struct CPlaylistEntry {
    CPlaylistEntry();
    CPlaylistEntry(const CPlaylistEntry &entry);
    CPlaylistEntry(long long id, const CHBString &name, const CHBString &displayName, int type, int a, int flags);
    ~CPlaylistEntry();
    void setPlaylists() __asm__("FUN_087d7a60");
    unsigned long long getId() const { return id; }
    const char *getName() const { return name.c_str(); }
    unsigned long long id;
    CHBString name;
    CHBString displayName;
    int type;
    int m_20;
    int flags;
};

class CPlaylistEntryList {
public:
    CPlaylistEntryList();
    CPlaylistEntryList(int capacity);
    ~CPlaylistEntryList();
    CPlaylistEntry &operator[](int i) __asm__("FUN_08777c78");
    const CPlaylistEntry &operator[](int i) const __asm__("FUN_0877793c");
    const CPlaylistEntry &last() const __asm__("FUN_087851a8");
    const CPlaylistEntry &lastEntry() const __asm__("FUN_08784ff8");
    CPlaylistEntryList &operator=(const CPlaylistEntryList &list) __asm__("FUN_08780c34");
    void clear() __asm__("FUN_087781e0");
    void append(const CPlaylistEntry &entry) __asm__("FUN_08778968");
    void insert(int index, int count, const CPlaylistEntry &entry) __asm__("FUN_087787fc");
    int size() const { return count; }

    int count;
    int m_4[9];
};

class CMediaRowValues {
public:
    unsigned size() const __asm__("FUN_0831c510");
};

class CMediaRow {
public:
    CMediaRow();
    ~CMediaRow();
    const CMediaRowValues &values() const __asm__("FUN_08f5b594");
    CHBVariant64 get(int column) const __asm__("FUN_08f5b5a8");

private:
    int m_0[3];
};

struct SMediaResult {
    SMediaResult(const SMediaResult &result);
    int m_0;
};

class CMediaResultSet {
public:
    virtual void resultSlot0();
    virtual void resultSlot1();
    virtual void resultSlot2();
    virtual void resultSlot3();
    virtual void release();
    virtual void resultSlot5();
    virtual void resultSlot6();
    virtual void resultSlot7();
    virtual int rowCount();
    virtual void resultSlot9();
    virtual void resultSlot10();
    virtual void resultSlot11();
    virtual SMediaResult row(int i, CMediaRow &row);
    virtual void resultSlot13();
    virtual void resultSlot14();
    virtual void resultSlot15();
    virtual void resultSlot16();
    virtual void resultSlot17();
    virtual void resultSlot18();
    virtual int reselect(const CHBVariant64 &arguments);
    virtual int requestRows(const CHBVariant64 &arguments, int start, int count, int a);
};

typedef CPlaylistEntryList CFolderPath;

#endif

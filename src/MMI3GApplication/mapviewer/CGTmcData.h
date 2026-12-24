#ifndef CGTMCDATA_H
#define CGTMCDATA_H

#pragma interface

#include "CSGTmcCmdCtrlClientBase.h"
#include "CGTmcEvent.h"

class CHBString;
class CGTmcTile;
class CTmcMessageIdUpdates;
struct CGTmcRowRangeTable;
struct CGTmcMessageList;
class CGTmcEventStyles;

struct CGTmcIdList {
    CGTmcIdList(int allowsDuplicates);
    ~CGTmcIdList();
    int find(const int &id) const __asm__("FUN_080dd9b4");
    int insertSorted(const int &id) __asm__("FUN_080dda00");
    void resize(int n, const int &fill) __asm__("FUN_0814b1e0");
    const int &at(int index) const __asm__("FUN_080d3950");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
    int m_allowsDuplicates;
    int m_compare;
};

class CGTmcSelectionListener {
public:
    CGTmcSelectionListener();
    virtual ~CGTmcSelectionListener();
    virtual void on2();
    virtual void on3();
    virtual void on4();
    virtual void on5();
    virtual void on6();
    virtual void on7();
    virtual void on8();
    virtual void on9();
    virtual void on10();
    virtual void on11();
    virtual void on12();
    virtual void on13();
    virtual void on14();
    virtual void on15();
};

class CGTmcWindowListener {
public:
    CGTmcWindowListener() {}
    virtual ~CGTmcWindowListener();
    virtual void on2();
    virtual void on3();
    virtual void on4();
};

class CGTmcTileListener {
public:
    CGTmcTileListener();
    virtual ~CGTmcTileListener();
    virtual void onTiles();
    void start() __asm__("FUN_08d33d00");

private:
    int m_4[3];
};

struct CGTmcTileMap {
    CGTmcTileMap();
    ~CGTmcTileMap();
    int remove(const CGTmcTileUse &use) __asm__("FUN_0934e454");
    int find(const CGTmcAreaEntry &entry) const __asm__("FUN_0934e334");
    int findKey(const CGTmcTileUse &use) const { return find(CGTmcAreaEntry(use, CGTmcEventArea())); }
    int insert(const CGTmcAreaEntry &entry) __asm__("FUN_0934e6b0");
    int insert(const CGTmcTileUse &use, const CGTmcEventArea &area) { return insert(CGTmcAreaEntry(use, area)); }

    int m_0[12];
};

struct CGTmcSignList {
    CGTmcSignList();
    ~CGTmcSignList();

    int m_0[12];
};

struct CGTmcTextList {
    CGTmcTextList();
    ~CGTmcTextList();
    int count() const { return m_0[0]; }
    const CGTmcChangeList &at(int index) const __asm__("FUN_09349bc0");
    void insert(int index, int n, const CGTmcChangeList *values) __asm__("FUN_0934cc28");
    void resize(int n, const CGTmcChangeList &fill) __asm__("FUN_0934ce64");
    void append(const CGTmcChangeList &value)
    {
        if (count() == 0)
            insert(count(), 1, &value);
        else
            insert(count(), 1, &value);
    }

    int m_0[9];
};

class CHBMutex {
public:
    CHBMutex(int recursive, int shared);
    ~CHBMutex();

private:
    int m_0[2];
};

class CGTmcObserver {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void setEnabled(int isEnabled);
};

struct CGTmcStoragePosition {
    CGTmcStoragePosition();

    unsigned short m_code;
    int m_x;
    int m_y;
};

class CGTmcStorage {
public:
    virtual void v0();
    virtual void v1();
    virtual void release(unsigned offset, const CHBString &client);
    virtual void use(unsigned offset, const CHBString &client);
    int messageId(unsigned offset) const __asm__("FUN_080fafd8");
    int readOnRoute(unsigned offset, int &value) const __asm__("FUN_080fb0ec");
    int readOppositeDirection(unsigned offset, int &value) const __asm__("FUN_080fb1dc");
    int readPosition(unsigned offset, int index, CGTmcStoragePosition &position) const __asm__("FUN_080fb320");
    int readLocationTable(unsigned offset, unsigned short &table) const __asm__("FUN_080fb468");
    int readKind(unsigned offset, unsigned short &kind) const __asm__("FUN_080fb49c");
    int readUnmappedCodes(unsigned offset, unsigned short *codes, int count) const __asm__("FUN_080fb41c");
    int readQuantifiers(unsigned offset, unsigned count, unsigned short *codes, unsigned char *details) const
        __asm__("FUN_080fb5b4");
};

class CGTmcService {
public:
    CGTmcService(class CGTmcData *data);
    virtual ~CGTmcService();

private:
    int m_4[10];
};

struct CGTmcMessageIdEntry {
    CGTmcMessageIdEntry();
    CGTmcMessageIdEntry(const unsigned &id, const int &value);
    ~CGTmcMessageIdEntry();

    unsigned m_id;
    int m_value;
};

struct CGTmcMessageIdSet {
    int find(const CGTmcMessageIdEntry &entry) const __asm__("FUN_08074bc4");
    int findKey(const unsigned &id) const { return find(CGTmcMessageIdEntry(id, 0)); }
    int insert(const CGTmcMessageIdEntry &entry) __asm__("FUN_0807520c");
    int insert(const unsigned &id, const int &value) { return insert(CGTmcMessageIdEntry(id, value)); }
    const CGTmcMessageIdEntry &at(int index) const __asm__("FUN_08073fb4");
    void resize(int n, const CGTmcMessageIdEntry &fill) __asm__("FUN_08d18c1c");
    void clear() { resize(0, CGTmcMessageIdEntry()); }
    int count() const { return m_count; }

    int m_count;
    int m_4[6];
};

struct CGTmcTileList;
class CGTmcStyles;

struct CGTmcStreetSearch {
    const CGTmcTile *m_tile;
    CGTmcTileUse m_use;
    int m_element;
    const int *m_isAborted;
    CGTmcStreetMap *m_streets;
    CGTmcMessageIdSet m_newIds;
    CGTmcMessageIdSet m_oldIds;
    int m_tileIndex;
    int m_lastElement;
    int m_firstElement;
    int m_area;
    int m_text;
    int m_idIndex;
    int m_street;
    int m_partCount;
    unsigned m_id;
    int m_120;
    CGTmcMessageIdSet m_ids;
};

class CGTmcData : public CSGTmcCmdCtrlClientBase,
                  public CGTmcSelectionListener,
                  public CGTmcWindowListener,
                  public CGTmcTileListener {
public:
    CGTmcData(int device);
    virtual ~CGTmcData();
    virtual void on2();
    virtual void on3();
    virtual void on4();
    virtual void on5();
    virtual void on6();
    virtual void on7();
    virtual void on8();
    virtual void on9();
    virtual void on10();
    virtual void on11();
    virtual void on12();
    virtual void on13();
    virtual void onTiles();
    virtual void onWindow1();
    virtual void onWindow2();
    virtual void onWindow3();
    virtual void onWindow4();
    void addMRU(CGTmcTileUse use) __asm__("FUN_0935133c");
    void updateMRU(CGTmcTileUse use) __asm__("FUN_0934c4d0");
    bool isSelected(int id) const __asm__("FUN_0934ae88");
    void setSelection(const CGTmcIdList &ids) __asm__("FUN_0934da60");
    void setLanguage(int language) __asm__("FUN_0934dadc");
    void update() __asm__("FUN_0934da40");
    void checkDirectoryQueue() __asm__("FUN_0934ff88");
    void queueChanges(const CGTmcChangeList &changes) __asm__("FUN_09350078");
    void updateMsg(const CTmcMessageIdUpdates &updates) __asm__("FUN_093500c0");
    void checkForChanges(const CGTmcChangeList &changes) __asm__("FUN_0934fe44");
    void retrieveMessage(CGTmcChange change, CGTmcEvent &event) const __asm__("FUN_0934b00c");
    void addMessage(const CGTmcEvent &event) __asm__("FUN_0934f758");
    void updateMessage(const CGTmcEvent &event) __asm__("FUN_0934fdd8");
    void deleteMessage(unsigned id) __asm__("FUN_0934f0a8");
    void addCacheItem(CGTmcTileUse use, const CGTmcEvent &event) __asm__("FUN_0934eac0");
    void generatePolylines(const CGTmcTile &tile, const CGTmcEvent &event, const CGTmcRowRangeTable &rows,
                           int segment, CGTmcStreetPartList &parts) const __asm__("FUN_0934badc");
    void findRoads(const CGTmcTileList &tiles, const CGTmcStyles *styles, CGTmcStreetPartList &roads,
                   CGTmcStreetSearch &search) __asm__("FUN_0935162c");
    void reverse(CGTmcStreetPart &road) const __asm__("FUN_09349fe4");
    void joinLast(int index, CGTmcStreetPartList &roads) const __asm__("FUN_0934a168");
    void collectMessages(CGTmcStreetSearch &search) __asm__("FUN_093507b0");
    void findSigns(const CGTmcEventArea &area, const CGTmcEventStyles *styles, CGTmcMessageList &signs)
        __asm__("FUN_0934ddd0");
    void writeMessages(const CHBString &name) const __asm__("FUN_0934b43c");
    void readMessages(const CHBString &name) __asm__("FUN_0934fa04");

private:
    CGTmcEventMap m_events;
    CGTmcEventLinkList m_links;
    CGTmcTileMap m_tiles;
    CGTmcTextMap m_texts;
    CGTmcTileUseList m_uses;
    CGTmcIdList m_selection;
    int m_language;
    int m_version;
    CGTmcSignList m_signs;
    CGTmcTextList m_descriptions;
    CHBMutex m_mutex;
    CGTmcObserver *m_observer;
    CGTmcStorage *m_storage;
    CGTmcService *m_service;
};

#endif

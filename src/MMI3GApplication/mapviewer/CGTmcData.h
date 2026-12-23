#ifndef CGTMCDATA_H
#define CGTMCDATA_H

#pragma interface

#include "CSGTmcCmdCtrlClientBase.h"

struct CGTmcTileUse {
    bool operator>(const CGTmcTileUse &other) const __asm__("FUN_093498e8");
    bool operator==(const CGTmcTileUse &other) const __asm__("FUN_0934991c");

    unsigned m_tile;
    unsigned long long m_time;
};

struct CGTmcTileUseList {
    CGTmcTileUseList(int capacity);
    ~CGTmcTileUseList();
    void removeValue(const CGTmcTileUse &use) __asm__("FUN_0934a644");
    void insert(int index, int n, const CGTmcTileUse *uses) __asm__("FUN_093341c0");
    void append(const CGTmcTileUse &use) { insert(m_count, 1, &use); }

    int m_count;
    int m_capacity;
    CGTmcTileUse *m_data;
    int m_default[3];
};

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

struct CGTmcEventMap {
    CGTmcEventMap();
    ~CGTmcEventMap();

    int m_0[7];
};

struct CGTmcEventLinkList {
    CGTmcEventLinkList();
    ~CGTmcEventLinkList();

    int m_0[8];
};

struct CGTmcTileMap {
    CGTmcTileMap();
    ~CGTmcTileMap();

    int m_0[12];
};

struct CGTmcTextMap {
    CGTmcTextMap();
    ~CGTmcTextMap();

    int m_0[15];
};

struct CGTmcSignList {
    CGTmcSignList();
    ~CGTmcSignList();

    int m_0[12];
};

struct CGTmcTextList {
    CGTmcTextList();
    ~CGTmcTextList();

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

class CGTmcService {
public:
    CGTmcService(class CGTmcData *data);
    virtual ~CGTmcService();

private:
    int m_4[10];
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
    void updateMRU(CGTmcTileUse use) __asm__("FUN_0934c4d0");
    bool isSelected(int id) const __asm__("FUN_0934ae88");
    void setSelection(const CGTmcIdList &ids) __asm__("FUN_0934da60");
    void setLanguage(int language) __asm__("FUN_0934dadc");
    void update() __asm__("FUN_0934da40");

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
    int m_372;
    CGTmcService *m_service;
};

#endif

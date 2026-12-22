#ifndef CGLITTASKS_H
#define CGLITTASKS_H

#pragma interface

#include "CGLitController.h"

enum { MaximumLitContainerAmount = 100 };

class CSQLiteDatabase;

class CISLitContainer : public CHeapObject {
public:
    CISLitContainer();
};

class CISLitDirectoryReader {
public:
    virtual ~CISLitDirectoryReader();
};

class CISLitDirectory : public CHeapObject, public CISLitDirectoryReader {
public:
    CISLitDirectory();
    virtual CSQLiteDatabase *getDatabase();
};

struct SGLitElementKey {
    SGLitElementKey(int container, unsigned short element);

    int m_container;
    unsigned short m_element;
};

class CISLitParser {
public:
    CISLitParser(CISLitDirectoryReader *reader);
    ~CISLitParser();
    int load(const SGLitElementKey &key, int a, int b) __asm__("FUN_0822c434");
    const char *getDetails() const __asm__("FUN_08ccaf60");
    const char *getName() __asm__("FUN_0822c3dc");

    int getCategory() const { return m_category; }

    int m_0[267];
    int m_entryType;
    int m_1072[251];
    int m_category;
    int m_categoryId;
    int m_2084[109];
};

class CISLitContainerReference : public CHeapReference {
public:
    int isValid() const { return m_object != 0; }
    CISLitContainer *get() const __asm__("FUN_08cdeed8");
};

struct SGLitContainerEntry {
    unsigned short m_tile;
    short m_2;
    int m_4[7];
};

struct SGLitContainerData {
    int isValid(unsigned short index) const { return index < m_amount; }
    unsigned short getTile(unsigned short index) const { return getEntry(index).m_tile; }
    const SGLitContainerEntry &getEntry(unsigned short index) const { return m_entries[index]; }

    unsigned m_amount;
    int m_4[6];
    SGLitContainerEntry m_entries[1];
};

CISLitContainerReference getLitContainer(CISLitTiles *tiles, unsigned container, CISLitParser &parser,
                                         CSQLiteDatabase *database) __asm__("FUN_08cdeb70");
CISLitContainerReference getLitContainerObject(CISLitTiles *tiles, int container) __asm__("FUN_08cdedf0");
int getLitContainersInArea(CISLitTiles *tiles, unsigned short layer, const SGArea &area, CISLitParser &parser,
                           unsigned first, unsigned maximum, int *containers, SGArea *areas, unsigned short *tileIds,
                           short *elements) __asm__("FUN_08cddd1c");
void getLitContainerInformation(CISLitDirectory *directory, int container, int *cached, int *size)
    __asm__("FUN_08cc5ac0");
int isUtf8(const CISLitTiles *tiles) __asm__("FUN_08c9c728");
int addReference(CISLitContainer *container) __asm__("FUN_08cdf2e8");
const SGLitContainerData *getContainerData(const CISLitContainer *container) __asm__("FUN_08c9c712");

class CISLitNameReader {
public:
    CISLitNameReader(const char *format, int size, CISLitDirectoryReader *reader);
    int read(unsigned short language, int type, int id, int size, char *name) __asm__("FUN_08cce860");

    char m_format[120];
    int m_size;
    CISLitParser m_parser;
};

inline unsigned short getTile(const unsigned long long &handle)
{
    return (unsigned)(handle >> 32);
}

inline short getElement(const unsigned long long &handle)
{
    return handle >> 48;
}

class CGLitPoiGetContainerTask : public CGTask {
public:
    CGLitPoiGetContainerTask(CGLitController *controller, int token, int client, int multiple, unsigned layer,
                             const unsigned long long *containers, unsigned short containerAmount,
                             const CISLitDirectoryReference &litDirectory, const CISLitTilesReference &litTiles,
                             unsigned short layerIndex, void *heapBase);
    virtual ~CGLitPoiGetContainerTask();
    virtual bool execute() __asm__("FUN_08c9f2dc");
    virtual void complete() __asm__("FUN_08c9ef00");
    static CGLitPoiGetContainerTask *create(CGLitController *controller, int token, int client, unsigned layer,
                                            unsigned long long container,
                                            const CISLitDirectoryReference &litDirectory,
                                            const CISLitTilesReference &litTiles, unsigned short layerIndex,
                                            void *heapBase) __asm__("FUN_08c9f154");
    static CGLitPoiGetContainerTask *create(CGLitController *controller, int token, int client, unsigned layer,
                                            CHBList<unsigned long long> containers,
                                            const CISLitDirectoryReference &litDirectory,
                                            const CISLitTilesReference &litTiles, unsigned short layerIndex,
                                            void *heapBase) __asm__("FUN_08c9f24c");

    CGLitController *m_controller;
    int m_token;
    int m_client;
    int m_multiple;
    unsigned m_layer;
    unsigned long long m_handles[MaximumLitContainerAmount];
    unsigned short m_handleAmount;
    CISLitDirectoryReference m_litDirectory;
    CISLitTilesReference m_litTiles;
    unsigned short m_layerIndex;
    void *m_heapBase;
    int m_result;
    SGSingleContainer m_container;
    CHBList<SGSingleContainer> m_containers;
};

class CGLitPoiContainersInAreaTask : public CGTask {
public:
    CGLitPoiContainersInAreaTask(CGLitController *controller, int token, int client, const CHBList<SGPoint> &area,
                                 unsigned layer, const CISLitDirectoryReference &litDirectory,
                                 const CISLitTilesReference &litTiles, unsigned short layerIndex);
    virtual ~CGLitPoiContainersInAreaTask();
    virtual bool execute() __asm__("FUN_08c9f8cc");
    virtual void complete() __asm__("FUN_08c9f61c");
    static CGLitPoiContainersInAreaTask *create(CGLitController *controller, int token, int client,
                                                const CHBList<SGPoint> &area, unsigned layer,
                                                const CISLitDirectoryReference &litDirectory,
                                                const CISLitTilesReference &litTiles, unsigned short layerIndex)
        __asm__("FUN_08c9f7e8");

    CGLitController *m_controller;
    int m_token;
    int m_client;
    CHBList<SGPoint> m_area;
    unsigned m_layer;
    CISLitDirectoryReference m_litDirectory;
    CISLitTilesReference m_litTiles;
    unsigned short m_layerIndex;
    int m_result;
    CHBList<SGContainerElement> m_containers;
};

class CGLitPoiExtendedElementInformationTask : public CGTask {
public:
    CGLitPoiExtendedElementInformationTask(CGLitController *controller, int token, unsigned layer,
                                           unsigned long long container, int elementIndex, unsigned short language,
                                           const CISLitDirectoryReference &litDirectory,
                                           const CISLitTilesReference &litTiles,
                                           const CHBList<unsigned short> &types);
    virtual ~CGLitPoiExtendedElementInformationTask();
    virtual bool execute() __asm__("FUN_08c9e8ec");
    virtual void complete() __asm__("FUN_08c9e5f8");
    static CGLitPoiExtendedElementInformationTask *create(
        CGLitController *controller, int token, unsigned layer, int elementIndex, unsigned long long container,
        unsigned short language, const CISLitDirectoryReference &litDirectory, const CISLitTilesReference &litTiles,
        const CHBList<unsigned short> &types) __asm__("FUN_08c9e580");
    static bool getDetailLine(const CISLitParser &parser, int key, char *line) __asm__("FUN_08c9e3b8");

    CGLitController *m_controller;
    int m_token;
    unsigned m_layer;
    unsigned long long m_container;
    unsigned short m_elementIndex;
    unsigned short m_language;
    CISLitDirectoryReference m_litDirectory;
    CISLitTilesReference m_litTiles;
    CHBList<unsigned short> m_types;
    int m_result;
    CHBList<SGElementText> m_texts;
};

#endif

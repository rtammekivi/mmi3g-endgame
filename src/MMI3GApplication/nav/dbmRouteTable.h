#ifndef DBMROUTETABLE_H
#define DBMROUTETABLE_H

#include "dbmMemory.h"

struct SRouteVector {
    unsigned int m_id;
    short m_chunk;
    short m_layer;
    int m_offset;
    int m_size;
};

enum ERoutePhase { ROUTE_IDLE, ROUTE_STORING, ROUTE_TABLES, ROUTE_READY, ROUTE_CLOSED };

struct SRouteTable {
    SMemoryBlock *m_route;
    SMemoryBlock *m_tables;
    int m_count;
    int m_limit;
    int m_upperCount;
    int m_numberOffset;
    int m_blockOffset;
    int m_layerOffset;
    int m_size;
    unsigned int m_viaFlags;
    int m_phase;
    short m_nextNumber;
};

void lockNdl(const char *name) __asm__("FUN_08ea3cac");
void unlockNdl(const char *name, int line) __asm__("FUN_08ea3d14");
void initRouteTable(SRouteTable *table, SMemoryBlock *route, SMemoryBlock *tables) __asm__("FUN_08ebec64");
int allocateRoute(SRouteTable *table, int count) __asm__("FUN_08ebecb4");
int storeRouteVector(SRouteTable *table, unsigned int id) __asm__("FUN_08ebefc4");
void storeViaFlags(SRouteTable *table, unsigned int flags) __asm__("FUN_08ebf0e8");
void finishRouteTables(SRouteTable *table) __asm__("FUN_08ebf150");
int getRouteVector(SRouteTable *table, int index, unsigned int *id, const char **data, int *size) __asm__("FUN_08ebf1e4");
int getRouteChunk(SRouteTable *table, int index, short *chunk, short *layer) __asm__("FUN_08ebf310");
unsigned int getViaFlags(SRouteTable *table) __asm__("FUN_08ebf3e0");
void closeRouteTable(SRouteTable *table) __asm__("FUN_08ebf440");
short getRouteNumber(const SRouteTable *table, int chunk) __asm__("FUN_08ebf4bc");
int storeRouteTables(SRouteTable *table) __asm__("FUN_08ebf784");
int isRouteBlock(const SRouteTable *table, int block) __asm__("FUN_08ebf864");
int getRouteBlockLayer(const SRouteTable *table, int block) __asm__("FUN_08ebf8ec");
int setRouteBlockLayer(SRouteTable *table, int block, int layer) __asm__("FUN_08ebf970");
int getRouteChunkLayer(const SRouteTable *table, int chunk) __asm__("FUN_08ebfa18");
int setRouteChunkLayer(SRouteTable *table, int chunk, int layer) __asm__("FUN_08ebfad4");

#endif

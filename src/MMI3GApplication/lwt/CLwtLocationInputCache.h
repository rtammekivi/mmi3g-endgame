#ifndef CLWTLOCATIONINPUTCACHE_H
#define CLWTLOCATIONINPUTCACHE_H

#pragma interface

#include "CISGdbLitMainDirectory.h"
#include "CISLitSearchPool.h"
#include "CLwtTextQuery.h"

class CLwtCacheEntry {
public:
    CLwtCacheEntry();

    unsigned getPriority() const { return m_priority; }

    int m_firstBlock;
    unsigned short m_blockAmount;
    unsigned char m_priority;
    unsigned short m_lockedAmount;
};

class CLwtBlockTable {
public:
    enum { BlockAmount = 160, HashAmount = 157 };

    struct SBlock {
        int m_id;
        unsigned short m_flags;
        short m_next;
    };

    unsigned short getHash(int block) const __asm__("FUN_08f0daf0");
    int add(int block) __asm__("FUN_08f0db24");
    int has(int block) const __asm__("FUN_08f0dbd0");
    void init() __asm__("FUN_08f0dc58");
    void reset() __asm__("FUN_08f0dc28");
    unsigned short getAmount() const __asm__("FUN_08f06938");
    unsigned short getCollisions() const __asm__("FUN_08f0694e");
    int getBlock(unsigned short index) const __asm__("FUN_08f06964");

    SBlock m_blocks[BlockAmount];
    unsigned short m_amount;
    short m_hashes[HashAmount];
    unsigned short m_collisions;
};

class CLwtCacheHeader {
public:
    enum { EntryAmount = 20 };

    CLwtCacheHeader();

    void reset()
    {
        m_entryAmount = 0;
        m_isCalculated = 0;
    }

    int isCalculated() const { return m_isCalculated; }

    CLwtCacheEntry m_entries[EntryAmount];
    int m_entryAmount;
    int m_isCalculated;
    char m_country[120];
    char m_state[120];
    char m_town[120];
    short m_type;
};

class CLwtCacheInfo {
public:
    CLwtCacheInfo(CISLitColumns *columns, unsigned limit);
    void reset() __asm__("FUN_08f069e4");

    CLwtCacheHeader m_header;
    CISLitColumns *m_columns;
    CLwtBlockTable m_blocks;
    unsigned m_limit;
    unsigned m_usedSize;
};

class CLwtCacheState {
public:
    CLwtCacheState(const char *name);
    virtual ~CLwtCacheState();
    virtual void enter(CLwtCacheInfo *info, CISGdbLitMainDirectory *directory, CISLitSearchPool *pool) = 0;
    virtual void cancel() __asm__("FUN_08f0e59c");
    const char *getName() const __asm__("FUN_08f06904");

protected:
    int m_isCanceled;
    char m_name[32];
};

class CLwtBlockCalculation : public CLwtCacheState {
public:
    CLwtBlockCalculation(const char *name);
    virtual ~CLwtBlockCalculation();
    virtual void enter(CLwtCacheInfo *info, CISGdbLitMainDirectory *directory, CISLitSearchPool *pool) __asm__("FUN_08f0e644");
};

class CLwtBlockState : public CLwtCacheState {
public:
    CLwtBlockState(const char *name, int firstPriority, int lastPriority);
    virtual ~CLwtBlockState();
    virtual void enter(CLwtCacheInfo *info, CISGdbLitMainDirectory *directory, CISLitSearchPool *pool) __asm__("FUN_08f0e7cc");
    virtual int lock(CLwtCacheEntry *entry, CLwtBlockTable *table, unsigned *size, unsigned limit) = 0;

protected:
    unsigned char m_firstPriority;
    unsigned char m_lastPriority;
    int m_entry;
    int m_block;
    CISGdbLitMainDirectory *m_directory;
};

class CLwtLoadedBlockLocker : public CLwtBlockState {
public:
    CLwtLoadedBlockLocker(const char *name, int firstPriority, int lastPriority);
    virtual ~CLwtLoadedBlockLocker();
    virtual int lock(CLwtCacheEntry *entry, CLwtBlockTable *table, unsigned *size, unsigned limit) __asm__("FUN_08f0e914");
};

class CLwtBlockLoader : public CLwtBlockState {
public:
    CLwtBlockLoader(const char *name, int firstPriority, int lastPriority);
    virtual ~CLwtBlockLoader();
    virtual int lock(CLwtCacheEntry *entry, CLwtBlockTable *table, unsigned *size, unsigned limit) __asm__("FUN_08f0ea94");
};

struct SLwtSavedCache {
    unsigned m_magic;
    unsigned m_checksum;
    CLwtCacheHeader m_header;
};

class CLwtLocationInputCache {
public:
    CLwtLocationInputCache();
    virtual ~CLwtLocationInputCache();
    void init(CISGdbLitMainDirectory *directory, CISLitSearchPool *pool) __asm__("FUN_08f06b30");
    int start(int *isWorking) __asm__("FUN_08f06c00");
    void unlock() __asm__("FUN_08f06d28");
    void cancel(int isRemoved) __asm__("FUN_08f06dd4");
    void recover() __asm__("FUN_08f06e3c");
    void save() __asm__("FUN_08f06ef4");
    void allocateCacheInfo() __asm__("FUN_08f06f44");
    void createStates() __asm__("FUN_08f06fac");

private:
    enum { StateAmount = 5 };

    CISGdbLitMainDirectory *m_directory;
    CISLitSearchPool *m_pool;
    SLwtSavedCache *m_saved;
    CLwtCacheInfo m_info;
    int m_isReady;
    int m_isRecovered;
    int m_isFinished;
    CLwtColumns m_columns;
    CLwtCacheState *m_states[StateAmount];
    int m_state;
    int m_isCanceled;
};

#endif

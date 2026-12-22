#ifndef CNTMTRAIL_H
#define CNTMTRAIL_H

#pragma interface

struct CNavMutex {
    static CNavMutex unlocked()
    {
        CNavMutex mutex = { 0, 0 };
        return mutex;
    }

    int create() __asm__("FUN_08e88e3c");
    int destroy() __asm__("FUN_08e88e68");
    int release() __asm__("FUN_08e88ed8");
    int acquire() __asm__("FUN_08e88f4c");

    int m_owner;
    int m_handle;
};

struct SMetaInfoData {
    unsigned short m_size;
    const void *m_data;
};

class CTrailText {
public:
    CTrailText(const void *data, unsigned short size);

private:
    int m_text[2];
};

class CTrailMetaInfo {
public:
    const SMetaInfoData *data() const __asm__("FUN_0820cca8");
    bool assign(const CTrailText &text) __asm__("FUN_0820cd18");
};

struct SWayPoint {
    int m_0[7];
};

struct SWayPoints {
    enum { eMaximum = 32 };

    int m_0;
    int m_count;
    SWayPoint m_points[eMaximum];
};

class CNTMTrail {
public:
    CNTMTrail();
    ~CNTMTrail();

    bool isValid() const __asm__("FUN_0820cb2c");
    int openFile(const char *extension, int flags) const __asm__("FUN_0820cd74");
    int writeMetaInfo(const CTrailMetaInfo &info) __asm__("FUN_0820ce24");
    int create(const CTrailMetaInfo &info) __asm__("FUN_0820cec4");
    int removeFile(const char *extension) const __asm__("FUN_0820cf78");
    bool remove() __asm__("FUN_0820cfcc");
    int readFile(int file, void *buffer, unsigned size, long long offset) const __asm__("FUN_0820d09c");
    bool checkVersion() __asm__("FUN_0820d0f0");
    unsigned wayPointCount() __asm__("FUN_0820d188");
    bool appendWayPoints(const SWayPoints *points) __asm__("FUN_0820d284");
    bool retrieveWayPoints(unsigned first, SWayPoints *points) __asm__("FUN_0820d398");
    bool retrieveMetaInfo(CTrailMetaInfo *info) __asm__("FUN_0820d4cc");

    unsigned short m_id;
    unsigned m_wayPointCount;
    int m_versionChecked;
    CNavMutex m_mutex;
};

class CNTMTrailIterator {
public:
    CNTMTrailIterator();

    void next() __asm__("FUN_0820cb50");
    CNTMTrail &trail() const __asm__("FUN_0820cbac");

    unsigned short m_index;
};

class CNTMTrailManager {
public:
    enum { eTrails = 15 };

    CNTMTrailManager();
    ~CNTMTrailManager();

    static CNTMTrailManager &instance() __asm__("FUN_0820c9d8");

    void findFirst() __asm__("FUN_0820c77e");
    bool registerTrail(unsigned id) __asm__("FUN_0820c7b0");
    unsigned short createTrail() __asm__("FUN_0820c7f8");
    bool removeTrail(unsigned id) __asm__("FUN_0820ca1c");

    int isUsed(unsigned id) const { return id > eTrails || m_trails[id - 1].m_id; }

    CNTMTrail m_trails[eTrails];
    CNavMutex m_mutex;
    CNTMTrailIterator m_first;
    CNTMTrailIterator m_end;
};

const char *trailPath() __asm__("FUN_0820d5f4");

#endif

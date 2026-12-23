#ifndef SOTACDLIST_H
#define SOTACDLIST_H

extern "C" void *memset(void *data, int value, unsigned int size);

typedef long long SotMutex;

int createMutex(SotMutex *mutex) __asm__("FUN_08e88e3c");

class SotAcdLock {
public:
    explicit SotAcdLock(SotMutex *mutex);
    ~SotAcdLock();

private:
    SotMutex *m_mutex;
};

struct SotAcdPosition {
    int m_x;
    int m_y;
    char m_flags;
    char m_9;
    short m_layer;
};

class SotAcdPlace : public SotAcdPosition {
public:
    SotAcdPlace() { clear(); }
    void clear() { memset(this, 0, sizeof(*this)); }
    int distance(const SotAcdPosition *position) const __asm__("FUN_08f43354");
};

struct SotAcdListEntry {
    SotAcdListEntry();

    int m_x;
    int m_y;
    int m_distance;
    short m_layer;
    unsigned char m_direction;
    unsigned char m_file;
    unsigned char m_info;
    char m_name[11];
    unsigned short m_previous;
    unsigned short m_next;
};

struct SotAcdListMemory {
    enum { MaxEntries = 200 };

    SotAcdListEntry m_entries[MaxEntries];
    unsigned short m_count;
    unsigned short m_empty;
    unsigned short m_first;
    unsigned short m_last;
    unsigned short m_current;
    SotAcdPosition m_position;
    int m_isPositionValid;
    int m_isSorting;
};

class SotAcdList {
public:
    enum { None = 0xffff, MaxEntries = SotAcdListMemory::MaxEntries, AlarmMargin = 600 };

    explicit SotAcdList(int size);
    void clear() __asm__("FUN_08f430d0");
    void init(SotAcdListMemory *memory) __asm__("FUN_08f43178");
    unsigned int count() const __asm__("FUN_08f3d014");
    void load(SotAcdListMemory *memory) __asm__("FUN_08f43190");
    void save(SotAcdListMemory *memory) const __asm__("FUN_08f431f0");
    int position(SotAcdPosition *position) const __asm__("FUN_08f432a4");
    SotAcdListEntry *first() __asm__("FUN_08f432c4");
    SotAcdListEntry *next() __asm__("FUN_08f432f8");
    int listDistance() const __asm__("FUN_08f43274");
    int needsReload(const SotAcdPosition *position) const __asm__("FUN_08f43368");
    int insert(const SotAcdPosition *position, const char *name, int file, short heading,
               unsigned char info) __asm__("FUN_08f43408");
    void sort() __asm__("FUN_08f436a8");
    int add(const SotAcdPosition *position, const char *name, int file, short heading,
            unsigned char info) __asm__("FUN_08f43788");
    void setPosition(const SotAcdPosition *position) __asm__("FUN_08f437f8");
    void trace(int isVerbose) const __asm__("FUN_08f43894");

private:
    SotAcdListEntry *m_entries;
    int m_size;
    unsigned short m_count;
    unsigned short m_empty;
    unsigned short m_first;
    unsigned short m_last;
    unsigned short m_current;
    SotAcdPlace m_position;
    int m_isPositionValid;
    int m_isSorting;
    SotMutex m_mutex;
};

unsigned char toAcdDirection(int heading) __asm__("FUN_08f42fe0");

#endif

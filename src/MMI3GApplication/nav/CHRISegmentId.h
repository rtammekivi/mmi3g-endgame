#ifndef CHRISEGMENTID_H
#define CHRISEGMENTID_H

#pragma interface

struct SPackedSegmentId {
    int m_part[4];
};

class CSegmentText {
public:
    virtual const char *text() const;
    virtual int append(const char *text);
    virtual void pad2();
    virtual void pad3();
    virtual int appendNumber(int number);
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual int length() const;
    virtual void pad11();
    virtual void pad12();
    virtual void clear();
};

class CHRIWay;

class CHRISegmentId {
public:
    CHRISegmentId();
    CHRISegmentId(const CHRIWay *way);
    CHRISegmentId(const SPackedSegmentId &packed);
    CHRISegmentId(int trip, short segment, int entry, int exit, char kind, int level, int extra);

    void set(int trip, short segment, int entry, int exit, char kind, int level, int extra) __asm__("FUN_08213d9a");
    void reset() __asm__("FUN_08213cfc");
    void clear() __asm__("FUN_0821578c");
    void assign(const SPackedSegmentId &packed) __asm__("FUN_08213e2c");
    void unpack(const SPackedSegmentId &packed) __asm__("FUN_08213dc8");
    void assign(const CHRIWay *way) __asm__("FUN_08213e70");
    void parse(const CSegmentText &text) __asm__("FUN_08214004");
    void print(CSegmentText &text) const __asm__("FUN_0821428c");
    void pack(SPackedSegmentId *packed) const __asm__("FUN_082141f8");
    void packTo(SPackedSegmentId *packed) const __asm__("FUN_08214194");
    int nodeType() const __asm__("FUN_08214308");
    void trace(char *trace, const char *prefix, const char *suffix) const __asm__("FUN_0821420c");
    int equals(const CHRISegmentId &other) const __asm__("FUN_08214140");

    int isDirectory() const __asm__("FUN_081fcf18");
    int isTrip() const __asm__("FUN_081fcf64");
    int isSpecial() const __asm__("FUN_08213d26");
    int level() const __asm__("FUN_081fcf8c");
    int trip() const __asm__("FUN_081fcf9c");
    int segment() const __asm__("FUN_081fcfc0");
    int tripSegment() const __asm__("FUN_082050cc");
    int tourId() const __asm__("FUN_082050f4");
    int entry() const __asm__("FUN_081fd006");
    int exit() const __asm__("FUN_081fd016");
    int trailId() const __asm__("FUN_081fcfe8");
    int kind() const __asm__("FUN_081fd026");
    int extra() const __asm__("FUN_081fd03a");

private:
    int m_trip;
    short m_segment;
    int m_entry;
    int m_exit;
    char m_kind;
    int m_level;
    int m_extra;
};

#endif

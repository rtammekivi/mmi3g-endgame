/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN3RowC1Ev=0x08f5b518 _ZN3RowD1Ev=0x08f5b550 _ZN7VariantD1Ev=0x08305d40 _ZN7VariantC1Ev=0x08328cc4 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceDblRow __asm__("d_09cf969c");
extern const char msgDblRowCount[] __asm__("s_09604044");
extern const char msgDblRowId[] __asm__("s_09604068");
extern const char msgDblRowEmpty[] __asm__("s_0960408c");
extern const CHBTraceInfo traceDblId __asm__("d_09cf9714");
extern const char msgDblIdA[] __asm__("s_096042c8");
extern const char msgDblIdB[] __asm__("s_096042dc");
extern const char msgDblIdC[] __asm__("s_096042ec");
extern const CHBTraceInfo traceDblPair __asm__("d_09cfa210");
extern const char msgDblPairA[] __asm__("s_09613c58");
extern const char msgDblPairB[] __asm__("s_09613c74");
extern const CHBTraceInfo traceDblMode __asm__("d_09cf96b4");
extern const char msgDblModeA[] __asm__("s_09604744");
extern const char msgDblModeB[] __asm__("s_0960475c");
extern const char msgDblModeC[] __asm__("s_09604788");
extern const CHBTraceInfo traceDblValue __asm__("d_09cf972c");
extern const char msgDblValue[] __asm__("s_09603f98");

struct Variant {
    char v[8];
    Variant() __asm__("FUN_08328cc4");
    ~Variant() __asm__("FUN_08305d40");
    int toInt() const __asm__("FUN_08329088");
    int toUInt() const __asm__("FUN_083290aa");
    unsigned long long toUInt64() const __asm__("FUN_0832914c");
};

struct Row {
    char r[12];
    Row() __asm__("FUN_08f5b518");
    ~Row() __asm__("FUN_08f5b550");
    Variant get(int col) const __asm__("FUN_08f5b5a8");
};

struct Status {
    char s[4];
};

struct ResultSet {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void release();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual unsigned count();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual Status row(unsigned i, Row &r);
};

struct CPMMEDblRowSink {
    void handle(const unsigned long long &id) __asm__("FUN_08776004");
};

struct CPMMEDblValueSink {
    void set(int value) __asm__("FUN_08775f20");
};

struct CPMMEPlayerDBLCtrlRow {
    void onRow() __asm__("FUN_087a5f40");
    void onRange(ResultSet *rs) __asm__("FUN_087a5c58");
    void onValue(ResultSet *rs) __asm__("FUN_087a5d2c");

    char m_pad0[4];
    union {
        CPMMEDblRowSink *m_sink;
        CPMMEDblValueSink *m_valueSink;
    };
    char m_pad8[48 - 8];
    ResultSet *m_result;
    char m_pad52[64 - 52];
    ResultSet *m_pending;
};

typedef void (*CPMMEDblRangeFn)(CPMMEDblRowSink *, const int &, const int &);

void CPMMEPlayerDBLCtrlRow::onRow()
{
    CHBTrace trace(&traceDblRow);
    unsigned n = m_result->count();
    trace.info(msgDblRowCount, n);
    if (n != 0) {
        Row row;
        m_result->row(0, row);
        unsigned long long id = row.get(0).toUInt64();
        trace.info(msgDblRowId, id);
        m_sink->handle(id);
    } else {
        trace.warning(msgDblRowEmpty);
    }
    m_result->release();
    m_result = 0;
}

void CPMMEPlayerDBLCtrlRow::onRange(ResultSet *rs)
{
    if (rs->count() != 0) {
        Row row;
        rs->row(0, row);
        int first = row.get(0).toUInt();
        rs->row(1, row);
        CPMMEDblRowSink *sink = m_sink;
        char *vt = *(char **)sink;
        (*(CPMMEDblRangeFn *)(vt + 124 + 32))(sink, first, row.get(0).toUInt() - 1);
    }
    m_pending->release();
    m_pending = 0;
}

void CPMMEPlayerDBLCtrlRow::onValue(ResultSet *rs)
{
    CHBTrace trace(&traceDblValue);
    if (rs->count() != 0) {
        Row row;
        rs->row(0, row);
        int value = row.get(0).toUInt();
        trace.info(msgDblValue, value);
        m_valueSink->set(value);
    }
}

struct CPMMEPlayerDBLCtrlInt {
    void handle(const int &value, int *target) __asm__("FUN_087a6774");
    void onInt(ResultSet *rs) __asm__("FUN_087a67cc");

    char m_pad0[60];
    ResultSet *m_pending;
    char m_pad64[0x88 - 64];
    int m_target;
};

void CPMMEPlayerDBLCtrlInt::onInt(ResultSet *rs)
{
    if (rs->count() != 0) {
        Row row;
        rs->row(0, row);
        handle(row.get(0).toInt(), &m_target);
    } else {
        m_target = 0;
    }
    m_pending->release();
    m_pending = 0;
}

struct CPMMEPlayerDBLCtrlId {
    void handle(const unsigned long long &id) __asm__("FUN_087a6b44");
    void onId() __asm__("FUN_087a6c48");

    char m_pad0[44];
    ResultSet *m_result;
};

void CPMMEPlayerDBLCtrlId::onId()
{
    CHBTrace trace(&traceDblId);
    trace.info(msgDblIdA);
    if (m_result->count() != 0) {
        Row row;
        m_result->row(0, row);
        unsigned value = row.get(0).toUInt();
        trace.info(msgDblIdB, value);
        handle(value);
    } else {
        trace.warning(msgDblIdC);
    }
    m_result->release();
    m_result = 0;
}

struct CPMMEDblPairSink {
    void set(int a, int b) __asm__("FUN_08459124");
};

struct CPMMEPlayerDBLCtrlPair {
    long long column(const Row &row, int col) __asm__("FUN_087a4d60");
    void finish() __asm__("FUN_087c2d00");
    void onPair(ResultSet *rs) __asm__("FUN_087c2d64");

    char m_pad0[0x6a0];
    CPMMEDblPairSink *m_sink;
    char m_pad6a4[0x6f4 - 0x6a4];
    char m_finish[4];
};

void CPMMEPlayerDBLCtrlPair::onPair(ResultSet *rs)
{
    CHBTrace trace(&traceDblPair);
    if (rs->count() != 0) {
        Row row;
        rs->row(0, row);
        long long first = column(row, 0);
        long long second = column(row, 1);
        trace.info(msgDblPairA, first);
        trace.info(msgDblPairB, second);
        m_sink->set(first, second);
    }
    ((CPMMEPlayerDBLCtrlPair *)m_finish)->finish();
}

struct CPMMEDblId {
    int m_a;
    int m_b;
};

struct CPMMEPlayerDBLCtrlMode {
    void select(const CPMMEDblId &first, const CPMMEDblId &second, int &mode) __asm__("FUN_087a7e44");
    void handleA(const CPMMEDblId &id) __asm__("FUN_087a6b44");
    void handleB(const CPMMEDblId &id) __asm__("FUN_087a7108");
    void onMode() __asm__("FUN_087a81a8");

    char m_pad0[36];
    ResultSet *m_result;
    char m_pad40[64 - 40];
    int m_pad64;
    CPMMEDblId m_first;
    CPMMEDblId m_second;
};

void CPMMEPlayerDBLCtrlMode::onMode()
{
    CHBTrace trace(&traceDblMode);
    trace.info(msgDblModeA);
    if (m_result->count() != 0) {
        Row row;
        Variant unused;
        m_result->row(0, row);
        int flag = row.get(0).toUInt();
        trace.info(msgDblModeB, flag);
        if (flag) {
            int mode = 2;
            select(m_first, m_second, mode);
            CPMMEDblId id = m_second;
            handleA(id);
        } else {
            CPMMEDblId id = m_first;
            handleB(id);
        }
    } else {
        trace.warning(msgDblModeC);
    }
    m_result->release();
    m_result = 0;
}

#ifndef CDMTRACERECORD_H
#define CDMTRACERECORD_H

struct SCdmTraceValue {
    enum { INTEGER = 2 };

    int m_type;
    unsigned long long m_value;

    void set(unsigned int value) __asm__("FUN_08e94b0c");
    SCdmTraceValue *assign(const SCdmTraceValue *value) __asm__("FUN_08e94b24");
};

class CCdmTraceValues {
public:
    CCdmTraceValues();
    virtual ~CCdmTraceValues();

    void init(SCdmTraceValue *values, unsigned int size) __asm__("FUN_08e94b60");
    int append(const SCdmTraceValue *value) __asm__("FUN_08e94b9c");

private:
    SCdmTraceValue *m_values;
    unsigned int m_count;
    unsigned int m_capacity;
    int m_16;
};

class CCdmTraceEntry {
public:
    CCdmTraceEntry(int kind);
    virtual ~CCdmTraceEntry();

protected:
    int m_kind;
    int m_data[6];
};

class CCdmTraceRecord : public CCdmTraceEntry {
public:
    enum { MAX_VALUES = 9 };

    CCdmTraceRecord(const char *name);
    virtual ~CCdmTraceRecord();

    void send(void *context, int first, int second) __asm__("FUN_08e94c54");

private:
    struct SValues {
        SValues();

        SCdmTraceValue m_values[MAX_VALUES];
    };

    int m_32;
    const char *m_name;
    SValues m_storage;
    CCdmTraceValues m_values;
};

#endif

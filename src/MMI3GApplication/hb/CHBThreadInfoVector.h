#ifndef CHBTHREADINFOVECTOR_H
#define CHBTHREADINFOVECTOR_H

#pragma interface

struct CHBThreadInfo {
    CHBThreadInfo();
    CHBThreadInfo(const CHBThreadInfo &other);
    ~CHBThreadInfo() {}

    unsigned short m_id;
    int m_processId;
    int m_threadId;
    int m_priority;
    unsigned long long m_cpuTime;
    const char *m_processName;
    char m_name[68];
};

struct CHBThreadInfoTable {
    int m_count;
    CHBThreadInfo m_items[1];
};

class CHBThreadInfoVector : public CHBThreadInfo {
public:
    CHBThreadInfoVector();
    CHBThreadInfoVector(const CHBThreadInfoTable *table);
    CHBThreadInfoVector(const CHBThreadInfoVector &other);
    ~CHBThreadInfoVector();
    CHBThreadInfoVector &operator=(const CHBThreadInfoVector &other) __asm__("FUN_080822b0");
    CHBThreadInfo &at(int index) __asm__("FUN_08082314");
    int count() const { return m_data ? m_data->m_count : 0; }

private:
    struct Data {
        int m_references;
        int m_count;
        CHBThreadInfo m_items[1];
    };

    void release()
    {
        if (m_data != 0 && --m_data->m_references == 0) {
            for (int i = m_data->m_count - 1; i != -1; --i)
                m_data->m_items[i].~CHBThreadInfo();
            operator delete(m_data);
        }
    }
    void share(const CHBThreadInfoVector &other)
    {
        m_data = other.m_data;
        if (m_data != 0)
            m_data->m_references++;
    }

    Data *m_data;
};

#endif

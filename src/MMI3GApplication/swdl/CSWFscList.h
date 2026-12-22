#ifndef CSWFSCLIST_H
#define CSWFSCLIST_H

#pragma interface

class CSWIllegalFsc {
public:
    unsigned m_id;
    int m_error;
};

class CSWFscList {
public:
    CSWFscList();
    CSWFscList(const CSWFscList &other);
    ~CSWFscList();
    bool operator==(const CSWFscList &other) const __asm__("FUN_0860e960");
    int count() const { return m_count; }
    bool isEmpty() const { return m_count == 0; }
    unsigned &at(int index) __asm__("FUN_08073230");
    const unsigned &at(int index) const __asm__("FUN_080a0610");
    void append(const unsigned &id) __asm__("FUN_0806dfe8");
    void resize(int size, const unsigned &fill) __asm__("FUN_0806de7c");

private:
    int m_count;
    int m_capacity;
    unsigned *m_data;
    unsigned m_default;
};

class CSWIllegalFscList {
public:
    CSWIllegalFscList();
    CSWIllegalFscList(const CSWIllegalFscList &other);
    ~CSWIllegalFscList();
    int count() const { return m_count; }
    bool isEmpty() const { return m_count == 0; }
    CSWIllegalFsc &at(int index) __asm__("FUN_0869c638");
    const CSWIllegalFsc &at(int index) const __asm__("FUN_0869c870");
    void append(const CSWIllegalFsc &fsc) __asm__("FUN_0869ccb8");
    void resize(int size, const CSWIllegalFsc &fill) __asm__("FUN_0869cb28");

private:
    int m_count;
    int m_capacity;
    CSWIllegalFsc *m_data;
    CSWIllegalFsc m_default;
};

#endif

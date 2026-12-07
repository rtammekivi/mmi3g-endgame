#ifndef C08365D14_H
#define C08365D14_H

#pragma interface

class P08365d14 {
public:
    virtual ~P08365d14();
    virtual void v1();
};

struct Q08365d14 {
    char pad[20];
    ~Q08365d14();
};

class C08365d14 {
public:
    virtual ~C08365d14();
    virtual void v2();

private:
    Q08365d14 m_q;
    P08365d14 *m_p24;
    P08365d14 *m_p28;
    P08365d14 *m_p32;
    int m_36, m_40;
    P08365d14 *m_p44;
    P08365d14 *m_p48;
    int m_52, m_56, m_60;
};

#endif

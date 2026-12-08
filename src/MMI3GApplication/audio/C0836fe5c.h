#ifndef C0836FE5C_H
#define C0836FE5C_H

#pragma interface

struct Q0836fe5c {
    char pad[20];
    char *m20;
    char pad2[4];
    ~Q0836fe5c();
};
struct S0836fe5c32 {
    char pad[20];
    ~S0836fe5c32();
};
struct S0836fe5c52 {
    char pad[12];
    ~S0836fe5c52();
};

class C0836fe5c {
public:
    virtual ~C0836fe5c();
    virtual void v2();

private:
    Q0836fe5c m_q;
    S0836fe5c32 m_s32;
    S0836fe5c52 m_s52;
    int m_64;
    int m_68;
};

#endif

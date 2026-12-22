/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN21CHBWindowFunctionBaseD2Ev=0x0924473c _ZN18CHBWindowFunction1D1Ev=0x09242484 _ZTV18CHBWindowFunction1=0x099f01f8 _ZN18CHBWindowFunction2D1Ev=0x092426ec _ZTV18CHBWindowFunction2=0x099f0210 _ZN18CHBWindowFunction3D1Ev=0x09242950 _ZTV18CHBWindowFunction3=0x099f0228 */
#pragma interface

class CHBWindowFunctionBase {
public:
    virtual ~CHBWindowFunctionBase();
};

class CHBWindowRange {
public:
    ~CHBWindowRange()
    {
        m_begin = 0;
        m_end = 0;
    }

private:
    char m_window[12];
    int m_begin;
    int m_end;
};

class CHBWindowFunction1 : public CHBWindowFunctionBase {
public:
    virtual ~CHBWindowFunction1();

private:
    CHBWindowRange m_range;
};

class CHBWindowFunction2 : public CHBWindowFunctionBase {
public:
    virtual ~CHBWindowFunction2();

private:
    CHBWindowRange m_range;
};

class CHBWindowFunction3 : public CHBWindowFunctionBase {
public:
    virtual ~CHBWindowFunction3();

private:
    CHBWindowRange m_range;
};

CHBWindowFunction1::~CHBWindowFunction1()
{
}

CHBWindowFunction2::~CHBWindowFunction2()
{
}

CHBWindowFunction3::~CHBWindowFunction3()
{
}

#ifndef CNAVIGATIONFUNCTIONS_H
#define CNAVIGATIONFUNCTIONS_H

#pragma interface

#include "CHBFunctionMethod.h"
#include "CHBFunctionPropUnclassified.h"
#include "CHBParaBool.h"
#include "CHBParaNumber.h"
#include "CHBParaStream.h"
#include "CHBParaString.h"

enum { INT32_MINIMUM = (int)0x80000000 };

extern const CHBParaNumberInfo uint8Info __asm__("d_09a6ba18");
extern const CHBParaNumberInfo int8Info __asm__("d_09a6ba08");
extern const CHBParaNumberInfo uint16Info __asm__("d_09a6b9f8");
extern const CHBParaNumberInfo int16Info __asm__("d_09a6b9e8");
extern const CHBParaNumberInfo uint32Info __asm__("d_09a6b9d8");
extern const CHBParaNumberInfo int32Info __asm__("d_09a6b9c8");
extern const CHBParaNumberInfo navigationInfo1 __asm__("d_09d106d8");
extern const CHBParaNumberInfo navigationInfo2 __asm__("d_09d106c8");
extern const CHBParaNumberInfo navigationInfo3 __asm__("d_09d106b8");
extern const CHBParaNumberInfo navigationInfo4 __asm__("d_09d106a8");
extern const CHBParaNumberInfo navigationInfo5 __asm__("d_09d10688");
extern const CHBParaNumberInfo navigationInfo6 __asm__("d_09d10678");
extern const CHBParaNumberInfo navigationInfo7 __asm__("d_09d10668");
extern const CHBParaNumberInfo navigationInfo8 __asm__("d_09d10658");
extern const CHBParaNumberInfo navigationInfo9 __asm__("d_09d10648");
extern const CHBParaNumberInfo navigationInfo10 __asm__("d_09d10638");
extern const CHBParaNumberInfo navigationInfo11 __asm__("d_09d10628");
extern const CHBParaNumberInfo navigationInfo12 __asm__("d_09d10618");
extern const CHBParaNumberInfo navigationInfo13 __asm__("d_09d10608");
extern const CHBParaNumberInfo navigationInfo14 __asm__("d_09d105f8");
extern const CHBParaNumberInfo navigationInfo15 __asm__("d_09d105e8");
extern const CHBParaNumberInfo navigationInfo16 __asm__("d_09d105d8");
extern const CHBParaNumberInfo navigationInfo17 __asm__("d_09d105c8");

class CNavigationFunction103 : public CHBFunctionMethod {
public:
    CNavigationFunction103();
    virtual ~CNavigationFunction103();
    virtual void reset();
    virtual void initializeSession(CHBMethodSession *session);
    virtual void resetSession(CHBMethodSession *session);

private:
    CHBParaNumber m_item1;
    CHBParaNumber m_item2;
};

class CNavigationFunction116 : public CHBFunctionPropUnclassified {
public:
    CNavigationFunction116();
    virtual ~CNavigationFunction116();
    virtual void reset();

private:
    CHBParaNumber m_item1;
    CHBParaNumber m_item2;
};

class CNavigationFunction231 : public CHBFunctionPropUnclassified {
public:
    CNavigationFunction231();
    virtual ~CNavigationFunction231();
    virtual void reset();

private:
    CHBParaNumber m_item1;
    CHBParaNumber m_item2;
    CHBParaNumber m_item3;
    CHBParaNumber m_item4;
};

class CNavigationFunction433 : public CHBFunctionPropUnclassified {
public:
    CNavigationFunction433();
    virtual ~CNavigationFunction433();
    virtual void reset();

private:
    CHBParaNumber m_item1;
    CHBParaNumber m_item2;
    CHBParaNumber m_item3;
    CHBParaNumber m_item4;
};

class CNavigationFunction235 : public CHBFunctionPropUnclassified {
public:
    CNavigationFunction235();
    virtual ~CNavigationFunction235();
    virtual void reset();

private:
    CHBParaNumber m_item1;
};

class CNavigationFunction237 : public CHBFunctionPropUnclassified {
public:
    CNavigationFunction237();
    virtual ~CNavigationFunction237();
    virtual void reset();

private:
    CHBParaNumber m_item1;
};

class CNavigationFunction238 : public CHBFunctionPropUnclassified {
public:
    CNavigationFunction238();
    virtual ~CNavigationFunction238();
    virtual void reset();

private:
    CHBParaNumber m_item1;
    CHBParaNumber m_item2;
    CHBParaNumber m_item3;
    CHBParaNumber m_item4;
};

class CNavigationFunction43A : public CHBFunctionPropUnclassified {
public:
    CNavigationFunction43A();
    virtual ~CNavigationFunction43A();
    virtual void reset();

private:
    CHBParaNumber m_item1;
    CHBParaStream m_item2;
};

class CNavigationFunction43B : public CHBFunctionPropUnclassified {
public:
    CNavigationFunction43B();
    virtual ~CNavigationFunction43B();
    virtual void reset();

private:
    CHBParaNumber m_item1;
};

class CNavigationFunction23D : public CHBFunctionMethod {
public:
    CNavigationFunction23D();
    virtual ~CNavigationFunction23D();
    virtual void reset();
    virtual void initializeSession(CHBMethodSession *session);
    virtual void resetSession(CHBMethodSession *session);

private:
    CHBParaNumber m_item1;
};

class CNavigationFunction43F : public CHBFunctionPropUnclassified {
public:
    CNavigationFunction43F();
    virtual ~CNavigationFunction43F();
    virtual void reset();

private:
    CHBParaNumber m_item1;
    CHBParaNumber m_item2;
    CHBParaNumber m_item3;
    CHBParaNumber m_item4;
    CHBParaNumber m_item5;
    CHBParaNumber m_item6;
    CHBParaNumber m_item7;
    CHBParaNumber m_item8;
    CHBParaNumber m_item9;
    CHBParaNumber m_item10;
    CHBParaNumber m_item11;
    CHBParaNumber m_item12;
    CHBParaNumber m_item13;
    CHBParaNumber m_item14;
};

class CNavigationFunctionF31 : public CHBFunctionMethod {
public:
    CNavigationFunctionF31();
    virtual ~CNavigationFunctionF31();
    virtual void reset();
    virtual void initializeSession(CHBMethodSession *session);
    virtual void resetSession(CHBMethodSession *session);

private:
    CHBParaNumber m_item1;
};

class CNavigationFunction440 : public CHBFunctionPropUnclassified {
public:
    CNavigationFunction440();
    virtual ~CNavigationFunction440();
    virtual void reset();

private:
    CHBParaNumber m_item1;
    CHBParaNumber m_item2;
    CHBParaNumber m_item3;
    CHBParaNumber m_item4;
    CHBParaNumber m_item5;
    CHBParaNumber m_item6;
    CHBParaNumber m_item7;
    CHBParaNumber m_item8;
    CHBParaNumber m_item9;
    CHBParaNumber m_item10;
    CHBParaNumber m_item11;
    CHBParaNumber m_item12;
    CHBParaNumber m_item13;
    CHBParaNumber m_item14;
};

class CNavigationFunctionD18 : public CHBFunctionPropUnclassified {
public:
    CNavigationFunctionD18();
    virtual ~CNavigationFunctionD18();
    virtual void reset();

private:
    CHBParaNumber m_item1;
    CHBParaNumber m_item2;
    CHBParaNumber m_item3;
    CHBParaNumber m_item4;
};

class CNavigationFunctionC42 : public CHBFunctionPropUnclassified {
public:
    CNavigationFunctionC42();
    virtual ~CNavigationFunctionC42();
    virtual void reset();

private:
    CHBParaNumber m_item1;
    CHBParaNumber m_item2;
    CHBParaNumber m_item3;
    CHBParaNumber m_item4;
    CHBParaNumber m_item5;
    CHBParaNumber m_item6;
    CHBParaNumber m_item7;
    CHBParaNumber m_item8;
    CHBParaNumber m_item9;
    CHBParaNumber m_item10;
    CHBParaNumber m_item11;
};

class CNavigationFunctionC43 : public CHBFunctionPropUnclassified {
public:
    CNavigationFunctionC43();
    virtual ~CNavigationFunctionC43();
    virtual void reset();

private:
    CHBParaNumber m_item1;
};

class CNavigationFunction243 : public CHBFunctionPropUnclassified {
public:
    CNavigationFunction243();
    virtual ~CNavigationFunction243();
    virtual void reset();

private:
    CHBParaNumber m_item1;
    CHBParaNumber m_item2;
    CHBParaNumber m_item3;
    CHBParaNumber m_item4;
    CHBParaNumber m_item5;
};

class CNavigationFunction444 : public CHBFunctionMethod {
public:
    CNavigationFunction444();
    virtual ~CNavigationFunction444();
    virtual void reset();
    virtual void initializeSession(CHBMethodSession *session);
    virtual void resetSession(CHBMethodSession *session);

private:
    CHBParaStream m_item1;
};

class CNavigationFunctionF45 : public CHBFunctionMethod {
public:
    CNavigationFunctionF45();
    virtual ~CNavigationFunctionF45();
    virtual void reset();
    virtual void initializeSession(CHBMethodSession *session);
    virtual void resetSession(CHBMethodSession *session);

private:
    CHBParaStream m_item1;
    CHBParaStream m_item2;
};

class CNavigationFunctionF46 : public CHBFunctionPropUnclassified {
public:
    CNavigationFunctionF46();
    virtual ~CNavigationFunctionF46();
    virtual void reset();

private:
    CHBParaNumber m_item1;
    CHBParaNumber m_item2;
    CHBParaNumber m_item3;
    CHBParaNumber m_item4;
    CHBParaBool m_item5;
    CHBParaNumber m_item6;
    CHBParaNumber m_item7;
    CHBParaNumber m_item8;
    CHBParaNumber m_item9;
    CHBParaStream m_item10;
};

class CNavigationFunctionF47 : public CHBFunctionPropUnclassified {
public:
    CNavigationFunctionF47();
    virtual ~CNavigationFunctionF47();
    virtual void reset();

private:
    CHBParaNumber m_item1;
};

class CNavigationFunction450 : public CHBFunctionMethod {
public:
    CNavigationFunction450();
    virtual ~CNavigationFunction450();
    virtual void reset();
    virtual void initializeSession(CHBMethodSession *session) __asm__("FUN_08dfc904");
    virtual void resetSession(CHBMethodSession *session);

    int setResult0(unsigned long long id, const CHBString &value) __asm__("FUN_08dfcaf4");

private:
    CHBParaNumber m_item1;
    CHBParaNumber m_item2;
    CHBParaString m_item3;
};

class CNavigationFunction251 : public CHBFunctionMethod {
public:
    CNavigationFunction251();
    virtual ~CNavigationFunction251();
    virtual void reset();
    virtual void initializeSession(CHBMethodSession *session) __asm__("FUN_08dfcdd4");
    virtual void resetSession(CHBMethodSession *session);

    int setResult0(unsigned long long id, const CHBMessageStream &value) __asm__("FUN_08dfcfa8");

private:
    CHBParaNumber m_item1;
    CHBParaStream m_item2;
    CHBParaStream m_item3;
};

class CNavigationFunction452 : public CHBFunctionMethod {
public:
    CNavigationFunction452();
    virtual ~CNavigationFunction452();
    virtual void reset();
    virtual void initializeSession(CHBMethodSession *session) __asm__("FUN_08dfd254");
    virtual void resetSession(CHBMethodSession *session);

    int setResult0(unsigned long long id, const CHBMessageStream &value) __asm__("FUN_08dfd3e8");

private:
    CHBParaNumber m_item1;
    CHBParaStream m_item2;
};

class CNavigationFunction253 : public CHBFunctionMethod {
public:
    CNavigationFunction253();
    virtual ~CNavigationFunction253();
    virtual void reset();
    virtual void initializeSession(CHBMethodSession *session) __asm__("FUN_08dfd718");
    virtual void resetSession(CHBMethodSession *session);

    int setResult0(unsigned long long id, unsigned value) __asm__("FUN_08dfd988");
    int setResult1(unsigned long long id, int value) __asm__("FUN_08dfda38");

private:
    CHBParaNumber m_item1;
    CHBParaStream m_item2;
    CHBParaNumber m_item3;
    CHBParaBool m_item4;
};

class CNavigationFunction254 : public CHBFunctionMethod {
public:
    CNavigationFunction254();
    virtual ~CNavigationFunction254();
    virtual void reset();
    virtual void initializeSession(CHBMethodSession *session) __asm__("FUN_08dfdd9c");
    virtual void resetSession(CHBMethodSession *session);

    int setResult0(unsigned long long id, unsigned char value) __asm__("FUN_08dfe09c");
    int setResult1(unsigned long long id, int value) __asm__("FUN_08dfe14c");
    int setResult2(unsigned long long id, const CHBMessageStream &value) __asm__("FUN_08dfe1fc");

private:
    CHBParaNumber m_item1;
    CHBParaStream m_item2;
    CHBParaNumber m_item3;
    CHBParaNumber m_item4;
    CHBParaStream m_item5;
};

class CNavigationFunction255 : public CHBFunctionMethod {
public:
    CNavigationFunction255();
    virtual ~CNavigationFunction255();
    virtual void reset();
    virtual void initializeSession(CHBMethodSession *session) __asm__("FUN_08dfe5ac");
    virtual void resetSession(CHBMethodSession *session);

    int setResult0(unsigned long long id, const CHBString &value) __asm__("FUN_08dfe8c0");
    int setResult1(unsigned long long id, const CHBString &value) __asm__("FUN_08dfe96c");
    int setResult2(unsigned long long id, int value) __asm__("FUN_08dfea18");

private:
    CHBParaNumber m_item1;
    CHBParaStream m_item2;
    CHBParaString m_item3;
    CHBParaString m_item4;
    CHBParaBool m_item5;
};

class CNavigationFunction456 : public CHBFunctionMethod {
public:
    CNavigationFunction456();
    virtual ~CNavigationFunction456();
    virtual void reset();
    virtual void initializeSession(CHBMethodSession *session) __asm__("FUN_08dfecf8");
    virtual void resetSession(CHBMethodSession *session);

    int setResult0(unsigned long long id, const CHBMessageStream &value) __asm__("FUN_08dfeecc");

private:
    CHBParaNumber m_item1;
    CHBParaStream m_item2;
    CHBParaStream m_item3;
};

class CNavigationFunctionF52 : public CHBFunctionMethod {
public:
    CNavigationFunctionF52();
    virtual ~CNavigationFunctionF52();
    virtual void reset();
    virtual void initializeSession(CHBMethodSession *session);
    virtual void resetSession(CHBMethodSession *session);

private:
    CHBParaStream m_item1;
    CHBParaBool m_item2;
};

class CNavigationFunctionF56 : public CHBFunctionPropUnclassified {
public:
    CNavigationFunctionF56();
    virtual ~CNavigationFunctionF56();
    virtual void reset();

private:
    CHBParaNumber m_item1;
    CHBParaNumber m_item2;
    CHBParaNumber m_item3;
    CHBParaNumber m_item4;
    CHBParaStream m_item5;
};

class CNavigationFunction260 : public CHBFunctionMethod {
public:
    CNavigationFunction260();
    virtual ~CNavigationFunction260();
    virtual void reset();
    virtual void initializeSession(CHBMethodSession *session) __asm__("FUN_08dff990");
    virtual void resetSession(CHBMethodSession *session);

    int setResult0(unsigned long long id, unsigned short value) __asm__("FUN_08dffb70");

private:
    CHBParaNumber m_item1;
    CHBParaStream m_item2;
    CHBParaNumber m_item3;
};

class CNavigationFunctionF60 : public CHBFunctionMethod {
public:
    CNavigationFunctionF60();
    virtual ~CNavigationFunctionF60();
    virtual void reset();
    virtual void initializeSession(CHBMethodSession *session) __asm__("FUN_08dfff38");
    virtual void resetSession(CHBMethodSession *session);

private:
    CHBParaNumber m_item1;
    CHBParaNumber m_item2;
    CHBParaNumber m_item3;
    CHBParaString m_item4;
    CHBParaStream m_item5;
    CHBParaNumber m_item6;
};

#endif

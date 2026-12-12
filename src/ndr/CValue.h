#ifndef NDR_CVALUE_H
#define NDR_CVALUE_H

#pragma interface

class CValue {
public:
    CValue() __asm__("FUN_08048910");
    CValue(const char *s) __asm__("FUN_08048254");
    CValue(int v) __asm__("FUN_080484b4");
    virtual ~CValue();
    virtual void v2() __asm__("FUN_08046dcc");
    virtual void v3() __asm__("FUN_08046de0");
    virtual void *data() __asm__("FUN_080469f2");
    virtual void *payload() __asm__("FUN_080469d0");
    virtual int size() __asm__("FUN_08046df4");
    virtual void v7() __asm__("FUN_08046a02");
    virtual int type() __asm__("FUN_08046e0c");
    virtual void v9() __asm__("FUN_08046e24");
    virtual void v10() __asm__("FUN_080477b8");
    virtual void v11() __asm__("FUN_08046e40");
    virtual void v12() __asm__("FUN_080471f4");
    virtual void v13() __asm__("FUN_08047560");
    virtual void append(int key, const CValue &v) __asm__("FUN_08047e18");
    virtual void setType(short type) __asm__("FUN_08047de8");
    virtual void v16() __asm__("FUN_08047cdc");
    virtual void v17() __asm__("FUN_08047c54");
    virtual void v18() __asm__("FUN_08048674");
    virtual void v19() __asm__("FUN_080485f4");
    virtual void v20() __asm__("FUN_08048574");
    virtual void v21() __asm__("FUN_080484f4");
    virtual void v22() __asm__("FUN_08048474");
    virtual void v23() __asm__("FUN_080483f4");
    virtual void v24() __asm__("FUN_08048374");
    virtual void v25() __asm__("FUN_080482f4");
    virtual void v26() __asm__("FUN_080482b0");
    virtual void v27() __asm__("FUN_08048214");
    virtual void v28() __asm__("FUN_080481d4");
    virtual void v29() __asm__("FUN_08047f74");
    virtual void v30() __asm__("FUN_08046abc");
    virtual void v31() __asm__("FUN_08046ace");
    virtual void v32() __asm__("FUN_08046ae0");
    virtual void v33() __asm__("FUN_08046af2");
    virtual void v34() __asm__("FUN_08046b04");
    virtual void v35() __asm__("FUN_08046b14");
    virtual void v36() __asm__("FUN_08046ba0");
    virtual void v37() __asm__("FUN_08046c34");
    virtual void v38() __asm__("FUN_08046cf8");
    virtual void v39() __asm__("FUN_080478c8");
    virtual void v40() __asm__("FUN_080472b0");
    virtual void v41() __asm__("FUN_080472ca");
    virtual void v42() __asm__("FUN_08047308");
    virtual void v43() __asm__("FUN_08047434");
    virtual void v44() __asm__("FUN_080479e0");
    CValue &operator=(const CValue &v) __asm__("FUN_08047248");

    void *mData;
    int mSize;
    int mCount;
};

#endif

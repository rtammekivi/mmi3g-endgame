#ifndef CMOSTSETTINGS_H
#define CMOSTSETTINGS_H

#pragma interface

class CMostDevice;
class CMostConnection;

class CMostSettings {
public:
    virtual int value0();
    virtual int value1();
    virtual int value2();
    virtual int value3();
    virtual int value4();
    virtual int value5();
    virtual int value6();
    virtual int value7();
    virtual int value8();
    virtual int value9();
    virtual int value10();
    virtual int value11();
    virtual int value12();
    virtual int value13();
    virtual int value14();
    virtual int value15();
    virtual int value16();
    virtual int value17();
    virtual int value18();
    virtual int value19();
    virtual int value20();
    virtual int value21();
    virtual int value22();
    virtual int value23();
    virtual int value24();
};

CMostSettings *getMostSettings() __asm__("FUN_0855666c");
CMostConnection *openMostConnection(CMostDevice *device, int a, int b, int c, int d, int e, int f, int g, int h, int i,
                                    int j, int k, int l, int m, int n, int o, int p, int q, int r, int s, int t)
    __asm__("FUN_08c59334");

#endif

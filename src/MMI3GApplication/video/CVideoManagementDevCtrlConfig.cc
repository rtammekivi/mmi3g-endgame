/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceConfig __asm__("d_09cdbeb4");
extern const char msgOpenName[] __asm__("s_09510970");
int readConfig(const void *table, const void *key, int *value) __asm__("FUN_0807c07c");
void *openStore(const char *name) __asm__("FUN_0847dc20");
void closeStore(void *store) __asm__("FUN_0847dc64");

class CVideoManagementDevCtrlConfig {
public:
    void *load0() __asm__("FUN_084282b8");
    void *load1() __asm__("FUN_0842836c");
    void *load2() __asm__("FUN_08428420");
    void *load3() __asm__("FUN_084284d4");
    void *load4() __asm__("FUN_08428588");
    void *load5() __asm__("FUN_0842863c");
    void *load6() __asm__("FUN_084286f0");
    void *loadSigned0() __asm__("FUN_08428048");
    void *loadSigned1() __asm__("FUN_08428118");
    void *loadSigned2() __asm__("FUN_084281e8");
};

extern const char table0[] __asm__("d_09cdbaa4");
extern const char keyA0[] __asm__("d_09cdba94");
extern const char keyB0[] __asm__("d_09cdba84");
extern const char msg0[] __asm__("s_09510c30");
void store0(void *store, const unsigned char &a, const unsigned char &b) __asm__("FUN_0847e140");

extern const char table1[] __asm__("d_09cdba68");
extern const char keyA1[] __asm__("d_09cdba58");
extern const char keyB1[] __asm__("d_09cdba48");
extern const char msg1[] __asm__("s_09510c60");
void store1(void *store, const unsigned char &a, const unsigned char &b) __asm__("FUN_0847e1d4");

extern const char table2[] __asm__("d_09cdba2c");
extern const char keyA2[] __asm__("d_09cdba1c");
extern const char keyB2[] __asm__("d_09cdba0c");
extern const char msg2[] __asm__("s_09510c90");
void store2(void *store, const unsigned char &a, const unsigned char &b) __asm__("FUN_0847def0");

extern const char table3[] __asm__("d_09cdb9f0");
extern const char keyA3[] __asm__("d_09cdb9e0");
extern const char keyB3[] __asm__("d_09cdb9d0");
extern const char msg3[] __asm__("s_09510cbc");
void store3(void *store, const unsigned char &a, const unsigned char &b) __asm__("FUN_0847df34");

extern const char table4[] __asm__("d_09cdb9b4");
extern const char keyA4[] __asm__("d_09cdb9a4");
extern const char keyB4[] __asm__("d_09cdb994");
extern const char msg4[] __asm__("s_09510ce4");
void store4(void *store, const unsigned char &a, const unsigned char &b) __asm__("FUN_0847df78");

extern const char table5[] __asm__("d_09cdb978");
extern const char keyA5[] __asm__("d_09cdb968");
extern const char keyB5[] __asm__("d_09cdb958");
extern const char msg5[] __asm__("s_09510d0c");
void store5(void *store, const unsigned char &a, const unsigned char &b) __asm__("FUN_0847dfbc");

extern const char table6[] __asm__("d_09cdbe98");
extern const char keyA6[] __asm__("d_09cdbe88");
extern const char keyB6[] __asm__("d_09cdbe78");
extern const char msg6[] __asm__("s_09510d30");
void store6(void *store, const unsigned char &a, const unsigned char &b) __asm__("FUN_0847deac");

void *CVideoManagementDevCtrlConfig::load0()
{
    CHBTrace trace(&traceConfig);
    int a = -1;
    int b = -1;
    readConfig(table0, keyA0, &a);
    readConfig(table0, keyB0, &b);
    void *handle = openStore(msgOpenName);
    if (handle) {
        trace.info(msg0, a, b);
        store0(handle, (unsigned char)a, (unsigned char)b);
        closeStore(handle);
    }
    return this;
}

void *CVideoManagementDevCtrlConfig::load1()
{
    CHBTrace trace(&traceConfig);
    int a = -1;
    int b = -1;
    readConfig(table1, keyA1, &a);
    readConfig(table1, keyB1, &b);
    void *handle = openStore(msgOpenName);
    if (handle) {
        trace.info(msg1, a, b);
        store1(handle, (unsigned char)a, (unsigned char)b);
        closeStore(handle);
    }
    return this;
}

void *CVideoManagementDevCtrlConfig::load2()
{
    CHBTrace trace(&traceConfig);
    int a = -1;
    int b = -1;
    readConfig(table2, keyA2, &a);
    readConfig(table2, keyB2, &b);
    void *handle = openStore(msgOpenName);
    if (handle) {
        trace.info(msg2, a, b);
        store2(handle, (unsigned char)a, (unsigned char)b);
        closeStore(handle);
    }
    return this;
}

void *CVideoManagementDevCtrlConfig::load3()
{
    CHBTrace trace(&traceConfig);
    int a = -1;
    int b = -1;
    readConfig(table3, keyA3, &a);
    readConfig(table3, keyB3, &b);
    void *handle = openStore(msgOpenName);
    if (handle) {
        trace.info(msg3, a, b);
        store3(handle, (unsigned char)a, (unsigned char)b);
        closeStore(handle);
    }
    return this;
}

void *CVideoManagementDevCtrlConfig::load4()
{
    CHBTrace trace(&traceConfig);
    int a = -1;
    int b = -1;
    readConfig(table4, keyA4, &a);
    readConfig(table4, keyB4, &b);
    void *handle = openStore(msgOpenName);
    if (handle) {
        trace.info(msg4, a, b);
        store4(handle, (unsigned char)a, (unsigned char)b);
        closeStore(handle);
    }
    return this;
}

void *CVideoManagementDevCtrlConfig::load5()
{
    CHBTrace trace(&traceConfig);
    int a = -1;
    int b = -1;
    readConfig(table5, keyA5, &a);
    readConfig(table5, keyB5, &b);
    void *handle = openStore(msgOpenName);
    if (handle) {
        trace.info(msg5, a, b);
        store5(handle, (unsigned char)a, (unsigned char)b);
        closeStore(handle);
    }
    return this;
}

void *CVideoManagementDevCtrlConfig::load6()
{
    CHBTrace trace(&traceConfig);
    int a = -1;
    int b = -1;
    readConfig(table6, keyA6, &a);
    readConfig(table6, keyB6, &b);
    void *handle = openStore(msgOpenName);
    if (handle) {
        trace.info(msg6, a, b);
        store6(handle, (unsigned char)a, (unsigned char)b);
        closeStore(handle);
    }
    return this;
}

extern const char tableS0[] __asm__("d_09cdbb88");
extern const char keyAS0[] __asm__("d_09cdbb78");
extern const char keyBS0[] __asm__("d_09cdbb68");
extern const char keyCS0[] __asm__("d_09cdbb58");
extern const char msgS0[] __asm__("s_09510b9c");
void storeS0(void *store, const unsigned char &a, const unsigned char &b, signed char c) __asm__("FUN_0847e050");

extern const char tableS1[] __asm__("d_09cdbb3c");
extern const char keyAS1[] __asm__("d_09cdbb2c");
extern const char keyBS1[] __asm__("d_09cdbb1c");
extern const char keyCS1[] __asm__("d_09cdbb0c");
extern const char msgS1[] __asm__("s_09510bd0");
void storeS1(void *store, const unsigned char &a, const unsigned char &b, signed char c) __asm__("FUN_0847e0a0");

extern const char tableS2[] __asm__("d_09cdbaf0");
extern const char keyAS2[] __asm__("d_09cdbae0");
extern const char keyBS2[] __asm__("d_09cdbad0");
extern const char keyCS2[] __asm__("d_09cdbac0");
extern const char msgS2[] __asm__("s_09510c00");
void storeS2(void *store, const unsigned char &a, const unsigned char &b, signed char c) __asm__("FUN_0847e0f0");

void *CVideoManagementDevCtrlConfig::loadSigned0()
{
    CHBTrace trace(&traceConfig);
    int a = -1;
    int b = -1;
    int c = -1;
    readConfig(tableS0, keyAS0, &a);
    readConfig(tableS0, keyBS0, &b);
    readConfig(tableS0, keyCS0, &c);
    void *handle = openStore(msgOpenName);
    if (handle) {
        trace.info(msgS0, a, b, c);
        storeS0(handle, (unsigned char)a, (unsigned char)b, c);
        closeStore(handle);
    }
    return this;
}

void *CVideoManagementDevCtrlConfig::loadSigned1()
{
    CHBTrace trace(&traceConfig);
    int a = -1;
    int b = -1;
    int c = -1;
    readConfig(tableS1, keyAS1, &a);
    readConfig(tableS1, keyBS1, &b);
    readConfig(tableS1, keyCS1, &c);
    void *handle = openStore(msgOpenName);
    if (handle) {
        trace.info(msgS1, a, b, c);
        storeS1(handle, (unsigned char)a, (unsigned char)b, c);
        closeStore(handle);
    }
    return this;
}

void *CVideoManagementDevCtrlConfig::loadSigned2()
{
    CHBTrace trace(&traceConfig);
    int a = -1;
    int b = -1;
    int c = -1;
    readConfig(tableS2, keyAS2, &a);
    readConfig(tableS2, keyBS2, &b);
    readConfig(tableS2, keyCS2, &c);
    void *handle = openStore(msgOpenName);
    if (handle) {
        trace.info(msgS2, a, b, c);
        storeS2(handle, (unsigned char)a, (unsigned char)b, c);
        closeStore(handle);
    }
    return this;
}

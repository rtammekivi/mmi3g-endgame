/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CBTResGate {
public:
    int isSet(int n) __asm__("FUN_0809b520");
    void release(int n) __asm__("FUN_0809b566");
};

void *resGet_0809b988(char *p) __asm__("FUN_0809b988");
void *resGet_0809d088(char *p) __asm__("FUN_0809d088");
void *resGet_0809d2f4(char *p) __asm__("FUN_0809d2f4");
void *resGet_0809e690(char *p) __asm__("FUN_0809e690");
void *resGet_08c57c08(char *p) __asm__("FUN_08c57c08");

void *devRes_08f85000(char *self) __asm__("FUN_08f85000");
void *devRes_08f85000(char *self)
{
    void *p = resGet_0809d088(self + 0x238);
    CBTResGate *gate = (CBTResGate *)(self + 0x14c);
    if (!gate->isSet(1) && p)
        gate->release(1);
    return p;
}

void *devRes_08f85058(char *self) __asm__("FUN_08f85058");
void *devRes_08f85058(char *self)
{
    void *p = resGet_0809b988(self + 0x1f4);
    CBTResGate *gate = (CBTResGate *)(self + 0x14c);
    if (!gate->isSet(2) && p)
        gate->release(2);
    return p;
}

void *devRes_08f850b0(char *self) __asm__("FUN_08f850b0");
void *devRes_08f850b0(char *self)
{
    void *p = resGet_0809b988(self + 0x1b0);
    CBTResGate *gate = (CBTResGate *)(self + 0x14c);
    if (!gate->isSet(3) && p)
        gate->release(3);
    return p;
}

void *devRes_08f85108(char *self) __asm__("FUN_08f85108");
void *devRes_08f85108(char *self)
{
    void *p = resGet_0809d088(self + 0x1c8);
    CBTResGate *gate = (CBTResGate *)(self + 0x14c);
    if (!gate->isSet(0) && p)
        gate->release(0);
    return p;
}

void *devRes_08f85160(char *self) __asm__("FUN_08f85160");
void *devRes_08f85160(char *self)
{
    void *p = resGet_0809d088(self + 0x1b0);
    CBTResGate *gate = (CBTResGate *)(self + 0x14c);
    if (!gate->isSet(1) && p)
        gate->release(1);
    return p;
}

void *devRes_08f851b8(char *self) __asm__("FUN_08f851b8");
void *devRes_08f851b8(char *self)
{
    void *p = resGet_0809b988(self + 0x1e0);
    CBTResGate *gate = (CBTResGate *)(self + 0x14c);
    if (!gate->isSet(0) && p)
        gate->release(0);
    return p;
}

void *devRes_08f85210(char *self) __asm__("FUN_08f85210");
void *devRes_08f85210(char *self)
{
    void *p = resGet_0809b988(self + 0x1e0);
    CBTResGate *gate = (CBTResGate *)(self + 0x14c);
    if (!gate->isSet(0) && p)
        gate->release(0);
    return p;
}

void *devRes_08f85268(char *self) __asm__("FUN_08f85268");
void *devRes_08f85268(char *self)
{
    void *p = resGet_0809d2f4(self + 0x1b0);
    CBTResGate *gate = (CBTResGate *)(self + 0x14c);
    if (!gate->isSet(0) && p)
        gate->release(0);
    return p;
}

void *devRes_08f852c0(char *self) __asm__("FUN_08f852c0");
void *devRes_08f852c0(char *self)
{
    void *p = resGet_0809b988(self + 0x1f8);
    CBTResGate *gate = (CBTResGate *)(self + 0x14c);
    if (!gate->isSet(1) && p)
        gate->release(1);
    return p;
}

void *devRes_08f8535c(char *self) __asm__("FUN_08f8535c");
void *devRes_08f8535c(char *self)
{
    void *p = resGet_0809b988(self + 0x1e0);
    CBTResGate *gate = (CBTResGate *)(self + 0x14c);
    if (!gate->isSet(0) && p)
        gate->release(0);
    return p;
}

void *devRes_08f853b4(char *self) __asm__("FUN_08f853b4");
void *devRes_08f853b4(char *self)
{
    void *p = resGet_08c57c08(self + 0x224);
    CBTResGate *gate = (CBTResGate *)(self + 0x14c);
    if (!gate->isSet(1) && p)
        gate->release(1);
    return p;
}

void *devRes_08f8540c(char *self) __asm__("FUN_08f8540c");
void *devRes_08f8540c(char *self)
{
    void *p = resGet_0809b988(self + 0x1e0);
    CBTResGate *gate = (CBTResGate *)(self + 0x14c);
    if (!gate->isSet(0) && p)
        gate->release(0);
    return p;
}

void *devRes_08f85464(char *self) __asm__("FUN_08f85464");
void *devRes_08f85464(char *self)
{
    void *p = resGet_0809d2f4(self + 0x224);
    CBTResGate *gate = (CBTResGate *)(self + 0x14c);
    if (!gate->isSet(1) && p)
        gate->release(1);
    return p;
}

void *devRes_08f854bc(char *self) __asm__("FUN_08f854bc");
void *devRes_08f854bc(char *self)
{
    void *p = resGet_0809d2f4(self + 0x1b0);
    CBTResGate *gate = (CBTResGate *)(self + 0x14c);
    if (!gate->isSet(0) && p)
        gate->release(0);
    return p;
}

void *devRes_08f85514(char *self) __asm__("FUN_08f85514");
void *devRes_08f85514(char *self)
{
    void *p = resGet_0809b988(self + 0x1e0);
    CBTResGate *gate = (CBTResGate *)(self + 0x14c);
    if (!gate->isSet(0) && p)
        gate->release(0);
    return p;
}

void *devRes_08f8556c(char *self) __asm__("FUN_08f8556c");
void *devRes_08f8556c(char *self)
{
    void *p = resGet_0809e690(self + 0x224);
    CBTResGate *gate = (CBTResGate *)(self + 0x14c);
    if (!gate->isSet(1) && p)
        gate->release(1);
    return p;
}

void *resGet3_08c58710(char *p, int a, int b) __asm__("FUN_08c58710");

void *devRes_08f85318(char *self, int a) __asm__("FUN_08f85318");
void *devRes_08f85318(char *self, int a)
{
    void *p = resGet3_08c58710(self + 0x23c, a, 0);
    if (p)
        ((CBTResGate *)(self + 0x14c))->release(2);
    return p;
}

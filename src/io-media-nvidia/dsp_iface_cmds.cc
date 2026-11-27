/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct DspIface {
    char pad[184];
    void *dsp;
};

struct DspCmd {
    int cmd;
    int x4;
    int x8;
    int x12;
    int arg;
};

int dsp_iface_send(DspIface *d, DspCmd *c) __asm__("FUN_08142520");

int dsp_iface_true(DspIface *d) __asm__("FUN_081423c0");
int dsp_iface_true(DspIface *d)
{
    return 1;
}

int dsp_iface_cmd0(DspIface *d, int arg) __asm__("FUN_081423e0");
int dsp_iface_cmd0(DspIface *d, int arg)
{
    DspCmd c;
    c.x4 = 0;
    c.x12 = 1;
    c.cmd = 0;
    c.arg = arg;
    return dsp_iface_send(d, &c);
}

int dsp_iface_cmd1(DspIface *d, int arg) __asm__("FUN_08142420");
int dsp_iface_cmd1(DspIface *d, int arg)
{
    DspCmd c;
    c.x4 = 0;
    c.x12 = 1;
    c.cmd = 1;
    c.arg = arg;
    return dsp_iface_send(d, &c);
}

int dsp_iface_cmd2(DspIface *d, int *out) __asm__("FUN_08142460");
int dsp_iface_cmd2(DspIface *d, int *out)
{
    DspCmd c;
    c.x4 = 0;
    c.x12 = 1;
    c.cmd = 2;
    int r = dsp_iface_send(d, &c);
    *out = c.x12;
    return r;
}

int dsp_iface_cmd3(DspIface *d) __asm__("FUN_081424a0");
int dsp_iface_cmd3(DspIface *d)
{
    DspCmd c;
    c.x4 = 0;
    c.x12 = 1;
    c.cmd = 3;
    return dsp_iface_send(d, &c);
}

int dsp_iface_cmd4(DspIface *d) __asm__("FUN_081424e0");
int dsp_iface_cmd4(DspIface *d)
{
    DspCmd c;
    c.x4 = 0;
    c.x12 = 1;
    c.cmd = 4;
    return dsp_iface_send(d, &c);
}

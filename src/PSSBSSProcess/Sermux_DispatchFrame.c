/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SermuxChan {
    char pad0[0x60];
    unsigned int dlci;
    int state;
};

struct SermuxFrame {
    int state;
    int f4;
    unsigned char buf[0xbc];
    unsigned char *wp;
    unsigned char dlci;
    unsigned int len;
    unsigned int left;
};

struct Sermux {
    void *owner;
    struct SermuxChan *chan[5];
    char pad18[0x20 - 0x18];
    struct SermuxFrame rx;
    char link[0x234 - 0xf4];
    unsigned int errors;
};

void SermuxChan_Receive(struct SermuxChan *ch, unsigned char *buf, unsigned int len) __asm__("FUN_0815d63c");
void SermuxLink_Receive(void *link, unsigned char *buf, unsigned int len) __asm__("d_0815e266+2");

void Sermux_DispatchFrame(struct Sermux *m, unsigned int dlci, unsigned char *buf, unsigned int len) __asm__("FUN_0815ce48");

void Sermux_DispatchFrame(struct Sermux *m, unsigned int dlci, unsigned char *buf, unsigned int len)
{
    unsigned char *p = buf;
    int found = 0;
    unsigned int i = 0;
    unsigned char ctrl;

    do {
        i++;
        if (m->chan[i] != 0 && m->chan[i]->dlci == dlci)
            found = 1;
    } while (i <= 3 && !found);
    if (dlci > 61 || (dlci != 0 && !found))
        return;
    p++;
    ctrl = *p & 0xef;
    if (dlci != 0 && ctrl == 0xef) {
        if (m->chan[i]->state == 5)
            SermuxChan_Receive(m->chan[i], buf, len);
    } else if (ctrl == 0x63 || ctrl == 0x0f || ctrl == 0xef || ctrl == 0x2f || ctrl == 0x43)
        SermuxLink_Receive(m->link, buf, len);
}


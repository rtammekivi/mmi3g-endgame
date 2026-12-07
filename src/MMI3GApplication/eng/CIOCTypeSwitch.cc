/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct MSG08903bec { char pad[20]; int type; };
extern const CHBTraceInfo info08903bec __asm__("d_09d03508");
extern const char x0_08903bec[] __asm__("s_096bd42c");
extern const char x1_08903bec[] __asm__("s_096bd440");
extern const char x2_08903bec[] __asm__("s_096bd458");
extern const char x3_08903bec[] __asm__("s_096bd468");
void c08903b6c(char *) __asm__("FUN_08903b6c");
void c08903ab0(char *) __asm__("FUN_08903ab0");
void c08903b08(char *, MSG08903bec *) __asm__("FUN_08903b08");
void h08903bec(char *self, MSG08903bec *m) __asm__("FUN_08903bec");
void h08903bec(char *self, MSG08903bec *m)
{
    CHBTrace trace(&info08903bec);
    switch (m->type) {
    case 11:
        trace.info(x0_08903bec);
        c08903b6c(self);
        break;
    case 12:
        trace.info(x1_08903bec);
        c08903ab0(self);
        break;
    case 1:
        trace.info(x2_08903bec);
        c08903b08(self, m);
        break;
    default:
        trace.warning(x3_08903bec, m->type);
        break;
    }
}

struct MSG089046b4 { char pad[20]; int type; };
extern const CHBTraceInfo info089046b4 __asm__("d_09d03598");
extern const char x0_089046b4[] __asm__("s_096bdda8");
extern const char x1_089046b4[] __asm__("s_096bddbc");
extern const char x2_089046b4[] __asm__("s_096bddd4");
extern const char x3_089046b4[] __asm__("s_096bdde4");
void c08904634(char *) __asm__("FUN_08904634");
void c08904548(char *) __asm__("FUN_08904548");
void c089045a0(char *, MSG089046b4 *) __asm__("FUN_089045a0");
void h089046b4(char *self, MSG089046b4 *m) __asm__("FUN_089046b4");
void h089046b4(char *self, MSG089046b4 *m)
{
    CHBTrace trace(&info089046b4);
    switch (m->type) {
    case 11:
        trace.info(x0_089046b4);
        c08904634(self);
        break;
    case 12:
        trace.info(x1_089046b4);
        c08904548(self);
        break;
    case 1:
        trace.info(x2_089046b4);
        c089045a0(self, m);
        break;
    default:
        trace.warning(x3_089046b4, m->type);
        break;
    }
}

struct MSG0890557c { char pad[20]; int type; };
extern const CHBTraceInfo info0890557c __asm__("d_09d03634");
extern const char x0_0890557c[] __asm__("s_096be840");
extern const char x1_0890557c[] __asm__("s_096be854");
extern const char x2_0890557c[] __asm__("s_096be86c");
extern const char x3_0890557c[] __asm__("s_096be87c");
void c08904fe4(char *) __asm__("FUN_08904fe4");
void c08904f8c(char *) __asm__("FUN_08904f8c");
void c08905348(char *, MSG0890557c *, int) __asm__("FUN_08905348");
void c089054f0(char *, MSG0890557c *) __asm__("FUN_089054f0");
void h0890557c(char *self, MSG0890557c *m) __asm__("FUN_0890557c");
void h0890557c(char *self, MSG0890557c *m)
{
    CHBTrace trace(&info0890557c);
    switch (m->type) {
    case 11:
        trace.info(x0_0890557c);
        c08904fe4(self);
        break;
    case 12:
        trace.info(x1_0890557c);
        c08904f8c(self);
        break;
    case 1:
        trace.info(x2_0890557c);
        c08905348(self, m, 0);
        break;
    default:
        trace.warning(x3_0890557c, m->type);
        c089054f0(self, m);
        break;
    }
}

struct MSG089075e4 { char pad[20]; int type; };
extern const CHBTraceInfo info089075e4 __asm__("d_09d03748");
extern const char x0_089075e4[] __asm__("s_096bf7c0");
extern const char x1_089075e4[] __asm__("s_096bf7d4");
extern const char x2_089075e4[] __asm__("s_096bf7ec");
extern const char x3_089075e4[] __asm__("s_096bf7fc");
extern const char x4_089075e4[] __asm__("s_096bf808");
void c0890756c(char *) __asm__("FUN_0890756c");
void c08905af8(char *) __asm__("FUN_08905af8");
void c08905b9c(char *) __asm__("FUN_08905b9c");
void c0890748c(char *, MSG089075e4 *) __asm__("FUN_0890748c");
void c089073c4(char *, MSG089075e4 *) __asm__("FUN_089073c4");
void h089075e4(char *self, MSG089075e4 *m) __asm__("FUN_089075e4");
void h089075e4(char *self, MSG089075e4 *m)
{
    CHBTrace trace(&info089075e4);
    switch (m->type) {
    case 11:
        trace.info(x0_089075e4);
        c0890756c(self);
        break;
    case 12:
        trace.info(x1_089075e4);
        c08905af8(self);
        break;
    case 1:
        trace.info(x2_089075e4);
        trace.info(x3_089075e4);
        c08905b9c(self);
        c0890748c(self, m);
        break;
    default:
        trace.warning(x4_089075e4, m->type);
        trace.info(x3_089075e4);
        c08905b9c(self);
        c089073c4(self, m);
        break;
    }
}

struct MSG0890935c { char pad[20]; int type; };
extern const CHBTraceInfo info0890935c __asm__("d_09d03850");
extern const char x0_0890935c[] __asm__("s_096c0830");
extern const char x1_0890935c[] __asm__("s_096c0844");
extern const char x2_0890935c[] __asm__("s_096c085c");
extern const char x3_0890935c[] __asm__("s_096c086c");
extern const char x4_0890935c[] __asm__("s_096c0878");
void c089092e4(char *) __asm__("FUN_089092e4");
void c08908078(char *) __asm__("FUN_08908078");
void c089080fc(char *) __asm__("FUN_089080fc");
void c08909204(char *, MSG0890935c *) __asm__("FUN_08909204");
void c0890913c(char *, MSG0890935c *) __asm__("FUN_0890913c");
void h0890935c(char *self, MSG0890935c *m) __asm__("FUN_0890935c");
void h0890935c(char *self, MSG0890935c *m)
{
    CHBTrace trace(&info0890935c);
    switch (m->type) {
    case 11:
        trace.info(x0_0890935c);
        c089092e4(self);
        break;
    case 12:
        trace.info(x1_0890935c);
        c08908078(self);
        break;
    case 1:
        trace.info(x2_0890935c);
        trace.info(x3_0890935c);
        c089080fc(self);
        c08909204(self, m);
        break;
    default:
        trace.warning(x4_0890935c, m->type);
        trace.info(x3_0890935c);
        c089080fc(self);
        c0890913c(self, m);
        break;
    }
}

struct MSG0890ba18 { char pad[20]; int type; };
extern const CHBTraceInfo info0890ba18 __asm__("d_09d03958");
extern const char x0_0890ba18[] __asm__("s_096c27d0");
extern const char x1_0890ba18[] __asm__("s_096c2870");
void c0890b9a0(char *) __asm__("FUN_0890b9a0");
void c08909d04(char *) __asm__("FUN_08909d04");
void c08909d88(char *) __asm__("FUN_08909d88");
void c0890b8c0(char *, MSG0890ba18 *) __asm__("FUN_0890b8c0");
void c0890b7f8(char *, MSG0890ba18 *) __asm__("FUN_0890b7f8");
void h0890ba18(char *self, MSG0890ba18 *m) __asm__("FUN_0890ba18");
void h0890ba18(char *self, MSG0890ba18 *m)
{
    CHBTrace trace(&info0890ba18);
    switch (m->type) {
    case 11:
        c0890b9a0(self);
        break;
    case 12:
        c08909d04(self);
        break;
    case 1:
        c08909d88(self);
        c0890b8c0(self, m);
        break;
    default:
        trace.warning(x0_0890ba18, m->type);
        trace.info(x1_0890ba18);
        c08909d88(self);
        c0890b7f8(self, m);
        break;
    }
}

struct MSG08916b20 { char pad[20]; int type; };
extern const CHBTraceInfo info08916b20 __asm__("d_09d03b98");
extern const char x0_08916b20[] __asm__("s_096c8368");
extern const char x1_08916b20[] __asm__("s_096c837c");
void c08915580(char *) __asm__("FUN_08915580");
void c0890c2d8(char *) __asm__("FUN_0890c2d8");
void c08916a34(char *, MSG08916b20 *) __asm__("FUN_08916a34");
void c08916864(char *, MSG08916b20 *) __asm__("FUN_08916864");
void h08916b20(char *self, MSG08916b20 *m) __asm__("FUN_08916b20");
void h08916b20(char *self, MSG08916b20 *m)
{
    CHBTrace trace(&info08916b20);
    switch (m->type) {
    case 11:
        c08915580(self);
        break;
    case 12:
        c0890c2d8(self);
        break;
    case 1:
        trace.info(x0_08916b20);
        c08916a34(self, m);
        break;
    default:
        trace.warning(x1_08916b20, m->type);
        c08916864(self, m);
        break;
    }
}

struct MSG08919490 { char pad[20]; int type; };
extern const CHBTraceInfo info08919490 __asm__("d_09d03e08");
extern const char x0_08919490[] __asm__("s_096c9e08");
void c08919414(char *) __asm__("FUN_08919414");
void c089180e8(char *) __asm__("FUN_089180e8");
void c0891818c(char *, int) __asm__("FUN_0891818c");
void c08919330(char *, MSG08919490 *) __asm__("FUN_08919330");
void c08919270(char *, MSG08919490 *) __asm__("FUN_08919270");
void h08919490(char *self, MSG08919490 *m) __asm__("FUN_08919490");
void h08919490(char *self, MSG08919490 *m)
{
    CHBTrace trace(&info08919490);
    switch (m->type) {
    case 11:
        c08919414(self);
        break;
    case 12:
        c089180e8(self);
        break;
    case 1:
        c0891818c(self, 0);
        c08919330(self, m);
        break;
    default:
        trace.warning(x0_08919490, m->type);
        c0891818c(self, 0);
        c08919270(self, m);
        break;
    }
}

struct MSG0891a9c4 { char pad[20]; int type; };
extern const CHBTraceInfo info0891a9c4 __asm__("d_09d03ebc");
extern const char x0_0891a9c4[] __asm__("s_096caab4");
extern const char x1_0891a9c4[] __asm__("s_096caac8");
extern const char x2_0891a9c4[] __asm__("s_096caae0");
extern const char x3_0891a9c4[] __asm__("s_096caaf0");
void c0891a0b4(char *) __asm__("FUN_0891a0b4");
void c0891a058(char *) __asm__("FUN_0891a058");
void c0891a3f4(char *, MSG0891a9c4 *, int) __asm__("FUN_0891a3f4");
void c0891a948(char *, MSG0891a9c4 *) __asm__("FUN_0891a948");
void h0891a9c4(char *self, MSG0891a9c4 *m) __asm__("FUN_0891a9c4");
void h0891a9c4(char *self, MSG0891a9c4 *m)
{
    CHBTrace trace(&info0891a9c4);
    switch (m->type) {
    case 11:
        trace.info(x0_0891a9c4);
        c0891a0b4(self);
        break;
    case 12:
        trace.info(x1_0891a9c4);
        c0891a058(self);
        break;
    case 1:
        trace.info(x2_0891a9c4);
        c0891a3f4(self, m, 0);
        break;
    default:
        trace.warning(x3_0891a9c4, m->type);
        c0891a948(self, m);
        break;
    }
}

struct MSG0891bcfc { char pad[20]; int type; };
extern const CHBTraceInfo info0891bcfc __asm__("d_09d03f70");
extern const char x0_0891bcfc[] __asm__("s_096cb6e4");
extern const char x1_0891bcfc[] __asm__("s_096cb6f8");
extern const char x2_0891bcfc[] __asm__("s_096cb710");
extern const char x3_0891bcfc[] __asm__("s_096cb720");
void c0891b4c4(char *) __asm__("FUN_0891b4c4");
void c0891b468(char *) __asm__("FUN_0891b468");
void c0891b814(char *, MSG0891bcfc *, int) __asm__("FUN_0891b814");
void c0891bc80(char *, MSG0891bcfc *) __asm__("FUN_0891bc80");
void h0891bcfc(char *self, MSG0891bcfc *m) __asm__("FUN_0891bcfc");
void h0891bcfc(char *self, MSG0891bcfc *m)
{
    CHBTrace trace(&info0891bcfc);
    switch (m->type) {
    case 11:
        trace.info(x0_0891bcfc);
        c0891b4c4(self);
        break;
    case 12:
        trace.info(x1_0891bcfc);
        c0891b468(self);
        break;
    case 1:
        trace.info(x2_0891bcfc);
        c0891b814(self, m, 0);
        break;
    default:
        trace.warning(x3_0891bcfc, m->type);
        c0891bc80(self, m);
        break;
    }
}

struct MSG0891c880 { char pad[20]; int type; };
extern const CHBTraceInfo info0891c880 __asm__("d_09d04018");
extern const char x0_0891c880[] __asm__("s_096cc134");
extern const char x1_0891c880[] __asm__("s_096cc148");
extern const char x2_0891c880[] __asm__("s_096cc160");
extern const char x3_0891c880[] __asm__("s_096cc170");
void c0891c800(char *) __asm__("FUN_0891c800");
void c0891c738(char *) __asm__("FUN_0891c738");
void c0891c794(char *, MSG0891c880 *) __asm__("FUN_0891c794");
void h0891c880(char *self, MSG0891c880 *m) __asm__("FUN_0891c880");
void h0891c880(char *self, MSG0891c880 *m)
{
    CHBTrace trace(&info0891c880);
    switch (m->type) {
    case 11:
        trace.info(x0_0891c880);
        c0891c800(self);
        break;
    case 12:
        trace.info(x1_0891c880);
        c0891c738(self);
        break;
    case 1:
        trace.info(x2_0891c880);
        c0891c794(self, m);
        break;
    default:
        trace.warning(x3_0891c880, m->type);
        break;
    }
}

struct MSG0891d99c { char pad[20]; int type; };
extern const CHBTraceInfo info0891d99c __asm__("d_09d040b4");
extern const char x0_0891d99c[] __asm__("s_096ccbec");
extern const char x1_0891d99c[] __asm__("s_096ccc00");
extern const char x2_0891d99c[] __asm__("s_096ccc18");
extern const char x3_0891d99c[] __asm__("s_096ccc28");
void c0891d2f4(char *) __asm__("FUN_0891d2f4");
void c0891d29c(char *) __asm__("FUN_0891d29c");
void c0891d554(char *, MSG0891d99c *, int) __asm__("FUN_0891d554");
void c0891d8c8(char *, MSG0891d99c *) __asm__("FUN_0891d8c8");
void h0891d99c(char *self, MSG0891d99c *m) __asm__("FUN_0891d99c");
void h0891d99c(char *self, MSG0891d99c *m)
{
    CHBTrace trace(&info0891d99c);
    switch (m->type) {
    case 11:
        trace.info(x0_0891d99c);
        c0891d2f4(self);
        break;
    case 12:
        trace.info(x1_0891d99c);
        c0891d29c(self);
        break;
    case 1:
        trace.info(x2_0891d99c);
        c0891d554(self, m, 0);
        break;
    default:
        trace.warning(x3_0891d99c, m->type);
        c0891d8c8(self, m);
        break;
    }
}

struct MSG0891f018 { char pad[20]; int type; };
extern const CHBTraceInfo info0891f018 __asm__("d_09d04168");
extern const char x0_0891f018[] __asm__("s_096cda84");
extern const char x1_0891f018[] __asm__("s_096cda98");
extern const char x2_0891f018[] __asm__("s_096cdab0");
extern const char x3_0891f018[] __asm__("s_096cdac0");
void c0891e358(char *) __asm__("FUN_0891e358");
void c0891e300(char *) __asm__("FUN_0891e300");
void c0891e770(char *, MSG0891f018 *, int) __asm__("FUN_0891e770");
void c0891ef9c(char *, MSG0891f018 *) __asm__("FUN_0891ef9c");
void h0891f018(char *self, MSG0891f018 *m) __asm__("FUN_0891f018");
void h0891f018(char *self, MSG0891f018 *m)
{
    CHBTrace trace(&info0891f018);
    switch (m->type) {
    case 11:
        trace.info(x0_0891f018);
        c0891e358(self);
        break;
    case 12:
        trace.info(x1_0891f018);
        c0891e300(self);
        break;
    case 1:
        trace.info(x2_0891f018);
        c0891e770(self, m, 0);
        break;
    default:
        trace.warning(x3_0891f018, m->type);
        c0891ef9c(self, m);
        break;
    }
}

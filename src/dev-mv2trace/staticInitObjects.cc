/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

void f080444a0_w(const void *) __asm__("FUN_080444a0");
void f08044544_w(const void *) __asm__("FUN_08044544");
void f0804531c_w(const void *) __asm__("FUN_0804531c");
void f08045334_w(const void *) __asm__("FUN_08045334");
extern char d_080518cc_[] __asm__("d_080518cc");
extern char d_080518b0_[] __asm__("d_080518b0");

void staticInit0804534c(int initialize, int priority) __asm__("FUN_0804534c");

void staticInit0804534c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        f080444a0_w(d_080518cc_);
    if (int c = g)
        f08044544_w(d_080518b0_);
    g = priority == k && initialize == 0;
    if (int c = g)
        f0804531c_w(d_080518b0_);
    if (int c = g)
        f08045334_w(d_080518cc_);
}

void f08045f44_w(const void *) __asm__("FUN_08045f44");
void f0804d068_w(const void *) __asm__("FUN_0804d068");
void f0804d080_w(const void *) __asm__("FUN_0804d080");
void f08045f5c_w(const void *) __asm__("FUN_08045f5c");
extern char d_08051a54_[] __asm__("d_08051a54");
extern char d_08051a34_[] __asm__("d_08051a34");

void staticInit0804d098(int initialize, int priority) __asm__("FUN_0804d098");

void staticInit0804d098(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        f08045f44_w(d_08051a54_);
    if (int c = g)
        f0804d068_w(d_08051a34_);
    g = priority == k && initialize == 0;
    if (int c = g)
        f0804d080_w(d_08051a34_);
    if (int c = g)
        f08045f5c_w(d_08051a54_);
}

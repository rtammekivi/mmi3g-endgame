/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct O;
extern char s089b89d0[] __asm__("d_0971971c");
extern char s089b8a8c[] __asm__("d_09719730");
O *get(const char *) __asm__("FUN_091c6830");
void setk(O *, int) __asm__("FUN_091c6934");
void setp(O *, int *) __asm__("FUN_091c696c");
void fin(O *) __asm__("FUN_091c6874");
int f089b89d0(int sel) __asm__("FUN_089b89d0");
int f089b8a8c(int sel) __asm__("FUN_089b8a8c");

int f089b89d0(int sel)
{
    O *o = get(s089b89d0);
    if (o) {
        switch (sel) {
        case 0:
            setk(o, 0);
            break;
        case 1:
            setk(o, 1);
            break;
        case 2:
            setk(o, 2);
            break;
        case 3:
            setk(o, 3);
            break;
        case 4: {
            int v = 0;
            setp(o, &v);
            break;
        }
        case 5: {
            int v = 1;
            setp(o, &v);
            break;
        }
        case 6: {
            int v = 2;
            setp(o, &v);
            break;
        }
        }
        fin(o);
    }
    return 0;
}

int f089b8a8c(int sel)
{
    O *o = get(s089b8a8c);
    if (o) {
        switch (sel) {
        case 0:
            setk(o, 0);
            break;
        case 1:
            setk(o, 1);
            break;
        case 2:
            setk(o, 2);
            break;
        case 3:
            setk(o, 3);
            break;
        case 4: {
            int v = 0;
            setp(o, &v);
            break;
        }
        case 5: {
            int v = 1;
            setp(o, &v);
            break;
        }
        case 6: {
            int v = 2;
            setp(o, &v);
            break;
        }
        }
        fin(o);
    }
    return 0;
}

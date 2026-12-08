/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
class Singleton {
public:
    static Singleton *instance() __asm__("FUN_08063e00");
};

class Handler {
public:
    void handle(int a, int b) __asm__("FUN_08067df0");
};

class Owner {
public:
    void forward(int a, int b) __asm__("FUN_08418584");
};

void Owner::forward(int a, int b)
{
    Handler *h = (Handler *)((char *)Singleton::instance() + 156);
    h->handle(a, b);
}

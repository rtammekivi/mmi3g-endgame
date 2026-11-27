/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct ev32 {
    unsigned long long key;
    int d[6];
};

struct it32 {
    ev32 *cur;
    it32() : cur(0) {}
    explicit it32(ev32 *p) : cur(p) {}
    ev32 &operator*() const { return *cur; }
    it32 operator+(const int &n) const { return it32(cur + n); }
};

struct ev32_less {
    bool operator()(const ev32 &a, const ev32 &b) const
    {
        return a.key > b.key;
    }
};

void push_heap32(it32 first, int hole, int top, ev32 v, ev32_less c) __asm__("FUN_080b4da0");
void adjust_heap32(it32 first, int hole, int len, ev32 v, ev32_less c) __asm__("FUN_080b4e60");

void adjust_heap32(it32 first, int hole, int len, ev32 v, ev32_less c)
{
    int top = hole;
    int second = 2 * hole + 2;

    while (second < len) {
        if (c(*(first + second), *(first + (second - 1))))
            second--;
        *(first + hole) = *(first + second);
        hole = second;
        second = 2 * (second + 1);
    }
    if (second == len) {
        *(first + hole) = *(first + (second - 1));
        hole = second - 1;
    }
    push_heap32(first, hole, top, v, c);
}

/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct ev36 {
    long long key;
    int rev;
    int d[6];
};

struct it36 {
    ev36 *cur;
    it36() : cur(0) {}
    explicit it36(ev36 *p) : cur(p) {}
    ev36 &operator*() const { return *cur; }
    it36 operator+(const int &n) const { return it36(cur + n); }
};

struct ev36_less {
    bool operator()(const ev36 &a, const ev36 &b) const
    {
        if (a.rev)
            return b.key > a.key;
        return a.key > b.key;
    }
};

void push_heap36(it36 first, int hole, int top, ev36 v, ev36_less c) __asm__("FUN_080b4b60");
void adjust_heap36(it36 first, int hole, int len, ev36 v, ev36_less c) __asm__("FUN_080b4c60");

void adjust_heap36(it36 first, int hole, int len, ev36 v, ev36_less c)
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
    push_heap36(first, hole, top, v, c);
}

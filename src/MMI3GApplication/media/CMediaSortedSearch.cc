/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct E087cb534 {
    int m[3];
};

struct Cmp087cb534 {
    int compare(const E087cb534 &e, const int &key) __asm__("FUN_087cb520");
};

struct E087d0144 {
    int m[5];
};

struct Cmp087d0144 {
    int compare(const E087d0144 &e, const int &key) __asm__("FUN_087d0128");
};

int search087cb534(E087cb534 *base, int n, const int &key, Cmp087cb534 &cmp) __asm__("FUN_087cb534");
int search087d0144(E087d0144 *base, int n, const int &key, Cmp087d0144 &cmp) __asm__("FUN_087d0144");

int search087cb534(E087cb534 *base, int n, const int &key, Cmp087cb534 &cmp)
{
    int lo = 0;
    while (n > 0) {
        int half = n / 2;
        int next = half;
        if (cmp.compare(base[lo + half], key) > 0) {
            next++;
            n -= next;
            lo += next;
            next = n;
        }
        n = next;
    }
    return lo;
}

int search087d0144(E087d0144 *base, int n, const int &key, Cmp087d0144 &cmp)
{
    int lo = 0;
    while (n > 0) {
        int half = n / 2;
        int next = half;
        if (cmp.compare(base[lo + half], key) > 0) {
            next++;
            n -= next;
            lo += next;
            next = n;
        }
        n = next;
    }
    return lo;
}

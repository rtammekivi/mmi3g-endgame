/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct E087954a8 {
    long long id;
    int pad[2];
    int type;
};

E087954a8 *get087954a8(int *list, int i) __asm__("FUN_0877793c");
int use087954a8(void *o, E087954a8 *e) __asm__("FUN_087740e0");

int f087954a8(int *self, const long long *key, void *o, int flag) __asm__("FUN_087954a8");

int f087954a8(int *self, const long long *key, void *o, int flag)
{
    for (int i = 0; i < *self; i++) {
        if (*key == get087954a8(self, i)->id) {
            if (flag) {
                if (get087954a8(self, i)->type == 4) {
                    use087954a8(o, get087954a8(self, i));
                    return 1;
                }
            } else {
                if (get087954a8(self, i)->type != 4) {
                    use087954a8(o, get087954a8(self, i));
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct S08921dfc {
    int n;
    char pad[28];
    int multi;
    char cmp[4];
};
int idx08921dfc(S08921dfc *) __asm__("FUN_08921ac0");
void *get08921dfc(S08921dfc *, int) __asm__("FUN_089219d4");
int cmp08921dfc(void *, void *, const unsigned long long *) __asm__("FUN_08921a0c");
void ins08921dfc(S08921dfc *, int, int, const unsigned long long *) __asm__("FUN_08921c90");
int f08921dfc(S08921dfc *s, const unsigned long long *key) __asm__("FUN_08921dfc");

int f08921dfc(S08921dfc *s, const unsigned long long *key)
{
    int inserted = 0;
    int pos = idx08921dfc(s);
    if (s->multi || pos >= s->n || cmp08921dfc(s->cmp, get08921dfc(s, pos), key) != 0) {
        ins08921dfc(s, pos, 1, key);
        inserted = 1;
    }
    return inserted;
}

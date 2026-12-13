/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct V { V &operator=(const V &o) __asm__("FUN_08327cc4"); int m; };
struct E { int m_key; V m_value; };
struct L { int indexOf(const int &key) __asm__("FUN_087cb658"); E &operator[](int i) __asm__("FUN_087cb4b0"); };
struct C {
    int find(const int &key, V &out) __asm__("FUN_087cb6bc");
    int m_0;
    L m_list;
};
int C::find(const int &key, V &out) {
    int found = 0;
    int i = m_list.indexOf(key);
    if (i != -1) {
        out = m_list[i].m_value;
        found = 1;
    }
    return found;
}

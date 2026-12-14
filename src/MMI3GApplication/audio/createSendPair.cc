/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct T090658e8 {
    T090658e8 &operator=(const T090658e8 &o) __asm__("FUN_090617c8");
    int m_0[2];
};
struct D090658e8 {
    void setRecord(const T090658e8 &v) { m_468 = v; }
    void setValue(const long long &v) { m_476 = v; }
    char m_0[468];
    T090658e8 m_468;
    long long m_476;
};
struct M090658e8 {
    char m_0[56];
    D090658e8 m_data;
};
struct C090658e8 {
    M090658e8 *create(int kind) __asm__("FUN_09065074");
    void send(M090658e8 *m) __asm__("FUN_08093164");
    void f(const T090658e8 &record, long long value) __asm__("FUN_090658e8");
};

void C090658e8::f(const T090658e8 &record, long long value)
{
    M090658e8 *m = create(40);
    m->m_data.setRecord(record);
    m->m_data.setValue(value);
    send(m);
}

/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-omit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sCHBCompositeCpp[] __asm__("s_099f0610");

class CHBComponent;

class CHBComponentList {
public:
    int indexOf(CHBComponent *const &component) const __asm__("FUN_0807be4c");
    void remove(int first, int last) __asm__("FUN_080772e0");
    void squeeze() __asm__("FUN_0808d7e0");

    int m_count;
    int m_capacity;
    CHBComponent **m_data;
    CHBComponent *m_default;
};

class CHBComposite {
public:
    void remove(CHBComponent *component) __asm__("FUN_09244d8c");

private:
    int m_0[2];
    CHBComponentList m_components;
};

void CHBComposite::remove(CHBComponent *component)
{
    int index = m_components.indexOf(component);
    if (index < 0) {
        hbAssertFailed(103, sCHBCompositeCpp);
        return;
    }
    m_components.remove(index, index);
    if (m_components.m_count == 0)
        m_components.squeeze();
}

/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/fuf -fcheck-new */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN9CNameListC1Ev=0x08e727a8 _ZN9CNameListD1Ev=0x08e72778 _ZN14SSavedLocationC1ERKS_=0x08e772e4 _ZN14SSavedLocationC1ERKiRKP9CNameList=0x08e772c0 _ZN14SSavedLocationD1Ev=0x08e772d6 */
void *operator new(unsigned size) throw();
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFileCurLoc[] __asm__("s_0986f064");

class CHBString;

class CNameList {
public:
    CNameList();
    ~CNameList();
    int count() const { return m_count; }
    const CHBString *&operator[](int index) __asm__("FUN_08e5f198");
    void append(const CHBString *const &name) __asm__("FUN_08e5c534");
    void remove(int first, int last) __asm__("FUN_08e77600");
    void removeLast() __asm__("FUN_08e772fa");

private:
    int m_count;
    int m_4[3];
};

struct SSavedLocation {
    SSavedLocation(const SSavedLocation &other);
    SSavedLocation(const int &level, CNameList *const &names);
    ~SSavedLocation();

    int m_level;
    CNameList *m_names;
};

class CSavedLocations {
public:
    SSavedLocation &getLast() __asm__("FUN_08e774dc");
    void removeLast() __asm__("FUN_08e77270");
    void append(const SSavedLocation &location) __asm__("FUN_08e77934");

private:
    int m_0[4];
};

class CCurLoc {
public:
    void restore() __asm__("FUN_08e77660");
    void save(int level) __asm__("FUN_08e77950");

private:
    int m_0[3];
    CNameList *m_names;
    CSavedLocations m_saved;
};

void CCurLoc::restore()
{
    SSavedLocation saved(m_saved.getLast());
    m_saved.removeLast();
    if (!saved.m_names) {
        m_names->removeLast();
    } else if (saved.m_level == -1) {
        delete m_names;
        m_names = saved.m_names;
    } else {
        if (saved.m_level)
            hbAssertFailed(120, sourceFileCurLoc);
        for (int i = saved.m_names->count(); i >= 0; i--) {
            const CHBString *&name = (*saved.m_names)[i];
            m_names->append(name);
        }
        delete saved.m_names;
    }
}

void CCurLoc::save(int level)
{
    if (level == -1 || level >= m_names->count()) {
        m_saved.append(SSavedLocation(-1, m_names));
        m_names = new CNameList;
    } else {
        CNameList *removed = new CNameList;
        for (int i = m_names->count() - level; i < m_names->count(); i++)
            removed->append((*m_names)[i]);
        m_saved.append(SSavedLocation(0, removed));
        m_names->remove(m_names->count() - level, m_names->count() - 1);
    }
}

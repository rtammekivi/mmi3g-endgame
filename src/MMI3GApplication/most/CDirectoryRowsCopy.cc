/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZN13CDirectoryRowC1Ev=0x0872e6dc _ZN9CHBStringC1ERKS_=0x08078b38 _ZN14CDirectoryDateC1ERKS_=0x08658150 _ZN14CDirectoryRowsC1ERKS_=0x0872eba8 */

class CHBString {
public:
    CHBString(const CHBString &other);
    ~CHBString();

private:
    char *m_0;
};

class CDirectoryDate {
public:
    CDirectoryDate(const CDirectoryDate &other);

private:
    int m_0[9];
};

class CDirectoryRow {
public:
    CDirectoryRow();

private:
    CHBString m_0;
    CHBString m_4;
    int m_8;
    CDirectoryDate m_12;
    int m_48;
    int m_52;
};

void copyRows(CDirectoryRow *to, const CDirectoryRow *from, int count) __asm__("FUN_08658fa0");

class CDirectoryRows {
public:
    static CDirectoryRow *allocate(int count) { return count ? new CDirectoryRow[count] : 0; }
    CDirectoryRows(const CDirectoryRows &other);

private:
    int m_count;
    int m_capacity;
    CDirectoryRow *m_rows;
    CDirectoryRow m_default;
};

CDirectoryRows::CDirectoryRows(const CDirectoryRows &other)
    : m_count(other.m_count),
      m_capacity(other.m_capacity),
      m_rows(allocate(other.m_capacity)),
      m_default(other.m_default)
{
    if (m_count)
        copyRows(m_rows, other.m_rows, m_count);
}

/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf */
/* asmtree-syms: _Znwj=0x0807e738 _ZN12CHBParaULongC1EiPKv=0x0809cf20 _ZN13CHBParaUShortC1EiPKv=0x0809cc98 */
typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size) throw();

class CHBParameter {
    int m_0[6];
};

class CHBParaULong : public CHBParameter {
public:
    CHBParaULong(int value, const void *range);
};

class CHBParaUShort : public CHBParameter {
public:
    CHBParaUShort(int value, const void *range);
};

class CHBParameterColumn {
public:
    void append(CHBParameter *const &parameter) __asm__("FUN_0805f580");
    CHBParameter *&at(int index) __asm__("FUN_0807193c");

private:
    int m_0[4];
};

class CHBParameterList {
public:
    void resize(int count) __asm__("FUN_0809e120");
    void append(CHBParameter *parameter) __asm__("FUN_0809e178");

private:
    int m_0[5];
};

class CHBParameterMask {
public:
    void resize(int size, int keep) __asm__("FUN_0809b69c");

private:
    int m_0[3];
};

class CFollowingMasterFMQuality {
public:
    void setRowCount(unsigned count) __asm__("FUN_09210160");

private:
    char m_0[336];
    CHBParameterList m_statusParams;
    int m_356[5];
    CHBParameterMask m_setMask;
    CHBParameterMask m_getMask;
    int m_400[6];
    unsigned char m_maxRows;
    unsigned char m_columns;
    unsigned char m_rows;
    int m_428[3];
    CHBParameterColumn m_frequency;
    CHBParameterColumn m_quality;
};

extern const char ulongRange[] __asm__("d_09a6b9d8");
extern const char ushortRange[] __asm__("d_09a6b9f8");

void CFollowingMasterFMQuality::setRowCount(unsigned count)
{
    int i;
    if (count > m_rows && count <= m_maxRows) {
        for (i = m_rows; i < (int)count; i++) {
            m_frequency.append(new CHBParaULong(0, ulongRange));
            m_quality.append(new CHBParaUShort(0, ushortRange));
        }
        m_statusParams.resize(count * m_columns);
        for (i = m_rows; i < (int)count; i++) {
            m_statusParams.append(m_frequency.at(i));
            m_statusParams.append(m_quality.at(i));
        }
        m_rows = count;
        m_getMask.resize(count * m_columns, 0);
        m_setMask.resize(count * m_columns, 0);
    }
}

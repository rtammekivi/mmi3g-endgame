/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CTextQueryC1EPKcS1_P11ITextSource=0x08cce034 _ZN16CTextQueryBufferD1Ev=0x0822c41c */
extern const char s_languageFormat[] __asm__("s_09423f80");
extern const char s_numberFormat[] __asm__("s_09423f88");

inline int isTextBefore(char value, char end)
{
    return value != 0 && value != end;
}

class ITextSource {
private:
    int m_values[8];
};

class CTextDatabaseHeader {
private:
    int m_values[7];
};

class CTextDatabase : public CTextDatabaseHeader, public ITextSource {
};

class CTextQueryBuffer {
public:
    ~CTextQueryBuffer();

private:
    int m_values[630];
};

class CTextQuery {
public:
    CTextQuery(const char *format, const char *language, ITextSource *source);
    int read(short table, int column, char *text) __asm__("FUN_08cce590");

private:
    int m_values[31];
    CTextQueryBuffer m_buffer;
};

class CRouteText {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void clear();
    int assign(const char *text) __asm__("FUN_08e7cb70");
};

int formatNumber(char *text, const char *format, ...) __asm__("FUN_08e85900");

class CRouteTextQuery {
public:
    bool read(CRouteText *text, const char *language, int column, int id) __asm__("FUN_0822cd8c");

private:
    int m_value;
    CTextDatabase *m_database;
    int m_values[5];
    short m_table;
};

bool CRouteTextQuery::read(CRouteText *text, const char *language, int column, int id)
{
    text->clear();
    char value[120];
    CTextQuery query(s_languageFormat, language, m_database);
    formatNumber(value, s_numberFormat, id);
    if (query.read(m_table, column, value)) {
        char *from = value;
        while (isTextBefore(*from, '|'))
            from++;
        if (*from == '|') {
            from++;
            if (*from) {
                char result[120];
                char *to = result;
                do {
                    *to++ = *from++;
                } while (*from);
                *to++ = '\t';
                *to++ = '#';
                from = value;
                while (*from != '|')
                    *to++ = *from++;
                *to = 0;
                text->assign(result);
                return true;
            }
        }
    }
    return false;
}

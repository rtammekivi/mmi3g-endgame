/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c memset=0x0804b7cc */
extern "C" void *memset(void *, int, unsigned);
struct Node {
    Node *next;
    int m_4[4];
    char data[1];
};
struct Col {
    int m_0[5];
    Node *first;
};
struct Ref {
    Col *col;
    unsigned rows;
};
struct Msg {
    int m_0[6];
    void *db;
};
int findCol(void *db, const char *name, Ref *r) __asm__("FUN_0804a3c8");
int countRows(Col *c, unsigned *n) __asm__("FUN_0804d27c");

struct Row0922bee0 {
    int m[5];
};
class T0922bee0 {
public:
    virtual void v0();
    virtual void v1();
    virtual int fill(Row0922bee0 *r, unsigned col, char *data);
    void clear() __asm__("FUN_0922bd64");
    int parse(Msg *m) __asm__("FUN_0922bee0");
    const char **m_names;
    unsigned m_ncols;
    unsigned m_nrows;
    Row0922bee0 *m_rows;
};
int T0922bee0::parse(Msg *m)
{
    int err = 0;
    unsigned i;
    clear();
    if (!m || !m_names || !m_ncols)
        return 2;
    Ref *refs = new Ref[m_ncols];
    if (!refs)
        return 5;
    memset(refs, 0, m_ncols * sizeof(Ref));
    for (i = 0; i < m_ncols; i++) {
        int r = findCol(m->db, m_names[i], &refs[i]);
        if (!r)
            r = countRows(refs[i].col, &refs[i].rows);
        if (r) {
            delete[] refs;
            return r;
        }
    }
    for (i = 1; i < m_ncols; i++) {
        if (refs[0].rows != refs[i].rows) {
            delete[] refs;
            return 1;
        }
    }
    m_nrows = refs[0].rows;
    if (!m_nrows) {
        delete[] refs;
        return 0;
    }
    m_rows = new Row0922bee0[m_nrows];
    if (!m_rows) {
        m_nrows = 0;
        delete[] refs;
        return 5;
    }
    memset(m_rows, 0, m_nrows * sizeof(Row0922bee0));
    for (i = 0; i < m_ncols; i++) {
        Row0922bee0 *row = m_rows;
        for (Node *n = refs[i].col->first; n; n = n->next, row++) {
            if (!fill(row, i, n->data)) {
                err = 1;
                break;
            }
        }
    }
    if (err)
        clear();
    delete[] refs;
    return err;
}

struct Row0922c2c8 {
    int m[5];
};
class T0922c2c8 {
public:
    virtual void v0();
    virtual void v1();
    virtual int fill(Row0922c2c8 *r, unsigned col, char *data);
    void clear() __asm__("FUN_0922c14c");
    int parse(Msg *m) __asm__("FUN_0922c2c8");
    const char **m_names;
    unsigned m_ncols;
    unsigned m_nrows;
    Row0922c2c8 *m_rows;
};
int T0922c2c8::parse(Msg *m)
{
    int err = 0;
    unsigned i;
    clear();
    if (!m || !m_names || !m_ncols)
        return 2;
    Ref *refs = new Ref[m_ncols];
    if (!refs)
        return 5;
    memset(refs, 0, m_ncols * sizeof(Ref));
    for (i = 0; i < m_ncols; i++) {
        int r = findCol(m->db, m_names[i], &refs[i]);
        if (!r)
            r = countRows(refs[i].col, &refs[i].rows);
        if (r) {
            delete[] refs;
            return r;
        }
    }
    for (i = 1; i < m_ncols; i++) {
        if (refs[0].rows != refs[i].rows) {
            delete[] refs;
            return 1;
        }
    }
    m_nrows = refs[0].rows;
    if (!m_nrows) {
        delete[] refs;
        return 0;
    }
    m_rows = new Row0922c2c8[m_nrows];
    if (!m_rows) {
        m_nrows = 0;
        delete[] refs;
        return 5;
    }
    memset(m_rows, 0, m_nrows * sizeof(Row0922c2c8));
    for (i = 0; i < m_ncols; i++) {
        Row0922c2c8 *row = m_rows;
        for (Node *n = refs[i].col->first; n; n = n->next, row++) {
            if (!fill(row, i, n->data)) {
                err = 1;
                break;
            }
        }
    }
    if (err)
        clear();
    delete[] refs;
    return err;
}

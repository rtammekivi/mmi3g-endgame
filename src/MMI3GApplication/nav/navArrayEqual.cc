/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Z12isArrayEqualI16CNavGuidanceItemEiPKT_S3_i=0x0816fd9c _Z12isArrayEqualI10CNavIconIdEiPKT_S3_i=0x081669e0 _Z12isArrayEqualI10CNavTextIdEiPKT_S3_i=0x08166a60 */

struct CNavGuidanceItem {
    bool operator==(const CNavGuidanceItem &other) const __asm__("FUN_08335ff4");

    char m_data[536];
};

struct CNavIconId {
    bool operator==(const CNavIconId &other) const { return m_id == other.m_id; }

    int m_id;
    int m_4;
};

struct CNavTextId {
    bool operator==(const CNavTextId &other) const { return m_id == other.m_id; }

    int m_id;
    int m_4;
};

template <class T> int isArrayEqual(const T *a, const T *b, int n)
{
    int r = a == b;
    if (!r) {
        bool valid = a && b;
        if (valid && n >= 0) {
            r = true;
            while (n-- > 0 && r) {
                if (!(a[n] == b[n]))
                    r = false;
            }
        }
    }
    return r;
}

template int isArrayEqual(const CNavGuidanceItem *a, const CNavGuidanceItem *b, int n);
template int isArrayEqual(const CNavIconId *a, const CNavIconId *b, int n);
template int isArrayEqual(const CNavTextId *a, const CNavTextId *b, int n);

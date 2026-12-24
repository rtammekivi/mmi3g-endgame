/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
class CRBDiagOutputOrder {
public:
    int compare(const unsigned char *first, const unsigned char *second) const __asm__("FUN_093a6488");
};

int CRBDiagOutputOrder::compare(const unsigned char *first, const unsigned char *second) const
{
    if (*first > *second)
        return -1;
    return *first < *second;
}

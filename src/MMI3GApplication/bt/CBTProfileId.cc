/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN12CBTProfileIdC1Ev=0x08f6d364 _ZN12CBTProfileIdC1ERKS_=0x08f6d382 */

struct CBTProfileId {
    CBTProfileId();
    CBTProfileId(const CBTProfileId &other);
    bool operator==(const CBTProfileId &other) const __asm__("FUN_08f6d3b4");
    unsigned short uuid;
    unsigned char major;
    unsigned char minor;
};

CBTProfileId::CBTProfileId() : uuid(0xffff), major(0), minor(0)
{
}

CBTProfileId::CBTProfileId(const CBTProfileId &other) : uuid(other.uuid), major(other.major), minor(other.minor)
{
}

bool CBTProfileId::operator==(const CBTProfileId &other) const
{
    bool same = true;
    if (uuid != other.uuid || major != other.major || minor != other.minor)
        same = false;
    return same;
}

inline int bothSet(int a, int b)
{
    return a & b;
}

int btProfilesEqual(const CBTProfileId *a, const CBTProfileId *b, int n) __asm__("FUN_08f6dfd4");

int btProfilesEqual(const CBTProfileId *a, const CBTProfileId *b, int n)
{
    int same = a == b;
    if (!same && bothSet(a != 0, b != 0) && n >= 0) {
        same = true;
        while (n-- > 0 && same)
            same = a[n] == b[n] ? same : 0;
    }
    return same;
}

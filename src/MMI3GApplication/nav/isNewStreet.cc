/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -fno-if-conversion */
struct STwid {
    int m_id;
    int m_direction;
};

struct SSegmentQuery;

class CStreetInfo {
public:
    int isLoaded() __asm__("FUN_0828b2c4");
    const STwid *twid() __asm__("FUN_0821e91c");
    void load(const STwid &twid, const SSegmentQuery *query) __asm__("FUN_08296780");
    int isNumbered() __asm__("FUN_08296720");
    int isNamed() __asm__("FUN_082968a8");
    int isSame(CStreetInfo *other) __asm__("FUN_082965a4");
    int id() __asm__("FUN_082966e8");
    int kind() __asm__("FUN_08296920");

private:
    int m_0[64];
};

struct SManeuverRecord {
    char m_0[1536];
    CStreetInfo m_street;
    signed char m_isNewStreet;
    char m_1793[23];
    CStreetInfo m_previousStreet;
    char m_2072[1192];
    int m_previousQuery[17];
    int m_query[14];
};

int isNewStreet(SManeuverRecord *maneuver) __asm__("FUN_0828bd5c");

int isNewStreet(SManeuverRecord *maneuver)
{
    signed char isNew = maneuver->m_isNewStreet;
    if (isNew == -1) {
        CStreetInfo *street = &maneuver->m_street;
        if (!street->isLoaded()) {
            STwid twid = *street->twid();
            street->load(twid, (const SSegmentQuery *)maneuver->m_query);
        }
        if (!street->isNumbered() || !street->isNamed()) {
            isNew = 0;
        } else {
            CStreetInfo *previous = &maneuver->m_previousStreet;
            if (!previous->isLoaded()) {
                STwid twid = *previous->twid();
                previous->load(twid, (const SSegmentQuery *)maneuver->m_previousQuery);
            }
            if (!previous->isNumbered())
                isNew = 0;
            else if (street->isSame(previous))
                isNew = 1;
            else if (previous->id() != street->id())
                isNew = 0;
            else if (previous->kind() == street->kind())
                isNew = 0;
            else
                isNew = 0;
        }
        maneuver->m_isNewStreet = isNew;
    }
    return isNew;
}

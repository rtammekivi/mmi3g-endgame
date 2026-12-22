/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
class CWayFlags {
public:
    CWayFlags(int flags = 0);
    CWayFlags &set(int flag) __asm__("FUN_08218f64");

private:
    int m_flags;
};

class CWay;
class CWayElement;

int getElementState(const CWayElement *element, int *state) __asm__("FUN_08ecc86c");

class CRouteWay {
public:
    bool hasRestriction() __asm__("FUN_0822be04");

private:
    const CWayElement *getElement() __asm__("FUN_08228526");
};

class CRouteWayHolder {
public:
    bool isRestricted() __asm__("FUN_0822be04");

private:
    int m_header[16];
    class CElementOwner {
    public:
        const CWayElement *getElement() __asm__("FUN_08228526");
    } m_way;
};

bool CRouteWayHolder::isRestricted()
{
    bool restricted = false;
    int state;
    if (getElementState(m_way.getElement(), &state) == 0)
        restricted = state == 3 || state == 0;
    return restricted;
}

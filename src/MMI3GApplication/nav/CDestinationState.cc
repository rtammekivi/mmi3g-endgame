/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
class CDestinationState {
public:
    bool isActive() __asm__("FUN_082274a0");
    bool isRoute() __asm__("FUN_082275fc");
    bool isIntermediate() __asm__("FUN_08227630");
    bool isFinal() __asm__("FUN_08227664");
    bool isStart() __asm__("FUN_08227698");
    int getPriority() __asm__("FUN_08226fb8");

private:
    int m_state;
    int m_type;
};

int comparePriority(CDestinationState *first, CDestinationState *second) __asm__("FUN_0822700c");

inline int areBoth(const void *first, const void *second)
{
    return (first != 0) & (second != 0);
}

bool CDestinationState::isRoute()
{
    bool isMatch = false;
    if (isActive() && m_type == 0)
        isMatch = true;
    return isMatch;
}

bool CDestinationState::isIntermediate()
{
    bool isMatch = false;
    if (isActive() && m_type == 3)
        isMatch = true;
    return isMatch;
}

bool CDestinationState::isFinal()
{
    bool isMatch = false;
    if (isActive() && m_type == 12)
        isMatch = true;
    return isMatch;
}

int CDestinationState::getPriority()
{
    if (isIntermediate())
        return 4;
    if (isFinal())
        return 3;
    if (isActive())
        return 2;
    return isStart() ? 1 : 0;
}

int comparePriority(CDestinationState *first, CDestinationState *second)
{
    int result = 0;
    if (areBoth(first, second)) {
        int firstPriority = first->getPriority();
        int secondPriority = second->getPriority();
        if (firstPriority < secondPriority)
            result = 1;
        else if (firstPriority > secondPriority)
            result = -1;
    }
    return result;
}

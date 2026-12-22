/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
struct CRouteTexts {
    int m_way;
    int m_values[3];
    int m_count;
    int m_value;
    const int *m_texts;
    int m_type;
    int m_language;
};

class CRouteTextMatcher {
public:
    bool isSame(const CRouteTexts &first, const CRouteTexts &second) __asm__("FUN_0822b840");
};

bool CRouteTextMatcher::isSame(const CRouteTexts &first, const CRouteTexts &second)
{
    bool isSame = false;
    if (first.m_way == second.m_way && first.m_type == second.m_type && first.m_language == second.m_language &&
        first.m_count == second.m_count) {
        isSame = true;
        int last = 0;
        for (int i = 0; i < first.m_count; i++) {
            if (first.m_texts[i] != second.m_texts[i]) {
                int maximum = first.m_count - last - 1;
                if (maximum < last)
                    maximum = last;
                bool isFound = false;
                int other;
                for (int distance = 1; distance <= maximum && !isFound; distance++) {
                    other = last + distance;
                    if (other < first.m_count)
                        isFound = first.m_texts[i] == second.m_texts[other];
                    if (!isFound) {
                        other = last - distance;
                        if (other >= 0)
                            isFound = first.m_texts[i] == second.m_texts[other];
                    }
                }
                if (!isFound) {
                    isSame = false;
                    break;
                }
                last = other;
            } else {
                last = i;
            }
        }
    }
    return isSame;
}

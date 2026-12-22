/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CDirectoryPair {
public:
    bool operator==(const CDirectoryPair &other) const __asm__("FUN_090780e8");

private:
    int m_0[2];
};

bool equalItems(const CDirectoryPair *first, const CDirectoryPair *second, int count) __asm__("FUN_0870cdf0");

bool equalItems(const CDirectoryPair *first, const CDirectoryPair *second, int count)
{
    bool equal = first == second;
    if (!equal) {
        int valid = first && second;
        if (valid)
            if (count >= 0) {
        equal = true;
            while (count-- > 0 && equal)
                if (!(first[count] == second[count]))
                    equal = false;
        }
    }
    return equal;
}

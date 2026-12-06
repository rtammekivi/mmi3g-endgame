/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct TVKey {
    int m_0;
    int m_4;
};

struct TVItem {
    int m_0;
    int m_4;
    int m_8;
};

struct TVItems {
    int m_count;
    TVItem &at(int i) __asm__("FUN_089b0a7c");
};

class CTVTunerPresCtrl {
public:
    int contains(const TVKey &key, TVItems &items) __asm__("FUN_089b45b4");
};

int CTVTunerPresCtrl::contains(const TVKey &key, TVItems &items)
{
    int n = items.m_count;
    for (int i = 0; i < n; i++) {
        int a = key.m_0;
        if (a == items.at(i).m_4) {
            int b = key.m_4;
            if (b == items.at(i).m_8)
                return 1;
        }
    }
    return 0;
}

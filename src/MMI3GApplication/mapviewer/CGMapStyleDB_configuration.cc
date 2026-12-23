/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
class CGMapFont;

class CGMapFonts {
public:
    int count() const { return m_count; }
    const CGMapFont *const &operator[](int index) const __asm__("FUN_08d045fc");

private:
    int m_count;
    int m_4[4];
};

struct CGMapStyleConfiguration {
    unsigned m_state;
    unsigned m_mask;
    unsigned m_index;
};

class CGMapStyleDB {
public:
    unsigned char selectConfiguration(unsigned state) const __asm__("FUN_08d55370");
    const CGMapFont *font(int index) const __asm__("FUN_08d55468");

private:
    int m_0[18];
    CGMapFonts m_fonts;
    int m_5c[29];
    const CGMapStyleConfiguration *m_configurations;
    int m_configurationAmount;
    unsigned char m_configuration;
    int m_isConfigurationSet;
};

unsigned char CGMapStyleDB::selectConfiguration(unsigned state) const
{
    unsigned char configuration = m_configuration;
    if (!m_isConfigurationSet && m_configurations) {
        for (int i = m_configurationAmount - 1; i >= 0; i--) {
            if (m_configurations[i].m_state == (m_configurations[i].m_mask & state)) {
                configuration = m_configurations[i].m_index;
                break;
            }
        }
    }
    return configuration;
}

const CGMapFont *CGMapStyleDB::font(int index) const
{
    const CGMapFont *font = 0;
    if (m_fonts.count() && index < m_fonts.count())
        font = m_fonts[index];
    return font;
}

/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#pragma interface

extern const short volumeLevels[61] __asm__("d_09a33676");
extern const short levelsOfSetting5[19] __asm__("d_09a33650");
extern const short levelsOfSetting6[19] __asm__("d_09a3362a");
extern const short levelsOfSetting4[19] __asm__("d_09a33604");
extern const short levelsOfSetting3[19] __asm__("d_09a335de");
extern const short levelsOfSetting7[19] __asm__("d_09a335b8");
extern const short levelsOfSetting8[27] __asm__("d_09a33582");
extern const short levelsOfSetting9[25] __asm__("d_09a33550");
extern const short levelsOfSetting10[8] __asm__("d_09a33540");

enum { SOUND_SETTINGS = 36 };

struct CSoundSettingRange {
    short m_min;
    short m_max;
    const short *m_levels;
    int m_count;
};

class CSoundSettingTable {
public:
    virtual ~CSoundSettingTable();

private:
    int m_4[146];

protected:
    CSoundSettingRange m_ranges[SOUND_SETTINGS];
};

class CProjectSoundSettingTable : public CSoundSettingTable {
public:
    void initialise() __asm__("FUN_08376e10");
};

void CProjectSoundSettingTable::initialise()
{
    for (unsigned i = 0; i < SOUND_SETTINGS; i++) {
        switch (i) {
        case 0:
        case 1:
        case 2:
        case 21:
        case 22:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 31:
        case 32:
            m_ranges[i].m_levels = volumeLevels;
            m_ranges[i].m_count = 61;
            m_ranges[i].m_min = volumeLevels[0];
            m_ranges[i].m_max = volumeLevels[60];
            break;
        case 5:
            m_ranges[i].m_levels = levelsOfSetting5;
            m_ranges[i].m_count = 19;
            m_ranges[i].m_min = levelsOfSetting5[0];
            m_ranges[i].m_max = levelsOfSetting5[18];
            break;
        case 6:
            m_ranges[i].m_levels = levelsOfSetting6;
            m_ranges[i].m_count = 19;
            m_ranges[i].m_min = levelsOfSetting6[0];
            m_ranges[i].m_max = levelsOfSetting6[18];
            break;
        case 4:
            m_ranges[i].m_levels = levelsOfSetting4;
            m_ranges[i].m_count = 19;
            m_ranges[i].m_min = levelsOfSetting4[0];
            m_ranges[i].m_max = levelsOfSetting4[18];
            break;
        case 3:
            m_ranges[i].m_levels = levelsOfSetting3;
            m_ranges[i].m_count = 19;
            m_ranges[i].m_min = levelsOfSetting3[0];
            m_ranges[i].m_max = levelsOfSetting3[18];
            break;
        case 7:
            m_ranges[i].m_levels = levelsOfSetting7;
            m_ranges[i].m_count = 19;
            m_ranges[i].m_min = levelsOfSetting7[0];
            m_ranges[i].m_max = levelsOfSetting7[18];
            break;
        case 8:
            m_ranges[i].m_levels = levelsOfSetting8;
            m_ranges[i].m_count = 27;
            m_ranges[i].m_min = levelsOfSetting8[0];
            m_ranges[i].m_max = levelsOfSetting8[26];
            break;
        case 9:
            m_ranges[i].m_levels = levelsOfSetting9;
            m_ranges[i].m_count = 25;
            m_ranges[i].m_min = levelsOfSetting9[0];
            m_ranges[i].m_max = levelsOfSetting9[24];
            break;
        case 10:
            m_ranges[i].m_levels = levelsOfSetting10;
            m_ranges[i].m_count = 8;
            m_ranges[i].m_min = levelsOfSetting10[0];
            m_ranges[i].m_max = levelsOfSetting10[7];
            break;
        case 11:
        case 35:
            m_ranges[i].m_levels = 0;
            m_ranges[i].m_count = 0;
            m_ranges[i].m_min = 0;
            m_ranges[i].m_max = 1;
            break;
        case 13:
        case 33:
        case 34:
            m_ranges[i].m_levels = 0;
            m_ranges[i].m_count = 0;
            m_ranges[i].m_min = -13;
            m_ranges[i].m_max = 13;
            break;
        default:
            m_ranges[i].m_levels = 0;
            m_ranges[i].m_count = 0;
            m_ranges[i].m_min = -5000;
            m_ranges[i].m_max = 5000;
            break;
        }
    }
}

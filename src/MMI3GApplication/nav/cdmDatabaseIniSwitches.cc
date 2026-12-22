/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct NavCoreConfig {
    char m_settings[28];
    const char *m_databaseIni;
};

extern const NavCoreConfig *const navCoreConfig __asm__("d_09874968");

static inline int usesDatabaseIni()
{
    return navCoreConfig->m_databaseIni && *navCoreConfig->m_databaseIni;
}

#define DATABASE_INI_SWITCHES(unit, function, first, second, third, fourth) \
    extern int unit##First __asm__(first); \
    extern int unit##Second __asm__(second); \
    extern int unit##Third __asm__(third); \
    extern int unit##Fourth __asm__(fourth); \
    void initialize##unit() __asm__(function); \
    void initialize##unit() \
    { \
        unit##First = unit##Second = unit##Third = unit##Fourth = usesDatabaseIni(); \
    }

DATABASE_INI_SWITCHES(SysMultcon, "FUN_08e8bb88", "d_09d1693c", "d_09d16940", "d_09d16944", "d_09d16948")
DATABASE_INI_SWITCHES(CdmUnit2, "FUN_08e8be20", "d_09d1694c", "d_09d16950", "d_09d16954", "d_09d16958")
DATABASE_INI_SWITCHES(CdmUnit3, "FUN_08e8c07c", "d_09d1695c", "d_09d16960", "d_09d16964", "d_09d16968")
DATABASE_INI_SWITCHES(CdmUnit4, "FUN_08e8c28c", "d_09d1696c", "d_09d16970", "d_09d16974", "d_09d16978")
DATABASE_INI_SWITCHES(Cdmconfig, "FUN_08e8c408", "d_09d1697c", "d_09d16980", "d_09d16984", "d_09d16988")
DATABASE_INI_SWITCHES(TCdmDirectoryIterator, "FUN_08e8cba0", "d_09d170c4", "d_09d170c8", "d_09d170cc", "d_09d170d0")
DATABASE_INI_SWITCHES(CdmUnit7, "FUN_08e8d4a0", "d_09d170d4", "d_09d170d8", "d_09d170dc", "d_09d170e0")
DATABASE_INI_SWITCHES(CCdmNobssManagement, "FUN_08e8ea10", "d_09d1710c", "d_09d17110", "d_09d17114", "d_09d17118")
DATABASE_INI_SWITCHES(CCdmNavMediaRecognition, "FUN_08e8f688", "d_09d17234", "d_09d17238", "d_09d1723c", "d_09d17240")
DATABASE_INI_SWITCHES(CdmUnit10, "FUN_08e901bc", "d_09d175b8", "d_09d175bc", "d_09d175c0", "d_09d175c4")
DATABASE_INI_SWITCHES(CdmUnit11, "FUN_08e909cc", "d_09d17628", "d_09d1762c", "d_09d17630", "d_09d17634")
DATABASE_INI_SWITCHES(CCdmJobManager, "FUN_08e91064", "d_09d17644", "d_09d17648", "d_09d1764c", "d_09d17650")
DATABASE_INI_SWITCHES(CCdmDatabaseList, "FUN_08e9137c", "d_09d1a138", "d_09d1a13c", "d_09d1a140", "d_09d1a144")
DATABASE_INI_SWITCHES(CdmUnit14, "FUN_08e91410", "d_09d1a148", "d_09d1a14c", "d_09d1a150", "d_09d1a154")
DATABASE_INI_SWITCHES(CCdmCommunicationToMOST, "FUN_08e91634", "d_09d1a168", "d_09d1a16c", "d_09d1a170", "d_09d1a174")
DATABASE_INI_SWITCHES(CCdmMultiDatabaseAccess, "FUN_08e921c0", "d_09d1a178", "d_09d1a17c", "d_09d1a180", "d_09d1a184")
DATABASE_INI_SWITCHES(CCdmISO9660Access, "FUN_08e93400", "d_09d1ccb8", "d_09d1ccbc", "d_09d1ccc0", "d_09d1ccc4")
DATABASE_INI_SWITCHES(CdmUnit18, "FUN_08e94a80", "d_09d1d7b8", "d_09d1d7bc", "d_09d1d7c0", "d_09d1d7c4")
DATABASE_INI_SWITCHES(CdmUnit19, "FUN_08e9560c", "d_09d1dbd0", "d_09d1dbd4", "d_09d1dbd8", "d_09d1dbdc")
DATABASE_INI_SWITCHES(CdmNavDbDriverNobss, "FUN_08e96958", "d_09d1dbe0", "d_09d1dbe4", "d_09d1dbe8", "d_09d1dbec")
DATABASE_INI_SWITCHES(CdmNavDbDriverDbinfo, "FUN_08e96f04", "d_09d1dbf0", "d_09d1dbf4", "d_09d1dbf8", "d_09d1dbfc")
DATABASE_INI_SWITCHES(CdmNavDbDriver, "FUN_08e983ac", "d_09d1dc00", "d_09d1dc04", "d_09d1dc08", "d_09d1dc0c")
DATABASE_INI_SWITCHES(CdmNavCdDriver, "FUN_08e990a4", "d_09d1f610", "d_09d1f614", "d_09d1f618", "d_09d1f61c")
DATABASE_INI_SWITCHES(CdmUnit24, "FUN_08e9927c", "d_09d1f630", "d_09d1f634", "d_09d1f638", "d_09d1f63c")
DATABASE_INI_SWITCHES(CdmFileHandleWithoutRwlock, "FUN_08e995fc", "d_09d1f640", "d_09d1f644", "d_09d1f648", "d_09d1f64c")
DATABASE_INI_SWITCHES(CdmDbinfoInterface, "FUN_08e99bd8", "d_09d1f650", "d_09d1f654", "d_09d1f658", "d_09d1f65c")
DATABASE_INI_SWITCHES(CdmDbinfo, "FUN_08e99d84", "d_09d1f6d0", "d_09d1f6d4", "d_09d1f6d8", "d_09d1f6dc")
DATABASE_INI_SWITCHES(CdmUnit28, "FUN_08e99ee4", "d_09d1f6e0", "d_09d1f6e4", "d_09d1f6e8", "d_09d1f6ec")
DATABASE_INI_SWITCHES(CdmAcline, "FUN_08e9a1fc", "d_09d1f770", "d_09d1f774", "d_09d1f778", "d_09d1f77c")
DATABASE_INI_SWITCHES(Cdmtools, "FUN_08e9a47c", "d_09d1f818", "d_09d1f81c", "d_09d1f820", "d_09d1f824")
DATABASE_INI_SWITCHES(CdmUnit31, "FUN_08e9a5c4", "d_09d1f828", "d_09d1f82c", "d_09d1f830", "d_09d1f834")
DATABASE_INI_SWITCHES(CCdmOSDirectoryIterator, "FUN_08e9a8a4", "d_09d1f838", "d_09d1f83c", "d_09d1f840", "d_09d1f844")
DATABASE_INI_SWITCHES(CdmUnit33, "FUN_08e9a9cc", "d_09d1f848", "d_09d1f84c", "d_09d1f850", "d_09d1f854")
DATABASE_INI_SWITCHES(CCdmJobQueue, "FUN_08e9b2d4", "d_09d1f858", "d_09d1f85c", "d_09d1f860", "d_09d1f864")
DATABASE_INI_SWITCHES(CdmUnit35, "FUN_08e9b48c", "d_09d1f868", "d_09d1f86c", "d_09d1f870", "d_09d1f874")
DATABASE_INI_SWITCHES(CdmSingleFileDriver, "FUN_08e9b9dc", "d_09d1f878", "d_09d1f87c", "d_09d1f880", "d_09d1f884")
DATABASE_INI_SWITCHES(CdmUnit37, "FUN_08e9bb08", "d_09d1f888", "d_09d1f88c", "d_09d1f890", "d_09d1f894")
DATABASE_INI_SWITCHES(CCdmFileSystemAccess, "FUN_08e9c788", "d_09d1f898", "d_09d1f89c", "d_09d1f8a0", "d_09d1f8a4")
DATABASE_INI_SWITCHES(CdmUnit39, "FUN_08e9c900", "d_09d22208", "d_09d2220c", "d_09d22210", "d_09d22214")
DATABASE_INI_SWITCHES(CdmUnit40, "FUN_08e9cb68", "d_09d22218", "d_09d2221c", "d_09d22220", "d_09d22224")

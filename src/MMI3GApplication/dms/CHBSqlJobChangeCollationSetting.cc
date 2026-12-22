/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN9CHBSqlJobC2EiiP14CHBSqlDatabase=0x08321cc0 _ZN36CHBSqlJobChangeCollationSettingEventC1Eii=0x08317cfc _ZN36CHBSqlJobChangeCollationSettingEventC1EiiRK12CHBSqlResultRK9CHBString=0x08317d54 _ZTV36CHBSqlJobChangeCollationSettingEvent=0x09487a68 _ZN31CHBSqlJobChangeCollationSettingC1ERKiP14CHBSqlDatabaseP15CHBSqlCollationRK9CHBStringS7_=0x08317e74 _ZTV31CHBSqlJobChangeCollationSetting=0x09487aa0 */
#pragma interface

#include "CHBSqlJob.h"

extern const char msgNoCollation[] __asm__("s_09487afc");
extern const char msgLocaleNotChanged[] __asm__("s_09487b2c");

class CHBSqlCollator {
public:
    virtual void vf0_Collator();
    virtual void vf1_Collator();
    virtual void vf2_Collator();
    virtual void vf3_Collator();
    virtual void vf4_Collator();
    virtual void vf5_Collator();
    virtual void vf6_Collator();
    virtual void vf7_Collator();
    virtual void vf8_Collator();
    virtual void vf9_Collator();
    virtual int setLocale(const CHBString &locale, const CHBString &variant);
    virtual void setStrength(int strength);
};

struct CHBSqlCollationEntry {
    CHBString m_name;
    CHBSqlCollator *m_collator;
};

struct CHBSqlCollation {
    CHBSqlCollationEntry &operator[](int index) __asm__("FUN_08317f14");
    int count() const { return m_count; }

    int m_count;
};

class CHBSqlJobChangeCollationSettingEvent : public CHBSqlJobEvent {
public:
    CHBSqlJobChangeCollationSettingEvent(int client, int setting);
    CHBSqlJobChangeCollationSettingEvent(int client, int setting, const CHBSqlResult &result, const CHBString &message);
    virtual ~CHBSqlJobChangeCollationSettingEvent();

private:
    int m_setting;
};

class CHBSqlJobChangeCollationSetting : public CHBSqlJob {
public:
    CHBSqlJobChangeCollationSetting(const int &client, CHBSqlDatabase *database, CHBSqlCollation *collation,
                                    const CHBString &locale, const CHBString &variant);
    virtual ~CHBSqlJobChangeCollationSetting();
    virtual int execute() __asm__("FUN_08317f28");
    virtual void vf4_WorkerJob();
    virtual void sendResult();
    virtual void sendError(const CHBSqlResult &result, const CHBString &message);

private:
    CHBSqlCollation *m_collation;
    CHBString m_locale;
    CHBString m_variant;
    int m_keyLevel;
    int m_setting;
};

CHBSqlJobChangeCollationSettingEvent::CHBSqlJobChangeCollationSettingEvent(int client, int setting)
    : CHBSqlJobEvent(client, 0, CHBSqlResult(SQL_OK), sqlNoMessage), m_setting(setting)
{
}

CHBSqlJobChangeCollationSettingEvent::CHBSqlJobChangeCollationSettingEvent(int client, int setting,
                                                                           const CHBSqlResult &result,
                                                                           const CHBString &message)
    : CHBSqlJobEvent(client, 0, result, message), m_setting(setting)
{
}

CHBSqlJobChangeCollationSetting::CHBSqlJobChangeCollationSetting(const int &client, CHBSqlDatabase *database,
                                                                 CHBSqlCollation *collation, const CHBString &locale,
                                                                 const CHBString &variant)
    : CHBSqlJob(client, 0, database), m_collation(collation), m_locale(locale), m_variant(variant), m_keyLevel(-1),
      m_setting(1)
{
}

int CHBSqlJobChangeCollationSetting::execute()
{
    if (!m_locale.isEmpty()) {
        if (!m_database->hasCollation()) {
            sendError(CHBSqlResult(SQL_NO_COLLATION), CHBString(msgNoCollation));
        } else if (m_database->isOpen()) {
            CHBSqlResult result(SQL_OK);
            for (int i = 0; i < m_collation->count() && result.isOk(); i++) {
                if (!(*m_collation)[i].m_collator->setLocale(m_locale, m_variant))
                    result.m_code = SQL_LOCALE_NOT_CHANGED;
            }
            if (result.isOk())
                sendResult();
            else
                sendError(result, CHBString(msgLocaleNotChanged));
        } else {
            sendError(CHBSqlResult(m_database->errorCode()), CHBString(m_database->errorMessage()));
        }
    } else if (m_keyLevel != -1) {
        int strength = 3;
        if (m_keyLevel == 0)
            strength = 0;
        else if (m_keyLevel == 1)
            strength = 1;
        else if (m_keyLevel == 2)
            strength = 2;
        for (int i = 0; i < m_collation->count(); i++)
            (*m_collation)[i].m_collator->setStrength(strength);
        sendResult();
    }
    return 1;
}

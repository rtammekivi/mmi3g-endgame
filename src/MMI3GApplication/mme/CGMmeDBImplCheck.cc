/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 d_09a31390=0x09a31390 _ZN8CGQdbApiC1ERK9CHBString=0x08f94574 _ZN8CGQdbApiD1Ev=0x08f94788 _ZN11CConfigFileC1EPKc=0x083eb6c4 _ZN11CConfigFileD1Ev=0x083eb680 _Znaj=0x0807e760 _ZdaPv=0x0807e79c strcmp=0x0804bcd4 strdup=0x0804b698 dirname=0x080497dc realpath=0x0804a0f0 free=0x0805e7a0 */
#include "CGMmeDevCtrl.h"
#include "CGMmeDBImpl.h"
#include "CConfigFile.h"

extern "C" {
int strcmp(const char *a, const char *b);
char *strdup(const char *text);
char *dirname(char *path);
char *realpath(const char *path, char *resolved);
void free(void *memory);
}

extern const CHBTraceInfo checkTrace __asm__("d_09cda130");
extern const unsigned short pathSize __asm__("d_099427d4");

extern const char sSchemaFile[] __asm__("s_094f96b4");
extern const char sBaseSchema[] __asm__("s_094f96c0");
extern const char sBackupDir[] __asm__("s_094f9738");
extern const char sFilename[] __asm__("s_094f9784");
extern const char sCannotConnect[] __asm__("s_094f97a4");
extern const char sDataSource[] __asm__("s_094f97bc");
extern const char sParseError[] __asm__("s_094f97cc");

void CGMmeDBImpl::checkDatabase()
{
    CHBTrace trace(&checkTrace);
    CGQdbApi qdb(CHBString(m_devCtrl->config()->m_deviceName.c_str()));
    if (qdb.connect(1)) {
        trace.error(sCannotConnect, qdb.path().c_str());
    } else {
        if (qdb.dataSource() != emptyPath) {
            trace.info(sDataSource, qdb.dataSource().c_str());
            CConfigFile file(m_devCtrl->config()->m_qdbConfigFile.c_str());
            if (!file.load()) {
                int state = 3;
                char *resolved = new char[pathSize];
                const char *section = m_devCtrl->config()->qdbSection(DATABASE_LIBRARY).c_str();
                realpath(qdb.dataSource().c_str(), resolved);
                int isSame = !strcmp(qdb.dataSource().c_str(), resolved);
                if (file.keyHasValue(section, sFilename, qdb.dataSource().c_str()) ||
                    (!isSame && file.keyHasValue(section, sFilename, resolved))) {
                    state = 0;
                } else {
                    char *copy = 0;
                    if ((!isSame && (copy = strdup(qdb.dataSource().c_str()),
                                     file.keyHasValue(section, sBackupDir, dirname(copy)))) ||
                        file.keyHasValue(section, sBackupDir, dirname(resolved))) {
                        state = 1;
                    } else {
                        const CConfigValueList *schema = file.getKeyValues(section, sSchemaFile);
                        const CHBString &dataSource = qdb.dataSource();
                        if (schema && schema->count() > 0 && dataSource.find((*schema)[0]) != dataSource.end()) {
                            state = 2;
                        } else {
                            schema = file.getKeyValues(section, sBaseSchema);
                            if (schema && schema->count() > 0 &&
                                dataSource.find((*schema)[0]) != dataSource.end())
                                state = 2;
                        }
                    }
                    if (copy)
                        free(copy);
                }
                m_if.setDatabaseState(state);
                if (state != 3)
                    m_checked = 1;
                if (resolved)
                    delete[] resolved;
            } else {
                trace.info(sParseError, file.fileName());
            }
        }
        qdb.disconnect();
    }
}

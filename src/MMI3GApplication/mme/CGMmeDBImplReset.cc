/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 d_09a31390=0x09a31390 _ZN11CConfigFileC1EPKc=0x083eb6c4 _ZN11CConfigFileD1Ev=0x083eb680 __get_errno_ptr=0x0804acc0 remove=0x08049c04 fopen=0x0804b778 fclose=0x0804b98c */
#include "CGMmeDevCtrl.h"
#include "CGMmeDBImpl.h"
#include "CConfigFile.h"

extern "C" {
int *__get_errno_ptr() __attribute__((const));
int remove(const char *path);
FILE *fopen(const char *name, const char *mode);
int fclose(FILE *file);
}

extern const CHBTraceInfo resetTrace __asm__("d_09cda148");

extern const char sSchemaFile[] __asm__("s_094f96b4");
extern const char sBaseSchema[] __asm__("s_094f96c0");
extern const char sNotConfigured[] __asm__("s_094f96cc");
extern const char sReadMode[] __asm__("s_094f9708");
extern const char sSchemaMissing[] __asm__("s_094f970c");
extern const char sBackupDir[] __asm__("s_094f9738");
extern const char sSlash[] __asm__("s_094f9744");
extern const char sRemoved[] __asm__("s_094f9748");
extern const char sNotRemoved[] __asm__("s_094f975c");
extern const char sFilename[] __asm__("s_094f9784");
extern const char sCannotParse[] __asm__("s_094f9790");

enum { FILE_NOT_FOUND = 2, NOT_A_DIRECTORY = 20 };

int CGMmeDBImpl::nextDatabase(int database)
{
    switch (database) {
    case 0:
        return 1;
    case 1:
        return 2;
    case 2:
        return 3;
    case 3:
        return 4;
    case 4:
        return 4;
    }
    return 4;
}

void CGMmeDBImpl::resetToFactory()
{
    CHBTrace trace(&resetTrace);
    int result = 0;
    CConfigFile file(m_devCtrl->config()->m_qdbConfigFile.c_str());
    int database = 0;
    int error = file.load();
    if (error)
        result = 2;
    if (!error) {
        for (; database != nextDatabase(database) && !result; database = nextDatabase(database)) {
            if (m_devCtrl->config()->qdbSection(database).length()) {
                const char *section = m_devCtrl->config()->qdbSection(database).c_str();
                const CConfigValueList *schema = file.getKeyValues(section, sSchemaFile);
                if (!schema || !schema->count()) {
                    schema = file.getKeyValues(section, sBaseSchema);
                    if (!schema || !schema->count()) {
                        result = 1;
                        trace.error(sNotConfigured, section);
                        break;
                    }
                }
                FILE *schemaFile = fopen((*schema)[0].c_str(), sReadMode);
                if (schemaFile) {
                    fclose(schemaFile);
                } else {
                    result = 1;
                    trace.error(sSchemaMissing, (*schema)[0].c_str());
                }
            }
        }
        for (database = 0; database != nextDatabase(database) && !result; database = nextDatabase(database)) {
            CHBString path;
            if (database == DATABASE_ALL)
                continue;
            if (!m_devCtrl->config()->qdbSection(database).length())
                continue;
            const CConfigValueList *directories =
                file.getKeyValues(m_devCtrl->config()->qdbSection(database).c_str(), sBackupDir);
            if (directories) {
                for (int i = 0; i < directories->count() && !result; i++) {
                    CHBString directory((*directories)[i]);
                    if (directory.charAt(directory.length()) == '/')
                        path = directory + m_devCtrl->config()->qdbSection(database);
                    else
                        path = directory + CHBString(sSlash) + m_devCtrl->config()->qdbSection(database);
                    int failed = remove(path.c_str());
                    if (!failed || *__get_errno_ptr() == FILE_NOT_FOUND || *__get_errno_ptr() == NOT_A_DIRECTORY) {
                        if (!failed)
                            trace.info(sRemoved, path.c_str());
                    } else {
                        trace.error(sNotRemoved, path.c_str(), *__get_errno_ptr());
                        result = 2;
                    }
                }
            }
        }
        for (database = 0; database != nextDatabase(database) && !result; database = nextDatabase(database)) {
            if (database != DATABASE_ALL && m_devCtrl->config()->qdbSection(database).length()) {
                const CConfigValueList *files =
                    file.getKeyValues(m_devCtrl->config()->qdbSection(database).c_str(), sFilename);
                if (files) {
                    int failed = remove((*files)[0].c_str());
                    if (!failed || *__get_errno_ptr() == FILE_NOT_FOUND || *__get_errno_ptr() == NOT_A_DIRECTORY) {
                        if (!failed)
                            trace.info(sRemoved, (*files)[0].c_str());
                    } else {
                        trace.error(sNotRemoved, (*files)[0].c_str(), *__get_errno_ptr());
                        result = 2;
                    }
                } else {
                    result = 2;
                }
            }
        }
    } else {
        trace.error(sCannotParse, m_devCtrl->config()->m_qdbConfigFile.c_str());
    }
    m_if.responseResetToFactory(result);
}

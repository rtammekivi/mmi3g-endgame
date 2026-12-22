/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CBrowserErrorDataC1ERKii=0x083a54fc _ZN17CBrowserErrorDataD1Ev=0x083a5510 _ZN23CBrowserCertificateFileD1Ev=0x08c7aa60 _ZN26CBrowserAddCertificateDataC1Ei=0x083a5f74 _ZN26CBrowserAddCertificateDataD1Ev=0x083a5f84 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZdaPv=0x0807e79c _Znaj=0x0807e760 */
#include "CHBEZWorkerThread.h"

extern const char s_file[] __asm__("s_094ece74");
extern const char s_tooMany[] __asm__("s_094eda74");
extern const char s_openFailed[] __asm__("s_094edabc");
extern const char s_opened[] __asm__("s_094edaf0");
extern const char s_wrongSize[] __asm__("s_094edb24");
extern const char s_root[] __asm__("s_094edb60");
extern const char s_ca[] __asm__("s_094edb74");
extern const char s_server[] __asm__("s_094edb88");
extern const char s_client[] __asm__("s_094edba0");
extern const char s_crl[] __asm__("s_094edbb8");
extern const char s_certificate[] __asm__("s_094edbcc");
extern const char s_imported[] __asm__("s_094edc0c");
extern const char s_noMemory[] __asm__("s_094edc58");
extern const char s_decodingFailed[] __asm__("s_094edc64");
extern const char s_databaseFull[] __asm__("s_094edc78");
extern const char s_alreadyExists[] __asm__("s_094edc84");
extern const char s_addFailed[] __asm__("s_094edc98");
extern const char s_unknown[] __asm__("s_094edca8");
extern const char s_importFailed[] __asm__("s_094edcb0");
extern const char s_closed[] __asm__("s_094edce8");

class CBrowserErrorData {
public:
    CBrowserErrorData(const int &code, int detail);
    ~CBrowserErrorData();

private:
    int m_0[2];
};

class CBrowserAddCertificateData {
public:
    CBrowserAddCertificateData(int result);
    ~CBrowserAddCertificateData();

private:
    int m_0[1];
};

struct CertificateImport {
    int m_format;
    int m_type;
    int m_authMode;
    const char *m_password;
    char *m_data;
    int m_size;
    int m_24[2];
};

void postEvent(const CBrowserErrorData &data) __asm__("FUN_083af190");
void postEvent(const CBrowserAddCertificateData &data) __asm__("FUN_083af6e8");
int openCertificates(void *browser, int *database) __asm__("FUN_08a444b8");
void closeCertificates(void *browser, int database) __asm__("FUN_08a444e4");
int importCertificate(int database, CertificateImport *import, int flags) __asm__("FUN_08a5f7e4");

void CHBEZWorkerThread::processAddCertificate(const CBrowserAddCertificateMsg *msg)
{
    CHBTrace trace(&traceMessage);
    if (!m_front) {
        hbAssertFailed(1759, s_file);
        postEvent(CBrowserErrorData(0x8000000b, 0));
        return;
    }
    int result = 1;
    if (m_certificateCount >= 1024) {
        trace.error(s_tooMany);
        CBrowserAddCertificateData data(3);
        postEvent(CBrowserAddCertificateData(3));
        return;
    }
    {
        int size = msg->file().size();
        char *buffer = new char[size];
        if (buffer) {
            int database;
            int error = openCertificates(m_front->browser(), &database);
            if (error) {
                trace.warning(s_openFailed, error);
                CBrowserAddCertificateData data(1);
                postEvent(CBrowserAddCertificateData(1));
                delete[] buffer;
                return;
            }
            trace.info(s_opened);
            int copied = msg->file().read(buffer, size, 0);
            if (copied != size)
                trace.warning(s_wrongSize, copied, size);
            int type = 0;
            CHBString name(s_root);
            switch (msg->m_type) {
            case 0:
                type = 0;
                name = s_root;
                break;
            case 1:
                type = 1;
                name = s_ca;
                break;
            case 2:
                type = 2;
                name = s_server;
                break;
            case 3:
                type = 3;
                name = s_client;
                break;
            case 4:
                type = 4;
                name = s_crl;
                break;
            default:
                name = s_root;
                break;
            }
            trace.info(s_certificate, size, name.c_str(), msg->m_authMode);
            CertificateImport import;
            clearMemory(&import, 0, sizeof(import));
            import.m_format = 1;
            import.m_type = type;
            import.m_authMode = msg->m_authMode;
            {
                CHBString password = msg->password();
                import.m_password = password.c_str();
                import.m_data = buffer;
                import.m_size = size;
            }
            int index = importCertificate(database, &import, 0);
            if (index >= 0) {
                result = 0;
                m_certificateCount++;
                trace.info(s_imported, index, m_certificateCount);
            } else {
                CHBString text;
                switch (index) {
                case -2:
                    result = 2;
                    text = s_noMemory;
                    break;
                case -4:
                    result = 4;
                    text = s_decodingFailed;
                    break;
                case -5:
                    result = 3;
                    text = s_databaseFull;
                    break;
                case -3:
                    result = 5;
                    text = s_alreadyExists;
                    break;
                case -1:
                    result = 1;
                    text = s_addFailed;
                    break;
                default:
                    result = 1;
                    text = s_unknown;
                    break;
                }
                trace.warning(s_importFailed, text.c_str());
            }
            closeCertificates(m_front->browser(), database);
            trace.info(s_closed, result);
            delete[] buffer;
        }
        CBrowserAddCertificateData data(result);
        postEvent(CBrowserAddCertificateData(result));
    }
}

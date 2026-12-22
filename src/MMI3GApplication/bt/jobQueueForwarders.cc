/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

class CPhonebookJobs {
public:
    void start() __asm__("FUN_08879bdc");
    void stop() __asm__("FUN_08879c44");
};

class CPhonebookJobOwner {
public:
    void startJobs() __asm__("FUN_0887b0f4");
    void stopJobs() __asm__("FUN_0887c034");

private:
    char m_owner[304];
    CPhonebookJobs m_jobs;
};

void CPhonebookJobOwner::startJobs()
{
    m_jobs.start();
}

void CPhonebookJobOwner::stopJobs()
{
    m_jobs.stop();
}

class CStorageJobQueue {
public:
    void finish() __asm__("FUN_08883070");
};

class CStorageJobOwner {
public:
    void finishRead() __asm__("FUN_088a14bc");
    void finishWrite() __asm__("FUN_088a161c");

private:
    char m_owner[1416];
    CStorageJobQueue m_jobs;
};

void CStorageJobOwner::finishRead()
{
    m_jobs.finish();
}

void CStorageJobOwner::finishWrite()
{
    m_jobs.finish();
}

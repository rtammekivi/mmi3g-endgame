#include "hbsystime.h"

const char sHBSysTimePath2ShmObj[] = "/hbsystime";
const short HBSysTimeMajorVersion = 1;
const short HBSysTimeMinorVersion = 0;

static HBSysTimeShm *m_pSystemOffsets;
static int m_iErrorShm;

void __attribute__((destructor)) hbsystime_deinit(void)
{
    if (m_pSystemOffsets != NULL) {
        munmap(m_pSystemOffsets, sizeof(m_pSystemOffsets));
        m_pSystemOffsets = NULL;
    }
}

int isShmVersionCompatible(void)
{
    int ret = 0;

    if (m_pSystemOffsets == NULL
        || m_pSystemOffsets->sMajorVersion != HBSysTimeMajorVersion
        || m_pSystemOffsets->sMinorVersion < HBSysTimeMinorVersion)
        ret = -1;
    return ret;
}

int isShmInitialized(void)
{
    register int zero __asm__("r13") = 0;
    register int ret __asm__("r9");
    int fd;

    if (m_pSystemOffsets == NULL) {
        if (m_iErrorShm != 0 && m_iErrorShm != ENOENT) {
            ret = -1;
            errno = m_iErrorShm;
        } else {
            errno = zero;
            fd = shm_open(sHBSysTimePath2ShmObj, O_RDWR, 0666);
            if (fd == -1) {
                m_iErrorShm = errno;
            } else {
                m_pSystemOffsets = mmap(0, sizeof(*m_pSystemOffsets), PROT_READ, MAP_SHARED, fd, zero);
                if (m_pSystemOffsets == MAP_FAILED) {
                    m_pSystemOffsets = (void *)zero;
                    m_iErrorShm = errno;
                }
                close(fd);
            }
            ret = isShmVersionCompatible();
        }
    } else {
        ret = isShmVersionCompatible();
    }
    return ret;
}

time_t hb_time(time_t *tloc)
{
    time_t offset = 0;
    time_t now;
    int ret;

    errno = 0;
    ret = isShmInitialized();
    printf("Error: %d\n", ret);
    if (ret == 0 && m_pSystemOffsets != NULL)
        offset = m_pSystemOffsets->tOffset;
    else
        errno = EIO;
    now = time(NULL) + offset;
    if (tloc != NULL)
        *tloc = now;
    return now;
}

int hb_clock_gettime(struct timespec *tp)
{
    int ret = -1;

    errno = 0;
    isShmInitialized();
    if (tp != NULL) {
        ret = clock_gettime(CLOCK_REALTIME, tp);
        if (ret == 0 && isShmInitialized() == 0) {
            tp->tv_sec += m_pSystemOffsets->tOffset;
        } else {
            ret = -1;
            errno = EIO;
        }
    }
    return ret;
}

void hb_tzset(void)
{
    tzset();
}

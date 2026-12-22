#include <string.h>
#include "lvm.h"
#include "lvm_util.h"
#include "res_comm.h"
#include "res_error.h"

extern res_comm_t *comm_channels[RES_COMM_CHANNELS] __asm__("d_08070d48");
extern pthread_mutex_t comm_list_mutex __asm__("d_0806c88c");
extern const char *comm_keywords[RES_COMM_KEYWORDS] __asm__("d_0806c7b4");
extern int comm_put_count __asm__("d_0806e8a0");

int pthread_mutex_lock_test(pthread_mutex_t *mutex, const char *keyword)
{
    int ret;

    ret = pthread_mutex_trylock(mutex);
    if (ret == 0)
        return 0;
    ret = pthread_mutex_lock(mutex);
    if (ret != 0)
        LVM_TRACE(LVM_LOG_TRACE, 32, "thread %d failed to lock (keyword %s)\n", pthread_self(), keyword);
    return ret;
}

int res_comm_init(res_comm_t *comm)
{
    pthread_mutexattr_t attr;
    int i;

    if (comm == NULL) {
        LVM_TRACE(LVM_LOG_ERROR, 51, "encountered null pointer\n");
        return -1;
    }
    pthread_mutexattr_init(&attr);
    pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);
    memset(comm, 0, sizeof(*comm));
    pthread_mutex_init(&comm->in.mutex, &attr);
    pthread_mutex_init(&comm->out.mutex, &attr);
    LVM_TRACE(LVM_LOG_DEBUG, 63, "mutexi: %p\n", &comm->in.mutex);
    LVM_TRACE(LVM_LOG_DEBUG, 64, "mutexo: %p\n", &comm->out.mutex);
    LVM_TRACE(LVM_LOG_DEBUG, 65, "mutexl: %p\n", &comm_list_mutex);
    sem_init(&comm->sem, 0, 0);
    for (i = 0; i < RES_COMM_CHANNELS; i++) {
        if (comm_channels[i] == NULL) {
            comm_channels[i] = comm;
            break;
        }
    }
    return 0;
}

int res_comm_deinit(res_comm_t *comm)
{
    int i;

    if (comm == NULL)
        return -1;
    LVM_TRACE(LVM_LOG_DEBUG, 88, "Locking comm mutex0 %p for destruction\n", &comm->in.mutex);
    pthread_mutex_lock_test(&comm->out.mutex, "destruct1");
    LVM_TRACE(LVM_LOG_DEBUG, 90, "Locking comm mutex1 %p for destruction\n", &comm->out.mutex);
    pthread_mutex_lock_test(&comm->in.mutex, "destruct2");
    sem_destroy(&comm->sem);
    pthread_mutex_destroy(&comm->in.mutex);
    pthread_mutex_destroy(&comm->out.mutex);
    pthread_mutex_lock_test(&comm_list_mutex, "list remove");
    for (i = 0; i < RES_COMM_CHANNELS; i++) {
        if (comm_channels[i] == comm) {
            comm_channels[i] = NULL;
            break;
        }
    }
    pthread_mutex_unlock(&comm_list_mutex);
    return 0;
}

int res_comm_buf_put(res_comm_buf_t *buf, unsigned char c)
{
    int ret = -1;

    pthread_mutex_lock_test(&buf->mutex, "buf put");
    if (buf->count < sizeof(buf->data)) {
        buf->data[buf->wr] = c;
        buf->count++;
        buf->wr = (buf->wr + 1) & (RES_COMM_BUFSIZE - 1);
        comm_put_count++;
        ret = 0;
    }
    pthread_mutex_unlock(&buf->mutex);
    return ret;
}

int res_comm_buf_putstr(res_comm_buf_t *buf, const char *s)
{
    int ret = 0;
    int timeout = 500;

    if (buf == NULL || s == NULL)
        return -1;
    while (*s != '\0') {
        ret = res_comm_buf_put(buf, *s);
        if (ret != 0) {
            if (timeout == 0) {
                ret = -1;
                break;
            }
            if (timeout > 0) {
                lvm_delay(25);
                timeout--;
            }
        } else {
            s++;
        }
        if (buf->stop)
            break;
    }
    if (timeout == 0)
        LVM_TRACE(LVM_LOG_ERROR, 173, "Failed to send data to client, timeout!\n");
    return ret;
}

int res_comm_input_puts(res_comm_t *comm, const char *s)
{
    if (comm == NULL || s == NULL)
        return -1;
    if (strcmp("+++ABORT\n", s) == 0) {
        if (comm->on_close != NULL)
            comm->on_close(comm->close_arg);
    } else {
        res_comm_buf_putstr(&comm->in, s);
        sem_post(&comm->sem);
    }
    return 0;
}

void res_comm_buf_stop(res_comm_buf_t *buf)
{
    if (buf != NULL)
        buf->stop++;
}

void res_comm_buf_resume(res_comm_buf_t *buf)
{
    if (buf != NULL)
        buf->stop = 0;
}

int res_comm_input_put(res_comm_t *comm, unsigned char c)
{
    int ret;

    ret = res_comm_buf_put(&comm->in, c);
    sem_post(&comm->sem);
    return ret;
}

static inline unsigned char res_comm_checksum(const char *s)
{
    unsigned char sum = 0;

    while (*s != '\0')
        sum += *s++;
    return sum + ',' + '*';
}

int res_comm_buf_putline(res_comm_buf_t *buf, const char *line)
{
    char text[RES_COMM_LINESIZE + 1];

    memset(text, 0, sizeof(text));
    sprintf(text, "%s,*%02X\n", line, res_comm_checksum(line));
    LVM_TRACE(LVM_LOG_DEBUG, 220, "LIN ! %s", text);
    return res_comm_buf_putstr(buf, text);
}

int res_comm_buf_get(res_comm_buf_t *buf)
{
    int ret = -1;

    pthread_mutex_lock_test(&buf->mutex, "buf get");
    if (buf->count > 0) {
        ret = buf->data[buf->rd];
        buf->rd = (buf->rd + 1) & (RES_COMM_BUFSIZE - 1);
        buf->count--;
    }
    pthread_mutex_unlock(&buf->mutex);
    return ret;
}

int res_comm_output_get(res_comm_t *comm)
{
    return res_comm_buf_get(&comm->out);
}

int res_comm_output_read(res_comm_t *comm, unsigned char *data, int size)
{
    int count = 0;
    int c;

    do {
        c = res_comm_buf_get(&comm->out);
        if (size > 0 && c > 0) {
            *data++ = c;
            size--;
            count++;
        }
    } while (c > 0 && size > 0);
    return count;
}

int res_comm_output_avail(res_comm_t *comm)
{
    int ret;

    pthread_mutex_lock_test(&comm->out.mutex, "out avail");
    ret = comm->out.count;
    pthread_mutex_unlock(&comm->out.mutex);
    return ret;
}

int res_comm_set_callback(res_comm_t *comm, int (*on_close)(void *arg), void *arg)
{
    comm->on_close = on_close;
    comm->close_arg = arg;
    return 0;
}

int res_comm_set_notify(res_comm_t *comm, int (*notify)(void *arg), void *arg)
{
    comm->notify = notify;
    comm->notify_arg = arg;
    return 0;
}

static inline void res_comm_notify(res_comm_t *comm)
{
    if (comm->notify_arg != NULL && res_comm_output_avail(comm))
        comm->notify(comm->notify_arg);
}

int res_comm_send_line(res_comm_t *comm, const char *line)
{
    int ret;

    LVM_TRACE(LVM_LOG_INFO, 323, "Sending Line: [%s]\n", line);
    pthread_mutex_lock_test(&comm->out.mutex, "send line");
    res_comm_notify(comm);
    pthread_mutex_unlock(&comm->out.mutex);
    ret = res_comm_buf_putline(&comm->out, line);
    pthread_mutex_lock_test(&comm->out.mutex, "send line 2");
    res_comm_notify(comm);
    pthread_mutex_unlock(&comm->out.mutex);
    return ret;
}

const char *res_comm_strerror(int code)
{
    switch (code) {
    default:
        return "UKNOWN ERROR CODE";
    case RES_E_SYNTAX:
        return "?SYNTAX ERROR";
    case RES_E_NONE:
        return "NONE";
    case RES_E_UNKNOWN:
        return "UNKNOWN ERROR";
    case RES_E_IN_USE:
        return "RESOURCE IN USE";
    case RES_E_NOT_FOUND:
        return "RESOURCE NOT FOUND";
    case RES_E_CONDITION:
        return "CONDITION NOT MET";
    case RES_E_REFERENCED:
        return "OBJECT REFERENCED";
    case RES_E_OBJECT:
        return "OBJECT FAILURE";
    case RES_E_EXISTS:
        return "RESOURCE EXISTS";
    case RES_E_NO_MEMORY:
        return "OUT OF MEMORY";
    case RES_E_INVALID_CONFIG:
        return "INVALID CONFIG";
    case RES_E_INTRUSION:
        return "INTRUSION ATTEMPT DETECTED";
    case RES_E_NO_CONFIG:
        return "NO CONFIG";
    case RES_E_CONFIG:
        return "CONFIGURATION ERROR";
    case RES_E_NO_PACKAGE_DIR:
        return "PACKAGE DIRECTORY DOES NOT EXIST";
    case RES_E_NO_DEFINITION_DIR:
        return "DEFINITION DIRECTORY NOT FOUND";
    case RES_E_LIMIT:
        return "EXCEEDED INTERNAL LIMIT";
    case RES_E_DATA:
        return "DATA ERROR";
    case RES_E_CONFIG_DAMAGED:
        return "CONFIG DATA DAMAGED";
    case RES_E_IO:
        return "IO ERROR";
    case RES_E_NO_FILE:
        return "NO SUCH FILE";
    case RES_E_WRITE_PROTECT:
        return "WRITE PROTECT";
    case RES_E_ABORTED:
        return "OPERATION ABORTED";
    case RES_E_INVALID:
        return "INVALID OPERATION";
    case RES_E_UTILITY:
        return "UTILITY MISSING";
    case RES_E_NOT_IMPLEMENTED:
        return "REQUIRED FUNCTION NOT IMPLEMENTED";
    case RES_E_PARAMETER:
        return "PARAMETER ERROR";
    case RES_E_NO_DEVICE:
        return "NO SUCH DEVICE";
    }
}

int res_comm_keyword(const char *word)
{
    unsigned int i;

    if (word == NULL)
        return RES_COMM_KEYWORDS;
    for (i = 0; i < RES_COMM_KEYWORDS; i++) {
        if (strcmp(word, comm_keywords[i]) == 0)
            return i;
    }
    return RES_COMM_KEYWORDS;
}

int res_comm_send_result(res_comm_t *comm, int code)
{
    char text[0x101];

    memset(text, 0, sizeof(text));
    if (code < 0)
        snprintf(text, sizeof(text) - 1, "200 RESULT %d,%s,%d,%s", code != 0, code == 0 ? "OK" : "ERROR", 20 - code,
                 res_comm_strerror(code));
    else
        snprintf(text, sizeof(text) - 1, "200 RESULT %d,%s,%d,%s", code != 0, code == 0 ? "OK" : "ERROR", code,
                 res_comm_strerror(code));
    return res_comm_send_line(comm, text);
}

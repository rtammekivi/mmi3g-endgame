#include <errno.h>
#include <semaphore.h>
#include <stdlib.h>
#include <string.h>
#include "lvm.h"
#include "lvm_util.h"
#include "res_base.h"
#include "res_comm.h"
#include "res_env.h"
#include "res_error.h"
#include "res_if.h"

enum res_comm_keyword {
    KEYWORD_MOUNT,
    KEYWORD_STORAGE,
    KEYWORD_DEVICE,
    KEYWORD_AS,
    KEYWORD_FROM,
    KEYWORD_TO,
    KEYWORD_MODE_RAW,
    KEYWORD_TYPE_HDD,
    KEYWORD_READ,
    KEYWORD_REMOVE,
    KEYWORD_FILEDEF,
    KEYWORD_PACKAGE,
    KEYWORD_DISPLAY,
    KEYWORD_RESOURCES,
    KEYWORD_INSTALL,
    KEYWORD_ACTIVATE,
    KEYWORD_SET,
    KEYWORD_POST,
    KEYWORD_PROCESS,
    KEYWORD_SYSTEM,
    KEYWORD_COMMAND,
    KEYWORD_DOWN,
    KEYWORD_EXIT,
    KEYWORD_DISMOUNT,
    KEYWORD_LINK,
    KEYWORD_ON,
    KEYWORD_DEACTIVATE,
    KEYWORD_SLEEPING,
    KEYWORD_RAW,
    KEYWORD_REPAIR,
    KEYWORD_REPLACE,
    KEYWORD_WITH,
    KEYWORD_ORPHANED,
    KEYWORD_DISCARD,
    KEYWORD_FILE,
    KEYWORD_DEFINITIONS,
    KEYWORD_DEFINITION,
    KEYWORD_DECLARE,
    KEYWORD_BE,
    KEYWORD_EXECUTE,
    KEYWORD_QUICK,
    KEYWORD_CHECK,
    KEYWORD_OF,
    KEYWORD_INITIALISE,
    KEYWORD_THOROUGH,
    KEYWORD_COMMIT,
    KEYWORD_ACTIVATION,
    KEYWORD_PERSISTENT,
    KEYWORD_UNSET,
    KEYWORD_OPTION,
    KEYWORD_UNPACK,
    KEYWORD_KEY,
    KEYWORD_VALUE
};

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
        __asm__ ("" : "+m" (buf->rd));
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

int res_comm_analyze_line(res_comm_t *comm, const char *line)
{
    char delim[] = ", ";
    char *token[RES_COMM_TOKENS] = { 0 };
    int ret = RES_E_SYNTAX;
    int changed = 0;
    int activated = 0;
    char *copy;
    int i;

    if (line == NULL)
        return -1;
    copy = malloc(strlen(line) + 2);
    if (copy != NULL) {
        strcpy(copy, line);
        token[0] = strtok(copy, delim);
        for (i = 1; i < RES_COMM_TOKENS; i++)
            token[i] = strtok(NULL, delim);
        if (res_comm_keyword(token[0]) == KEYWORD_DISCARD && res_comm_keyword(token[1]) == KEYWORD_ORPHANED &&
            res_comm_keyword(token[2]) == KEYWORD_FILE && res_comm_keyword(token[3]) == KEYWORD_DEFINITIONS &&
            res_comm_keyword(token[4]) == KEYWORD_FROM && res_comm_keyword(token[5]) == KEYWORD_STORAGE &&
            res_comm_keyword(token[6]) == KEYWORD_DEVICE && token[7] != NULL) {
            ret = res_if_discard_orphans(token[7]);
            changed++;
        }
        if (res_comm_keyword(token[0]) == KEYWORD_REMOVE && res_comm_keyword(token[1]) == KEYWORD_FILE &&
            res_comm_keyword(token[2]) == KEYWORD_DEFINITION && res_comm_keyword(token[4]) == KEYWORD_FROM &&
            res_comm_keyword(token[5]) == KEYWORD_STORAGE && res_comm_keyword(token[6]) == KEYWORD_DEVICE &&
            token[3] != NULL && token[7] != NULL) {
            ret = res_if_remove_file_definition(token[7], token[3]);
            changed++;
        }
        if (res_comm_keyword(token[0]) == KEYWORD_SET && res_comm_keyword(token[1]) == KEYWORD_KEY &&
            res_comm_keyword(token[3]) == KEYWORD_TO && res_comm_keyword(token[4]) == KEYWORD_VALUE && token[5] != NULL &&
            token[2] != NULL)
            ret = res_if_set_key(token[2], token[5]);
        if (res_comm_keyword(token[0]) == KEYWORD_INITIALISE && res_comm_keyword(token[1]) == KEYWORD_STORAGE &&
            res_comm_keyword(token[2]) == KEYWORD_DEVICE && token[3] != NULL) {
            ret = res_if_initialize_storagedev(token[3]);
            changed++;
        }
        if (res_comm_keyword(token[0]) == KEYWORD_MOUNT && res_comm_keyword(token[1]) == KEYWORD_STORAGE &&
            res_comm_keyword(token[2]) == KEYWORD_DEVICE && res_comm_keyword(token[3]) == KEYWORD_AS &&
            res_comm_keyword(token[5]) == KEYWORD_FROM && res_comm_keyword(token[7]) == KEYWORD_TO && token[4] != NULL &&
            token[6] != NULL && token[8] != NULL) {
            res_storagedev_args_t args;
            int flags = 0;

            for (i = 9; i < 13; i++) {
                if (token[i] != NULL) {
                    switch (res_comm_keyword(token[i])) {
                    case KEYWORD_LINK:
                        LVM_TRACE(LVM_LOG_ERROR, 569, "SEEN LINK\n");
                        flags |= RES_FLAG_SYMLINK;
                        break;
                    case KEYWORD_READ:
                        LVM_TRACE(LVM_LOG_ERROR, 575, "SEEN READ ONLY\n");
                        flags |= RES_FLAG_READONLY;
                        break;
                    case KEYWORD_REPAIR:
                        LVM_TRACE(LVM_LOG_ERROR, 581, "SEEN REPAIR\n");
                        flags |= RES_FLAG_CREATE;
                        break;
                    case KEYWORD_RAW:
                        flags |= RES_FLAG_NODB;
                        LVM_TRACE(LVM_LOG_ERROR, 588, "SEEN RAW\n");
                        break;
                    }
                }
            }
            if (res_env_test_global(8))
                flags |= RES_FLAG_CREATE;
            args.device = token[6];
            args.path = token[8];
            args.flags = flags;
            ret = res_if_create_storage_device(token[4], &args);
            if (ret == 0)
                ret = res_if_mount_storage_device(token[4]);
            changed++;
        }
        if (res_comm_keyword(token[0]) == KEYWORD_DECLARE && res_comm_keyword(token[1]) == KEYWORD_STORAGE &&
            res_comm_keyword(token[2]) == KEYWORD_DEVICE && res_comm_keyword(token[4]) == KEYWORD_TO &&
            res_comm_keyword(token[5]) == KEYWORD_BE && token[3] != NULL && token[6] != NULL)
            changed++;
        if (res_comm_keyword(token[0]) == KEYWORD_DISPLAY && res_comm_keyword(token[1]) == KEYWORD_RESOURCES)
            ret = res_if_show_resources(NULL);
        if (res_comm_keyword(token[0]) == KEYWORD_REMOVE && res_comm_keyword(token[1]) == KEYWORD_PACKAGE &&
            res_comm_keyword(token[3]) == KEYWORD_FROM && res_comm_keyword(token[4]) == KEYWORD_STORAGE &&
            res_comm_keyword(token[5]) == KEYWORD_DEVICE && token[2] != NULL && token[6] != NULL) {
            ret = res_if_remove_package(token[6], token[2]);
            changed++;
        }
        if (res_comm_keyword(token[0]) == KEYWORD_ACTIVATE && res_comm_keyword(token[1]) == KEYWORD_PACKAGE &&
            token[2] != NULL && token[6] != NULL) {
            ret = res_if_activate_package(token[6], token[2], token[8]);
            if (ret == 0)
                activated = 1;
        }
        if (res_comm_keyword(token[0]) == KEYWORD_DEACTIVATE && res_comm_keyword(token[1]) == KEYWORD_PACKAGE &&
            token[2] != NULL && token[6] != NULL) {
            ret = res_if_deactivate_package(token[6], token[2], token[8]);
            activated++;
        }
        if (res_comm_keyword(token[0]) == KEYWORD_EXECUTE && res_comm_keyword(token[1]) == KEYWORD_QUICK &&
            res_comm_keyword(token[2]) == KEYWORD_CHECK && res_comm_keyword(token[3]) == KEYWORD_OF &&
            res_comm_keyword(token[4]) == KEYWORD_PACKAGE && res_comm_keyword(token[6]) == KEYWORD_ON &&
            res_comm_keyword(token[7]) == KEYWORD_STORAGE && res_comm_keyword(token[8]) == KEYWORD_DEVICE &&
            token[5] != NULL && token[9] != NULL) {
            ret = res_if_quick_check(token[5], token[9]);
            changed++;
        }
        if (res_comm_keyword(token[0]) == KEYWORD_EXECUTE && res_comm_keyword(token[1]) == KEYWORD_THOROUGH &&
            res_comm_keyword(token[2]) == KEYWORD_CHECK && res_comm_keyword(token[3]) == KEYWORD_OF &&
            res_comm_keyword(token[4]) == KEYWORD_PACKAGE && res_comm_keyword(token[6]) == KEYWORD_ON &&
            res_comm_keyword(token[7]) == KEYWORD_STORAGE && res_comm_keyword(token[8]) == KEYWORD_DEVICE &&
            token[5] != NULL && token[9] != NULL) {
            ret = res_if_thorough_check(token[5], token[9]);
            changed++;
        }
        if (res_comm_keyword(token[0]) == KEYWORD_COMMIT && res_comm_keyword(token[1]) == KEYWORD_PERSISTENT &&
            res_comm_keyword(token[2]) == KEYWORD_ACTIVATION && res_comm_keyword(token[3]) == KEYWORD_TO &&
            res_comm_keyword(token[4]) == KEYWORD_STORAGE && res_comm_keyword(token[5]) == KEYWORD_DEVICE &&
            token[6] != NULL) {
            ret = res_if_update_symlinks(token[6]);
            if (ret == 0)
                activated++;
        }
        if (res_comm_keyword(token[0]) == KEYWORD_SET && res_comm_keyword(token[1]) == KEYWORD_OPTION && token[2] != NULL)
            ret = res_if_set_flags(strtol(token[2], NULL, 0), -1);
        if (res_comm_keyword(token[0]) == KEYWORD_UNSET && res_comm_keyword(token[1]) == KEYWORD_OPTION &&
            token[2] != NULL)
            ret = res_if_set_flags(strtol(token[2], NULL, 0), 0);
        if (res_comm_keyword(token[0]) == KEYWORD_DISPLAY && res_comm_keyword(token[1]) == KEYWORD_PACKAGE &&
            token[2] != NULL && token[6] != NULL)
            ret = res_if_show_package(token[6], token[2]);
        if (res_comm_keyword(token[0]) == KEYWORD_DISMOUNT && res_comm_keyword(token[1]) == KEYWORD_STORAGE &&
            res_comm_keyword(token[2]) == KEYWORD_DEVICE && token[3] != NULL) {
            ret = res_if_destroy_storage_device(token[3]);
            changed++;
        }
        if (res_comm_keyword(token[0]) == KEYWORD_DOWN && token[1] == NULL)
            ret = RES_E_NOT_SUPPORTED;
        if (res_comm_keyword(token[0]) == KEYWORD_SET && res_comm_keyword(token[1]) == KEYWORD_POST &&
            res_comm_keyword(token[2]) == KEYWORD_PROCESS && res_comm_keyword(token[3]) == KEYWORD_SYSTEM &&
            res_comm_keyword(token[4]) == KEYWORD_COMMAND && res_comm_keyword(token[5]) == KEYWORD_TO && token[6] != NULL)
            ret = RES_E_NOT_SUPPORTED;
        if (res_comm_keyword(token[0]) == KEYWORD_REPLACE && res_comm_keyword(token[1]) == KEYWORD_PACKAGE &&
            res_comm_keyword(token[3]) == KEYWORD_ON && res_comm_keyword(token[4]) == KEYWORD_STORAGE &&
            res_comm_keyword(token[5]) == KEYWORD_DEVICE && res_comm_keyword(token[7]) == KEYWORD_WITH &&
            res_comm_keyword(token[8]) == KEYWORD_PACKAGE && res_comm_keyword(token[10]) == KEYWORD_ON &&
            res_comm_keyword(token[11]) == KEYWORD_STORAGE && res_comm_keyword(token[12]) == KEYWORD_DEVICE &&
            token[9] != NULL && token[13] != NULL && token[2] != NULL && token[6] != NULL) {
            int unpack = 0;
            int i;

            for (i = 13; i < 14; i++) {
                if (token[i] != NULL) {
                    switch (res_comm_keyword(token[i])) {
                    case KEYWORD_UNPACK:
                        unpack |= 1;
                        break;
                    }
                }
            }
            ret = res_if_replace_package_on_storage_dev_with_package_by_name(token[13], token[9], token[6], token[2], unpack);
            changed++;
        }
        if (res_comm_keyword(token[0]) == KEYWORD_INSTALL && res_comm_keyword(token[1]) == KEYWORD_PACKAGE &&
            res_comm_keyword(token[3]) == KEYWORD_FROM && res_comm_keyword(token[4]) == KEYWORD_STORAGE &&
            res_comm_keyword(token[5]) == KEYWORD_DEVICE && res_comm_keyword(token[7]) == KEYWORD_TO &&
            res_comm_keyword(token[8]) == KEYWORD_STORAGE && res_comm_keyword(token[9]) == KEYWORD_DEVICE) {
            int unpack = 0;
            int i;

            if (token[2] != NULL && token[6] != NULL && token[10] != NULL) {
                for (i = 11; i < 12; i++) {
                    if (token[i] != NULL) {
                        switch (res_comm_keyword(token[i])) {
                        case KEYWORD_UNPACK:
                            unpack |= 1;
                            break;
                        default:
                            break;
                        }
                    }
                }
                ret = res_if_install_package_to_storage_dev_by_name(token[6], token[2], token[10], unpack);
                changed++;
            }
        }
        free(copy);
    }
    res_comm_send_result(comm, ret);
    res_env_clear_abort();
    if (changed || activated) {
        if (pthread_mutex_lock(&comm_list_mutex) == 0) {
            for (i = 0; i < RES_COMM_CHANNELS; i++) {
                if (comm_channels[i] != NULL) {
                    if (comm_channels[i] == comm) {
                        if (activated)
                            res_comm_send_line(comm, "212 ACTIVATION CHANGED");
                        if (changed)
                            res_comm_send_line(comm, "201 CONFIGURATION CHANGED");
                    } else {
                        if (activated)
                            res_comm_send_line(comm_channels[i], "212 ACTIVATION CHANGED, REMOTE");
                        if (changed)
                            res_comm_send_line(comm_channels[i], "201 CONFIGURATION CHANGED, REMOTE");
                    }
                }
            }
            pthread_mutex_unlock(&comm_list_mutex);
        }
    }
    return 0;
}

int res_comm_check_input(res_comm_t *comm)
{
    int c;

    do {
        while (sem_wait(&comm->sem) == -1 && errno == EINTR)
            ;
        do {
            c = res_comm_buf_get(&comm->in);
            if (c < 0)
                break;
            __asm__ ("" : : "r" (comm));
            while (0)
                ;
            if ((unsigned int)comm->linepos < RES_COMM_BUFSIZE)
                comm->line[comm->linepos++] = c;
            if (c == '\n' || c == '\r') {
                comm->line[comm->linepos] = 0;
                if (comm->linepos > 0)
                    comm->line[comm->linepos - 1] = 0;
                LVM_TRACE(LVM_LOG_INFO, 414, "LIN <- %s\n", comm->line);
                res_comm_analyze_line(comm, comm->line);
                comm->linepos = 0;
                __asm__ ("" : : "r" (c));
            }
        } while (c >= 0);
    } while (c >= 0);
    return 0;
}

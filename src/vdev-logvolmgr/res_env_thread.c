#include <errno.h>
#include <stdlib.h>
#include "lvm.h"
#include "res_env_thread.h"

extern pthread_key_t env_key __asm__("d_08070dc8");

void *res_env_thread(void *arg)
{
    res_env_thread_t *thread = (res_env_thread_t *)arg;
    res_env_t *ctx = &thread->env;
    res_env_t *env;

    pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, NULL);
    pthread_setspecific(env_key, ctx);
    env = pthread_getspecific(env_key);
    if (env == NULL) {
        printf("error getting thread specific info\n");
        exit(-12);
    }
    sem_post(&thread->ready);
    LVM_TRACE(LVM_LOG_ERROR, 25, "running as thread %d\n", pthread_self());
    res_env_message(205, "LVM PROTOCOL VERSION 1.0.0");
    while (1) {
        pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, NULL);
        res_comm_check_input(&env->comm);
        pthread_setcancelstate(PTHREAD_CANCEL_ENABLE, NULL);
        pthread_testcancel();
    }
}

res_env_thread_t *res_env_thread_create(void)
{
    res_env_thread_t *thread = calloc(sizeof(*thread), 1);
    pthread_attr_t attr;

    if (thread != NULL) {
        pthread_attr_init(&attr);
        pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_JOINABLE);
        sem_init(&thread->ready, 0, 0);
        res_env_init(&thread->env);
        if (pthread_create(&thread->tid, &attr, res_env_thread, thread) != 0) {
            free(thread);
            return NULL;
        }
        while (sem_wait(&thread->ready) == -1 && errno == EINTR)
            ;
    }
    return thread;
}

res_comm_t *res_env_thread_comm(res_env_thread_t *thread)
{
    return res_env_get_comm(&thread->env);
}

int res_env_thread_destroy(res_env_thread_t *thread)
{
    pthread_cancel(thread->tid);
    res_comm_buf_stop(&thread->env.comm.out);
    res_comm_input_puts(&thread->env.comm, "");
    pthread_join(thread->tid, NULL);
    res_env_deinit(&thread->env);
    sem_destroy(&thread->ready);
    return 0;
}

#include "mediacopier.h"

void mediacopier_copy_progress_set(int state)
{
    pthread_mutex_lock(&mutex);
    copy_progress = state;
    pthread_cond_signal(&cond_CopyinProgress);
    pthread_mutex_unlock(&mutex);
}

int mediacopier_copy_progress_block(void)
{
    int rc = 0;

    pthread_mutex_lock(&mutex);
    while (copy_progress == 0)
        pthread_cond_wait(&cond_CopyinProgress, &mutex);
    if (copy_progress == 2) {
        copy_progress = 0;
        rc = -1;
    }
    pthread_mutex_unlock(&mutex);
    return rc;
}

void mediacopier_cancel_block(void)
{
    pthread_mutex_lock(&mutex);
    while (copy_cancel != 0)
        pthread_cond_wait(&cond_CopyCancel, &mutex);
    pthread_mutex_unlock(&mutex);
}

void mediacopier_cancel_clear(void)
{
    pthread_mutex_lock(&mutex);
    copy_cancel = 0;
    pthread_cond_signal(&cond_CopyCancel);
    pthread_mutex_unlock(&mutex);
}

void mediacopier_enable_clear(void)
{
    pthread_mutex_lock(&mutex);
    mediacopier_Enabled = 0;
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&mutex);
}

void mediacopier_continue(void)
{
    pthread_mutex_lock(&mutex);
    copy_cancel = 0;
    mediacopier_Enabled = 1;
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&mutex);
}

void mediacopier_block(void)
{
    pthread_mutex_lock(&mutex);
    while (mediacopier_Enabled == 0)
        pthread_cond_wait(&cond, &mutex);
    pthread_mutex_unlock(&mutex);
}

void mediacopier_cancel(int how)
{
    if (verbose > 0)
        MME_LOG(5, "mediacopier_cancel", 224, 1, "Cancel Request");
    pthread_mutex_lock(&mutex);
    mediacopier_Enabled = 0;
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&mutex);
    pthread_mutex_lock(&mutex);
    if (how == 1)
        copy_cancel = 2;
    else
        copy_cancel = 1;
    pthread_cond_signal(&cond_CopyCancel);
    pthread_mutex_unlock(&mutex);
}

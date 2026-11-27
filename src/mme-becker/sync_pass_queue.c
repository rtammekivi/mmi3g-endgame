#include "sync.h"
#include <pthread.h>

struct sync_pass_data {
    pthread_mutex_t mutex;
    struct sync_pass1 *in1;
    struct sync_file *in2;
    unsigned in1_count;
    unsigned in2_count;
};

struct sync_merge_data {
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    struct sync_pass1 *in1;
    struct sync_file *in2;
};

extern struct sync_pass_data sync_pass __asm__("d_08233c38");
extern struct sync_merge_data sync_merge_data __asm__("d_08233c70");
extern uint64_t sync_pass_total __asm__("d_08233c28");
extern unsigned option_sync_buffer;
extern unsigned sync_pass_reserve __asm__("d_0822bce0");
extern char *sync_empty __asm__("d_0822bcdc");
extern int option_delay_after_sync_merge_ms;
extern unsigned short metadata_string_max_title;
extern char option_force_accurate_after_full_sync;
extern char sync_count_data[] __asm__("d_082336a0");

int sync_merge_pass1(struct sync_pass1 *in, unsigned count) __asm__("FUN_081a23a0");
int sync_merge_pass2(struct sync_file *in, unsigned count) __asm__("FUN_081a2f80");
int sync_check_count(void *data, int force);

int sync_mergeinternal(void) __asm__("FUN_081a1700");
int sync_mergeinternal(void)
{
    struct sync_pass1 *in1;
    struct sync_file *in2;
    unsigned n1;
    unsigned n2;

    if (pthread_mutex_lock(&sync_pass.mutex) != 0) {
        MME_LOG(1, "sync_mergeinternal", 1199, 0, "Unable to take mutex for sync pass data.");
        return -1;
    }
    if (verbose > 6)
        MME_LOG(5, "sync_mergeinternal", 1204, 7, "First count %d; second count %d.", sync_pass.in1_count, sync_pass.in2_count);
    in1 = sync_pass.in1;
    sync_pass.in1 = sync_merge_data.in1;
    sync_merge_data.in1 = in1;
    in2 = sync_pass.in2;
    sync_pass.in2 = sync_merge_data.in2;
    sync_merge_data.in2 = in2;
    n1 = sync_pass.in1_count;
    sync_pass.in1_count = 0;
    n2 = sync_pass.in2_count;
    sync_pass.in2_count = 0;
    pthread_mutex_unlock(&sync_pass.mutex);
    sync_merge_pass1(sync_merge_data.in1, n1);
    sync_merge_pass2(sync_merge_data.in2, n2);
    sync_check_count(sync_count_data, 0);
    if (option_delay_after_sync_merge_ms > 0)
        delay(option_delay_after_sync_merge_ms);
    return 1;
}

int sync_merge(char wait)
{
    if (pthread_mutex_lock(&sync_merge_data.mutex) != 0) {
        MME_LOG(2, "sync_merge", 1251, 0, (char *)0x08213a58);
        return -1;
    }
    if (wait) {
        if (verbose > 5)
            MME_LOG(5, "sync_merge", 1256, 6, "Sync merge called directly.");
        sync_mergeinternal();
    } else {
        if (verbose > 5)
            MME_LOG(5, "sync_merge", 1260, 6, "Signalling for background sync merge.");
        pthread_cond_signal(&sync_merge_data.cond);
    }
    if (pthread_mutex_unlock(&sync_merge_data.mutex) != 0) {
        MME_LOG(2, "sync_merge", 1265, 0, (char *)0x08213ae4);
        return -1;
    }
    return 1;
}

int sync_free_pass1(struct sync_pass1 *in, int count) __asm__("FUN_081a1920");
int sync_free_pass1(struct sync_pass1 *in, int count)
{
    int i;

    for (i = 0; i < count; i++) {
        if (in[i].filename != sync_empty)
            free(in[i].filename);
        in[i].filename = NULL;
        free(in[i].f72);
        in[i].f72 = NULL;
    }
    return 1;
}

int sync_free_pass2(struct sync_file *in, int count) __asm__("FUN_081a19c0");
int sync_free_pass2(struct sync_file *in, int count)
{
    int i;

    for (i = 0; i < count; i++) {
        if (in[i].title) {
            free(in[i].title);
            in[i].title = NULL;
        }
        if (in[i].artist != sync_empty)
            free(in[i].artist);
        if (in[i].album != sync_empty)
            free(in[i].album);
        if (in[i].genre != sync_empty)
            free(in[i].genre);
        if (in[i].composer != sync_empty)
            free(in[i].composer);
        if (in[i].description != sync_empty)
            free(in[i].description);
        if (in[i].pad9c != sync_empty)
            free(in[i].pad9c);
        in[i].artist = NULL;
        in[i].album = NULL;
        in[i].genre = NULL;
        in[i].composer = NULL;
        in[i].description = NULL;
        in[i].pad9c = NULL;
    }
    return 1;
}

int sync_addFirstPassFile(struct sync_pass1 *f)
{
    unsigned n;
    int signal;

    signal = 0;
    if (pthread_mutex_lock(&sync_pass.mutex) != 0) {
        MME_LOG(1, "sync_addFirstPassFile", 1336, 0, "Could not lock mutex for first pass file add.");
        sync_free_pass1(f, 1);
        return -1;
    }
    while (sync_pass.in1_count >= option_sync_buffer) {
        if (verbose > 5)
            MME_LOG(5, "sync_addFirstPassFile", 1350, 6, "Sync merge in add first pass (in1_count = %u).", sync_pass.in1_count);
        pthread_mutex_unlock(&sync_pass.mutex);
        sync_merge(1);
        if (pthread_mutex_lock(&sync_pass.mutex) != 0) {
            MME_LOG(1, "sync_addFirstPassFile", 1354, 0, "Could not lock mutex for first pass file add.");
            sync_free_pass1(f, 1);
            return -1;
        }
    }
    n = sync_pass.in1_count;
    sync_pass.in1[n] = *f;
    sync_pass.in1_count = ++n;
    sync_pass_total++;
    if (verbose > 5)
        MME_LOG(5, "sync_addFirstPassFile", 1366, 6, "Added first pass file %d; total %lld.", n, sync_pass_total);
    if (sync_pass.in1_count + sync_pass.in2_count >= option_sync_buffer - sync_pass_reserve || (f->type & 1))
        signal = 1;
    if (pthread_mutex_unlock(&sync_pass.mutex) != 0) {
        MME_LOG(1, "sync_addFirstPassFile", 1379, 0, "Could not unlock mutex for first pass file add.");
        return -1;
    }
    if (signal) {
        if (verbose > 5)
            MME_LOG(5, "sync_addFirstPassFile", 1384, 6, "Signalling sync merge from first pass.");
        sync_merge(0);
    }
    return 1;
}

int sync_addSecondPassFile(struct sync_file *f)
{
    unsigned n;
    int signal;

    signal = 0;
    if (f->artist == NULL)
        f->artist = sync_empty;
    if (f->album == NULL)
        f->album = sync_empty;
    if (f->genre == NULL)
        f->genre = sync_empty;
    if (f->composer == NULL)
        f->composer = sync_empty;
    if (f->pad9c == NULL)
        f->pad9c = sync_empty;
    if (f->description == NULL)
        f->description = sync_empty;
    if (f->title != NULL && strlen(f->title) > metadata_string_max_title)
        f->title[metadata_string_max_title] = 0;
    if (option_force_accurate_after_full_sync)
        f->accurate = 1;
    if (pthread_mutex_lock(&sync_pass.mutex) != 0) {
        MME_LOG(2, "sync_addSecondPassFile", 1427, 0, "Could not lock mutex for second pass file add.");
        sync_free_pass2(f, 1);
        return -1;
    }
    while (sync_pass.in2_count >= option_sync_buffer) {
        if (verbose > 5)
            MME_LOG(5, "sync_addSecondPassFile", 1441, 6, "Sync merge in second pass (in2_count = %u).", sync_pass.in2_count);
        pthread_mutex_unlock(&sync_pass.mutex);
        sync_merge(1);
        if (pthread_mutex_lock(&sync_pass.mutex) != 0) {
            MME_LOG(2, "sync_addSecondPassFile", 1445, 0, "Could not lock mutex for second pass file add.");
            sync_free_pass2(f, 1);
            return -1;
        }
    }
    n = sync_pass.in2_count;
    sync_pass.in2[n] = *f;
    sync_pass.in2_count = ++n;
    sync_pass_total++;
    if (verbose > 6)
        MME_LOG(5, "sync_addSecondPassFile", 1457, 7, "Added second pass file %d; total %lld.", n, sync_pass_total);
    if (sync_pass.in1_count + sync_pass.in2_count >= option_sync_buffer - sync_pass_reserve)
        signal = 1;
    if (pthread_mutex_unlock(&sync_pass.mutex) != 0) {
        MME_LOG(2, "sync_addSecondPassFile", 1465, 0, "Could not unlock mutex for second pass file add.");
        return -1;
    }
    if (signal) {
        if (verbose > 5)
            MME_LOG(5, "sync_addSecondPassFile", 1470, 6, "Signalling sync merge from second pass.");
        sync_merge(0);
    }
    return 1;
}

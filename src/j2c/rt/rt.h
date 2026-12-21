#ifndef J2C_RT_H
#define J2C_RT_H

#include "j2c.h"

extern J2cThread *j2c_main_thread;
extern J2cThread *j2c_threads;
extern J2cClass *j2c_all_classes[];
extern jobj *j2c_static_refs[];
extern jobj j2c_lits[];
extern const int j2c_nlits;

J2cThread *j2c_thread_main(void *top);
J2cThread *j2c_thread_start(J2cThread *t, jobj jthread, int daemon, int prio);
J2cThread *j2c_thread_spawn(J2cThread *t, jobj jthread, void (*body)(J2cThread *), int daemon, int prio);
void j2c_refs_start(J2cThread *t);
void j2c_gc_register_final(jobj o);
void j2c_thread_run(J2cThread *t);
void j2c_thread_end(J2cThread *t);
void j2c_wait_nondaemon(J2cThread *t);
void j2c_thread_sleep(J2cThread *t, jlong ms, jint ns);
void j2c_thread_yield(J2cThread *t);
void j2c_thread_interrupt(J2cThread *target);
int j2c_thread_interrupted(J2cThread *target, int clear);
void j2c_thread_set_priority(J2cThread *target, int p);
int j2c_stop_world(J2cThread *t);
void j2c_start_world(J2cThread *t);
void j2c_monitor_free(jobj o);
void j2c_monitor_wait(J2cThread *t, jobj o, jlong ms, jint ns);
void j2c_monitor_notify(J2cThread *t, jobj o, int all);
int j2c_holds_lock(J2cThread *t, jobj o);
int j2c_init_begin(J2cThread *t, J2cClass *c);
void j2c_init_end(J2cThread *t, J2cClass *c, int st);

int j2c_parse_args(int argc, char **argv);
int j2c_inflate_raw(const unsigned char *in, unsigned long inlen, unsigned char *out, unsigned long outlen);
extern size_t j2c_xmx;
void j2c_throw_io(J2cThread *t, const char *msg);
void j2c_throw_msg(J2cThread *t, J2cClass *c, const char *msg);
void j2c_heap_init(size_t size);
void j2c_gc_set_oome(jobj e);
size_t j2c_heap_free(void);
size_t j2c_heap_total(void);
void j2c_rt_roots(void (*mark)(void *));
jobj j2c_intern(J2cThread *t, jobj s);
J2cClass *j2c_class_named(jobj name);
J2cClass *j2c_class_by_desc(const char *d, int len);

#endif

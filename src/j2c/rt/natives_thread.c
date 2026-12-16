#include "gen.h"
#include "rt.h"
#include <stdlib.h>

#define THREAD(o) ((S_java_lang_Thread *)(o))
#define VMTHREAD(o) ((J2cThread *)(intptr_t)THREAD(o)->f_threadRef)

jobj M_java_lang_Thread__currentThread___4Ljava_lang_Thread_2(J2cThread *t)
{
    return t->jthread;
}

void M_java_lang_Thread__startImpl___4V(J2cThread *t, jobj th)
{
    J2cThread *n;
    THREAD(th)->f_started = 1;
    n = j2c_thread_start(t, th, THREAD(th)->f_isDaemon, THREAD(th)->f_priority);
    if (!n) {
        jobj e = j2c_new_OutOfMemoryError(t);
        if (e) t->exc = e;
        return;
    }
    THREAD(th)->f_threadRef = (jlong)(intptr_t)n;
}

void M_java_lang_Thread__interruptImpl___4V(J2cThread *t, jobj th)
{
    (void)t;
    if (THREAD(th)->f_threadRef) j2c_thread_interrupt(VMTHREAD(th));
}

jint M_java_lang_Thread__interrupted___4Z(J2cThread *t)
{
    return (jboolean)j2c_thread_interrupted(t, 1);
}

jint M_java_lang_Thread__isInterruptedImpl___4Z(J2cThread *t, jobj th)
{
    (void)t;
    return THREAD(th)->f_threadRef ? (jboolean)j2c_thread_interrupted(VMTHREAD(th), 0) : 0;
}

void M_java_lang_Thread__setPriorityImpl__I_4V(J2cThread *t, jobj th, jint p)
{
    (void)t;
    if (THREAD(th)->f_threadRef) j2c_thread_set_priority(VMTHREAD(th), p);
}

void M_java_lang_Thread__sleep__JI_4V(J2cThread *t, jlong ms, jint ns)
{
    j2c_thread_sleep(t, ms, ns);
}

void M_java_lang_Thread__yield___4V(J2cThread *t)
{
    j2c_thread_yield(t);
}

void M_java_lang_Object__wait__JI_4V(J2cThread *t, jobj o, jlong ms, jint ns)
{
    j2c_monitor_wait(t, o, ms, ns);
}

void M_java_lang_Object__notify___4V(J2cThread *t, jobj o)
{
    j2c_monitor_notify(t, o, 0);
}

void M_java_lang_Object__notifyAll___4V(J2cThread *t, jobj o)
{
    j2c_monitor_notify(t, o, 1);
}

void M_java_lang_Runtime__gc___4V(J2cThread *t, jobj r)
{
    (void)r;
    j2c_gc_collect(t);
}

jlong M_java_lang_Runtime__freeMemory___4J(J2cThread *t, jobj r)
{
    (void)t;
    (void)r;
    return (jlong)j2c_heap_free();
}

jlong M_java_lang_Runtime__totalMemory___4J(J2cThread *t, jobj r)
{
    (void)t;
    (void)r;
    return (jlong)j2c_heap_total();
}

void M_java_lang_Runtime__exitImpl__I_4V(J2cThread *t, jobj r, jint code)
{
    (void)t;
    (void)r;
    exit(code);
}

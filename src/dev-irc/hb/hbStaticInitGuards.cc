/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms:  */

void f080507d4_w_w(const void *, const void *) __asm__("FUN_08068848");
void f08052e24_w_w_w_w(const void *, const void *, const void *, const void *) __asm__("FUN_080696c8");
void f08052f4c_w(const void *) __asm__("FUN_08069708");
void f08050870_w(const void *) __asm__("FUN_080688e4");
extern char d_08080670_[] __asm__("d_08076258");
void FUN_08051b18_() __asm__("FUN_08069278");
extern char s_08076d9c_[] __asm__("s_08072ad8");
extern char s_08076dbc_[] __asm__("s_08072af8");
extern char d_08080654_[] __asm__("d_0807623c");
void FUN_08051b40_() __asm__("FUN_080692a0");
extern char s_08076de4_[] __asm__("s_08072b20");
extern char s_08076e04_[] __asm__("s_08072b40");
extern char d_08080638_[] __asm__("d_08076220");
void FUN_08051b68_() __asm__("FUN_080692c8");
extern char s_08076e28_[] __asm__("s_08072b64");
extern char s_08076e48_[] __asm__("s_08072b84");
void f0805b324_w_i_i_i(const void *, int, int, int) __asm__("FUN_0806bc90");
extern char d_08080630_[] __asm__("d_08076218");
void f0805b37e_w(const void *) __asm__("FUN_0806bcce");
extern char d_0808072c_[] __asm__("d_080762d0");
extern char s_08077b20_[] __asm__("s_08073218");
void f0804375c_w_i_i_i_i_i_i(const void *, int, int, int, int, int, int) __asm__("FUN_0806b270");
extern char d_08080718_[] __asm__("d_080762bc");

void staticInit080522f8(int initialize, int priority) __asm__("FUN_08069364");

void staticInit080522f8(int initialize, int priority)
{
    if (int c = priority == 0xffff && initialize == 1)
        f08052e24_w_w_w_w(d_08080670_, (const void *)FUN_08051b18_, s_08076d9c_, s_08076dbc_);
    if (int c = priority == 0xffff && initialize == 1)
        f08052e24_w_w_w_w(d_08080654_, (const void *)FUN_08051b40_, s_08076de4_, s_08076e04_);
    if (int c = priority == 0xffff && initialize == 1)
        f08052e24_w_w_w_w(d_08080638_, (const void *)FUN_08051b68_, s_08076e28_, s_08076e48_);
    if (int c = priority == 0xffff && initialize == 1)
        f0805b324_w_i_i_i(d_08080630_, 1, 0, 0);
    if (int c = priority == 0xffff && initialize == 0)
        f0805b37e_w(d_08080630_);
    if (int c = priority == 0xffff && initialize == 0)
        f08052f4c_w(d_08080638_);
    if (int c = priority == 0xffff && initialize == 0)
        f08052f4c_w(d_08080654_);
    if (int c = priority == 0xffff && initialize == 0)
        f08052f4c_w(d_08080670_);
}

void staticInit0805a6cc(int initialize, int priority) __asm__("FUN_0806b434");

void staticInit0805a6cc(int initialize, int priority)
{
    if (int c = priority == 0xffff && initialize == 1)
        f080507d4_w_w(d_0808072c_, s_08077b20_);
    if (int c = priority == 0xffff && initialize == 1)
        f0804375c_w_i_i_i_i_i_i(d_08080718_, 32767, 0, -1, 0, 32767, 32767);
    if (int c = priority == 0xffff && initialize == 0)
        f08050870_w(d_0808072c_);
}

struct CHBTraceInfo {
    void construct(const char *name) __asm__("FUN_08068848");
    void construct(const char *name, int levels) __asm__("FUN_08068898");
    void destroy() __asm__("FUN_080688e4");
};

struct CHBMutex {
    void construct(int recursive, int shared) __asm__("FUN_0806b4fc");
    void destroy() __asm__("FUN_0806b510");
};

struct CHBSharedMutex {
    void construct(int recursive, int shared, int locked) __asm__("FUN_0806bc90");
    void destroy() __asm__("FUN_0806bcce");
};

extern CHBMutex ircTriggerMutex __asm__("d_080761ec");
extern CHBMutex ircLogsMutex __asm__("d_080761e4");
extern CHBTraceInfo scopePersistenceTrace __asm__("d_080763ec");
extern CHBTraceInfo nullTraceInfo __asm__("d_080763e0");
extern CHBSharedMutex scopeMutex __asm__("d_080763d8");

void staticInitIrcMutexes(int initialize, int priority) __asm__("FUN_08052eb8");

void staticInitIrcMutexes(int initialize, int priority)
{
    if (int c = priority == 0xffff && initialize == 1)
        ircTriggerMutex.construct(1, 0);
    if (int c = priority == 0xffff && initialize == 1)
        ircLogsMutex.construct(1, 0);
    if (int c = priority == 0xffff && initialize == 0)
        ircLogsMutex.destroy();
    if (int c = priority == 0xffff && initialize == 0)
        ircTriggerMutex.destroy();
}

void staticInitTraceScopeManager(int initialize, int priority) __asm__("FUN_0806cc08");

void staticInitTraceScopeManager(int initialize, int priority)
{
    if (int c = priority == 0xffff && initialize == 1)
        scopePersistenceTrace.construct("framework_core_trace_CHBTraceScopeManager_persistence");
    if (int c = priority == 0xffff && initialize == 1)
        nullTraceInfo.construct("CHBTraceScopeManager_sDummy", 0);
    if (int c = priority == 0xffff && initialize == 1)
        scopeMutex.construct(1, 0, 0);
    if (int c = priority == 0xffff && initialize == 0)
        scopeMutex.destroy();
    if (int c = priority == 0xffff && initialize == 0)
        nullTraceInfo.destroy();
    if (int c = priority == 0xffff && initialize == 0)
        scopePersistenceTrace.destroy();
}

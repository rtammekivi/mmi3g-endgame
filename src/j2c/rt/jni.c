#include <jni.h>
#include <dlfcn.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int j2c_jni_alen(void *a);
void *j2c_jni_adata(void *a);
int j2c_jni_slen(void *s);
const jchar *j2c_jni_schars(void *s);
void *j2c_jni_string(JNIEnv *env, const jchar *u, int n);
void *j2c_jni_class(JNIEnv *env, void *o);
void *j2c_jni_exc(JNIEnv *env, int clear);
void j2c_fatal(const char *msg);

static void trap(void)
{
    j2c_fatal("JNI function not implemented");
}

static jint JNICALL GetVersion(JNIEnv *env)
{
    (void)env;
    return JNI_VERSION_1_4;
}

static jsize JNICALL GetArrayLength(JNIEnv *env, jarray a)
{
    (void)env;
    return j2c_jni_alen(a);
}

static void *JNICALL GetElements(JNIEnv *env, jarray a, jboolean *copy)
{
    (void)env;
    if (copy) *copy = JNI_FALSE;
    return j2c_jni_adata(a);
}

static void trace_bytes(const char *what, const void *p, int n)
{
    static int trace = -1;
    const unsigned char *b = p;
    int i;
    if (trace < 0) trace = getenv("J2C_TRACE") != 0;
    if (!trace || n < 4 || b[0] < 0x20 || b[0] >= 0x7f) return;
    fprintf(stderr, "j2c: %s %d \"", what, n);
    for (i = 0; i < n && i < 240 && b[i]; i++) fputc(b[i] >= 0x20 && b[i] < 0x7f ? b[i] : '.', stderr);
    fputs("\"\n", stderr);
}

static void JNICALL ReleaseElements(JNIEnv *env, jarray a, void *p, jint mode)
{
    (void)env;
    (void)mode;
    trace_bytes("release", p, j2c_jni_alen(a));
}

static void JNICALL GetRegion(JNIEnv *env, jarray a, jsize start, jsize len, void *buf, int es)
{
    (void)env;
    memcpy(buf, (char *)j2c_jni_adata(a) + (size_t)start * es, (size_t)len * es);
}

#define REGION(name, T)                                                                              \
    static void JNICALL Get##name##ArrayRegion(JNIEnv *env, jarray a, jsize s, jsize n, T *buf)       \
    {                                                                                                \
        GetRegion(env, a, s, n, buf, sizeof(T));                                                     \
    }                                                                                                \
    static void JNICALL Set##name##ArrayRegion(JNIEnv *env, jarray a, jsize s, jsize n, const T *buf) \
    {                                                                                                \
        (void)env;                                                                                   \
        memcpy((char *)j2c_jni_adata(a) + (size_t)s * sizeof(T), buf, (size_t)n * sizeof(T));        \
        if (sizeof(T) == 1) trace_bytes("set", buf, n);                                              \
    }
REGION(Boolean, jboolean)
REGION(Byte, jbyte)
REGION(Char, jchar)
REGION(Short, jshort)
REGION(Int, jint)
REGION(Long, jlong)
REGION(Float, jfloat)
REGION(Double, jdouble)

static jsize JNICALL GetStringLength(JNIEnv *env, jstring s)
{
    (void)env;
    return j2c_jni_slen(s);
}

static const jchar *JNICALL GetStringChars(JNIEnv *env, jstring s, jboolean *copy)
{
    (void)env;
    if (copy) *copy = JNI_FALSE;
    return j2c_jni_schars(s);
}

static void JNICALL ReleaseStringChars(JNIEnv *env, jstring s, const jchar *p)
{
    (void)env;
    (void)s;
    (void)p;
}

static jsize utf_len(const jchar *u, int n)
{
    jsize r = 0;
    int i;
    for (i = 0; i < n; i++) r += u[i] && u[i] < 0x80 ? 1 : u[i] < 0x800 ? 2 : 3;
    return r;
}

static jsize JNICALL GetStringUTFLength(JNIEnv *env, jstring s)
{
    (void)env;
    return utf_len(j2c_jni_schars(s), j2c_jni_slen(s));
}

static const char *JNICALL GetStringUTFChars(JNIEnv *env, jstring s, jboolean *copy)
{
    const jchar *u = j2c_jni_schars(s);
    int n = j2c_jni_slen(s), i;
    char *r = malloc(utf_len(u, n) + 1), *p = r;
    (void)env;
    if (copy) *copy = JNI_TRUE;
    for (i = 0; i < n; i++) {
        jchar c = u[i];
        if (c && c < 0x80) *p++ = (char)c;
        else if (c < 0x800) {
            *p++ = (char)(0xc0 | c >> 6);
            *p++ = (char)(0x80 | (c & 0x3f));
        } else {
            *p++ = (char)(0xe0 | c >> 12);
            *p++ = (char)(0x80 | ((c >> 6) & 0x3f));
            *p++ = (char)(0x80 | (c & 0x3f));
        }
    }
    *p = 0;
    return r;
}

static void JNICALL ReleaseStringUTFChars(JNIEnv *env, jstring s, const char *p)
{
    (void)env;
    (void)s;
    free((void *)p);
}

static jstring JNICALL NewStringUTF(JNIEnv *env, const char *s)
{
    size_t n = strlen(s), k = 0;
    jchar *u = malloc((n + 1) * sizeof(jchar));
    const unsigned char *q = (const unsigned char *)s;
    jstring r;
    while (*q) {
        unsigned c = *q++;
        if (c >= 0xe0 && q[0] && q[1]) {
            c = ((c & 0x0f) << 12) | ((q[0] & 0x3f) << 6) | (q[1] & 0x3f);
            q += 2;
        } else if (c >= 0xc0 && q[0]) {
            c = ((c & 0x1f) << 6) | (q[0] & 0x3f);
            q++;
        }
        u[k++] = (jchar)c;
    }
    r = j2c_jni_string(env, u, (int)k);
    free(u);
    return r;
}

static jstring JNICALL NewString(JNIEnv *env, const jchar *u, jsize n)
{
    return j2c_jni_string(env, u, n);
}

static jclass JNICALL GetObjectClass(JNIEnv *env, jobject o)
{
    return j2c_jni_class(env, o);
}

static void JNICALL DeleteLocalRef(JNIEnv *env, jobject o)
{
    (void)env;
    (void)o;
}

static jboolean JNICALL IsSameObject(JNIEnv *env, jobject a, jobject b)
{
    (void)env;
    return a == b;
}

static jboolean JNICALL ExceptionCheck(JNIEnv *env);
static jthrowable JNICALL ExceptionOccurred(JNIEnv *env);
static void JNICALL ExceptionClear(JNIEnv *env);

static struct JNINativeInterface_ table;

const void *j2c_jni_table(void)
{
    if (!table.GetVersion) {
        void **slot = (void **)&table;
        size_t i;
        for (i = 0; i < sizeof table / sizeof(void *); i++) slot[i] = (void *)trap;
        table.reserved0 = table.reserved1 = table.reserved2 = table.reserved3 = 0;
        table.GetVersion = GetVersion;
        table.GetArrayLength = GetArrayLength;
        table.GetBooleanArrayElements = (void *)GetElements;
        table.GetByteArrayElements = (void *)GetElements;
        table.GetCharArrayElements = (void *)GetElements;
        table.GetShortArrayElements = (void *)GetElements;
        table.GetIntArrayElements = (void *)GetElements;
        table.GetLongArrayElements = (void *)GetElements;
        table.GetFloatArrayElements = (void *)GetElements;
        table.GetDoubleArrayElements = (void *)GetElements;
        table.ReleaseBooleanArrayElements = (void *)ReleaseElements;
        table.ReleaseByteArrayElements = (void *)ReleaseElements;
        table.ReleaseCharArrayElements = (void *)ReleaseElements;
        table.ReleaseShortArrayElements = (void *)ReleaseElements;
        table.ReleaseIntArrayElements = (void *)ReleaseElements;
        table.ReleaseLongArrayElements = (void *)ReleaseElements;
        table.ReleaseFloatArrayElements = (void *)ReleaseElements;
        table.ReleaseDoubleArrayElements = (void *)ReleaseElements;
        table.GetPrimitiveArrayCritical = (void *)GetElements;
        table.ReleasePrimitiveArrayCritical = (void *)ReleaseElements;
        table.GetBooleanArrayRegion = (void *)GetBooleanArrayRegion;
        table.GetByteArrayRegion = (void *)GetByteArrayRegion;
        table.GetCharArrayRegion = (void *)GetCharArrayRegion;
        table.GetShortArrayRegion = (void *)GetShortArrayRegion;
        table.GetIntArrayRegion = (void *)GetIntArrayRegion;
        table.GetLongArrayRegion = (void *)GetLongArrayRegion;
        table.GetFloatArrayRegion = (void *)GetFloatArrayRegion;
        table.GetDoubleArrayRegion = (void *)GetDoubleArrayRegion;
        table.SetBooleanArrayRegion = (void *)SetBooleanArrayRegion;
        table.SetByteArrayRegion = (void *)SetByteArrayRegion;
        table.SetCharArrayRegion = (void *)SetCharArrayRegion;
        table.SetShortArrayRegion = (void *)SetShortArrayRegion;
        table.SetIntArrayRegion = (void *)SetIntArrayRegion;
        table.SetLongArrayRegion = (void *)SetLongArrayRegion;
        table.SetFloatArrayRegion = (void *)SetFloatArrayRegion;
        table.SetDoubleArrayRegion = (void *)SetDoubleArrayRegion;
        table.GetStringLength = GetStringLength;
        table.GetStringChars = GetStringChars;
        table.ReleaseStringChars = ReleaseStringChars;
        table.GetStringUTFLength = GetStringUTFLength;
        table.GetStringUTFChars = GetStringUTFChars;
        table.ReleaseStringUTFChars = ReleaseStringUTFChars;
        table.NewStringUTF = NewStringUTF;
        table.NewString = NewString;
        table.GetObjectClass = GetObjectClass;
        table.DeleteLocalRef = DeleteLocalRef;
        table.IsSameObject = IsSameObject;
        table.ExceptionCheck = ExceptionCheck;
        table.ExceptionOccurred = ExceptionOccurred;
        table.ExceptionClear = ExceptionClear;
    }
    return &table;
}

static jboolean JNICALL ExceptionCheck(JNIEnv *env)
{
    return j2c_jni_exc(env, 0) != 0;
}

static jthrowable JNICALL ExceptionOccurred(JNIEnv *env)
{
    return j2c_jni_exc(env, 0);
}

static void JNICALL ExceptionClear(JNIEnv *env)
{
    j2c_jni_exc(env, 1);
}

static void *libs[64];
static volatile int nlibs;
static pthread_mutex_t libs_lock = PTHREAD_MUTEX_INITIALIZER;

int j2c_jni_open(const char *path)
{
    void *h = dlopen(path, RTLD_NOW | RTLD_GLOBAL);
    if (!h) return 0;
    pthread_mutex_lock(&libs_lock);
    if (nlibs < 64) libs[nlibs] = h, nlibs++;
    pthread_mutex_unlock(&libs_lock);
    return 1;
}

void *j2c_jni_lookup(const char *name, const char *longname)
{
    int i;
    void *p;
    for (i = 0; i < nlibs; i++) {
        if ((p = dlsym(libs[i], name)) != 0) return p;
        if ((p = dlsym(libs[i], longname)) != 0) return p;
    }
    p = dlsym(RTLD_DEFAULT, name);
    return p ? p : dlsym(RTLD_DEFAULT, longname);
}

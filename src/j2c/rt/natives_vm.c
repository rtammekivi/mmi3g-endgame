#include "gen.h"
#include "rt.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define STR(o) ((S_java_lang_String *)(o))
#define STR_CHARS(o) ((jchar *)J2C_ADATA(STR(o)->f_value) + STR(o)->f_offset)
#define VMCLASS(o) (((S_java_lang_Class *)(o))->vmclass)

const char **j2c_props;
int j2c_nprops;
const char *j2c_jxe_path;
size_t j2c_xmx;
static unsigned char *res;
static size_t res_len;

static unsigned rd16(const unsigned char *p) { return p[0] | p[1] << 8; }
static unsigned long rd32(const unsigned char *p) { return rd16(p) | (unsigned long)rd16(p + 2) << 16; }

static void load_resources(const char *path)
{
    int fd = open(path, O_RDONLY);
    unsigned char h[30];
    size_t cap = 1 << 20;
    if (fd < 0) {
        fprintf(stderr, "j2c: cannot open %s\n", path);
        return;
    }
    res = malloc(cap);
    res_len = 0;
    for (;;) {
        unsigned long size, usize;
        unsigned nlen, xlen, method;
        size_t need;
        if (read(fd, h, 30) != 30 || rd32(h) != 0x04034b50) break;
        method = rd16(h + 8);
        size = rd32(h + 18);
        usize = rd32(h + 22);
        nlen = rd16(h + 26);
        xlen = rd16(h + 28);
        need = 30 + nlen + xlen + (method == 8 ? usize : size);
        {
            char name[512];
            if (nlen >= sizeof name || read(fd, name, nlen) != (ssize_t)nlen) break;
            name[nlen] = 0;
            if (!strcmp(name, "rom.classes")) {
                lseek(fd, (off_t)(xlen + size), SEEK_CUR);
                continue;
            }
            while (res_len + need + 4 > cap) cap *= 2;
            res = realloc(res, cap);
            memcpy(res + res_len, h, 30);
            memcpy(res + res_len + 30, name, nlen);
        }
        if (method == 8) {
            unsigned char *z = malloc(size ? size : 1);
            int ok = z && read(fd, res + res_len + 30 + nlen, xlen) == (ssize_t)xlen &&
                     read(fd, z, size) == (ssize_t)size &&
                     j2c_inflate_raw(z, size, res + res_len + 30 + nlen + xlen, usize);
            free(z);
            if (!ok) {
                fprintf(stderr, "j2c: %s: bad deflated entry\n", path);
                break;
            }
            res[res_len + 8] = 0;
            res[res_len + 9] = 0;
            memcpy(res + res_len + 18, h + 22, 4);
        } else if (read(fd, res + res_len + 30 + nlen, xlen + size) != (ssize_t)(xlen + size))
            break;
        res_len += need;
    }
    close(fd);
    res = realloc(res, res_len + 4);
    res[res_len] = 0x50;
    res[res_len + 1] = 0x4b;
    res[res_len + 2] = 0x01;
    res[res_len + 3] = 0x02;
}

int j2c_parse_args(int argc, char **argv)
{
    int i, n = 0;
    j2c_props = calloc((size_t)argc * 2 + 1, sizeof(char *));
    for (i = 1; i < argc && argv[i][0] == '-'; i++) {
        const char *a = argv[i];
        if (a[1] == 'D') {
            const char *eq = strchr(a + 2, '=');
            char *k;
            if (eq) {
                k = malloc(eq - (a + 2) + 1);
                memcpy(k, a + 2, eq - (a + 2));
                k[eq - (a + 2)] = 0;
                j2c_props[n++] = k;
                j2c_props[n++] = eq + 1;
            } else {
                j2c_props[n++] = a + 2;
                j2c_props[n++] = "";
            }
        } else if (!strncmp(a, "-Xmx", 4)) {
            char *e;
            unsigned long v = strtoul(a + 4, &e, 10);
            if (*e == 'k' || *e == 'K') v <<= 10;
            else if (*e == 'm' || *e == 'M') v <<= 20;
            j2c_xmx = v;
        } else if (!strncmp(a, "-jxe:", 5)) {
            j2c_jxe_path = a + 5;
        } else if (!strcmp(a, "-cp") || !strcmp(a, "-classpath")) {
            i++;
        }
    }
    j2c_nprops = n / 2;
    if (!j2c_jxe_path) j2c_jxe_path = getenv("J2C_JXE");
    if (j2c_jxe_path) load_resources(j2c_jxe_path);
    return i;
}

static jobj system_loader(void)
{
#ifdef J2C_HAS_java_lang_ClassLoader
    return G_java_lang_ClassLoader__systemClassLoader;
#else
    return 0;
#endif
}

jint M_com_ibm_oti_vm_VM__getClassPathCount___4I(J2cThread *t)
{
    (void)t;
    return res ? 1 : 0;
}

void M_com_ibm_oti_vm_VM__initializeClassLoader__Ljava_lang_ClassLoader_2Z_4V(J2cThread *t, jobj l, jint boot)
{
    (void)t;
    (void)l;
    (void)boot;
}

jint M_com_ibm_oti_vm_VM__getClassPathEntryType__Ljava_lang_Object_2I_4I(J2cThread *t, jobj l, jint n)
{
    (void)t;
    (void)l;
    return res && n == 0 ? 4 : 5;
}

jlong M_com_ibm_oti_vm_VM__getJxePointerFromClassPath__Ljava_lang_Object_2I_4J(J2cThread *t, jobj l, jint n)
{
    (void)t;
    (void)l;
    return res && n == 0 ? (jlong)(intptr_t)res : 0;
}

jobj M_com_ibm_oti_vm_VM__getPathFromClassPath__I_4_3B(J2cThread *t, jint n)
{
    size_t len;
    jobj a;
    if (!j2c_jxe_path || n != 0) return 0;
    len = strlen(j2c_jxe_path);
    a = j2c_newarray(t, &j2c_prim_B, (jint)len);
    if (a) memcpy(J2C_ADATA(a), j2c_jxe_path, len);
    return a;
}

jint M_com_ibm_oti_vm_VM__getCPIndexImpl__Ljava_lang_Class_2_4I(J2cThread *t, jobj c)
{
    (void)t;
    (void)c;
    return res ? 0 : -1;
}

J2cClass *j2c_class_named(jobj name)
{
    J2cClass **c;
    jint n = STR(name)->f_count, i;
    const jchar *u = STR_CHARS(name);
    if (n > 1 && u[0] == '[') {
        char buf[512];
        int k = 0;
        if (n >= (jint)sizeof buf) return 0;
        while (k < n && u[k] == '[') buf[k] = '[', k++;
        if (k == n) return 0;
        if (u[k] == 'L') {
            if (u[n - 1] != ';' || n - k < 3) return 0;
        } else if (k != n - 1) return 0;
        for (i = k; i < n; i++) {
            if (u[i] > 0x7f || u[i] == '/') return 0;
            buf[i] = (char)u[i];
        }
        return j2c_class_by_desc(buf, n);
    }
    for (c = j2c_all_classes; *c; c++) {
        const char *cn = (*c)->name;
        for (i = 0; i < n && cn[i] && cn[i] == u[i]; i++) ;
        if (i == n && !cn[i]) return *c;
    }
    return 0;
}

jobj M_com_ibm_oti_vm_VM__findClassOrNull__Ljava_lang_String_2Ljava_lang_ClassLoader_2_4Ljava_lang_Class_2(
    J2cThread *t, jobj name, jobj l)
{
    J2cClass *c = name ? j2c_class_named(name) : 0;
    (void)l;
    return c ? j2c_class_object(t, c) : 0;
}

jobj M_java_lang_ClassLoader__findLoadedClass__Ljava_lang_String_2_4Ljava_lang_Class_2(J2cThread *t, jobj l,
                                                                                       jobj name)
{
    J2cClass *c = name ? j2c_class_named(name) : 0;
    (void)l;
    return c ? j2c_class_object(t, c) : 0;
}

jobj M_com_ibm_oti_vm_VM__getNonBootstrapClassLoader___4Ljava_lang_ClassLoader_2(J2cThread *t)
{
    (void)t;
    return 0;
}

jobj M_java_lang_Class__getClassLoaderImpl___4Ljava_lang_ClassLoader_2(J2cThread *t, jobj c)
{
    (void)t;
    (void)c;
    return system_loader();
}

jobj M_java_lang_ClassLoader__getStackClassLoader__I_4Ljava_lang_ClassLoader_2(J2cThread *t, jint depth)
{
    (void)t;
    (void)depth;
    return system_loader();
}

jobj M_com_ibm_oti_vm_VM__getStackClassLoader__I_4Ljava_lang_ClassLoader_2(J2cThread *t, jint depth)
{
    (void)t;
    (void)depth;
    return system_loader();
}

jint M_com_ibm_oti_vm_VM__isBootstrapClassLoader__Ljava_lang_ClassLoader_2_4Z(J2cThread *t, jobj l)
{
    (void)t;
    return l == 0 || l == system_loader();
}

jint M_java_lang_ClassLoader__isVerboseImpl___4Z(J2cThread *t, jobj l)
{
    (void)t;
    (void)l;
    return 0;
}

jint M_com_ibm_oti_vm_MemInputStream__nativeGetByte__JI_4B(J2cThread *t, jobj s, jlong p, jint off)
{
    (void)t;
    (void)s;
    return ((jbyte *)(intptr_t)p)[off];
}

void M_com_ibm_oti_vm_MemInputStream__nativeMemcpy___3BIJI_4V(J2cThread *t, jobj s, jobj buf, jint off, jlong p,
                                                              jint n)
{
    (void)s;
    if (!buf) {
        j2c_throw_npe(t);
        return;
    }
    if (off < 0 || n < 0 || off > J2C_ALEN(buf) - n) {
        j2c_throw_aioobe(t, off);
        return;
    }
    memcpy((char *)J2C_ADATA(buf) + off, (const void *)(intptr_t)p, (size_t)n);
}

jint M_com_ibm_oti_vm_VM__useNativesImpl___4Z(J2cThread *t)
{
    (void)t;
    return 0;
}

jobj M_com_ibm_oti_vm_VM__getHttpProxyImpl___4_3Ljava_lang_String_2(J2cThread *t)
{
    (void)t;
    return 0;
}


static const char *const base_props[] = {
    "java.vendor", "IBM Corporation",
    "java.vendor.url", "http://www.ibm.com/",
    "java.vm.name", "j2c",
    "java.vm.vendor", "IBM Corporation",
    "os.name", "QNX",
    "os.arch", "sh",
    "os.version", "6.3.0",
    "file.separator", "/",
    "path.separator", ":",
    "line.separator", "\n",
    "user.dir", "/",
    "user.home", "/",
    "user.name", "root",
    "java.home", "/j9",
    "java.class.path", "",
    "java.io.tmpdir", "/tmp",
    "com.ibm.oti.configuration", "foun10",
    "microedition.configuration", "CDC-1.0",
    "microedition.profiles", "FOUNDATION-1.0",
    "microedition.encoding", "ISO8859_1",
    0
};

jobj M_java_lang_System__getPropertyList___4_3Ljava_lang_String_2(J2cThread *t)
{
    int nb = 0, n, i;
    jobj a;
    while (base_props[nb]) nb++;
    n = nb + j2c_nprops * 2;
    a = j2c_newarray(t, &K_java_lang_String, n);
    if (!a) return 0;
    t->keep[3] = a;
    for (i = 0; i < n; i++) {
        jobj s = j2c_string_utf8(t, i < nb ? base_props[i] : j2c_props[i - nb]);
        if (!s) break;
        J2C_AELEM(a, jobj, i) = s;
    }
    t->keep[3] = 0;
    return t->exc ? 0 : a;
}

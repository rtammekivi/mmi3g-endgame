#include "gen.h"
#include "rt.h"
#include <stdlib.h>
#include <string.h>

#define STR(o) ((S_java_lang_String *)(o))
#define STR_CHARS(o) ((jchar *)J2C_ADATA(STR(o)->f_value) + STR(o)->f_offset)
#define VMCLASS(o) (((S_java_lang_Class *)(o))->vmclass)
#define METHOD(o) ((S_java_lang_reflect_Method *)(o))
#define CTOR(o) ((S_java_lang_reflect_Constructor *)(o))
#define FIELD(o) ((S_java_lang_reflect_Field *)(o))
#define ACC(o) ((S_java_lang_reflect_AccessibleObject *)(o))

static const J2cMember *member_of(jobj o)
{
    if (o->cls == &K_java_lang_reflect_Field) return (const J2cMember *)(intptr_t)FIELD(o)->f_vm1_3;
    if (o->cls == &K_java_lang_reflect_Constructor) return (const J2cMember *)(intptr_t)CTOR(o)->f_vm1_3;
    return (const J2cMember *)(intptr_t)METHOD(o)->f_vm1_3;
}

static jobj declaring(jobj o)
{
    if (o->cls == &K_java_lang_reflect_Field) return FIELD(o)->f_declaringClass;
    if (o->cls == &K_java_lang_reflect_Constructor) return CTOR(o)->f_declaringClass;
    return METHOD(o)->f_declaringClass;
}

static int is_ctor(const J2cMember *m) { return !strcmp(m->name, "<init>"); }
static int is_clinit(const J2cMember *m) { return !strcmp(m->name, "<clinit>"); }

static int jstr_eq(jobj s, const char *c)
{
    jint n = STR(s)->f_count, i;
    const jchar *u = STR_CHARS(s);
    for (i = 0; i < n; i++)
        if (!c[i] || u[i] != (unsigned char)c[i]) return 0;
    return c[n] == 0;
}

static int sig_match(jobj sig, const char *desc)
{
    jint n = STR(sig)->f_count, i;
    const jchar *u = STR_CHARS(sig);
    for (i = 0; i < n; i++) {
        char d = desc[i];
        if (!d) return 0;
        if (d == '/') d = '.';
        if (u[i] != (jchar)(unsigned char)d) return 0;
    }
    return desc[n - 1] == ')' || !desc[n];
}

static const char *desc_end(const char *d)
{
    while (*d == '[') d++;
    if (*d == 'L') return strchr(d, ';') + 1;
    return d + 1;
}

static jobj class_of_desc(J2cThread *t, const char *d, const char *e)
{
    J2cClass *c;
    if (*d == 'V') return j2c_class_object(t, &j2c_prim_V);
    c = j2c_class_by_desc(d, (int)(e - d));
    if (!c) {
        char buf[256];
        int n = (int)(e - d) < 255 ? (int)(e - d) : 255;
        memcpy(buf, d, n);
        buf[n] = 0;
        j2c_throw_linkage(t, 0, buf);
        return 0;
    }
    return j2c_class_object(t, c);
}

static jobj param_types(J2cThread *t, const char *desc)
{
    const char *d = desc + 1;
    int n = 0, i;
    jobj a;
    while (*d != ')') {
        d = desc_end(d);
        n++;
    }
    a = j2c_newarray(t, &K_java_lang_Class, n);
    if (!a) return 0;
    t->keep[3] = a;
    for (d = desc + 1, i = 0; i < n; i++) {
        const char *e = desc_end(d);
        jobj c = class_of_desc(t, d, e);
        if (!c) {
            t->keep[3] = 0;
            return 0;
        }
        J2C_AELEM(a, jobj, i) = c;
        d = e;
    }
    t->keep[3] = 0;
    return a;
}

static jobj fill_method(J2cThread *t, jobj o, J2cClass *c, const J2cMember *m)
{
    jobj co = j2c_class_object(t, c), name;
    if (!co) return 0;
    if (is_ctor(m)) {
        CTOR(o)->f_declaringClass = co;
        CTOR(o)->f_vm1_3 = (jlong)(intptr_t)m;
        return o;
    }
    METHOD(o)->f_declaringClass = co;
    METHOD(o)->f_vm1_3 = (jlong)(intptr_t)m;
    t->keep[2] = o;
    name = j2c_string_utf8(t, m->name);
    t->keep[2] = 0;
    if (!name) return 0;
    METHOD(o)->f_name = j2c_intern(t, name);
    return o;
}

static jobj new_method(J2cThread *t, J2cClass *c, const J2cMember *m)
{
    J2cClass *k = is_ctor(m) ? &K_java_lang_reflect_Constructor : &K_java_lang_reflect_Method;
    jobj o;
    j2c_init_class(t, k);
    if (t->exc) return 0;
    o = j2c_new(t, k);
    return o ? fill_method(t, o, c, m) : 0;
}

static jobj new_field(J2cThread *t, J2cClass *c, const J2cMember *m)
{
    jobj o, x;
    j2c_init_class(t, &K_java_lang_reflect_Field);
    if (t->exc) return 0;
    o = j2c_new(t, &K_java_lang_reflect_Field);
    if (!o) return 0;
    t->keep[2] = o;
    FIELD(o)->f_vm1_3 = (jlong)(intptr_t)m;
    x = j2c_class_object(t, c);
    if (x) FIELD(o)->f_declaringClass = x;
    x = x ? class_of_desc(t, m->desc, desc_end(m->desc)) : 0;
    if (x) FIELD(o)->f_type = x;
    x = x ? j2c_string_utf8(t, m->name) : 0;
    if (x) FIELD(o)->f_name = j2c_intern(t, x);
    t->keep[2] = 0;
    return t->exc ? 0 : o;
}

static jobj no_field(J2cThread *t, jobj name)
{
    jobj e = j2c_new_NoSuchFieldException(t, name);
    if (e) t->exc = e;
    return 0;
}

static jobj member_array(J2cThread *t, J2cClass *elem, int n)
{
    return j2c_newarray(t, elem, n);
}

jobj M_java_lang_Class__getDeclaredMethodImpl__Ljava_lang_String_2_3Ljava_lang_Class_2Ljava_lang_String_2Ljava_lang_reflect_Method_2_4Ljava_lang_reflect_Method_2(
    J2cThread *t, jobj co, jobj name, jobj params, jobj sig, jobj start)
{
    J2cClass *c = VMCLASS(co);
    int i = 0;
    (void)params;
    if (start) i = (int)(member_of(start) - c->methods) + 1;
    for (; i < c->nmethods; i++) {
        const J2cMember *m = &c->methods[i];
        if (is_ctor(m) || is_clinit(m) || !jstr_eq(name, m->name) || !sig_match(sig, m->desc)) continue;
        return new_method(t, c, m);
    }
    return 0;
}

static int count_methods(J2cClass *c, int ctors, int pub)
{
    int i, n = 0;
    for (i = 0; i < c->nmethods; i++) {
        const J2cMember *m = &c->methods[i];
        if (is_clinit(m) || is_ctor(m) != ctors || (pub && !(m->access & 1))) continue;
        n++;
    }
    return n;
}

static jobj methods_array(J2cThread *t, J2cClass *c, int ctors, int pub)
{
    int n = count_methods(c, ctors, pub), i, k = 0;
    jobj a = member_array(t, ctors ? &K_java_lang_reflect_Constructor : &K_java_lang_reflect_Method, n);
    if (!a) return 0;
    t->keep[1] = a;
    for (i = 0; i < c->nmethods && k < n; i++) {
        const J2cMember *m = &c->methods[i];
        jobj o;
        if (is_clinit(m) || is_ctor(m) != ctors || (pub && !(m->access & 1))) continue;
        o = new_method(t, c, m);
        if (!o) break;
        J2C_AELEM(a, jobj, k++) = o;
    }
    t->keep[1] = 0;
    return t->exc ? 0 : a;
}

jobj M_java_lang_Class__getDeclaredMethodsImpl___4_3Ljava_lang_reflect_Method_2(J2cThread *t, jobj co)
{
    return methods_array(t, VMCLASS(co), 0, 0);
}

jobj M_java_lang_Class__getDeclaredConstructorsImpl___4_3Ljava_lang_reflect_Constructor_2(J2cThread *t, jobj co)
{
    return methods_array(t, VMCLASS(co), 1, 0);
}

jobj M_java_lang_Class__getConstructorsImpl___4_3Ljava_lang_reflect_Constructor_2(J2cThread *t, jobj co)
{
    return methods_array(t, VMCLASS(co), 1, 1);
}

static jobj find_ctor(J2cThread *t, J2cClass *c, jobj sig, int pub)
{
    int i;
    for (i = 0; i < c->nmethods; i++) {
        const J2cMember *m = &c->methods[i];
        if (!is_ctor(m) || (pub && !(m->access & 1)) || !sig_match(sig, m->desc)) continue;
        return new_method(t, c, m);
    }
    return 0;
}

jobj M_java_lang_Class__getConstructorImpl___3Ljava_lang_Class_2Ljava_lang_String_2_4Ljava_lang_reflect_Constructor_2(
    J2cThread *t, jobj co, jobj params, jobj sig)
{
    (void)params;
    return find_ctor(t, VMCLASS(co), sig, 1);
}

jobj M_java_lang_Class__getDeclaredConstructorImpl___3Ljava_lang_Class_2Ljava_lang_String_2_4Ljava_lang_reflect_Constructor_2(
    J2cThread *t, jobj co, jobj params, jobj sig)
{
    (void)params;
    return find_ctor(t, VMCLASS(co), sig, 0);
}

static jobj find_method(J2cThread *t, J2cClass *c, jobj name, jobj sig)
{
    J2cClass *k;
    int i;
    for (k = c; k; k = k->super)
        for (i = 0; i < k->nmethods; i++) {
            const J2cMember *m = &k->methods[i];
            if (!(m->access & 1) || is_ctor(m) || is_clinit(m) || !jstr_eq(name, m->name) || !sig_match(sig, m->desc))
                continue;
            return new_method(t, k, m);
        }
    for (i = 0; i < c->nifaces; i++) {
        J2cClass *f = c->ifaces[i];
        int j;
        for (j = 0; j < f->nmethods; j++) {
            const J2cMember *m = &f->methods[j];
            if (is_clinit(m) || !jstr_eq(name, m->name) || !sig_match(sig, m->desc)) continue;
            return new_method(t, f, m);
        }
    }
    return 0;
}

jobj M_java_lang_Class__getMethodImpl__Ljava_lang_String_2_3Ljava_lang_Class_2Ljava_lang_String_2_4Ljava_lang_reflect_Method_2(
    J2cThread *t, jobj co, jobj name, jobj params, jobj sig)
{
    (void)params;
    return find_method(t, VMCLASS(co), name, sig);
}

static int public_virtual(J2cClass *c, const J2cMember **out, int max)
{
    J2cClass *k;
    int n = 0, i, j;
    for (k = c; k; k = k->super)
        for (i = 0; i < k->nmethods; i++) {
            const J2cMember *m = &k->methods[i];
            int dup = 0;
            if (!(m->access & 1) || (m->access & 8) || is_ctor(m) || is_clinit(m)) continue;
            for (j = 0; j < n && j < max && !dup; j++) dup = !strcmp(out[j]->name, m->name) && !strcmp(out[j]->desc, m->desc);
            if (dup) continue;
            if (n < max) out[n] = m;
            n++;
        }
    return n;
}

static J2cClass *owner_of(J2cClass *c, const J2cMember *m)
{
    J2cClass *k;
    for (k = c; k; k = k->super)
        if (m >= k->methods && m < k->methods + k->nmethods) return k;
    return c;
}

jint M_java_lang_Class__getVirtualMethodCountImpl___4I(J2cThread *t, jobj co)
{
    const J2cMember *buf[1];
    (void)t;
    return public_virtual(VMCLASS(co), buf, 0);
}

void M_java_lang_Class__getVirtualMethodsImpl___3Ljava_lang_reflect_Method_2I_4V(J2cThread *t, jobj co, jobj a, jint off)
{
    J2cClass *c = VMCLASS(co);
    int n = public_virtual(c, 0, 0), i;
    const J2cMember **ms = malloc((n + 1) * sizeof *ms);
    public_virtual(c, ms, n);
    for (i = 0; i < n && off + i < J2C_ALEN(a); i++)
        if (!fill_method(t, J2C_AELEM(a, jobj, off + i), owner_of(c, ms[i]), ms[i])) break;
    free(ms);
}

jint M_java_lang_Class__getStaticMethodCountImpl___4I(J2cThread *t, jobj co)
{
    J2cClass *c = VMCLASS(co);
    int i, n = 0;
    (void)t;
    for (i = 0; i < c->nmethods; i++)
        if ((c->methods[i].access & 9) == 9 && !is_clinit(&c->methods[i])) n++;
    return n;
}

void M_java_lang_Class__getStaticMethodsImpl___3Ljava_lang_reflect_Method_2I_4V(J2cThread *t, jobj co, jobj a, jint off)
{
    J2cClass *c = VMCLASS(co);
    int i, k = off;
    for (i = 0; i < c->nmethods && k < J2C_ALEN(a); i++)
        if ((c->methods[i].access & 9) == 9 && !is_clinit(&c->methods[i]))
            if (!fill_method(t, J2C_AELEM(a, jobj, k++), c, &c->methods[i])) return;
}

jint M_java_lang_Class__getInterfaceMethodCountImpl___4I(J2cThread *t, jobj co)
{
    J2cClass *c = VMCLASS(co);
    int i, n = 0;
    (void)t;
    for (i = 0; i < c->nmethods; i++)
        if (!is_clinit(&c->methods[i])) n++;
    for (i = 0; i < c->nifaces; i++) {
        int j;
        for (j = 0; j < c->ifaces[i]->nmethods; j++)
            if (!is_clinit(&c->ifaces[i]->methods[j])) n++;
    }
    return n;
}

void M_java_lang_Class__getInterfaceMethodsImpl___3Ljava_lang_reflect_Method_2I_4V(J2cThread *t, jobj co, jobj a, jint off)
{
    J2cClass *c = VMCLASS(co);
    int i, k = off;
    for (i = 0; i < c->nmethods && k < J2C_ALEN(a); i++)
        if (!is_clinit(&c->methods[i]))
            if (!fill_method(t, J2C_AELEM(a, jobj, k++), c, &c->methods[i])) return;
    for (i = 0; i < c->nifaces; i++) {
        J2cClass *f = c->ifaces[i];
        int j;
        for (j = 0; j < f->nmethods && k < J2C_ALEN(a); j++)
            if (!is_clinit(&f->methods[j]))
                if (!fill_method(t, J2C_AELEM(a, jobj, k++), f, &f->methods[j])) return;
    }
}

jobj M_java_lang_Class__allocateAndFillArray__I_4_3Ljava_lang_Object_2(J2cThread *t, jobj co, jint n)
{
    J2cClass *c = VMCLASS(co);
    jobj a;
    jint i;
    j2c_init_class(t, c);
    if (t->exc) return 0;
    a = j2c_newarray(t, c, n);
    if (!a) return 0;
    t->keep[1] = a;
    for (i = 0; i < n; i++) {
        jobj o = j2c_new(t, c);
        if (!o) break;
        J2C_AELEM(a, jobj, i) = o;
    }
    t->keep[1] = 0;
    return t->exc ? 0 : a;
}

jobj M_java_lang_Class__getDeclaredFieldsImpl___4_3Ljava_lang_reflect_Field_2(J2cThread *t, jobj co)
{
    J2cClass *c = VMCLASS(co);
    jobj a = j2c_newarray(t, &K_java_lang_reflect_Field, c->nfields);
    int i;
    if (!a) return 0;
    t->keep[1] = a;
    for (i = 0; i < c->nfields; i++) {
        jobj f = new_field(t, c, &c->fields[i]);
        if (!f) break;
        J2C_AELEM(a, jobj, i) = f;
    }
    t->keep[1] = 0;
    return t->exc ? 0 : a;
}

jobj M_java_lang_Class__getDeclaredFieldImpl__Ljava_lang_String_2_4Ljava_lang_reflect_Field_2(J2cThread *t, jobj co,
                                                                                               jobj name)
{
    J2cClass *c = VMCLASS(co);
    int i;
    for (i = 0; i < c->nfields; i++)
        if (jstr_eq(name, c->fields[i].name)) return new_field(t, c, &c->fields[i]);
    return no_field(t, name);
}

static jobj public_field(J2cThread *t, J2cClass *c, jobj name)
{
    int i;
    for (; c; c = c->super) {
        const J2cClass *const *d;
        for (i = 0; i < c->nfields; i++)
            if ((c->fields[i].access & 1) && jstr_eq(name, c->fields[i].name)) return new_field(t, c, &c->fields[i]);
        for (d = c->direct; d && *d; d++) {
            jobj f = public_field(t, (J2cClass *)*d, name);
            if (f || t->exc) return f;
        }
    }
    return 0;
}

jobj M_java_lang_Class__getFieldImpl__Ljava_lang_String_2_4Ljava_lang_reflect_Field_2(J2cThread *t, jobj co, jobj name)
{
    jobj f = public_field(t, VMCLASS(co), name);
    return f || t->exc ? f : no_field(t, name);
}

jint M_java_lang_reflect_AccessibleObject__getAccessibleImpl___4Z(J2cThread *t, jobj o)
{
    (void)t;
    return ACC(o)->f_vm1 != 0;
}

void M_java_lang_reflect_AccessibleObject__setAccessibleImpl__Z_4V(J2cThread *t, jobj o, jint v)
{
    (void)t;
    ACC(o)->f_vm1 = v;
}

jint M_java_lang_reflect_AccessibleObject__checkAccessibility__Ljava_lang_Class_2Ljava_lang_Object_2_4Z(J2cThread *t, jobj o,
                                                                                                         jobj c, jobj r)
{
    (void)t;
    (void)o;
    (void)c;
    (void)r;
    return 1;
}

jint M_java_lang_reflect_AccessibleObject__getModifiers___4I(J2cThread *t, jobj o)
{
    (void)t;
    return member_of(o)->access & 0xfff;
}

jobj M_java_lang_reflect_AccessibleObject__getParameterTypesImpl___4_3Ljava_lang_Class_2(J2cThread *t, jobj o)
{
    jobj a = param_types(t, member_of(o)->desc);
    if (!a) return 0;
    if (o->cls == &K_java_lang_reflect_Constructor) CTOR(o)->f_parameterTypes = a;
    else METHOD(o)->f_parameterTypes = a;
    return a;
}

jobj M_java_lang_reflect_AccessibleObject__getExceptionTypesImpl___4_3Ljava_lang_Class_2(J2cThread *t, jobj o)
{
    jobj a = j2c_newarray(t, &K_java_lang_Class, 0);
    if (!a) return 0;
    if (o->cls == &K_java_lang_reflect_Constructor) CTOR(o)->f_exceptionTypes = a;
    else METHOD(o)->f_exceptionTypes = a;
    return a;
}

jobj M_java_lang_reflect_AccessibleObject__getSignature___4Ljava_lang_String_2(J2cThread *t, jobj o)
{
    return j2c_string_utf8(t, member_of(o)->desc);
}

jobj M_java_lang_reflect_AccessibleObject__getStackClass__I_4Ljava_lang_Class_2(J2cThread *t, jint depth)
{
    (void)depth;
    return j2c_class_object(t, &K_java_lang_Object);
}

void M_java_lang_reflect_AccessibleObject__initializeClass__Ljava_lang_Class_2_4V(J2cThread *t, jobj c)
{
    j2c_init_class(t, VMCLASS(c));
}

jobj M_java_lang_reflect_Method__getNameImpl___4Ljava_lang_String_2(J2cThread *t, jobj o)
{
    jobj s = j2c_string_utf8(t, member_of(o)->name);
    if (s) METHOD(o)->f_name = s;
    return s;
}

jobj M_java_lang_reflect_Method__getReturnTypeImpl___4Ljava_lang_Class_2(J2cThread *t, jobj o)
{
    const char *d = strchr(member_of(o)->desc, ')') + 1;
    jobj c = class_of_desc(t, d, desc_end(d));
    if (c) METHOD(o)->f_returnType = c;
    return c;
}

jobj M_java_lang_reflect_Constructor__newInstanceImpl___4Ljava_lang_Object_2(J2cThread *t, jobj o)
{
    J2cClass *c = VMCLASS(CTOR(o)->f_declaringClass);
    if (c->flags & (J2C_ABSTRACT | J2C_INTERFACE)) return 0;
    j2c_init_class(t, c);
    if (t->exc) return 0;
    return j2c_new(t, c);
}

static void invoke(J2cThread *t, jobj o, jobj recv, jobj args, J2cValue *v)
{
    const J2cMember *m = member_of(o);
    J2cClass *c = VMCLASS(declaring(o));
    void *fn = m->fn;
    memset(v, 0, sizeof *v);
    if (!(m->access & 8) && m->vindex >= 0 && recv) {
        if (c->flags & J2C_INTERFACE) fn = j2c_itable(t, recv, c)[m->vindex];
        else fn = J2C_VT(recv)[m->vindex];
    }
    if (!fn || !m->inv) {
        j2c_throw_unsatisfied(t, m->name);
        return;
    }
    m->inv(t, fn, recv, args ? (jobj *)J2C_ADATA(args) : 0, v);
}

jobj M_java_lang_reflect_AccessibleObject__invokeImpl__Ljava_lang_Object_2_3Ljava_lang_Object_2Ljava_lang_Object_2_4Ljava_lang_Object_2(
    J2cThread *t, jobj o, jobj r, jobj a, jobj sel)
{
    J2cValue v;
    (void)sel;
    invoke(t, o, r, a, &v);
    return t->exc ? 0 : v.l;
}

void M_java_lang_reflect_AccessibleObject__invokeImpl__Ljava_lang_Object_2_3Ljava_lang_Object_2Ljava_lang_Void_2_4V(
    J2cThread *t, jobj o, jobj r, jobj a, jobj sel)
{
    J2cValue v;
    (void)sel;
    invoke(t, o, r, a, &v);
}

jint M_java_lang_reflect_AccessibleObject__invokeImpl__Ljava_lang_Object_2_3Ljava_lang_Object_2Ljava_lang_Integer_2_4I(
    J2cThread *t, jobj o, jobj r, jobj a, jobj sel)
{
    J2cValue v;
    (void)sel;
    invoke(t, o, r, a, &v);
    return v.i;
}

jlong M_java_lang_reflect_AccessibleObject__invokeImpl__Ljava_lang_Object_2_3Ljava_lang_Object_2Ljava_lang_Long_2_4J(
    J2cThread *t, jobj o, jobj r, jobj a, jobj sel)
{
    J2cValue v;
    (void)sel;
    invoke(t, o, r, a, &v);
    return v.j;
}

jfloat M_java_lang_reflect_AccessibleObject__invokeImpl__Ljava_lang_Object_2_3Ljava_lang_Object_2Ljava_lang_Float_2_4F(
    J2cThread *t, jobj o, jobj r, jobj a, jobj sel)
{
    J2cValue v;
    (void)sel;
    invoke(t, o, r, a, &v);
    return v.f;
}

jdouble M_java_lang_reflect_AccessibleObject__invokeImpl__Ljava_lang_Object_2_3Ljava_lang_Object_2Ljava_lang_Double_2_4D(
    J2cThread *t, jobj o, jobj r, jobj a, jobj sel)
{
    J2cValue v;
    (void)sel;
    invoke(t, o, r, a, &v);
    return v.d;
}

static const J2cMember *field_named(J2cClass *c, jobj name)
{
    int i;
    for (i = 0; i < c->nfields; i++)
        if (jstr_eq(name, c->fields[i].name)) return &c->fields[i];
    return 0;
}

static void *field_addr(J2cThread *t, jobj obj, jobj cls, jobj name)
{
    const J2cMember *m = field_named(VMCLASS(cls), name);
    if (!m) {
        j2c_throw_linkage(t, 2, "serialized field");
        return 0;
    }
    if (m->addr) return m->addr;
    if (!obj) {
        j2c_throw_npe(t);
        return 0;
    }
    return (char *)obj + m->offset;
}

#define SETF(sig, T, PT)                                                                                         \
    void M_java_io_ObjectInputStream__setField__Ljava_lang_Object_2Ljava_lang_Class_2Ljava_lang_String_2##sig##_4V( \
        J2cThread *t, jobj o, jobj c, jobj n, PT v)                                                            \
    {                                                                                                            \
        T *p = field_addr(t, o, c, n);                                                                           \
        if (p) *p = (T)v;                                                                                        \
    }
SETF(B, jbyte, jint)
SETF(C, jchar, jint)
SETF(D, jdouble, jdouble)
SETF(F, jfloat, jfloat)
SETF(I, jint, jint)
SETF(J, jlong, jlong)
SETF(S, jshort, jint)
SETF(Z, jboolean, jint)

void M_java_io_ObjectInputStream__objSetField__Ljava_lang_Object_2Ljava_lang_Class_2Ljava_lang_String_2Ljava_lang_String_2Ljava_lang_Object_2_4V(
    J2cThread *t, jobj o, jobj c, jobj n, jobj sig, jobj v)
{
    jobj *p = field_addr(t, o, c, n);
    (void)sig;
    if (p) *p = v;
}

#define GETF(name, sig, T, RT)                                                                                     \
    RT M_java_io_ObjectOutputStream__getField##name##__Ljava_lang_Object_2Ljava_lang_Class_2Ljava_lang_String_2_4##sig( \
        J2cThread *t, jobj o, jobj c, jobj n)                                                                      \
    {                                                                                                              \
        T *p = field_addr(t, o, c, n);                                                                             \
        return p ? (RT)*p : 0;                                                                                     \
    }
GETF(Bool, Z, jboolean, jint)
GETF(Byte, B, jbyte, jint)
GETF(Char, C, jchar, jint)
GETF(Double, D, jdouble, jdouble)
GETF(Float, F, jfloat, jfloat)
GETF(Int, I, jint, jint)
GETF(Long, J, jlong, jlong)
GETF(Short, S, jshort, jint)

jobj M_java_io_ObjectOutputStream__getFieldObj__Ljava_lang_Object_2Ljava_lang_Class_2Ljava_lang_String_2Ljava_lang_String_2_4Ljava_lang_Object_2(
    J2cThread *t, jobj o, jobj c, jobj n, jobj sig)
{
    jobj *p = field_addr(t, o, c, n);
    (void)sig;
    return p ? *p : 0;
}

jobj M_java_io_ObjectInputStream__newInstance__Ljava_lang_Class_2Ljava_lang_Class_2_4Ljava_lang_Object_2(J2cThread *t,
                                                                                                         jobj inst,
                                                                                                         jobj ctor)
{
    J2cClass *ic = VMCLASS(inst), *cc = VMCLASS(ctor);
    jobj o;
    int i;
    j2c_init_class(t, ic);
    if (t->exc) return 0;
    o = j2c_new(t, ic);
    if (!o) return 0;
    for (i = 0; i < cc->nmethods; i++) {
        const J2cMember *m = &cc->methods[i];
        if (is_ctor(m) && !strcmp(m->desc, "()V") && m->fn) {
            t->keep[1] = o;
            ((void (*)(J2cThread *, jobj))m->fn)(t, o);
            t->keep[1] = 0;
            return t->exc ? 0 : o;
        }
    }
    if (cc->ctor0) {
        cc->ctor0(t, o);
        return t->exc ? 0 : o;
    }
    j2c_throw_linkage(t, 1, "<init>()V");
    return 0;
}

jobj M_java_io_ObjectStreamClass__getConstructorSignature__Ljava_lang_reflect_Constructor_2_4Ljava_lang_String_2(J2cThread *t,
                                                                                                                 jobj o)
{
    return j2c_string_utf8(t, member_of(o)->desc);
}

jobj M_java_io_ObjectStreamClass__getMethodSignature__Ljava_lang_reflect_Method_2_4Ljava_lang_String_2(J2cThread *t, jobj o)
{
    return j2c_string_utf8(t, member_of(o)->desc);
}

jobj M_java_io_ObjectStreamClass__getFieldSignature__Ljava_lang_reflect_Field_2_4Ljava_lang_String_2(J2cThread *t, jobj o)
{
    return j2c_string_utf8(t, member_of(o)->desc);
}

jint M_java_io_ObjectStreamClass__hasClinit__Ljava_lang_Class_2_4Z(J2cThread *t, jobj co)
{
    J2cClass *c = VMCLASS(co);
    int i;
    (void)t;
    for (i = 0; i < c->nmethods; i++)
        if (is_clinit(&c->methods[i])) return 1;
    return 0;
}

void M_java_io_ObjectStreamClass__oneTimeInitialization___4V(J2cThread *t) { (void)t; }

static void throw_iae(J2cThread *t)
{
    jobj e = j2c_new_IllegalArgumentException(t);
    if (e) t->exc = e;
}

static const char PRIMS[] = "ZBCSIJFD";

static J2cClass *box_class(char k)
{
    switch (k) {
    case 'Z': return &K_java_lang_Boolean;
    case 'B': return &K_java_lang_Byte;
    case 'C': return &K_java_lang_Character;
    case 'S': return &K_java_lang_Short;
    case 'I': return &K_java_lang_Integer;
    case 'J': return &K_java_lang_Long;
    case 'F': return &K_java_lang_Float;
    case 'D': return &K_java_lang_Double;
    }
    return 0;
}

static char unbox(jobj o, J2cValue *v)
{
    J2cClass *c = o ? o->cls : 0;
    if (c == &K_java_lang_Boolean) v->i = ((S_java_lang_Boolean *)o)->f_value;
    else if (c == &K_java_lang_Byte) v->i = ((S_java_lang_Byte *)o)->f_value;
    else if (c == &K_java_lang_Character) v->i = ((S_java_lang_Character *)o)->f_value;
    else if (c == &K_java_lang_Short) v->i = ((S_java_lang_Short *)o)->f_value;
    else if (c == &K_java_lang_Integer) v->i = ((S_java_lang_Integer *)o)->f_value;
    else if (c == &K_java_lang_Long) v->j = ((S_java_lang_Long *)o)->f_value;
    else if (c == &K_java_lang_Float) v->f = ((S_java_lang_Float *)o)->f_value;
    else if (c == &K_java_lang_Double) v->d = ((S_java_lang_Double *)o)->f_value;
    else return 0;
    {
        int i;
        for (i = 0; i < 8; i++)
            if (box_class(PRIMS[i]) == c) return PRIMS[i];
    }
    return 0;
}

static jobj box(J2cThread *t, char k, J2cValue *v)
{
    J2cClass *c = box_class(k);
    jobj o;
    j2c_init_class(t, c);
    if (t->exc) return 0;
    o = j2c_new(t, c);
    if (!o) return 0;
    switch (k) {
    case 'Z': ((S_java_lang_Boolean *)o)->f_value = (jboolean)v->i; break;
    case 'B': ((S_java_lang_Byte *)o)->f_value = (jbyte)v->i; break;
    case 'C': ((S_java_lang_Character *)o)->f_value = (jchar)v->i; break;
    case 'S': ((S_java_lang_Short *)o)->f_value = (jshort)v->i; break;
    case 'I': ((S_java_lang_Integer *)o)->f_value = v->i; break;
    case 'J': ((S_java_lang_Long *)o)->f_value = v->j; break;
    case 'F': ((S_java_lang_Float *)o)->f_value = v->f; break;
    case 'D': ((S_java_lang_Double *)o)->f_value = v->d; break;
    }
    return o;
}

static int widen(char from, char to, J2cValue *v)
{
    jlong j;
    jdouble d;
    int fi = (int)(strchr(PRIMS, from) - PRIMS), ti = (int)(strchr(PRIMS, to) - PRIMS);
    if (from == to) return 1;
    if (from == 'Z' || to == 'Z' || to == 'C' || ti < fi || (from == 'C' && to == 'S')) return 0;
    if (from == 'B' && to == 'C') return 0;
    if (from == 'J') {
        j = v->j;
        if (to == 'F') v->f = (jfloat)j;
        else v->d = (jdouble)j;
        return 1;
    }
    if (from == 'F') {
        d = v->f;
        v->d = d;
        return 1;
    }
    if (to == 'J') v->j = v->i;
    else if (to == 'F') v->f = (jfloat)v->i;
    else if (to == 'D') v->d = (jdouble)v->i;
    return 1;
}

static void *field_ptr(J2cThread *t, jobj f, jobj obj)
{
    const J2cMember *m = member_of(f);
    J2cClass *c = VMCLASS(FIELD(f)->f_declaringClass);
    if (m->addr) {
        j2c_init_class(t, c);
        return t->exc ? 0 : m->addr;
    }
    if (!obj) {
        j2c_throw_npe(t);
        return 0;
    }
    if (!j2c_instanceof(obj, c)) {
        throw_iae(t);
        return 0;
    }
    return (char *)obj + m->offset;
}

static char field_get(J2cThread *t, jobj f, jobj obj, J2cValue *v)
{
    char k = member_of(f)->desc[0];
    void *p = field_ptr(t, f, obj);
    memset(v, 0, sizeof *v);
    if (!p) return 0;
    switch (k) {
    case 'Z': v->i = *(jboolean *)p; break;
    case 'B': v->i = *(jbyte *)p; break;
    case 'C': v->i = *(jchar *)p; break;
    case 'S': v->i = *(jshort *)p; break;
    case 'I': v->i = *(jint *)p; break;
    case 'J': v->j = *(jlong *)p; break;
    case 'F': v->f = *(jfloat *)p; break;
    case 'D': v->d = *(jdouble *)p; break;
    default: v->l = *(jobj *)p; return 'L';
    }
    return k;
}

static void field_set(J2cThread *t, jobj f, jobj obj, char k, J2cValue *v)
{
    const J2cMember *m = member_of(f);
    char fk = m->desc[0];
    void *p;
    if (fk == 'L' || fk == '[') {
        if (k != 'L') {
            throw_iae(t);
            return;
        }
        if (v->l) {
            const char *d = m->desc;
            J2cClass *fc = j2c_class_by_desc(d, (int)(desc_end(d) - d));
            if (fc && !j2c_instanceof(v->l, fc)) {
                throw_iae(t);
                return;
            }
        }
        p = field_ptr(t, f, obj);
        if (p) *(jobj *)p = v->l;
        return;
    }
    if (k == 'L' && !(k = unbox(v->l, v))) {
        throw_iae(t);
        return;
    }
    if (!widen(k, fk, v)) {
        throw_iae(t);
        return;
    }
    p = field_ptr(t, f, obj);
    if (!p) return;
    switch (fk) {
    case 'Z': *(jboolean *)p = (jboolean)v->i; break;
    case 'B': *(jbyte *)p = (jbyte)v->i; break;
    case 'C': *(jchar *)p = (jchar)v->i; break;
    case 'S': *(jshort *)p = (jshort)v->i; break;
    case 'I': *(jint *)p = v->i; break;
    case 'J': *(jlong *)p = v->j; break;
    case 'F': *(jfloat *)p = v->f; break;
    case 'D': *(jdouble *)p = v->d; break;
    }
}

jobj M_java_lang_reflect_Field__getImpl__Ljava_lang_Object_2_4Ljava_lang_Object_2(J2cThread *t, jobj f, jobj o)
{
    J2cValue v;
    char k = field_get(t, f, o, &v);
    if (!k) return 0;
    return k == 'L' ? v.l : box(t, k, &v);
}

#define FGET(name, k, RT, fld)                                                                   \
    RT M_java_lang_reflect_Field__get##name##Impl__Ljava_lang_Object_2_4##k(J2cThread *t, jobj f, jobj o) \
    {                                                                                            \
        J2cValue v;                                                                              \
        char fk = field_get(t, f, o, &v);                                                        \
        if (!fk) return 0;                                                                       \
        if (fk == 'L' || !widen(fk, #k[0], &v)) {                                                \
            throw_iae(t);                                                                        \
            return 0;                                                                            \
        }                                                                                        \
        return (RT)v.fld;                                                                        \
    }
FGET(Boolean, Z, jint, i)
FGET(Byte, B, jint, i)
FGET(Char, C, jint, i)
FGET(Short, S, jint, i)
FGET(Int, I, jint, i)
FGET(Long, J, jlong, j)
FGET(Float, F, jfloat, f)
FGET(Double, D, jdouble, d)

void M_java_lang_reflect_Field__setImpl__Ljava_lang_Object_2Ljava_lang_Object_2_4V(J2cThread *t, jobj f, jobj o, jobj x)
{
    J2cValue v;
    v.l = x;
    field_set(t, f, o, 'L', &v);
}

#define FSET(name, k, PT, fld)                                                                         \
    void M_java_lang_reflect_Field__set##name##Impl__Ljava_lang_Object_2##k##_4V(J2cThread *t, jobj f, jobj o, PT x) \
    {                                                                                                  \
        J2cValue v;                                                                                    \
        v.fld = x;                                                                                     \
        field_set(t, f, o, #k[0], &v);                                                                 \
    }
FSET(Boolean, Z, jint, i)
FSET(Byte, B, jint, i)
FSET(Char, C, jint, i)
FSET(Short, S, jint, i)
FSET(Int, I, jint, i)
FSET(Long, J, jlong, j)
FSET(Float, F, jfloat, f)
FSET(Double, D, jdouble, d)

jint M_java_lang_reflect_Field__getModifiers___4I(J2cThread *t, jobj f)
{
    (void)t;
    return member_of(f)->access & 0xfff;
}

jobj M_java_lang_reflect_Field__getNameImpl___4Ljava_lang_String_2(J2cThread *t, jobj f)
{
    return FIELD(f)->f_name ? FIELD(f)->f_name : j2c_string_utf8(t, member_of(f)->name);
}

jobj M_java_lang_reflect_Field__getSignature___4Ljava_lang_String_2(J2cThread *t, jobj f)
{
    return j2c_string_utf8(t, member_of(f)->desc);
}

jobj M_java_lang_reflect_Field__getTypeImpl___4Ljava_lang_Class_2(J2cThread *t, jobj f)
{
    const char *d = member_of(f)->desc;
    return FIELD(f)->f_type ? FIELD(f)->f_type : class_of_desc(t, d, desc_end(d));
}

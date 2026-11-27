/*
 * Decompiled with CFR 0.152.
 */
package java.lang;

import java.io.InputStream;
import java.io.Serializable;
import java.lang.reflect.Constructor;
import java.lang.reflect.Field;
import java.lang.reflect.Method;
import java.lang.reflect.Modifier;
import java.net.URL;
import java.security.AllPermission;
import java.security.Permission;
import java.security.PermissionCollection;
import java.security.Permissions;
import java.security.ProtectionDomain;
import java.util.Vector;

public final class Class
implements Serializable {
    private static final long serialVersionUID = 3206093459760846163L;
    private static ProtectionDomain AllPermissionsPD;
    private static final int j9Version = 67240497;
    private static final long j9Config = 7381247430415613952L;
    private static Class[] EmptyParameters;

    static {
        EmptyParameters = new Class[0];
    }

    private Class() {
    }

    private void checkMemberAccess(int n) {
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager == null) return;
        ClassLoader classLoader = ClassLoader.getStackClassLoader((int)2);
        if (classLoader == ClassLoader.systemClassLoader) return;
        securityManager.checkMemberAccess((Class)this, (int)n);
        String string = this.getPackageName();
        ClassLoader classLoader2 = this.getClassLoaderImpl();
        if (string == "") return;
        if (classLoader == classLoader2) return;
        if (classLoader.isAncestorOf((ClassLoader)classLoader2)) return;
        securityManager.checkPackageAccess((String)string);
    }

    public static Class forName(String string) throws ClassNotFoundException {
        ClassLoader classLoader = ClassLoader.callerClassLoader();
        return Class.forNameImpl((String)string, (boolean)true, (ClassLoader)classLoader);
    }

    public static Class forName(String string, boolean bl, ClassLoader classLoader) throws ClassNotFoundException {
        if (classLoader != null) return Class.forNameImpl((String)string, (boolean)bl, (ClassLoader)classLoader);
        ClassLoader classLoader2 = ClassLoader.callerClassLoader();
        if (classLoader2 == null) return Class.forNameImpl((String)string, (boolean)bl, (ClassLoader)classLoader);
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager == null) return Class.forNameImpl((String)string, (boolean)bl, (ClassLoader)classLoader);
        securityManager.checkPermission((Permission)RuntimePermission.permissionToGetClassLoader);
        return Class.forNameImpl((String)string, (boolean)bl, (ClassLoader)classLoader);
    }

    private static native Class forNameImpl(String var0, boolean var1, ClassLoader var2) throws ClassNotFoundException;

    public Class[] getClasses() {
        Class[] objectArray;
        this.checkMemberAccess((int)0);
        Vector vector = new Vector();
        Class clazz = this;
        while (clazz != null) {
            objectArray = clazz.getDeclaredClassesImpl();
            int n = 0;
            while (n < objectArray.length) {
                if (Modifier.isPublic((int)((Class)objectArray[n]).getModifiers())) {
                    vector.addElement((Object)objectArray[n]);
                }
                ++n;
            }
            clazz = clazz.getSuperclass();
        }
        objectArray = new Class[vector.size()];
        vector.copyInto((Object[])objectArray);
        return objectArray;
    }

    public ClassLoader getClassLoader() {
        ClassLoader classLoader = this.getClassLoaderImpl();
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            if (classLoader == ClassLoader.systemClassLoader) {
                return null;
            }
            ClassLoader classLoader2 = ClassLoader.callerClassLoader();
            if (classLoader2 != null && classLoader2 != classLoader && !classLoader2.isAncestorOf((ClassLoader)classLoader)) {
                securityManager.checkPermission((Permission)RuntimePermission.permissionToGetClassLoader);
            }
        }
        if (classLoader != ClassLoader.systemClassLoader) return classLoader;
        return null;
    }

    native ClassLoader getClassLoaderImpl();

    public native Class getComponentType();

    private void throwNoSuchMethodException(String string, Class[] classArray) throws NoSuchMethodException {
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append((String)this.getName()).append((char)'.').append((String)string).append((char)'(');
        if (classArray.length > 0) {
            stringBuffer.append(classArray[0] == null ? null : classArray[0].getName());
            int n = 1;
            while (n < classArray.length) {
                stringBuffer.append((String)", ").append(classArray[n] == null ? null : classArray[n].getName());
                ++n;
            }
        }
        stringBuffer.append((char)')');
        throw new NoSuchMethodException((String)stringBuffer.toString());
    }

    public Constructor getConstructor(Class[] classArray) throws NoSuchMethodException, SecurityException {
        this.checkMemberAccess((int)0);
        if (classArray == null || classArray.length == 0) {
            Constructor constructor = this.getConstructorImpl((Class[])EmptyParameters, (String)"()V");
            if (constructor != null) return constructor;
            this.throwNoSuchMethodException((String)"<init>", (Class[])EmptyParameters);
            return constructor;
        }
        int n = 3;
        String[] stringArray = new String[classArray.length];
        int n2 = 0;
        while (n2 < classArray.length) {
            if (classArray[n2] != null) {
                stringArray[n2] = classArray[n2].getSignature();
                n += stringArray[n2].length();
            } else {
                this.throwNoSuchMethodException((String)"<init>", (Class[])classArray);
            }
            ++n2;
        }
        StringBuffer stringBuffer = new StringBuffer((int)n);
        stringBuffer.append((char)'(');
        int n3 = 0;
        while (n3 < classArray.length) {
            stringBuffer.append((String)stringArray[n3]);
            ++n3;
        }
        stringBuffer.append((String)")V");
        Constructor constructor = this.getConstructorImpl((Class[])((Class[])classArray.clone()), (String)stringBuffer.toString());
        if (constructor != null) return constructor;
        this.throwNoSuchMethodException((String)"<init>", (Class[])classArray);
        return constructor;
    }

    private native Constructor getConstructorImpl(Class[] var1, String var2);

    public Constructor[] getConstructors() throws SecurityException {
        this.checkMemberAccess((int)0);
        return this.getConstructorsImpl();
    }

    private native Constructor[] getConstructorsImpl();

    public Class[] getDeclaredClasses() throws SecurityException {
        this.checkMemberAccess((int)1);
        return this.getDeclaredClassesImpl();
    }

    private native Class[] getDeclaredClassesImpl();

    public Constructor getDeclaredConstructor(Class[] classArray) throws NoSuchMethodException, SecurityException {
        this.checkMemberAccess((int)1);
        if (classArray == null || classArray.length == 0) {
            Constructor constructor = this.getDeclaredConstructorImpl((Class[])EmptyParameters, (String)"()V");
            if (constructor != null) return constructor;
            this.throwNoSuchMethodException((String)"<init>", (Class[])EmptyParameters);
            return constructor;
        }
        int n = 3;
        String[] stringArray = new String[classArray.length];
        int n2 = 0;
        while (n2 < classArray.length) {
            if (classArray[n2] != null) {
                stringArray[n2] = classArray[n2].getSignature();
                n += stringArray[n2].length();
            } else {
                this.throwNoSuchMethodException((String)"<init>", (Class[])classArray);
            }
            ++n2;
        }
        StringBuffer stringBuffer = new StringBuffer((int)n);
        stringBuffer.append((char)'(');
        int n3 = 0;
        while (n3 < classArray.length) {
            stringBuffer.append((String)stringArray[n3]);
            ++n3;
        }
        stringBuffer.append((String)")V");
        Constructor constructor = this.getDeclaredConstructorImpl((Class[])((Class[])classArray.clone()), (String)stringBuffer.toString());
        if (constructor != null) return constructor;
        this.throwNoSuchMethodException((String)"<init>", (Class[])classArray);
        return constructor;
    }

    private native Constructor getDeclaredConstructorImpl(Class[] var1, String var2);

    public Constructor[] getDeclaredConstructors() throws SecurityException {
        this.checkMemberAccess((int)1);
        return this.getDeclaredConstructorsImpl();
    }

    private native Constructor[] getDeclaredConstructorsImpl();

    public Field getDeclaredField(String string) throws NoSuchFieldException, SecurityException {
        this.checkMemberAccess((int)1);
        return this.getDeclaredFieldImpl((String)string);
    }

    private native Field getDeclaredFieldImpl(String var1) throws NoSuchFieldException;

    public Field[] getDeclaredFields() throws SecurityException {
        this.checkMemberAccess((int)1);
        return this.getDeclaredFieldsImpl();
    }

    private native Field[] getDeclaredFieldsImpl();

    public Method getDeclaredMethod(String string, Class[] classArray) throws NoSuchMethodException, SecurityException {
        int n;
        Class[] classArray2;
        String string2;
        this.checkMemberAccess((int)1);
        if (string == null || classArray == null || classArray.length == 0) {
            string2 = "()";
            classArray2 = EmptyParameters;
        } else {
            n = 2;
            String[] stringArray = new String[classArray.length];
            int n2 = 0;
            while (n2 < classArray.length) {
                if (classArray[n2] != null) {
                    stringArray[n2] = classArray[n2].getSignature();
                    n += stringArray[n2].length();
                } else {
                    this.throwNoSuchMethodException((String)string, (Class[])classArray);
                }
                ++n2;
            }
            StringBuffer stringBuffer = new StringBuffer((int)n);
            stringBuffer.append((char)'(');
            int n3 = 0;
            while (n3 < classArray.length) {
                stringBuffer.append((String)stringArray[n3]);
                ++n3;
            }
            stringBuffer.append((char)')');
            string2 = stringBuffer.toString();
            classArray2 = (Class[])classArray.clone();
        }
        Method method = this.getDeclaredMethodImpl((String)string, (Class[])classArray2, (String)string2, null);
        if (method == null) {
            this.throwNoSuchMethodException((String)string, (Class[])classArray2);
        }
        Method method2 = method;
        int n4 = method.getReturnType().getClassDepth();
        while ((method = this.getDeclaredMethodImpl((String)string, (Class[])classArray2, (String)string2, (Method)method)) != null) {
            n = method.getReturnType().getClassDepth();
            if (n <= n4) continue;
            method2 = method;
            n4 = n;
        }
        return method2;
    }

    private native Method getDeclaredMethodImpl(String var1, Class[] var2, String var3, Method var4);

    public Method[] getDeclaredMethods() throws SecurityException {
        this.checkMemberAccess((int)1);
        return this.getDeclaredMethodsImpl();
    }

    private native Method[] getDeclaredMethodsImpl();

    public Class getDeclaringClass() {
        return this.getDeclaringClassImpl();
    }

    private native Class getDeclaringClassImpl();

    public Field getField(String string) throws NoSuchFieldException, SecurityException {
        this.checkMemberAccess((int)0);
        return this.getFieldImpl((String)string);
    }

    private native Field getFieldImpl(String var1) throws NoSuchFieldException;

    public Field[] getFields() throws SecurityException {
        this.checkMemberAccess((int)0);
        return this.getFieldsImpl();
    }

    private native Field[] getFieldsImpl();

    public native Class[] getInterfaces();

    public Method getMethod(String string, Class[] classArray) throws NoSuchMethodException, SecurityException {
        Class[] classArray2;
        String string2;
        this.checkMemberAccess((int)0);
        if (string == null || classArray == null || classArray.length == 0) {
            string2 = "()";
            classArray2 = EmptyParameters;
        } else {
            int n = 2;
            String[] stringArray = new String[classArray.length];
            int n2 = 0;
            while (n2 < classArray.length) {
                if (classArray[n2] != null) {
                    stringArray[n2] = classArray[n2].getSignature();
                    n += stringArray[n2].length();
                } else {
                    this.throwNoSuchMethodException((String)string, (Class[])classArray);
                }
                ++n2;
            }
            StringBuffer stringBuffer = new StringBuffer((int)n);
            stringBuffer.append((char)'(');
            int n3 = 0;
            while (n3 < classArray.length) {
                stringBuffer.append((String)stringArray[n3]);
                ++n3;
            }
            stringBuffer.append((char)')');
            string2 = stringBuffer.toString();
            classArray2 = (Class[])classArray.clone();
        }
        Method method = this.getMethodImpl((String)string, (Class[])classArray2, (String)string2);
        if (method == null) {
            this.throwNoSuchMethodException((String)string, (Class[])classArray2);
        }
        Method method2 = method;
        int n = method.getReturnType().getClassDepth();
        Class clazz = method.getDeclaringClass();
        while ((method = clazz.getDeclaredMethodImpl((String)string, (Class[])classArray2, (String)string2, (Method)method)) != null) {
            int n4;
            if ((method.getModifiers() & 1) == 0 || (n4 = method.getReturnType().getClassDepth()) <= n) continue;
            method2 = method;
            n = n4;
        }
        return method2;
    }

    private native Method getMethodImpl(String var1, Class[] var2, String var3);

    public Method[] getMethods() throws SecurityException {
        this.checkMemberAccess((int)0);
        if (this.isPrimitive()) {
            return new Method[0];
        }
        if (this.isInterface()) {
            Class clazz = java.lang.reflect.Method.class;
            Method[] methodArray = (Method[])clazz.allocateAndFillArray((int)this.getInterfaceMethodCountImpl());
            this.getInterfaceMethodsImpl((Method[])methodArray, (int)0);
            return methodArray;
        }
        int n = this.getVirtualMethodCountImpl();
        Class clazz = java.lang.reflect.Method.class;
        Method[] methodArray = (Method[])clazz.allocateAndFillArray((int)(n + this.getStaticMethodCountImpl()));
        this.getVirtualMethodsImpl((Method[])methodArray, (int)0);
        this.getStaticMethodsImpl((Method[])methodArray, (int)n);
        return methodArray;
    }

    private native int getInterfaceMethodCountImpl();

    private native void getInterfaceMethodsImpl(Method[] var1, int var2);

    private native int getVirtualMethodCountImpl();

    private native void getVirtualMethodsImpl(Method[] var1, int var2);

    private native int getStaticMethodCountImpl();

    private native void getStaticMethodsImpl(Method[] var1, int var2);

    private native Object[] allocateAndFillArray(int var1);

    public native int getModifiers();

    public String getName() {
        return this.getNameImpl();
    }

    native String getNameImpl();

    public ProtectionDomain getProtectionDomain() {
        ProtectionDomain protectionDomain;
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkPermission((Permission)RuntimePermission.permissionToGetProtectionDomain);
        }
        if ((protectionDomain = this.getPDImpl()) != null) {
            return protectionDomain;
        }
        if (AllPermissionsPD != null) return AllPermissionsPD;
        Permissions permissions = new Permissions();
        permissions.add((Permission)new AllPermission());
        AllPermissionsPD = new ProtectionDomain(null, (PermissionCollection)permissions);
        return AllPermissionsPD;
    }

    native ProtectionDomain getPDImpl();

    String getPackageName() {
        String string = this.getName();
        int n = string.lastIndexOf((int)46);
        if (n < 0) return "";
        return string.substring((int)0, (int)n);
    }

    public URL getResource(String string) {
        ClassLoader classLoader = this.getClassLoaderImpl();
        if (classLoader != ClassLoader.systemClassLoader) return classLoader.getResource((String)this.toResourceName((String)string));
        return ClassLoader.getSystemResource((String)this.toResourceName((String)string));
    }

    public InputStream getResourceAsStream(String string) {
        ClassLoader classLoader = this.getClassLoaderImpl();
        if (classLoader != ClassLoader.systemClassLoader) return classLoader.getResourceAsStream((String)this.toResourceName((String)string));
        return ClassLoader.getSystemResourceAsStream((String)this.toResourceName((String)string));
    }

    private String getSignature() {
        if (this.isArray()) {
            return this.getName();
        }
        if (this.isPrimitive()) {
            if (this == Void.TYPE) {
                return "V";
            }
            if (this == Boolean.TYPE) {
                return "Z";
            }
            if (this == Byte.TYPE) {
                return "B";
            }
            if (this == Character.TYPE) {
                return "C";
            }
            if (this == Short.TYPE) {
                return "S";
            }
            if (this == Integer.TYPE) {
                return "I";
            }
            if (this == Long.TYPE) {
                return "J";
            }
            if (this == Float.TYPE) {
                return "F";
            }
            if (this == Double.TYPE) {
                return "D";
            }
        }
        String string = this.getName();
        return new StringBuffer((int)(string.length() + 2)).append((char)'L').append((String)string).append((char)';').toString();
    }

    public Object[] getSigners() {
        return this.getClassLoaderImpl().getSigners((Class)this);
    }

    public native Class getSuperclass();

    public native boolean isArray();

    public native boolean isAssignableFrom(Class var1);

    public native boolean isInstance(Object var1);

    public boolean isInterface() {
        if ((this.getModifiers() & 0x200) == 0) return false;
        return true;
    }

    public native boolean isPrimitive();

    public Object newInstance() throws IllegalAccessException, InstantiationException {
        this.checkMemberAccess((int)0);
        return this.newInstanceImpl();
    }

    private Object newInstancePrototype(Class clazz) throws InstantiationException {
        throw new InstantiationException((Class)clazz);
    }

    private native Object newInstanceImpl() throws IllegalAccessException, InstantiationException;

    private String toResourceName(String string) {
        if (string.length() > 0 && string.charAt((int)0) == '/') {
            return string.substring((int)1);
        }
        String string2 = this.getName();
        int n = string2.lastIndexOf((int)46);
        if (n != -1) return String.valueOf((Object)string2.substring((int)0, (int)(n + 1)).replace((char)'.', (char)'/')) + string;
        return string;
    }

    public String toString() {
        String string;
        if (this.isPrimitive()) {
            return this.getName();
        }
        if (this.isInterface()) {
            string = "interface ";
            return String.valueOf((Object)string) + this.getName();
        }
        string = "class ";
        return String.valueOf((Object)string) + this.getName();
    }

    public Package getPackage() {
        return this.getClassLoaderImpl().getPackage((String)this.getPackageName());
    }

    static final native Class[] getStackClasses(int var0, boolean var1);

    private native int getClassDepth();
}


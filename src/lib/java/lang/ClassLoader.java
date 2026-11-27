/*
 * Decompiled with CFR 0.152.
 */
package java.lang;

import com.ibm.oti.util.Msg;
import com.ibm.oti.util.PriviAction;
import com.ibm.oti.util.Util;
import com.ibm.oti.vm.AbstractClassLoader;
import com.ibm.oti.vm.BootstrapClassLoader;
import com.ibm.oti.vm.URLAppClassLoader;
import com.ibm.oti.vm.URLExtensionClassLoader;
import com.ibm.oti.vm.VM;
import java.io.IOException;
import java.io.InputStream;
import java.net.URL;
import java.security.AccessControlContext;
import java.security.AccessController;
import java.security.CodeSource;
import java.security.Permission;
import java.security.PermissionCollection;
import java.security.Policy;
import java.security.PrivilegedAction;
import java.security.ProtectionDomain;
import java.security.cert.Certificate;
import java.util.Enumeration;
import java.util.Hashtable;
import java.util.NoSuchElementException;
import java.util.Vector;

public abstract class ClassLoader {
    private static ProtectionDomain defaultProtectionDomain;
    static ClassLoader systemClassLoader;
    private static ClassLoader applicationClassLoader;
    private long vmRef;
    ClassLoader parent;
    private Hashtable packages = new Hashtable();
    private Object lazyInitLock = new Object();
    private Hashtable classSigners = null;
    private Hashtable packageSigners = new Hashtable();
    private static Certificate[] emptyCertificates;
    private Hashtable contexts = new Hashtable();
    private Hashtable bundleCache;

    static {
        emptyCertificates = new Certificate[0];
    }

    static final void initializeClassLoaders() {
        if (systemClassLoader != null) {
            return;
        }
        ClassLoader classLoader = null;
        String string = System.getProperty((String)"systemClassLoader");
        if (string == null) {
            classLoader = BootstrapClassLoader.singleton();
        } else {
            try {
                classLoader = (ClassLoader)Class.forName((String)string, (boolean)true, null).newInstance();
            }
            catch (Throwable throwable) {
                throwable.printStackTrace();
                System.exit((int)1);
            }
        }
        systemClassLoader = classLoader;
        AbstractClassLoader.setBootstrapClassLoader((ClassLoader)systemClassLoader);
        applicationClassLoader = systemClassLoader;
        ClassLoader classLoader2 = null;
        String string2 = System.getProperty((String)"extensionClassLoader");
        if (string2 == null) {
            classLoader2 = new URLExtensionClassLoader();
        } else {
            try {
                classLoader2 = (ClassLoader)Class.forName((String)string2, (boolean)true, (ClassLoader)systemClassLoader).newInstance();
            }
            catch (Throwable throwable) {
                throwable.printStackTrace();
                System.exit((int)1);
            }
        }
        applicationClassLoader = classLoader2;
        ClassLoader classLoader3 = null;
        String string3 = System.getProperty((String)"applicationClassLoader");
        if (string3 == null) {
            classLoader3 = new URLAppClassLoader((ClassLoader)applicationClassLoader);
        } else {
            try {
                classLoader3 = (ClassLoader)Class.forName((String)string3, (boolean)true, (ClassLoader)applicationClassLoader).newInstance();
                classLoader3.setParent((ClassLoader)applicationClassLoader);
            }
            catch (Throwable throwable) {
                throwable.printStackTrace();
                System.exit((int)1);
            }
        }
        applicationClassLoader = classLoader3;
    }

    protected ClassLoader() {
        this((ClassLoader)applicationClassLoader);
    }

    protected ClassLoader(ClassLoader classLoader) {
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkCreateClassLoader();
        }
        this.parent = classLoader;
        if (systemClassLoader == null) return;
        VM.initializeClassLoader((ClassLoader)this, (boolean)false);
    }

    protected final Class defineClass(String string, byte[] byArray, int n, int n2) throws ClassFormatError {
        return this.defineClass((String)string, (byte[])byArray, (int)n, (int)n2, null);
    }

    private String checkClassName(String string) {
        int n = string.lastIndexOf((int)46);
        if (n < 0) return "";
        String string2 = string.substring((int)0, (int)n);
        if (!string.startsWith((String)"java.")) return string2;
        throw new SecurityException((String)Msg.getString((String)"K01d2", (Object)string2, (Object)string));
    }

    protected final Class defineClass(final String string, final byte[] byArray, final int n, final int n2, ProtectionDomain protectionDomain) throws ClassFormatError {
        Object object;
        Object[] objectArray = (Certificate[])null;
        if (protectionDomain != null && (object = protectionDomain.getCodeSource()) != null) {
            objectArray = ((CodeSource)object).getCertificates();
        }
        if (string != null) {
            object = this.checkClassName((String)string);
            this.checkPackageSigners((String)object, (String)string, (Certificate[])objectArray);
        }
        if (protectionDomain == null) {
            protectionDomain = ClassLoader.getDefaultProtectionDomain();
        }
        object = protectionDomain;
        final ProtectionDomain pd = protectionDomain;
        AccessControlContext accessControlContext = null;
        if (string != null) {
            accessControlContext = (AccessControlContext)this.contexts.get((Object)string);
        }
        Class clazz = accessControlContext == null ? this.defineClassImpl((String)string, (byte[])byArray, (int)n, (int)n2, (Object)object) : (Class)AccessController.doPrivileged((PrivilegedAction)new PrivilegedAction(){

            public Object run() {
                return ClassLoader.this.defineClassImpl((String)string, (byte[])byArray, (int)n, (int)n2, (Object)pd);
            }
        }, (AccessControlContext)accessControlContext);
        if (this.isVerboseImpl()) {
            URL uRL;
            CodeSource codeSource;
            String string2 = "<unknown>";
            if (object != null && (codeSource = ((ProtectionDomain)object).getCodeSource()) != null && (uRL = codeSource.getLocation()) != null) {
                string2 = uRL.toString();
            }
            VM.dumpString((String)("class load: " + clazz.getName() + " from: " + string2 + "\n"));
        }
        if (objectArray == null) return clazz;
        this.setSigners((Class)clazz, (Object[])objectArray);
        return clazz;
    }

    private native boolean isVerboseImpl();

    private void checkPackageSigners(String string, String string2, Certificate[] certificateArray) {
        Certificate[] certificateArray2 = (Certificate[])this.packageSigners.get((Object)string);
        if (certificateArray2 == null) {
            if (certificateArray == null) {
                this.packageSigners.put((Object)string, (Object)emptyCertificates);
                return;
            }
            this.packageSigners.put((Object)string, (Object)certificateArray);
            return;
        }
        if (certificateArray == null) {
            if (certificateArray2.length == 0) return;
        }
        if (certificateArray == certificateArray2) {
            return;
        }
        if (certificateArray == null) throw new SecurityException((String)Msg.getString((String)"K01d1", (Object)string2));
        if (certificateArray.length != certificateArray2.length) throw new SecurityException((String)Msg.getString((String)"K01d1", (Object)string2));
        boolean bl = true;
        int n = 0;
        while (n < certificateArray.length) {
            block8: {
                if (certificateArray[n] != certificateArray2[n] && !certificateArray[n].equals((Object)certificateArray2[n])) {
                    int n2 = 0;
                    while (n2 < certificateArray2.length) {
                        if (n2 == n || certificateArray[n] != certificateArray2[n2] && !certificateArray[n].equals((Object)certificateArray2[n2])) {
                            ++n2;
                            continue;
                        }
                        break block8;
                    }
                    bl = false;
                    break;
                }
            }
            ++n;
        }
        if (!bl) throw new SecurityException((String)Msg.getString((String)"K01d1", (Object)string2));
    }

    private static final ProtectionDomain getDefaultProtectionDomain() {
        if (defaultProtectionDomain != null) return defaultProtectionDomain;
        CodeSource codeSource = new CodeSource(null, null);
        Policy policy = (Policy)AccessController.doPrivileged((PrivilegedAction)new PriviAction());
        if (policy == null) return defaultProtectionDomain;
        PermissionCollection permissionCollection = policy.getPermissions((CodeSource)codeSource);
        defaultProtectionDomain = new ProtectionDomain((CodeSource)codeSource, (PermissionCollection)permissionCollection);
        return defaultProtectionDomain;
    }

    private final native Class defineClassImpl(String var1, byte[] var2, int var3, int var4, Object var5);

    protected Class findClass(String string) throws ClassNotFoundException {
        throw new ClassNotFoundException();
    }

    protected final native Class findLoadedClass(String var1);

    protected final Class findSystemClass(String string) throws ClassNotFoundException {
        return applicationClassLoader.loadClass((String)string);
    }

    public final ClassLoader getParent() {
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager == null) return this.parent;
        ClassLoader classLoader = ClassLoader.callerClassLoader();
        if (classLoader == null) return this.parent;
        if (classLoader == this) return this.parent;
        if (classLoader.isAncestorOf((ClassLoader)this)) return this.parent;
        securityManager.checkPermission((Permission)RuntimePermission.permissionToGetClassLoader);
        return this.parent;
    }

    public URL getResource(String string) {
        URL uRL = this.parent == null ? systemClassLoader.findResource((String)string) : this.parent.getResource((String)string);
        if (uRL == null) return this.findResource((String)string);
        return uRL;
    }

    public final Enumeration getResources(String string) throws IOException {
        ClassLoader classLoader = this;
        final Vector vector = new Vector();
        while (true) {
            Enumeration enumeration;
            if ((enumeration = classLoader.findResources((String)string)) != null && enumeration.hasMoreElements()) {
                vector.addElement((Object)enumeration);
            }
            if (classLoader == systemClassLoader) {
                return new Enumeration(){
                    int index;
                    {
                        this.index = vector.size() - 1;
                    }

                    public boolean hasMoreElements() {
                        while (this.index >= 0) {
                            if (((Enumeration)vector.elementAt((int)this.index)).hasMoreElements()) {
                                return true;
                            }
                            --this.index;
                        }
                        return false;
                    }

                    public Object nextElement() {
                        while (this.index >= 0) {
                            Enumeration enumeration = (Enumeration)vector.elementAt((int)this.index);
                            if (enumeration.hasMoreElements()) {
                                return (URL)enumeration.nextElement();
                            }
                            --this.index;
                        }
                        throw new NoSuchElementException();
                    }
                };
            }
            classLoader = classLoader.parent;
            if (classLoader != null) continue;
            classLoader = systemClassLoader;
        }
    }

    public InputStream getResourceAsStream(String string) {
        URL uRL = this.getResource((String)string);
        try {
            if (uRL == null) return null;
            return uRL.openStream();
        }
        catch (IOException iOException) {}
        return null;
    }

    public static ClassLoader getSystemClassLoader() {
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager == null) return applicationClassLoader;
        ClassLoader classLoader = ClassLoader.callerClassLoader();
        if (classLoader == null) return applicationClassLoader;
        if (classLoader == applicationClassLoader) return applicationClassLoader;
        if (classLoader.isAncestorOf((ClassLoader)applicationClassLoader)) return applicationClassLoader;
        securityManager.checkPermission((Permission)RuntimePermission.permissionToGetClassLoader);
        return applicationClassLoader;
    }

    public static URL getSystemResource(String string) {
        return ClassLoader.getSystemClassLoader().getResource((String)string);
    }

    public static Enumeration getSystemResources(String string) throws IOException {
        return ClassLoader.getSystemClassLoader().getResources((String)string);
    }

    public static InputStream getSystemResourceAsStream(String string) {
        return ClassLoader.getSystemClassLoader().getResourceAsStream((String)string);
    }

    public Class loadClass(String string) throws ClassNotFoundException {
        return this.loadClass((String)string, (boolean)false);
    }

    protected synchronized Class loadClass(String string, boolean bl) throws ClassNotFoundException {
        Class clazz = this.findLoadedClass((String)string);
        if (clazz == null) {
            try {
                clazz = this.parent == null ? systemClassLoader.loadClass((String)string) : this.parent.loadClass((String)string, (boolean)bl);
            }
            catch (ClassNotFoundException classNotFoundException) {}
            if (clazz == null) {
                SecurityManager securityManager = System.getSecurityManager();
                if (securityManager != null) {
                    this.contexts.put((Object)string, (Object)AccessController.getContext());
                    try {
                        clazz = this.findClass((String)string);
                    }
                    finally {
                        this.contexts.remove((Object)string);
                    }
                } else {
                    clazz = this.findClass((String)string);
                }
            }
        }
        if (!bl) return clazz;
        this.resolveClass((Class)clazz);
        return clazz;
    }

    protected final void resolveClass(Class clazz) {
        if (clazz == null) throw new NullPointerException();
        J9VMInternals.verify((Class)clazz);
    }

    private void setParent(ClassLoader classLoader) {
        this.parent = classLoader;
    }

    final boolean isSystemClassLoader() {
        if (this == systemClassLoader) {
            return true;
        }
        ClassLoader classLoader = applicationClassLoader;
        while (classLoader != null) {
            if (this == classLoader) {
                return true;
            }
            classLoader = classLoader.parent;
        }
        return false;
    }

    final boolean isAncestorOf(ClassLoader classLoader) {
        if (classLoader == null) {
            return false;
        }
        if (this == systemClassLoader) {
            return true;
        }
        ClassLoader classLoader2 = classLoader.parent;
        while (classLoader2 != null) {
            if (this == classLoader2) {
                return true;
            }
            classLoader2 = classLoader2.parent;
        }
        return false;
    }

    protected URL findResource(String string) {
        return null;
    }

    protected Enumeration findResources(String string) throws IOException {
        return new Vector().elements();
    }

    protected String findLibrary(String string) {
        return null;
    }

    protected Package getPackage(String string) {
        Package package_;
        if (this == systemClassLoader) return (Package)this.packages.get((Object)string);
        ClassLoader classLoader = this.parent;
        if (classLoader == null) {
            classLoader = systemClassLoader;
        }
        if ((package_ = classLoader.getPackage((String)string)) == null) return (Package)this.packages.get((Object)string);
        return package_;
    }

    protected Package[] getPackages() {
        Package[] packageArray = (Package[])null;
        if (this.parent == null) {
            if (this != systemClassLoader) {
                packageArray = systemClassLoader.getPackages();
            }
        } else {
            packageArray = this.parent.getPackages();
        }
        int n = this.packages.size();
        if (packageArray != null) {
            n += packageArray.length;
        }
        Package[] packageArray2 = new Package[n];
        Enumeration enumeration = this.packages.elements();
        int n2 = 0;
        if (packageArray != null) {
            while (n2 < packageArray.length) {
                packageArray2[n2] = packageArray[n2];
                ++n2;
            }
        }
        while (enumeration.hasMoreElements()) {
            packageArray2[n2++] = (Package)enumeration.nextElement();
        }
        return packageArray2;
    }

    protected Package definePackage(String string, String string2, String string3, String string4, String string5, String string6, String string7, URL uRL) throws IllegalArgumentException {
        Hashtable hashtable = this.packages;
        synchronized (hashtable) {
            if (this.getPackage((String)string) != null) throw new IllegalArgumentException((String)Msg.getString((String)"K0053", (Object)string));
            Package package_ = new Package((String)string, (String)string2, (String)string3, (String)string4, (String)string5, (String)string6, (String)string7, (URL)uRL);
            this.packages.put((Object)string, (Object)package_);
            return package_;
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    final Object[] getSigners(Class clazz) {
        Object object = this.lazyInitLock;
        synchronized (object) {
            if (this.classSigners == null) {
                return null;
            }
        }
        try {
            object = this.classSigners.get((Object)clazz);
            if (object == null) return null;
            return (Object[])object.clone();
        }
        catch (CloneNotSupportedException cloneNotSupportedException) {}
        return null;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    protected final void setSigners(Class clazz, Object[] objectArray) {
        if (clazz.getClassLoaderImpl() != this) {
            clazz.getClassLoaderImpl().setSigners((Class)clazz, (Object[])objectArray);
            return;
        }
        if (objectArray == null) {
            Object object = this.lazyInitLock;
            synchronized (object) {
                if (this.classSigners == null) {
                    return;
                }
            }
            this.classSigners.remove((Object)clazz);
            return;
        }
        Object object = this.lazyInitLock;
        synchronized (object) {
            if (this.classSigners == null) {
                this.classSigners = new Hashtable();
            }
        }
        this.classSigners.put((Object)clazz, (Object)objectArray);
    }

    static final native ClassLoader getStackClassLoader(int var0);

    static ClassLoader callerClassLoader() {
        ClassLoader classLoader = ClassLoader.getStackClassLoader((int)2);
        if (classLoader != systemClassLoader) return classLoader;
        return null;
    }

    static synchronized void loadLibraryWithClassLoader(String string, ClassLoader classLoader) {
        String string2;
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkLink((String)string);
        }
        if (classLoader != null && (string2 = classLoader.findLibrary((String)string)) != null) {
            ClassLoader.loadLibraryWithPath((String)string2, (ClassLoader)classLoader, null);
            return;
        }
        ClassLoader.loadLibraryWithPath((String)string, (ClassLoader)classLoader, (String)System.internalGetProperties().getProperty((String)(classLoader == null ? "com.ibm.oti.vm.bootstrap.library.path" : "java.library.path")));
    }

    static void loadLibraryWithPath(String string, ClassLoader classLoader, String string2) {
        String string3;
        byte[] byArray = ClassLoader.loadLibraryWithPath((byte[])Util.getBytes((String)string), (ClassLoader)classLoader, (byte[])(string2 == null ? null : Util.getBytes((String)string2)));
        if (byArray == null) return;
        try {
            string3 = Util.convertFromUTF8((byte[])byArray, (int)0, (int)byArray.length);
        }
        catch (IOException iOException) {
            string3 = Util.toString((byte[])byArray);
        }
        throw new UnsatisfiedLinkError((String)(String.valueOf((Object)string) + " (" + string3 + ")"));
    }

    private static native byte[] loadLibraryWithPath(byte[] var0, ClassLoader var1, byte[] var2);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private Hashtable getBundleCache() {
        Object object = this.lazyInitLock;
        synchronized (object) {
            if (this.bundleCache != null) return this.bundleCache;
            this.bundleCache = new Hashtable();
            return this.bundleCache;
        }
    }
}


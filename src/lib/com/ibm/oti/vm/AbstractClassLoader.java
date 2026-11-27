/*
 * Decompiled with CFR 0.152.
 */
package com.ibm.oti.vm;

import com.ibm.oti.net.www.protocol.jxe.Handler;
import com.ibm.oti.util.PriviAction;
import com.ibm.oti.util.Util;
import com.ibm.oti.vm.Jxe;
import com.ibm.oti.vm.JxePermission;
import com.ibm.oti.vm.VM;
import java.io.BufferedInputStream;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileNotFoundException;
import java.io.FilePermission;
import java.io.IOException;
import java.io.InputStream;
import java.net.MalformedURLException;
import java.net.URL;
import java.net.URLStreamHandler;
import java.security.AccessController;
import java.security.CodeSource;
import java.security.Permission;
import java.security.PermissionCollection;
import java.security.Policy;
import java.security.PrivilegedAction;
import java.security.ProtectionDomain;
import java.util.Enumeration;
import java.util.Hashtable;
import java.util.Vector;
import java.util.jar.Attributes;
import java.util.jar.JarFile;
import java.util.jar.Manifest;
import java.util.zip.ZipEntry;
import java.util.zip.ZipFile;

public abstract class AbstractClassLoader
extends ClassLoader {
    private static ClassLoader systemClassLoader;
    String[] parsedPath;
    int[] types;
    Object[] cache;
    FilePermission[] permissions;
    private static final RuntimePermission permissionToExitVM;

    static {
        permissionToExitVM = new RuntimePermission((String)"exitVM");
    }

    public AbstractClassLoader() {
    }

    public AbstractClassLoader(ClassLoader classLoader) {
        super((ClassLoader)classLoader);
    }

    String parsePath(String string) {
        int n = 0;
        int n2 = 0;
        int n3 = string.length();
        while (n < n3) {
            int n4 = string.indexOf((int)File.pathSeparatorChar, (int)n);
            if (n4 == -1) {
                n4 = n3;
            }
            if (n4 - n > 0) {
                ++n2;
            }
            n = n4 + 1;
        }
        this.parsedPath = new String[n2];
        this.types = new int[n2];
        this.cache = new Object[n2];
        n2 = 0;
        n = 0;
        StringBuffer stringBuffer = new StringBuffer();
        while (n < n3) {
            int n5 = string.indexOf((int)File.pathSeparatorChar, (int)n);
            if (n5 == -1) {
                n5 = n3;
            }
            if (n5 - n > 0) {
                String string2 = string.substring((int)n, (int)n5);
                stringBuffer.append((String)string2);
                if (n5 < n3) {
                    stringBuffer.append((char)File.pathSeparatorChar);
                }
                this.parsedPath[n2++] = string2;
            }
            n = n5 + 1;
        }
        return stringBuffer.toString();
    }

    private void fillCache(int n) {
        this.types[n] = VM.getClassPathEntryType((Object)this, (int)n);
        switch (this.types[n]) {
            case 0: {
                this.cache[n] = this.cache;
                return;
            }
            case 1: 
            case 2: {
                String string;
                if (this.parsedPath[n] == null) {
                    this.parsedPath[n] = Util.toString((byte[])VM.getPathFromClassPath((int)n));
                }
                File file = new File((String)this.parsedPath[n]);
                try {
                    string = file.getCanonicalPath();
                }
                catch (IOException iOException) {
                    string = file.getAbsolutePath();
                }
                if (this.types[n] == 1) {
                    if (string.charAt((int)(string.length() - 1)) != File.separatorChar) {
                        string = new StringBuffer((int)(string.length() + 1)).append((String)string).append((char)File.separatorChar).toString();
                    }
                    this.parsedPath[n] = string;
                    this.cache[n] = this.cache;
                    return;
                }
                this.parsedPath[n] = string;
                try {
                    JarFile jarFile = new JarFile((String)this.parsedPath[n]);
                    this.cache[n] = jarFile;
                    return;
                }
                catch (IOException iOException) {
                    this.types[n] = 5;
                    this.cache[n] = this.cache;
                }
                return;
            }
            case 4: {
                Jxe jxe = VM.getJxeFromClassPath((Object)this, (int)n);
                if (jxe != null) {
                    this.cache[n] = jxe;
                    return;
                }
            }
            case 3: 
            case 5: {
                this.cache[n] = this.cache;
                return;
            }
        }
    }

    public InputStream getResourceAsStream(String string) {
        InputStream inputStream;
        if (string == null) return null;
        if (string.length() < 1) return null;
        if (string.charAt((int)0) == '/') {
            return null;
        }
        if (this != systemClassLoader && (inputStream = this.getParent() == null ? systemClassLoader.getResourceAsStream((String)string) : this.getParent().getResourceAsStream((String)string)) != null) {
            return inputStream;
        }
        int n = 0;
        while (n < this.cache.length) {
            try {
                if (this.cache[n] == null) {
                    this.fillCache((int)n);
                }
                switch (this.types[n]) {
                    case 2: {
                        Object object;
                        Object object2;
                        ZipFile zipFile = (ZipFile)this.cache[n];
                        ZipEntry zipEntry = zipFile.getEntry((String)string);
                        if (zipEntry != null) {
                            object2 = System.getSecurityManager();
                            if (object2 != null) {
                                if (this.permissions == null) {
                                    this.permissions = new FilePermission[this.cache.length];
                                }
                                if ((object = this.permissions[n]) == null) {
                                    this.permissions[n] = new FilePermission((String)this.parsedPath[n], (String)"read");
                                    object = this.permissions[n];
                                }
                                ((SecurityManager)object2).checkPermission((Permission)object);
                            }
                            try {
                                return zipFile.getInputStream((ZipEntry)zipEntry);
                            }
                            catch (IOException iOException) {
                            }
                        }
                        break;
                    }
                    case 4: {
                        Object object2 = (Jxe)this.cache[n];
                        java.io.InputStream object = ((Jxe)object2).getResourceAsStream((String)string);
                        if (object != null) {
                            return object;
                        }
                        break;
                    }
                    case 1: {
                        String string2 = new StringBuffer((int)(this.parsedPath[n].length() + string.length())).append((String)this.parsedPath[n]).append((String)string).toString();
                        File file = new File((String)string2);
                        if (file.exists()) {
                            try {
                                return new BufferedInputStream((InputStream)new FileInputStream((File)file));
                            }
                            catch (FileNotFoundException fileNotFoundException) {
                            }
                        }
                        break;
                    }
                }
            }
            catch (SecurityException securityException) {}
            ++n;
        }
        return null;
    }

    protected URL findResource(final String string) {
        URL uRL = (URL)AccessController.doPrivileged((PrivilegedAction)new PrivilegedAction(){

            public Object run() {
                int n = 0;
                while (n < AbstractClassLoader.this.cache.length) {
                    URL uRL = ((AbstractClassLoader)AbstractClassLoader.this).findResourceImpl((int)((int)n), (String)((String)string));
                    if (uRL != null) {
                        return uRL;
                    }
                    ++n;
                }
                return null;
            }
        });
        if (uRL == null) return uRL;
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager == null) return uRL;
        try {
            securityManager.checkPermission((Permission)uRL.openConnection().getPermission());
            return uRL;
        }
        catch (IOException iOException) {
            return null;
        }
        catch (SecurityException securityException) {
            return null;
        }
    }

    private URL findResourceImpl(int n, String string) {
        if (string == null) return null;
        if (string.length() == 0) {
            return null;
        }
        if (string.charAt((int)0) == '/') {
            return null;
        }
        if (this.cache[n] == null) {
            this.fillCache((int)n);
        }
        try {
            switch (this.types[n]) {
                case 2: {
                    ZipFile zipFile = (ZipFile)this.cache[n];
                    if (zipFile.getEntry((String)string) == null) return null;
                    return new URL((String)"jar", null, (int)-1, (String)(String.valueOf((Object)AbstractClassLoader.toURLString((String)this.parsedPath[n])) + "!/" + string), null);
                }
                case 4: {
                    Jxe jxe = (Jxe)this.cache[n];
                    InputStream inputStream = jxe.getResourceAsStream((String)string);
                    if (inputStream == null) return null;
                    return new URL((String)"jxe", (String)jxe.getUuid(), (int)-1, (String)("/" + string), (URLStreamHandler)new Handler((Jxe)jxe));
                }
                case 1: {
                    String string2 = new StringBuffer((int)(this.parsedPath[n].length() + string.length())).append((String)this.parsedPath[n]).append((String)string).toString();
                    File file = new File((String)string2);
                    if (!file.exists()) return null;
                    return new URL((String)AbstractClassLoader.toURLString((String)string2));
                }
            }
            return null;
        }
        catch (MalformedURLException malformedURLException) {}
        return null;
    }

    protected Enumeration findResources(final String string) throws IOException {
        Vector vector = (Vector)AccessController.doPrivileged((PrivilegedAction)new PrivilegedAction(){

            public Object run() {
                Vector vector = new Vector();
                int n = 0;
                while (n < AbstractClassLoader.this.cache.length) {
                    URL uRL = ((AbstractClassLoader)AbstractClassLoader.this).findResourceImpl((int)((int)n), (String)((String)string));
                    if (uRL != null) {
                        vector.addElement((Object)uRL);
                    }
                    ++n;
                }
                return vector;
            }
        });
        int n = vector.size();
        if (n <= 0) return vector.elements();
        SecurityManager securityManager = System.getSecurityManager();
        if (securityManager == null) return vector.elements();
        Vector vector2 = new Vector((int)n);
        int n2 = 0;
        while (n2 < n) {
            URL uRL = (URL)vector.elementAt((int)n2);
            try {
                securityManager.checkPermission((Permission)uRL.openConnection().getPermission());
                vector2.addElement((Object)uRL);
            }
            catch (IOException iOException) {
            }
            catch (SecurityException securityException) {}
            ++n2;
        }
        vector = vector2;
        return vector.elements();
    }

    static String toURLString(String string) {
        String string2 = string;
        if (File.separatorChar != '/') {
            string2 = string2.replace((char)File.separatorChar, (char)'/');
        }
        StringBuffer stringBuffer = new StringBuffer((int)(string2.length() + 6)).append((String)"file:");
        if (string2.startsWith((String)"/")) return stringBuffer.append((String)string2).toString();
        stringBuffer.append((char)'/');
        return stringBuffer.append((String)string2).toString();
    }

    public static void setBootstrapClassLoader(ClassLoader classLoader) {
        if (systemClassLoader != null) {
            throw new IllegalArgumentException();
        }
        systemClassLoader = classLoader;
    }

    Object getFilePD(int n) {
        String string;
        boolean bl = false;
        if (n >= 0) {
            if (this.cache[n] == null) {
                this.fillCache((int)n);
            }
            if (this.types[n] == 4) {
                bl = true;
                string = ((Jxe)this.cache[n]).getUuid();
            } else {
                string = this.parsedPath[n];
            }
        } else {
            string = File.separator;
        }
        ProtectionDomain protectionDomain = (ProtectionDomain)this.getProtectionDomainCache().get((Object)string);
        if (protectionDomain != null) return protectionDomain;
        URL uRL = null;
        String string2 = bl ? "jxe://" + string + "/" : AbstractClassLoader.toURLString((String)string);
        try {
            uRL = new URL((String)string2);
        }
        catch (MalformedURLException malformedURLException) {}
        Policy policy = (Policy)AccessController.doPrivileged((PrivilegedAction)new PriviAction());
        if (policy == null) {
            return protectionDomain;
        }
        CodeSource codeSource = new CodeSource((URL)uRL, null);
        PermissionCollection permissionCollection = policy.getPermissions((CodeSource)codeSource);
        if (bl) {
            permissionCollection.add((Permission)new JxePermission((String)string));
        } else if (string != null && uRL.getProtocol().equals((Object)"file")) {
            if (string.endsWith((String)File.separator)) {
                permissionCollection.add((Permission)new FilePermission((String)(String.valueOf((Object)string) + "-"), (String)"read"));
            } else {
                permissionCollection.add((Permission)new FilePermission((String)string, (String)"read"));
            }
        }
        if (this.addExitPermission()) {
            permissionCollection.add((Permission)permissionToExitVM);
        }
        protectionDomain = new ProtectionDomain((CodeSource)codeSource, (PermissionCollection)permissionCollection);
        this.getProtectionDomainCache().put((Object)string, (Object)protectionDomain);
        return protectionDomain;
    }

    boolean addExitPermission() {
        return false;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    void definePackage(String string, final int n) {
        Object object;
        if (n >= 0 && this.cache[n] == null) {
            AccessController.doPrivileged((PrivilegedAction)new PrivilegedAction(){

                public Object run() {
                    ((AbstractClassLoader)AbstractClassLoader.this).fillCache((int)((int)n));
                    return null;
                }
            });
        }
        if (n >= 0 && this.types[n] == 2) {
            Object object2;
            object = null;
            try {
                object2 = (JarFile)this.cache[n];
                object = (Object)((JarFile)object2).getManifest();
            }
            catch (IOException iOException) {}
            if (object != null) {
                object2 = (Object)this.types;
                synchronized (this.types) {
                    if (super.getPackage((String)string) != null) {
                        // ** MonitorExit[var4_4] (shouldn't be in output)
                        return;
                    }
                    Attributes attributes = ((Manifest)object).getMainAttributes();
                    String string2 = attributes.getValue((Attributes.Name)Attributes.Name.SEALED);
                    boolean bl = string2 != null && string2.toLowerCase().equals((Object)"true");
                    String string3 = String.valueOf((Object)string.replace((char)'.', (char)'/')) + "/";
                    Attributes attributes2 = ((Manifest)object).getAttributes((String)string3);
                    if (attributes2 != null && (string2 = attributes2.getValue((Attributes.Name)Attributes.Name.SEALED)) != null) {
                        bl = string2.toLowerCase().equals((Object)"true");
                    }
                    URL uRL = null;
                    try {
                        if (bl) {
                            uRL = new URL((String)AbstractClassLoader.toURLString((String)this.parsedPath[n]));
                        }
                    }
                    catch (MalformedURLException malformedURLException) {}
                    this.definePackage((String)string, (String)attributes.getValue((Attributes.Name)Attributes.Name.SPECIFICATION_TITLE), (String)attributes.getValue((Attributes.Name)Attributes.Name.SPECIFICATION_VERSION), (String)attributes.getValue((Attributes.Name)Attributes.Name.SPECIFICATION_VENDOR), (String)attributes.getValue((Attributes.Name)Attributes.Name.IMPLEMENTATION_TITLE), (String)attributes.getValue((Attributes.Name)Attributes.Name.IMPLEMENTATION_VERSION), (String)attributes.getValue((Attributes.Name)Attributes.Name.IMPLEMENTATION_VENDOR), (URL)uRL);
                    // ** MonitorExit[var4_4] (shouldn't be in output)
                    return;
                }
            }
        }
        object = this.types;
        synchronized (this.types) {
            if (super.getPackage((String)string) != null) {
                // ** MonitorExit[var3_3] (shouldn't be in output)
                return;
            }
            this.definePackage((String)string, null, null, null, null, null, null, null);
            // ** MonitorExit[var3_3] (shouldn't be in output)
            return;
        }
    }

    Hashtable getProtectionDomainCache() {
        return null;
    }

    String getPackageName(Class clazz) {
        String string = clazz.getName();
        int n = string.lastIndexOf((int)46);
        if (n != -1) return string.substring((int)0, (int)n);
        return null;
    }
}


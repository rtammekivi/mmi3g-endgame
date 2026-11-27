/*
 * Decompiled with CFR 0.152.
 */
package com.ibm.oti.vm;

import com.ibm.oti.util.Msg;
import com.ibm.oti.vm.AbstractClassLoader;
import com.ibm.oti.vm.VM;
import java.util.Enumeration;
import java.util.Hashtable;

public final class BootstrapClassLoader
extends AbstractClassLoader {
    private static BootstrapClassLoader singleton;
    private static Object findClassLock;
    private Hashtable packages = new Hashtable();
    private volatile boolean defining = false;

    static {
        VM.initializeVM();
        Class clazz = java.lang.Integer.class;
        findClassLock = new Object();
    }

    private BootstrapClassLoader() {
        System.getProperty((String)"com.ibm.oti.system.class.path");
        int n = VM.getClassPathCount();
        this.types = new int[n];
        this.cache = new Object[n];
        this.parsedPath = new String[n];
        VM.initializeClassLoader((ClassLoader)this, (boolean)true);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public Class loadClass(String string) throws ClassNotFoundException {
        Class clazz;
        Object object = findClassLock;
        synchronized (object) {
            clazz = VM.findClassOrNull((String)string, (ClassLoader)this);
        }
        if (clazz == null) return clazz;
        object = this.getPackageName((Class)clazz);
        if (object == null) return clazz;
        int n = VM.getCPIndexImpl((Class)clazz);
        if (super.getPackage((String)object) != null) return clazz;
        Hashtable hashtable = this.packages;
        synchronized (hashtable) {
            if (this.packages.containsKey((Object)object)) return clazz;
            this.packages.put((Object)object, (Object)new Integer((int)n));
            return clazz;
        }
    }

    public static ClassLoader singleton() {
        if (singleton != null) throw new InstantiationError((String)Msg.getString((String)"K0084"));
        singleton = new BootstrapClassLoader();
        return singleton;
    }

    protected Package getPackage(String string) {
        if (this.packages.size() <= 0) return super.getPackage((String)string);
        this.definePackages();
        return super.getPackage((String)string);
    }

    protected Package[] getPackages() {
        if (this.packages.size() <= 0) return super.getPackages();
        this.definePackages();
        return super.getPackages();
    }

    private void definePackages() {
        if (this.defining) {
            return;
        }
        while (true) {
            Hashtable hashtable = null;
            synchronized (this.packages) {
                if (this.packages.size() == 0) {
                    break;
                }
                hashtable = (Hashtable)this.packages.clone();
                this.packages.clear();
            }
            if (hashtable != null) {
                this.defining = true;
                try {
                    this.definePackages(hashtable);
                }
                finally {
                    this.defining = false;
                }
            }
        }
    }

    private void definePackages(Hashtable hashtable) {
        Enumeration enumeration = hashtable.keys();
        while (enumeration.hasMoreElements()) {
            String string = (String)enumeration.nextElement();
            this.definePackage((String)string, (int)((Integer)hashtable.get((Object)string)).intValue());
        }
    }
}


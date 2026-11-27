/*
 * Decompiled with CFR 0.152.
 */
package com.ibm.oti.net.www.protocol.jar;

import com.ibm.oti.util.Msg;
import com.ibm.oti.vm.VM;
import java.io.File;
import java.io.FileNotFoundException;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.lang.ref.ReferenceQueue;
import java.lang.ref.WeakReference;
import java.net.MalformedURLException;
import java.net.URL;
import java.net.URLConnection;
import java.security.AccessController;
import java.security.Permission;
import java.security.PrivilegedAction;
import java.util.Comparator;
import java.util.Date;
import java.util.Enumeration;
import java.util.Hashtable;
import java.util.TreeSet;
import java.util.jar.JarEntry;
import java.util.jar.JarFile;
import java.util.zip.ZipEntry;
import java.util.zip.ZipFile;

public class JarURLConnection
extends java.net.JarURLConnection {
    static Hashtable jarCache = new Hashtable();
    InputStream jarInput;
    private JarFile jarFile;
    private JarEntry jarEntry;
    ReferenceQueue cacheQueue = new ReferenceQueue();
    static TreeSet lru = new TreeSet((Comparator)new LRUComparitor());
    static int Limit = ((Integer)AccessController.doPrivileged((PrivilegedAction)new PrivilegedAction(){

        public Object run() {
            return Integer.getInteger((String)"jar.cacheSize", (int)500);
        }
    })).intValue();

    static {
        VM.closeJars();
    }

    public JarURLConnection(URL uRL) throws MalformedURLException {
        super((URL)uRL);
    }

    public void connect() throws IOException {
        this.jarFileURLConnection = this.getJarFileURL().openConnection();
        this.findJarFile();
        this.findJarEntry();
        this.connected = true;
    }

    public JarFile getJarFile() throws IOException {
        if (!this.connected) {
            this.connect();
        }
        return this.jarFile;
    }

    private void findJarFile() throws IOException {
        URL uRL = this.getJarFileURL();
        if (uRL.getProtocol().equals((Object)"file")) {
            String string = uRL.getFile();
            String string2 = uRL.getHost();
            if (string2 != null && string2.length() > 0) {
                string = "//" + string2 + string;
            }
            this.jarFile = this.openJarFile((String)string, (String)string, (boolean)false);
            return;
        }
        final String string = this.jarFileURLConnection.getURL().toExternalForm();
        this.jarFile = (JarFile)AccessController.doPrivileged((PrivilegedAction)new PrivilegedAction(){

            public Object run() {
                try {
                    return JarURLConnection.this.openJarFile(null, (String)string, (boolean)false);
                }
                catch (IOException iOException) {
                    return null;
                }
            }
        });
        if (this.jarFile != null) {
            return;
        }
        final InputStream inputStream = this.jarFileURLConnection.getInputStream();
        try {
            this.jarFile = (JarFile)AccessController.doPrivileged((PrivilegedAction)new PrivilegedAction(){

                public Object run() {
                    try {
                        File file = File.createTempFile((String)"j9jar_", (String)".tmp", null);
                        FileOutputStream fileOutputStream = new FileOutputStream((File)file);
                        byte[] byArray = new byte[4096];
                        int n = 0;
                        while ((n = inputStream.read((byte[])byArray)) > -1) {
                            fileOutputStream.write((byte[])byArray, (int)0, (int)n);
                        }
                        fileOutputStream.close();
                        String string2 = file.getPath();
                        return JarURLConnection.this.openJarFile((String)string2, (String)string, (boolean)true);
                    }
                    catch (IOException iOException) {
                        return null;
                    }
                }
            });
        }
        finally {
            inputStream.close();
        }
        if (this.jarFile == null) {
            throw new IOException();
        }
    }

    JarFile openJarFile(String string, String string2, boolean bl) throws IOException {
        CacheEntry cacheEntry;
        while ((cacheEntry = (CacheEntry)this.cacheQueue.poll()) != null) {
            jarCache.remove((Object)cacheEntry.key);
        }
        cacheEntry = (CacheEntry)jarCache.get((Object)string2);
        JarFile jarFile = null;
        if (cacheEntry != null) {
            jarFile = (JarFile)cacheEntry.get();
        }
        if (jarFile == null && string != null) {
            int n = 1 + (bl ? 4 : 0);
            jarFile = new JarFile((File)new File((String)string), (boolean)true, (int)n);
            jarCache.put((Object)string2, (Object)new CacheEntry((Object)jarFile, (String)string2, (ReferenceQueue)this.cacheQueue));
        } else {
            SecurityManager securityManager = System.getSecurityManager();
            if (securityManager != null) {
                securityManager.checkPermission((Permission)this.getPermission());
            }
            if (bl) {
                lru.remove((Object)new LRUKey((JarFile)jarFile, (long)0L));
            }
        }
        if (bl) {
            lru.add((Object)new LRUKey((JarFile)jarFile, (long)new Date().getTime()));
            if (lru.size() > Limit) {
                TreeSet treeSet = lru;
                treeSet.remove((Object)treeSet.first());
            }
        }
        return jarFile;
    }

    public JarEntry getJarEntry() throws IOException {
        if (!this.connected) {
            this.connect();
        }
        return this.jarEntry;
    }

    private void findJarEntry() throws IOException {
        if (this.getEntryName() == null) {
            return;
        }
        this.jarEntry = this.jarFile.getJarEntry((String)this.getEntryName());
        if (this.jarEntry == null) {
            throw new FileNotFoundException((String)this.getEntryName());
        }
    }

    public InputStream getInputStream() throws IOException {
        if (!this.connected) {
            this.connect();
        }
        if (this.jarInput != null) {
            return this.jarInput;
        }
        if (this.jarEntry == null) {
            throw new IOException((String)Msg.getString((String)"K00fc"));
        }
        this.jarInput = this.jarFile.getInputStream((ZipEntry)this.jarEntry);
        return this.jarInput;
    }

    public String getContentType() {
        try {
            if (this.url.getFile().endsWith((String)"!/")) {
                return this.getJarFileURL().openConnection().getContentType();
            }
        }
        catch (IOException iOException) {}
        return URLConnection.guessContentTypeFromName((String)this.url.getFile());
    }

    public int getContentLength() {
        try {
            if (this.url.getFile().endsWith((String)"!/")) {
                return this.getJarFileURL().openConnection().getContentLength();
            }
        }
        catch (IOException iOException) {}
        return -1;
    }

    public Object getContent() throws IOException {
        if (!this.connected) {
            this.connect();
        }
        if (this.jarEntry == null) {
            return this.jarFile;
        }
        return super.getContent();
    }

    public Permission getPermission() throws IOException {
        if (this.jarFileURLConnection != null) {
            return this.jarFileURLConnection.getPermission();
        }
        return this.getJarFileURL().openConnection().getPermission();
    }

    public static void closeCachedFiles() {
        Enumeration enumeration = jarCache.elements();
        while (enumeration.hasMoreElements()) {
            try {
                ZipFile zipFile = (ZipFile)((CacheEntry)enumeration.nextElement()).get();
                if (zipFile == null) continue;
                zipFile.close();
            }
            catch (IOException iOException) {}
        }
    }

    static final class LRUKey {
        JarFile jar;
        long ts;

        LRUKey(JarFile jarFile, long l) {
            this.jar = jarFile;
            this.ts = l;
        }

        public boolean equals(Object object) {
            return this.jar == ((LRUKey)object).jar;
        }
    }

    static final class CacheEntry
    extends WeakReference {
        Object key;

        CacheEntry(Object object, String string, ReferenceQueue referenceQueue) {
            super((Object)object, (ReferenceQueue)referenceQueue);
            this.key = string;
        }
    }

    static final class LRUComparitor
    implements Comparator {
        LRUComparitor() {
        }

        public int compare(Object object, Object object2) {
            if (((LRUKey)object).ts > ((LRUKey)object2).ts) {
                return 1;
            }
            return ((LRUKey)object).ts == ((LRUKey)object2).ts ? 0 : -1;
        }

        public boolean equals(Object object, Object object2) {
            return object.equals((Object)object2);
        }
    }
}


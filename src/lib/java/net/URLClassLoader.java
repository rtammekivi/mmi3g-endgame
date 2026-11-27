// 
// Decompiled by Procyon v0.6.0
// 

package java.net;

import java.util.ListIterator;
import java.util.jar.JarFile;
import com.ibm.oti.vm.Jxe;
import java.util.jar.JarEntry;
import com.ibm.oti.util.Msg;
import java.security.cert.Certificate;
import java.io.FileInputStream;
import java.util.zip.ZipEntry;
import java.util.ArrayList;
import java.util.StringTokenizer;
import java.util.jar.Attributes;
import java.util.jar.Manifest;
import com.ibm.oti.vm.JxeException;
import com.ibm.oti.vm.JxeUtil;
import com.ibm.oti.net.www.protocol.jxe.JxeURLConnection;
import com.ibm.oti.vm.JxePermission;
import java.security.Permission;
import java.io.FilePermission;
import java.io.File;
import java.security.PermissionCollection;
import java.security.CodeSource;
import java.io.ByteArrayOutputStream;
import java.io.InputStream;
import java.io.Serializable;
import com.ibm.oti.util.InvalidJarIndexException;
import java.io.IOException;
import java.security.AccessController;
import java.security.PrivilegedAction;
import java.util.Vector;
import java.util.Enumeration;
import java.security.AccessControlContext;
import java.util.Hashtable;
import java.util.HashMap;
import com.ibm.oti.util.IdentityHashtable;
import java.security.SecureClassLoader;

public class URLClassLoader extends SecureClassLoader
{
    private static URL[] NO_PATH;
    private static Class JxeHandler;
    URL[] urls;
    URL[] orgUrls;
    private IdentityHashtable resCache;
    private URLStreamHandlerFactory factory;
    HashMap extensions;
    Hashtable[] indexes;
    private Hashtable jxeManifestCache;
    private AccessControlContext currentContext;
    
    static {
        URLClassLoader.NO_PATH = new URL[0];
    }
    
    public URLClassLoader(final URL[] array) {
        this(array, ClassLoader.getSystemClassLoader(), null);
    }
    
    public URLClassLoader(final URL[] array, final ClassLoader classLoader) {
        this(array, classLoader, null);
    }
    
    protected void addURL(final URL url) {
        try {
            final URL searchURL = this.createSearchURL(url);
            this.urls = this.addURL(this.urls, searchURL);
            this.orgUrls = this.addURL(this.orgUrls, url);
            this.extensions.put(searchURL, null);
        }
        catch (final MalformedURLException ex) {}
    }
    
    URL[] addURL(final URL[] array, final URL url) {
        final URL[] array2 = new URL[array.length + 1];
        System.arraycopy(array, 0, (Object)array2, 0, array.length);
        array2[array.length] = url;
        final Hashtable[] indexes = new Hashtable[this.indexes.length + 1];
        System.arraycopy(this.indexes, 0, (Object)indexes, 0, this.indexes.length);
        this.indexes = indexes;
        return array2;
    }
    
    public Enumeration findResources(final String s) throws IOException {
        if (s == null) {
            return null;
        }
        Vector vector = (Vector)AccessController.doPrivileged(new PrivilegedAction() {
            public Object run() {
                final URLClassLoader this$0 = URLClassLoader.this;
                return this$0.findResources(this$0.urls, s, new Vector());
            }
        }, this.currentContext);
        final int size = vector.size();
        if (size > 0) {
            final SecurityManager securityManager = System.getSecurityManager();
            if (securityManager != null) {
                final Vector vector2 = new Vector(size);
                for (int i = 0; i < size; ++i) {
                    final URL url = (URL)vector.elementAt(i);
                    try {
                        securityManager.checkPermission(url.openConnection().getPermission());
                        vector2.addElement(url);
                    }
                    catch (final IOException ex) {}
                    catch (final SecurityException ex2) {}
                }
                vector = vector2;
            }
        }
        return vector.elements();
    }
    
    Vector findResources(final URL[] array, final String s, final Vector vector) {
        final boolean b = array == this.urls;
        for (int i = 0; i < array.length; ++i) {
            if (array[i] != null) {
                final URL[] array2 = { array[i] };
                final URL resourceImpl = this.findResourceImpl(array2, s);
                if (array2[0] == null) {
                    array[i] = null;
                }
                else {
                    if (resourceImpl != null && !vector.contains(resourceImpl)) {
                        vector.addElement(resourceImpl);
                    }
                    if (b) {
                        this.findInExtensions(this.explore(array[i], i), s, i, vector, false);
                    }
                }
            }
        }
        return vector;
    }
    
    Object findInIndex(final int n, final String s, final Vector vector, final boolean b) {
        final Hashtable hashtable = this.indexes[n];
        if (hashtable != null) {
            final int lastIndex = s.lastIndexOf("/");
            final String s2 = (lastIndex > 0) ? s.substring(0, lastIndex) : s;
            if (vector != null) {
                final URL[] array = (URL[])hashtable.get(s2);
                if (array != null) {
                    this.findResources(array, s, vector);
                }
            }
            else if (b) {
                final URL[] array2 = (URL[])hashtable.get(s2);
                if (array2 != null) {
                    return this.findResourceImpl(array2, s);
                }
            }
            else {
                final String replace = s.replace('.', '/');
                final int lastIndex2 = replace.lastIndexOf(47);
                URL[] array3;
                if (lastIndex2 != -1) {
                    array3 = (URL[])hashtable.get(replace.substring(0, lastIndex2));
                }
                else {
                    array3 = (URL[])hashtable.get(String.valueOf(replace.substring(0, replace.length())) + ".class");
                }
                if (array3 != null) {
                    final Class classImpl = this.findClassImpl(array3, s);
                    if (classImpl == null) {
                        throw new InvalidJarIndexException();
                    }
                    return classImpl;
                }
            }
        }
        return null;
    }
    
    Object findInExtensions(final URL[] array, final String s, final int n, final Vector vector, final boolean b) {
        if (array != null) {
            for (int i = 0; i < array.length; ++i) {
                if (array[i] != null) {
                    final URL[] array2 = { array[i] };
                    if (vector != null) {
                        final URL resourceImpl = this.findResourceImpl(array2, s);
                        if (array2[0] == null) {
                            array[i] = null;
                        }
                        else {
                            if (resourceImpl != null && !vector.contains(resourceImpl)) {
                                vector.addElement(resourceImpl);
                            }
                            this.findInExtensions(this.explore(array[i], n), s, n, vector, b);
                        }
                    }
                    else {
                        Serializable s2;
                        if (b) {
                            s2 = this.findResourceImpl(array2, s);
                        }
                        else {
                            s2 = this.findClassImpl(array2, s);
                        }
                        if (s2 != null) {
                            return s2;
                        }
                        if (array2[0] == null) {
                            array[i] = null;
                        }
                        else {
                            final Object inExtensions = this.findInExtensions(this.explore(array[i], n), s, n, vector, b);
                            if (inExtensions != null) {
                                return inExtensions;
                            }
                        }
                    }
                }
            }
            return null;
        }
        return this.findInIndex(n, s, vector, b);
    }
    
    private static byte[] getBytes(final InputStream inputStream, final boolean b) throws IOException {
        if (b) {
            final byte[] array = new byte[inputStream.available()];
            inputStream.read(array, 0, array.length);
            inputStream.close();
            return array;
        }
        final byte[] array2 = new byte[4096];
        int available = inputStream.available();
        if (available < 1024) {
            available = 1024;
        }
        final ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream(available);
        int i;
        while ((i = inputStream.read(array2)) > 0) {
            byteArrayOutputStream.write(array2, 0, i);
        }
        return byteArrayOutputStream.toByteArray();
    }
    
    protected PermissionCollection getPermissions(final CodeSource codeSource) {
        final PermissionCollection permissions = super.getPermissions(codeSource);
        URL url = codeSource.getLocation();
        if (url.getProtocol().equals("jar")) {
            try {
                url = ((JarURLConnection)url.openConnection()).getJarFileURL();
            }
            catch (final IOException ex) {}
        }
        if (url.getProtocol().equals("file")) {
            String s = url.getFile();
            final String host = url.getHost();
            if (host != null && host.length() > 0) {
                s = "//" + host + s;
            }
            if (File.separatorChar != '/') {
                s = s.replace('/', File.separatorChar);
            }
            if (isDirectory(url)) {
                permissions.add(new FilePermission(String.valueOf(s) + "-", "read"));
            }
            else {
                permissions.add(new FilePermission(s, "read"));
            }
        }
        else if (url.getProtocol().equals("jxe")) {
            permissions.add(new JxePermission(url.getHost()));
        }
        else {
            String host2 = url.getHost();
            if (host2.length() == 0) {
                host2 = "localhost";
            }
            permissions.add(new SocketPermission(host2, "connect, accept"));
        }
        return permissions;
    }
    
    public URL[] getURLs() {
        return this.orgUrls;
    }
    
    private static boolean isDirectory(final URL url) {
        final String file = url.getFile();
        return file.length() > 0 && file.charAt(file.length() - 1) == '/';
    }
    
    public static URLClassLoader newInstance(final URL[] array) {
        final URLClassLoader urlClassLoader = (URLClassLoader)AccessController.doPrivileged(new PrivilegedAction() {
            public Object run() {
                return new SubURLClassLoader(array);
            }
        });
        urlClassLoader.currentContext = AccessController.getContext();
        return urlClassLoader;
    }
    
    public static URLClassLoader newInstance(final URL[] array, final ClassLoader classLoader) {
        final URLClassLoader urlClassLoader = (URLClassLoader)AccessController.doPrivileged(new PrivilegedAction() {
            public Object run() {
                return new SubURLClassLoader(array, classLoader);
            }
        });
        urlClassLoader.currentContext = AccessController.getContext();
        return urlClassLoader;
    }
    
    public URLClassLoader(final URL[] array, final ClassLoader classLoader, final URLStreamHandlerFactory factory) {
        super(classLoader);
        this.resCache = new IdentityHashtable(32);
        this.jxeManifestCache = new Hashtable(8);
        this.currentContext = null;
        final SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkCreateClassLoader();
        }
        this.factory = factory;
        this.currentContext = AccessController.getContext();
        final int length = array.length;
        this.urls = new URL[length];
        this.orgUrls = new URL[length];
        this.extensions = new HashMap(length << 1);
        for (int i = 0; i < length; ++i) {
            try {
                this.urls[i] = this.createSearchURL(array[i]);
                this.extensions.put(this.urls[i], null);
            }
            catch (final MalformedURLException ex) {}
            this.orgUrls[i] = array[i];
        }
        this.indexes = new Hashtable[length];
    }
    
    protected Class findClass(final String s) throws ClassNotFoundException {
        final Class clazz = (Class)AccessController.doPrivileged(new PrivilegedAction() {
            public Object run() {
                final URLClassLoader this$0 = URLClassLoader.this;
                return this$0.findClassImpl(this$0.urls, s);
            }
        }, this.currentContext);
        if (clazz != null) {
            return clazz;
        }
        throw new ClassNotFoundException(s);
    }
    
    private URL createSearchURL(final URL url) throws MalformedURLException {
        if (url == null) {
            return url;
        }
        final String protocol = url.getProtocol();
        if (protocol.equals("jxe")) {
            try {
                JxeUtil.romImageLoad(((JxeURLConnection)url.openConnection()).getJxe(), this);
            }
            catch (final IOException ex) {
                throw new MalformedURLException(ex.toString());
            }
            catch (final JxeException ex2) {
                throw new MalformedURLException(ex2.toString());
            }
            return url;
        }
        if (isDirectory(url) || protocol.equals("jar")) {
            return url;
        }
        if (this.factory == null) {
            return new URL("jar", "", -1, String.valueOf(url.toString()) + "!/");
        }
        return new URL("jar", "", -1, String.valueOf(url.toString()) + "!/", this.factory.createURLStreamHandler(protocol));
    }
    
    public URL findResource(final String s) {
        if (s == null) {
            return null;
        }
        final URL url = (URL)AccessController.doPrivileged(new PrivilegedAction() {
            public Object run() {
                final URLClassLoader this$0 = URLClassLoader.this;
                return this$0.findResourceImpl(this$0.urls, s);
            }
        }, this.currentContext);
        if (url != null) {
            final SecurityManager securityManager = System.getSecurityManager();
            if (securityManager != null) {
                try {
                    securityManager.checkPermission(url.openConnection().getPermission());
                }
                catch (final IOException ex) {
                    return null;
                }
                catch (final SecurityException ex2) {
                    return null;
                }
            }
        }
        return url;
    }
    
    URL findResourceImpl(final URL[] array, final String s) {
        final boolean b = array == this.urls;
        int i = 0;
        while (i < array.length) {
            if (array[i] != null) {
                Object jarFile = null;
                try {
                    final URL url = array[i];
                    final String protocol = url.getProtocol();
                    if (protocol.equals("jar")) {
                        jarFile = this.resCache.get(url);
                        if (jarFile == null) {
                            final URL jarFileURL = ((JarURLConnection)url.openConnection()).getJarFileURL();
                            try {
                                jarFile = ((JarURLConnection)new URL("jar", "", String.valueOf(jarFileURL.toExternalForm()) + "!/").openConnection()).getJarFile();
                                this.resCache.put(url, jarFile);
                            }
                            catch (final IOException ex) {
                                array[i] = null;
                                throw ex;
                            }
                        }
                        String string;
                        if (url.getFile().endsWith("!/")) {
                            string = s;
                        }
                        else {
                            final String file = url.getFile();
                            int lastIndex = file.lastIndexOf("!/");
                            if (lastIndex == -1) {
                                array[i] = null;
                                continue;
                            }
                            lastIndex += 2;
                            string = new StringBuffer(file.length() - lastIndex + s.length()).append(file.substring(lastIndex)).append(s).toString();
                        }
                        if (((JarFile)jarFile).getEntry(string) != null) {
                            return this.targetURL(url, s);
                        }
                    }
                    else if (protocol.equals("file")) {
                        final String file2 = url.getFile();
                        final String host = url.getHost();
                        int length = 0;
                        if (host != null) {
                            length = host.length();
                        }
                        final StringBuffer sb = new StringBuffer(2 + length + file2.length() + s.length());
                        if (length > 0) {
                            sb.append("//").append(host);
                        }
                        sb.append(file2);
                        String substring;
                        for (substring = s; substring.startsWith("/") || substring.startsWith("\\"); substring = substring.substring(1)) {}
                        sb.append(substring);
                        if (new File(sb.toString()).exists()) {
                            return this.targetURL(url, substring);
                        }
                    }
                    else {
                        final URL targetURL = this.targetURL(url, s);
                        final URLConnection openConnection = targetURL.openConnection();
                        try {
                            openConnection.getInputStream().close();
                        }
                        catch (final SecurityException ex2) {
                            return null;
                        }
                        if (!targetURL.getProtocol().equals("http")) {
                            return targetURL;
                        }
                        final int responseCode = ((HttpURLConnection)openConnection).getResponseCode();
                        if (responseCode >= 200 && responseCode < 300) {
                            return targetURL;
                        }
                    }
                }
                catch (final MalformedURLException ex3) {}
                catch (final IOException ex4) {}
                catch (final SecurityException ex5) {}
                if (jarFile != null && b) {
                    if (this.indexes[i] != null) {
                        final URL url2 = (URL)this.findInIndex(i, s, null, true);
                        if (url2 != null) {
                            return url2;
                        }
                    }
                    else {
                        final URL url3 = (URL)this.findInExtensions(this.explore(array[i], i), s, i, null, true);
                        if (url3 != null) {
                            return url3;
                        }
                    }
                }
            }
            ++i;
        }
        return null;
    }
    
    protected Package definePackage(final String s, final Manifest manifest, final URL url) throws IllegalArgumentException {
        final Attributes mainAttributes = manifest.getMainAttributes();
        final String string = String.valueOf(s.replace('.', '/')) + "/";
        Attributes attributes = manifest.getAttributes(string);
        boolean b = false;
        if (attributes == null) {
            b = true;
            attributes = mainAttributes;
        }
        String s2 = attributes.getValue(Attributes.Name.SPECIFICATION_TITLE);
        if (s2 == null && !b) {
            s2 = mainAttributes.getValue(Attributes.Name.SPECIFICATION_TITLE);
        }
        String s3 = attributes.getValue(Attributes.Name.SPECIFICATION_VERSION);
        if (s3 == null && !b) {
            s3 = mainAttributes.getValue(Attributes.Name.SPECIFICATION_VERSION);
        }
        String s4 = attributes.getValue(Attributes.Name.SPECIFICATION_VENDOR);
        if (s4 == null && !b) {
            s4 = mainAttributes.getValue(Attributes.Name.SPECIFICATION_VENDOR);
        }
        String s5 = attributes.getValue(Attributes.Name.IMPLEMENTATION_TITLE);
        if (s5 == null && !b) {
            s5 = mainAttributes.getValue(Attributes.Name.IMPLEMENTATION_TITLE);
        }
        String s6 = attributes.getValue(Attributes.Name.IMPLEMENTATION_VERSION);
        if (s6 == null && !b) {
            s6 = mainAttributes.getValue(Attributes.Name.IMPLEMENTATION_VERSION);
        }
        String s7 = attributes.getValue(Attributes.Name.IMPLEMENTATION_VENDOR);
        if (s7 == null && !b) {
            s7 = mainAttributes.getValue(Attributes.Name.IMPLEMENTATION_VENDOR);
        }
        return this.definePackage(s, s2, s3, s4, s5, s6, s7, this.isSealed(manifest, string) ? url : null);
    }
    
    private boolean isSealed(final Manifest manifest, final String s) {
        final String value = manifest.getMainAttributes().getValue(Attributes.Name.SEALED);
        boolean equals = value != null && value.toLowerCase().equals("true");
        final Attributes attributes = manifest.getAttributes(s);
        if (attributes != null) {
            final String value2 = attributes.getValue(Attributes.Name.SEALED);
            if (value2 != null) {
                equals = value2.toLowerCase().equals("true");
            }
        }
        return equals;
    }
    
    private URL[] getInternalURLs(final URL url, final String s) {
        final StringTokenizer stringTokenizer = new StringTokenizer(s);
        final Vector vector = new Vector();
        final String file = url.getFile();
        final String substring = file.substring(0, file.lastIndexOf("/", file.lastIndexOf("!/") - 1) + 1);
        final String protocol = url.getProtocol();
        final String host = url.getHost();
        final int port = url.getPort();
        while (stringTokenizer.hasMoreElements()) {
            final String nextToken = stringTokenizer.nextToken();
            if (!nextToken.equals("")) {
                try {
                    final URL url2 = new URL(protocol, host, port, String.valueOf(substring) + nextToken + "!/");
                    if (this.extensions.containsKey(url2)) {
                        continue;
                    }
                    this.extensions.put(url2, null);
                    vector.add(url2);
                }
                catch (final MalformedURLException ex) {}
            }
        }
        return (URL[])vector.toArray(new URL[0]);
    }
    
    private ArrayList readLines(final InputStream inputStream) throws IOException {
        byte[] array = new byte[144];
        final ArrayList list = new ArrayList();
        int n = 0;
        int i;
        while ((i = inputStream.read()) != -1) {
            if (i == 10) {
                list.add(new String(array, 0, n, "UTF8"));
                n = 0;
                continue;
            }
            if (i == 13) {
                list.add(new String(array, 0, n, "UTF8"));
                n = 0;
                i = inputStream.read();
                if (i == 10) {
                    continue;
                }
            }
            if (n == array.length) {
                final byte[] array2 = new byte[array.length << 1];
                System.arraycopy(array, 0, array2, 0, array.length);
                array = array2;
            }
            array[n++] = (byte)i;
        }
        if (n > 0) {
            list.add(new String(array, 0, n, "UTF8"));
        }
        return list;
    }
    
    private URL targetURL(URL uRL, String string) throws MalformedURLException {
        String string2 = new StringBuffer(uRL.getFile().length() + string.length()).append(uRL.getFile()).append(string).toString();
        if (JxeHandler == null) {
            try {
                JxeHandler = com.ibm.oti.net.www.protocol.jxe.Handler.class;
            }
            catch (Throwable throwable) {
                JxeHandler = java.lang.Object.class;
            }
        }
        URLStreamHandler uRLStreamHandler = null;
        if (uRL.getStreamHandler().getClass() == JxeHandler) {
            uRLStreamHandler = uRL.getStreamHandler();
        }
        return new URL(uRL.getProtocol(), uRL.getHost(), uRL.getPort(), string2, uRLStreamHandler);
    }
    
    Class findClassImpl(final URL[] array, final String s) {
        boolean b = false;
        final boolean b2 = array == this.urls;
        final String string = s.replace('.', '/') + ".class";
        for (int i = 0; i < array.length; ++i) {
            if (array[i] != null) {
                Object manifest = null;
                InputStream inputStream = null;
                JarEntry jarEntry = null;
                Object jarFile = null;
                Jxe jxe = null;
                byte[] array2 = null;
                try {
                    final URL url = array[i];
                    final String protocol = url.getProtocol();
                    if (protocol.equals("jar")) {
                        jarFile = this.resCache.get(url);
                        if (jarFile == null) {
                            final URL jarFileURL = ((JarURLConnection)url.openConnection()).getJarFileURL();
                            try {
                                jarFile = ((JarURLConnection)new URL("jar", "", String.valueOf(jarFileURL.toExternalForm()) + "!/").openConnection()).getJarFile();
                                this.resCache.put(url, jarFile);
                            }
                            catch (final IOException ex) {
                                array[i] = null;
                                throw ex;
                            }
                        }
                        if (url.getFile().endsWith("!/")) {
                            jarEntry = ((JarFile)jarFile).getJarEntry(string);
                        }
                        else {
                            final String file = url.getFile();
                            int lastIndex = file.lastIndexOf("!/");
                            if (lastIndex == -1) {
                                array[i] = null;
                                continue;
                            }
                            lastIndex += 2;
                            jarEntry = ((JarFile)jarFile).getJarEntry(new StringBuffer(file.length() - lastIndex + string.length()).append(file.substring(lastIndex)).append(string).toString());
                        }
                        if (jarEntry != null) {
                            b = true;
                            inputStream = ((JarFile)jarFile).getInputStream(jarEntry);
                            manifest = ((JarFile)jarFile).getManifest();
                        }
                    }
                    else if (protocol.equals("jxe")) {
                        jxe = ((JxeURLConnection)url.openConnection()).getJxe();
                        if (jxe != null) {
                            array2 = JxeUtil.getRomClass(jxe, s);
                            if (array2 != null) {
                                manifest = this.jxeManifestCache.get(jxe);
                                if (manifest == null) {
                                    final InputStream resourceAsStream = jxe.getResourceAsStream("META-INF/MANIFEST.MF");
                                    if (resourceAsStream != null) {
                                        manifest = new Manifest(resourceAsStream);
                                        resourceAsStream.close();
                                        this.jxeManifestCache.put(jxe, manifest);
                                    }
                                }
                            }
                            else {
                                jxe = null;
                            }
                        }
                    }
                    else if (protocol.equals("file")) {
                        final String file2 = url.getFile();
                        final String host = url.getHost();
                        String s2;
                        if (host != null && host.length() > 0) {
                            s2 = new StringBuffer(host.length() + file2.length() + string.length() + 2).append("//").append(host).append(file2).append(string).toString();
                        }
                        else {
                            s2 = new StringBuffer(file2.length() + string.length()).append(file2).append(string).toString();
                        }
                        final File file3 = new File(s2);
                        if (!file3.exists()) {
                            continue;
                        }
                        inputStream = new FileInputStream(file3);
                        b = true;
                    }
                    else {
                        inputStream = this.targetURL(url, string).openStream();
                    }
                }
                catch (final MalformedURLException ex2) {}
                catch (final IOException ex3) {}
                if (inputStream != null || jxe != null) {
                    Certificate[] certificates = null;
                    URL url2;
                    try {
                        url2 = (b2 ? this.orgUrls[i] : ((JarURLConnection)array[i].openConnection()).getJarFileURL());
                    }
                    catch (final IOException ex4) {
                        url2 = array[i];
                    }
                    if (inputStream != null) {
                        try {
                            array2 = getBytes(inputStream, b);
                            inputStream.close();
                        }
                        catch (final IOException ex5) {
                            return null;
                        }
                    }
                    if (jarEntry != null) {
                        certificates = jarEntry.getCertificates();
                    }
                    final CodeSource codeSource = new CodeSource(url2, certificates);
                    final int lastIndex2 = s.lastIndexOf(".");
                    if (lastIndex2 != -1) {
                        final String substring = s.substring(0, lastIndex2);
                        synchronized (this) {
                            final Package package1 = this.getPackage(substring);
                            if (package1 == null) {
                                if (manifest != null) {
                                    this.definePackage(substring, (Manifest)manifest, url2);
                                }
                                else {
                                    this.definePackage(substring, null, null, null, null, null, null, null);
                                }
                            }
                            else {
                                int sealed = 0;
                                if (manifest != null) {
                                    if (this.isSealed((Manifest)manifest, String.valueOf(substring.replace('.', '/')) + "/")) {
                                        sealed = (package1.isSealed(url2) ? 0 : 1);
                                    }
                                }
                                else {
                                    sealed = (package1.isSealed() ? 1 : 0);
                                }
                                if (sealed != 0) {
                                    throw new SecurityException(Msg.getString("K004c"));
                                }
                            }
                        }
                    }
                    return this.defineClass(s, array2, 0, array2.length, codeSource);
                }
                if (jarFile != null && b2) {
                    if (this.indexes[i] != null) {
                        final Class clazz = (Class)this.findInIndex(i, s, null, false);
                        if (clazz != null) {
                            return clazz;
                        }
                    }
                    else {
                        final Class clazz2 = (Class)this.findInExtensions(this.explore(array[i], i), s, i, null, false);
                        if (clazz2 != null) {
                            return clazz2;
                        }
                    }
                }
            }
        }
        return null;
    }
    
    URL[] explore(final URL url, final int n) {
        URL[] array;
        synchronized (this.extensions) {
            array = (URL[])this.extensions.get(url);
        }
        if (array != null) {
            return array;
        }
        if (this.indexes[n] != null) {
            return null;
        }
        if (!url.getProtocol().equals("jar")) {
            return null;
        }
        final JarFile jarFile = (JarFile)this.resCache.get(url);
        final ZipEntry entry = jarFile.getEntry("META-INF/INDEX.LIST");
        if (entry != null) {
            if (url.equals(this.urls[n])) {
                try {
                    final Hashtable hashtable = new Hashtable(15);
                    final InputStream inputStream = jarFile.getInputStream(entry);
                    final ArrayList lines = this.readLines(inputStream);
                    inputStream.close();
                    final ListIterator listIterator = lines.listIterator();
                    listIterator.next();
                    listIterator.next();
                    final URL jarFileURL = ((JarURLConnection)url.openConnection()).getJarFileURL();
                    String s = new File(jarFileURL.getFile()).getParent().replace(File.separatorChar, '/');
                    if (s.charAt(0) != '/') {
                        s = "/" + s;
                    }
                    final URL url2 = new URL(jarFileURL.getProtocol(), jarFileURL.getHost(), jarFileURL.getPort(), s);
                    while (listIterator.hasNext()) {
                        final URL url3 = new URL("jar:" + url2.toExternalForm() + "/" + (String)listIterator.next() + "!/");
                        while (listIterator.hasNext()) {
                            final String s2 = (String)listIterator.next();
                            if (s2.equals("")) {
                                break;
                            }
                            if (hashtable.containsKey(s2)) {
                                final URL[] array2 = (URL[])hashtable.get(s2);
                                final URL[] array3 = new URL[array2.length + 1];
                                System.arraycopy(array2, 0, (Object)array3, 0, array2.length);
                                array3[array2.length] = url3;
                                hashtable.put(s2, array3);
                            }
                            else {
                                hashtable.put(s2, new URL[] { url3 });
                            }
                        }
                    }
                    this.indexes[n] = hashtable;
                }
                catch (final MalformedURLException ex) {}
                catch (final IOException ex2) {}
            }
            return null;
        }
        Manifest manifest = null;
        try {
            manifest = jarFile.getManifest();
        }
        catch (final IOException ex3) {}
        String value = null;
        if (manifest != null) {
            value = manifest.getMainAttributes().getValue(Attributes.Name.CLASS_PATH);
        }
        synchronized (this.extensions) {
            array = (URL[])this.extensions.get(url);
            if (array == null) {
                array = ((value != null) ? this.getInternalURLs(url, value) : URLClassLoader.NO_PATH);
                this.extensions.put(url, array);
            }
        }
        return array;
    }
    
    static class SubURLClassLoader extends URLClassLoader
    {
        private boolean checkingPackageAccess;
        
        SubURLClassLoader(final URL[] array) {
            super(array, ClassLoader.getSystemClassLoader());
            this.checkingPackageAccess = false;
        }
        
        SubURLClassLoader(final URL[] array, final ClassLoader classLoader) {
            super(array, classLoader);
            this.checkingPackageAccess = false;
        }
        
      		protected synchronized Class loadClass(String className,
      				boolean resolveClass) throws ClassNotFoundException {
      			SecurityManager sm = System.getSecurityManager();
      			if (sm != null && !checkingPackageAccess) {
      				int index = className.lastIndexOf('.');
      				if (index > 0) { // skip if class is from a default package
      					try {
      						checkingPackageAccess = true;
      						sm.checkPackageAccess(className.substring(0, index));
      					} finally {
      						checkingPackageAccess = false;
      					}
      				}
      			}
      			return super.loadClass(className, resolveClass);
      		}
    }
}

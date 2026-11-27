// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.development.jobs;

import java.util.NoSuchElementException;
import java.util.StringTokenizer;
import java.io.ByteArrayOutputStream;
import java.net.MalformedURLException;
import java.net.URL;
import java.util.zip.ZipEntry;
import java.io.FileInputStream;
import java.io.InputStream;
import java.util.zip.ZipFile;
import java.util.Enumeration;
import java.io.IOException;
import java.io.File;
import java.util.Hashtable;
import java.util.Vector;
import de.audi.tghu.development.util.FileUtils;
import de.audi.tghu.development.jobs.JobConfigurationException;
import de.audi.tghu.development.jobs.JobEvent;
import de.audi.tghu.development.jobs.JobListener;
import de.audi.tghu.development.jobs.JobRunner;
import de.audi.tghu.development.jobs.SignatureBlockProcessor;
import de.audi.tghu.development.jobs.SignedContent;

public class JobClassLoader extends ClassLoader implements JobListener
{
    private boolean ENABLE_SECURE_CLASSLOADER;
    private static final FileUtils FILE_UTILS;
    private static final int BUFFER_SIZE = 8192;
    private JobRunner runner;
    private ClassLoader parent;
    private Vector pathComponents;
    private boolean parentFirst;
    private boolean ignoreBase;
    private Hashtable zipFiles;
    private Vector systemPackages;
    private Vector loaderPackages;
    
    public JobClassLoader() {
        super(null);
        this.ENABLE_SECURE_CLASSLOADER = true;
        this.pathComponents = new Vector();
        this.parentFirst = true;
        this.ignoreBase = false;
        this.zipFiles = new Hashtable();
        this.systemPackages = new Vector();
        this.loaderPackages = new Vector();
    }
    
    public JobClassLoader(final JobRunner runner, final String classPath) {
        super(null);
        this.ENABLE_SECURE_CLASSLOADER = true;
        this.pathComponents = new Vector();
        this.parentFirst = true;
        this.ignoreBase = false;
        this.zipFiles = new Hashtable();
        this.systemPackages = new Vector();
        this.loaderPackages = new Vector();
        this.setRunner(runner);
        this.setClassPath(classPath);
    }
    
    public JobClassLoader(final ClassLoader parent, final JobRunner jobRunner, final String s) {
        this(jobRunner, s);
        if (parent != null) {
            this.setParent(parent);
        }
    }
    
    public void setRunner(final JobRunner runner) {
        this.runner = runner;
        if (runner != null) {
            runner.addJobListener(this);
        }
    }
    
    public void setClassPath(final String s) {
        this.pathComponents.removeAllElements();
        if (s != null) {
            final String[] translatePath = translatePath(this.runner, s);
            for (int i = 0; i < translatePath.length; ++i) {
                try {
                    this.addPathElement(translatePath[i]);
                }
                catch (final JobConfigurationException ex) {}
            }
        }
    }
    
    public void setParent(final ClassLoader parent) {
        if (parent == null) {
            this.parent = JobClassLoader.class.getClassLoader();
        }
        else {
            this.parent = parent;
        }
    }
    
    public void addPathElement(final String s) throws JobConfigurationException {
        final File file = (this.runner != null) ? this.runner.resolveFile(s) : new File(s);
        try {
            this.addPathFile(file);
        }
        catch (final IOException ex) {
            throw new JobConfigurationException(ex);
        }
    }
    
    protected void addPathFile(final File file) throws IOException {
        this.pathComponents.addElement(file);
    }
    
    public String getClasspath() {
        final StringBuffer sb = new StringBuffer();
        int n = 1;
        final Enumeration elements = this.pathComponents.elements();
        while (elements.hasMoreElements()) {
            if (n == 0) {
                sb.append(System.getProperty("path.separator"));
            }
            else {
                n = 0;
            }
            sb.append(((File)elements.nextElement()).getAbsolutePath());
        }
        return sb.toString();
    }
    
    public static String[] translatePath(final JobRunner jobRunner, final String s) {
        final Vector vector = new Vector();
        if (s == null) {
            return new String[0];
        }
        final PathTokenizer pathTokenizer = new PathTokenizer(s);
        StringBuffer sb = new StringBuffer();
        while (pathTokenizer.hasMoreTokens()) {
            final String nextToken = pathTokenizer.nextToken();
            try {
                sb.append(resolveFile(jobRunner, nextToken));
            }
            catch (final JobConfigurationException ex) {
                jobRunner.log("Dropping path element " + nextToken + " as it is not valid relative to the job", 3);
            }
            for (int i = 0; i < sb.length(); ++i) {
                translateFileSep(sb, i);
            }
            vector.addElement(sb.toString());
            sb = new StringBuffer();
        }
        final String[] array = new String[vector.size()];
        vector.copyInto(array);
        return array;
    }
    
    protected static boolean translateFileSep(final StringBuffer sb, final int n) {
        if (sb.charAt(n) == '/' || sb.charAt(n) == '\\') {
            sb.setCharAt(n, File.separatorChar);
            return true;
        }
        return false;
    }
    
    private static String resolveFile(JobRunner jobRunner, String string) {
        if (jobRunner != null) {
            File file = jobRunner.resolveFile(string);
            return file.getAbsolutePath();
        }
        return string;
    }
    
    public synchronized void cleanup() {
        {
            final Enumeration elements = this.zipFiles.elements();
            Object nextElement;
            ZipFile content;
            while (elements.hasMoreElements()) {
                nextElement = elements.nextElement();
                if (nextElement instanceof SignedContent) {
                    content = ((SignedContent)nextElement).getContent();
                }
                else {
                    content = (ZipFile)nextElement;
                }
                try {
                    content.close();
                }
                catch (final IOException ex) {}
            }
        }
        this.zipFiles = new Hashtable();
        if (this.runner != null) {
            this.runner.removeJobListener(this);
        }
        this.runner = null;
    }
    
    public synchronized void setIsolated(final boolean ignoreBase) {
        this.ignoreBase = ignoreBase;
    }
    
    protected void log(final String s, final int n) {
        if (this.runner != null) {
            this.runner.log(s, n);
        }
    }
    
    public InputStream getResourceAsStream(String string) {
        InputStream inputStream = null;
        if (this.isParentFirst(string)) {
            inputStream = this.loadBaseResource(string);
            if (inputStream != null) {
                this.log("ResourceStream for " + string + " loaded from parent loader", 4);
            } else {
                inputStream = this.loadResource(string);
                if (inputStream != null) {
                    this.log("ResourceStream for " + string + " loaded from job loader", 4);
                }
            }
        } else {
            inputStream = this.loadResource(string);
            if (inputStream != null) {
                this.log("ResourceStream for " + string + " loaded from job loader", 4);
            } else {
                inputStream = this.loadBaseResource(string);
                if (inputStream != null) {
                    this.log("ResourceStream for " + string + " loaded from parent loader", 4);
                }
            }
        }
        if (inputStream == null) {
            this.log("Couldn't load ResourceStream for " + string, 4);
        }
        return inputStream;
    }
    
    private InputStream loadResource(String string) {
        InputStream inputStream = null;
        Enumeration enumeration = this.pathComponents.elements();
        while (enumeration.hasMoreElements() && inputStream == null) {
            File file = (File)enumeration.nextElement();
            inputStream = this.getResourceStream(file, string);
        }
        return inputStream;
    }
    
    private InputStream loadBaseResource(final String s) {
        if (this.parent == null) {
            return ClassLoader.getSystemResourceAsStream(s);
        }
        return this.parent.getResourceAsStream(s);
    }
    
    private InputStream getResourceStream(File file, String string) {
        try {
            if (!file.exists()) {
                return null;
            }
            block: {
                if (file.isDirectory()) {
                    File file2;
                    if ((file2 = new File(file, string)).exists()) {
                        return new FileInputStream(file2);
                    }
                    break block;
                }
                ZipFile zipFile;
                SignedContent signedContent = null;
                Object object2 = this.zipFiles.get(file);
                if (object2 != null) {
                    if (object2 instanceof SignedContent) {
                        signedContent = (SignedContent)object2;
                        zipFile = signedContent.getContent();
                    } else {
                        zipFile = (ZipFile)object2;
                    }
                } else {
                    zipFile = new ZipFile(file);
                    if (this.ENABLE_SECURE_CLASSLOADER) {
                        SignatureBlockProcessor signatureBlockProcessor = new SignatureBlockProcessor(this.runner, zipFile);
                        signedContent = signatureBlockProcessor.process();
                        this.zipFiles.put(file, signedContent);
                    } else {
                        this.zipFiles.put(file, zipFile);
                    }
                }
                ZipEntry zipEntry = zipFile.getEntry(string);
                if (zipEntry != null) {
                    if (signedContent != null && string.endsWith(".class")) {
                        InputStream inputStream = signedContent.getEntryInputStream(this.runner, zipEntry, string);
                        if (inputStream == null) {
                            throw new SecurityException("Corrupted file: the digest does not exist for the file " + string);
                        }
                        return inputStream;
                    }
                    return zipFile.getInputStream(zipEntry);
                }
            }
        }
        catch (Exception exception) {
            this.log("Ignoring Exception " + exception.getClass().getName() + ": " + exception.getMessage() + " reading resource " + string + " from " + file, 3);
        }
        return null;
    }
    
    private ZipFile getZipFileCache(File file) throws Exception {
        Object object = this.zipFiles.get(file);
        if (object != null) {
            if (object instanceof SignedContent) {
                return ((SignedContent)object).getContent();
            }
            return (ZipFile)object;
        }
        ZipFile zipFile = new ZipFile(file);
        if (this.ENABLE_SECURE_CLASSLOADER) {
            SignatureBlockProcessor signatureBlockProcessor = new SignatureBlockProcessor(this.runner, zipFile);
            SignedContent signedContent = signatureBlockProcessor.process();
            this.zipFiles.put(file, signedContent);
        } else {
            this.zipFiles.put(file, zipFile);
        }
        return zipFile;
    }
    
    private boolean isParentFirst(String string) {
        boolean bl = this.parentFirst;
        {
            Enumeration enumeration = this.systemPackages.elements();
            String string2;
            while (enumeration.hasMoreElements()) {
                string2 = (String)enumeration.nextElement();
                if (string.startsWith(string2)) {
                    bl = true;
                    break;
                }
            }
        }
        {
            Enumeration enumeration = this.loaderPackages.elements();
            String string2;
            while (enumeration.hasMoreElements()) {
                string2 = (String)enumeration.nextElement();
                if (string.startsWith(string2)) {
                    bl = false;
                    break;
                }
            }
        }
        return bl;
    }
    
    public URL getResource(final String s) {
        URL resourceURL = null;
        if (this.isParentFirst(s)) {
            resourceURL = ((this.parent == null) ? super.getResource(s) : this.parent.getResource(s));
        }
        if (resourceURL != null) {
            this.log("Resource " + s + " loaded from parent loader", 4);
        }
        else {
            final Enumeration elements = this.pathComponents.elements();
            File file;
            while (elements.hasMoreElements() && resourceURL == null) {
                file = (File)elements.nextElement();
                resourceURL = this.getResourceURL(file, s);
                if (resourceURL != null) {
                    this.log("Resource " + s + " loaded from job loader", 4);
                }
            }
        }
        if (resourceURL == null && !this.isParentFirst(s)) {
            resourceURL = ((this.parent == null) ? super.getResource(s) : this.parent.getResource(s));
            if (resourceURL != null) {
                this.log("Resource " + s + " loaded from parent loader", 4);
            }
        }
        if (resourceURL == null) {
            this.log("Couldn't load Resource " + s, 4);
        }
        return resourceURL;
    }
    
    protected Enumeration findResources(final String s) throws IOException {
        final ResourceEnumeration resourceEnumeration = new ResourceEnumeration(s);
        Enumeration resources;
        if (this.parent != null && this.parent != this.getParent()) {
            resources = this.parent.getResources(s);
        }
        else {
            resources = new EmptyEnumeration();
        }
        if (this.isParentFirst(s)) {
            return appendEnumeration(resources, resourceEnumeration);
        }
        return appendEnumeration(resourceEnumeration, resources);
    }
    
    protected URL getResourceURL(File file, String string) {
        try {
            if (!file.exists()) {
                return null;
            }
            block: {
                if (file.isDirectory()) {
                    File file2;
                    if ((file2 = new File(file, string)).exists()) {
                        try {
                            return FILE_UTILS.getFileURL(file2);
                        }
                        catch (MalformedURLException malformedURLException) {
                            return null;
                        }
                    }
                    break block;
                }
                ZipFile zipFile;
                ZipEntry zipEntry;
                if ((zipEntry = (zipFile = this.getZipFileCache(file)).getEntry(string)) != null) {
                    try {
                        return new URL("jar:" + FILE_UTILS.getFileURL(file) + "!/" + zipEntry);
                    }
                    catch (MalformedURLException malformedURLException) {
                        return null;
                    }
                }
            }
        }
        catch (Exception exception) {
            exception.printStackTrace();
        }
        return null;
    }
    
    protected synchronized Class loadClass(String string, boolean bl) throws ClassNotFoundException {
        Class clazz = this.findLoadedClass(string);
        if (clazz != null) {
            return clazz;
        }
        if (this.isParentFirst(string)) {
            try {
                clazz = this.findBaseClass(string);
                this.log("Class " + string + " loaded from parent loader (parentFirst)", 4);
            }
            catch (ClassNotFoundException classNotFoundException) {
                clazz = this.findClass(string);
                this.log("Class " + string + " loaded from job loader (parentFirst)", 4);
            }
        } else {
            try {
                clazz = this.findClass(string);
                this.log("Class " + string + " loaded from job loader", 4);
            }
            catch (ClassNotFoundException classNotFoundException) {
                if (this.ignoreBase) {
                    throw classNotFoundException;
                }
                clazz = this.findBaseClass(string);
                this.log("Class " + string + " loaded from parent loader", 4);
            }
        }
        if (bl) {
            this.resolveClass(clazz);
        }
        return clazz;
    }
    
    private String getClassFilename(final String s) {
        return s.replace('.', '/') + ".class";
    }
    
    protected Class defineClassFromData(final File file, final byte[] array, final String s) throws IOException {
        return this.defineClass(s, array, 0, array.length);
    }
    
    private Class getClassFromStream(InputStream inputStream, String string, File file) throws IOException, SecurityException {
        ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
        int n = -1;
        byte[] byArray = new byte[8192];
        while ((n = inputStream.read(byArray, 0, 8192)) != -1) {
            byteArrayOutputStream.write(byArray, 0, n);
        }
        byte[] byArray2 = byteArrayOutputStream.toByteArray();
        return this.defineClassFromData(file, byArray2, string);
    }
    
    public Class findClass(final String s) throws ClassNotFoundException {
        this.log("Finding class " + s, 4);
        return this.findClassInComponents(s);
    }
    
    protected boolean isInPath(File file) {
        Enumeration enumeration = this.pathComponents.elements();
        File file2;
        while (enumeration.hasMoreElements()) {
            file2 = (File)enumeration.nextElement();
            if (file2.equals(file)) {
                return true;
            }
        }
        return false;
    }
    
    private Class findClassInComponents(final String s) throws ClassNotFoundException {
        InputStream resourceStream = null;
        final String classFilename = this.getClassFilename(s);
        try {
            final Enumeration elements = this.pathComponents.elements();
            File file;
            while (elements.hasMoreElements()) {
                file = (File)elements.nextElement();
                try {
                    resourceStream = this.getResourceStream(file, classFilename);
                    if (resourceStream != null) {
                        this.log("Loaded from " + file + " " + classFilename, 4);
                        return this.getClassFromStream(resourceStream, s, file);
                    }
                }
                catch (final SecurityException ex) {
                    throw ex;
                }
                catch (final IOException ex2) {
                    this.log("Exception reading component " + file + " (reason: " + ((Throwable)ex2).getMessage() + ")", 3);
                }
            }
            throw new ClassNotFoundException(s);
        }
        finally {
            try {
                if (resourceStream != null) {
                    resourceStream.close();
                }
            }
            catch (final IOException ex) {}
        }
    }
    
    private Class findBaseClass(final String s) throws ClassNotFoundException {
        if (this.parent == null) {
            return this.findSystemClass(s);
        }
        return this.parent.loadClass(s);
    }
    
    public void addSystemPackageRoot(final String s) {
        this.systemPackages.addElement(s + (s.endsWith(".") ? "" : "."));
    }
    
    public void addLoaderPackageRoot(final String s) {
        this.loaderPackages.addElement(s + (s.endsWith(".") ? "" : "."));
    }
    
    public Class forceLoadClass(final String s) throws ClassNotFoundException {
        this.log("force loading " + s, 4);
        Class clazz = this.findLoadedClass(s);
        if (clazz == null) {
            clazz = this.findClass(s);
        }
        return clazz;
    }
    
    protected static Enumeration appendEnumeration(final Enumeration enumeration, final Enumeration enumeration2) {
        return new CompoundEnumeration(enumeration, enumeration2);
    }
    
    public void jobStarted(final JobEvent jobEvent) {
    }
    
    public void jobFinished(final JobEvent jobEvent) {
        this.cleanup();
    }
    
    public void messageLogged(final JobEvent jobEvent) {
    }
    
    static {
        FILE_UTILS = JobRunner.FILE_UTILS;
    }
    
    public static final class PathTokenizer
    {
        private StringTokenizer tokenizer;
        private String lookahead;
        private boolean dosStyleFilesystem;
        
        public PathTokenizer(final String s) {
            this.lookahead = null;
            this.tokenizer = new StringTokenizer(s, ":;", false);
            this.dosStyleFilesystem = (File.pathSeparatorChar == ';');
        }
        
        public boolean hasMoreTokens() {
            if (this.lookahead != null) {
                return true;
            }
            return this.tokenizer.hasMoreTokens();
        }
        
        public String nextToken() throws NoSuchElementException {
            String string = null;
            if (this.lookahead != null) {
                string = this.lookahead;
                this.lookahead = null;
            } else {
                string = this.tokenizer.nextToken().trim();
            }
            if (string.length() == 1 && Character.isLetter(string.charAt(0)) && this.dosStyleFilesystem && this.tokenizer.hasMoreTokens()) {
                String string2 = this.tokenizer.nextToken().trim();
                if (string2.startsWith("\\") || string2.startsWith("/")) {
                    string = string + ":" + string2;
                } else {
                    this.lookahead = string2;
                }
            }
            return string;
        }
    }
    
    private class ResourceEnumeration implements Enumeration
    {
        private String resourceName;
        private int pathElementsIndex;
        private URL nextResource;
        
        ResourceEnumeration(final String resourceName) {
            this.resourceName = resourceName;
            this.pathElementsIndex = 0;
            this.findNextResource();
        }
        
        public boolean hasMoreElements() {
            return this.nextResource != null;
        }
        
        public Object nextElement() {
            final URL nextResource = this.nextResource;
            this.findNextResource();
            return nextResource;
        }
        
        private void findNextResource() {
            URL resourceURL = null;
            while (this.pathElementsIndex < JobClassLoader.this.pathComponents.size() && resourceURL == null) {
                try {
                    final File file = (File)JobClassLoader.this.pathComponents.elementAt(this.pathElementsIndex);
                    resourceURL = JobClassLoader.this.getResourceURL(file, this.resourceName);
                    ++this.pathElementsIndex;
                }
                catch (final JobConfigurationException ex) {}
            }
            this.nextResource = resourceURL;
        }
    }
    
    public static final class EmptyEnumeration implements Enumeration
    {
        public boolean hasMoreElements() {
            return false;
        }
        
        public Object nextElement() throws NoSuchElementException {
            throw new NoSuchElementException();
        }
    }
    
    private static final class CompoundEnumeration implements Enumeration
    {
        private final Enumeration e1;
        private final Enumeration e2;
        
        public CompoundEnumeration(final Enumeration e1, final Enumeration e2) {
            this.e1 = e1;
            this.e2 = e2;
        }
        
        public boolean hasMoreElements() {
            return this.e1.hasMoreElements() || this.e2.hasMoreElements();
        }
        
        public Object nextElement() throws NoSuchElementException {
            if (this.e1.hasMoreElements()) {
                return this.e1.nextElement();
            }
            return this.e2.nextElement();
        }
    }
}

// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.development.util;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.Enumeration;
import java.io.IOException;
import java.util.Hashtable;
import java.util.HashSet;
import java.util.HashMap;
import java.util.Set;
import java.util.Map;
import java.io.File;
import java.util.Vector;
import de.audi.tghu.development.util.FileUtils;
import de.audi.tghu.development.util.IErrorTypeDelegate;
import de.audi.tghu.development.util.SelectorUtils;

public class DirectoryScanner
{
    protected static final String[] DEFAULTEXCLUDES;
    private FileUtils FILE_UTILS;
    private static final boolean[] CS_SCAN_ONLY;
    private static final boolean[] CS_THEN_NON_CS;
    private static Vector defaultExcludes;
    protected File basedir;
    protected String[] includes;
    protected String[] excludes;
    protected Vector filesIncluded;
    protected Vector filesNotIncluded;
    protected Vector filesExcluded;
    protected Vector dirsIncluded;
    protected Vector dirsNotIncluded;
    protected Vector dirsExcluded;
    protected Vector filesDeselected;
    protected Vector dirsDeselected;
    protected boolean haveSlowResults;
    protected boolean isCaseSensitive;
    private boolean followSymlinks;
    protected boolean everythingIncluded;
    private Map fileListMap;
    private Set scannedDirs;
    private Set includeNonPatterns;
    private Set excludeNonPatterns;
    private String[] includePatterns;
    private String[] excludePatterns;
    private boolean areNonPatternSetsReady;
    private boolean scanning;
    private Object scanLock;
    private boolean slowScanning;
    private Object slowScanLock;
    private IllegalStateException illegal;
    private IErrorTypeDelegate errorDelegator;
    
    public DirectoryScanner() {
        this.haveSlowResults = false;
        this.isCaseSensitive = true;
        this.followSymlinks = true;
        this.everythingIncluded = true;
        this.fileListMap = new HashMap();
        this.scannedDirs = new HashSet();
        this.includeNonPatterns = new HashSet();
        this.excludeNonPatterns = new HashSet();
        this.areNonPatternSetsReady = false;
        this.scanning = false;
        this.scanLock = new Object();
        this.slowScanning = false;
        this.slowScanLock = new Object();
        this.illegal = null;
        this.errorDelegator = null;
        this.FILE_UTILS = FileUtils.getFileUtils();
    }
    
    public DirectoryScanner(final IErrorTypeDelegate errorDelegator) {
        this.haveSlowResults = false;
        this.isCaseSensitive = true;
        this.followSymlinks = true;
        this.everythingIncluded = true;
        this.fileListMap = new HashMap();
        this.scannedDirs = new HashSet();
        this.includeNonPatterns = new HashSet();
        this.excludeNonPatterns = new HashSet();
        this.areNonPatternSetsReady = false;
        this.scanning = false;
        this.scanLock = new Object();
        this.slowScanning = false;
        this.slowScanLock = new Object();
        this.illegal = null;
        this.errorDelegator = null;
        this.FILE_UTILS = FileUtils.newFileUtils(errorDelegator);
        this.errorDelegator = errorDelegator;
    }
    
    protected static boolean matchPatternStart(final String s, final String s2) {
        return SelectorUtils.matchPatternStart(s, s2);
    }
    
    protected static boolean matchPatternStart(final String s, final String s2, final boolean b) {
        return SelectorUtils.matchPatternStart(s, s2, b);
    }
    
    protected static boolean matchPath(final String s, final String s2) {
        return SelectorUtils.matchPath(s, s2);
    }
    
    protected static boolean matchPath(final String s, final String s2, final boolean b) {
        return SelectorUtils.matchPath(s, s2, b);
    }
    
    public static boolean match(final String s, final String s2) {
        return SelectorUtils.match(s, s2);
    }
    
    protected static boolean match(final String s, final String s2, final boolean b) {
        return SelectorUtils.match(s, s2, b);
    }
    
    public static String[] getDefaultExcludes() {
        return (String[])(Object)DirectoryScanner.defaultExcludes.toArray(new String[DirectoryScanner.defaultExcludes.size()]);
    }
    
    public static boolean addDefaultExclude(final String s) {
        if (DirectoryScanner.defaultExcludes.indexOf(s) == -1) {
            DirectoryScanner.defaultExcludes.add(s);
            return true;
        }
        return false;
    }
    
    public static boolean removeDefaultExclude(final String s) {
        return DirectoryScanner.defaultExcludes.remove(s);
    }
    
    public static void resetDefaultExcludes() {
        DirectoryScanner.defaultExcludes = new Vector();
        for (int i = 0; i < DirectoryScanner.DEFAULTEXCLUDES.length; ++i) {
            DirectoryScanner.defaultExcludes.add(DirectoryScanner.DEFAULTEXCLUDES[i]);
        }
    }
    
    public void setBasedir(final String s) {
        this.setBasedir(new File(s.replace('/', File.separatorChar).replace('\\', File.separatorChar)));
    }
    
    public synchronized void setBasedir(final File basedir) {
        this.basedir = basedir;
    }
    
    public synchronized File getBasedir() {
        return this.basedir;
    }
    
    public synchronized boolean isCaseSensitive() {
        return this.isCaseSensitive;
    }
    
    public synchronized void setCaseSensitive(final boolean isCaseSensitive) {
        this.isCaseSensitive = isCaseSensitive;
    }
    
    public synchronized boolean isFollowSymlinks() {
        return this.followSymlinks;
    }
    
    public synchronized void setFollowSymlinks(final boolean followSymlinks) {
        this.followSymlinks = followSymlinks;
    }
    
    public synchronized void setIncludes(final String[] array) {
        if (array == null) {
            this.includes = null;
        }
        else {
            this.includes = new String[array.length];
            for (int i = 0; i < array.length; ++i) {
                this.includes[i] = normalizePattern(array[i]);
            }
        }
    }
    
    public synchronized void setExcludes(final String[] array) {
        if (array == null) {
            this.excludes = null;
        }
        else {
            this.excludes = new String[array.length];
            for (int i = 0; i < array.length; ++i) {
                this.excludes[i] = normalizePattern(array[i]);
            }
        }
    }
    
    public synchronized void addExcludes(final String[] excludes) {
        if (excludes != null && excludes.length > 0) {
            if (this.excludes != null && this.excludes.length > 0) {
                final String[] excludes2 = new String[excludes.length + this.excludes.length];
                System.arraycopy(this.excludes, 0, (Object)excludes2, 0, this.excludes.length);
                for (int i = 0; i < excludes.length; ++i) {
                    excludes2[this.excludes.length + i] = normalizePattern(excludes[i]);
                }
                this.excludes = excludes2;
            }
            else {
                this.setExcludes(excludes);
            }
        }
    }
    
    private static String normalizePattern(final String s) {
        String s2 = s.replace('/', File.separatorChar).replace('\\', File.separatorChar);
        if (s2.endsWith(File.separator)) {
            s2 += "**";
        }
        return s2;
    }
    
    public synchronized boolean isEverythingIncluded() {
        return this.everythingIncluded;
    }
    
    public void scan() throws IllegalStateException {
        synchronized (this.scanLock) {
            if (this.scanning) {
                while (this.scanning) {
                    try {
                        this.scanLock.wait();
                    }
                    catch (final InterruptedException ex) {}
                }
                if (this.illegal != null) {
                    throw this.illegal;
                }
                return;
            }
            else {
                this.scanning = true;
            }
        }
        try {
            synchronized (this) {
                this.illegal = null;
                this.clearResults();
                final boolean b = this.includes == null;
                this.includes = (b ? new String[] { "**" } : this.includes);
                final boolean b2 = this.excludes == null;
                this.excludes = (b2 ? new String[0] : this.excludes);
                if (this.basedir == null) {
                    this.illegal = new IllegalStateException("No basedir set");
                }
                else {
                    if (!this.basedir.exists()) {
                        this.illegal = new IllegalStateException("basedir " + this.basedir + " does not exist");
                    }
                    if (!this.basedir.isDirectory()) {
                        this.illegal = new IllegalStateException("basedir " + this.basedir + " is not a directory");
                    }
                }
                if (this.illegal != null) {
                    throw this.illegal;
                }
                if (this.isIncluded("")) {
                    if (!this.isExcluded("")) {
                        if (this.isSelected("", this.basedir)) {
                            this.dirsIncluded.addElement("");
                        }
                        else {
                            this.dirsDeselected.addElement("");
                        }
                    }
                    else {
                        this.dirsExcluded.addElement("");
                    }
                }
                else {
                    this.dirsNotIncluded.addElement("");
                }
                this.checkIncludePatterns();
                this.clearCaches();
                this.includes = b ? null : this.includes;
                this.excludes = b2 ? null : this.excludes;
            }
        }
        finally {
            synchronized (this.scanLock) {
                this.scanning = false;
                this.scanLock.notifyAll();
            }
        }
    }
    
    private void checkIncludePatterns() {
        Hashtable newroots = new Hashtable();
        for (int i = 0; i < this.includes.length; i++) {
            newroots.put(SelectorUtils.rtrimWildcardTokens(this.includes[i]), this.includes[i]);
        }
        if (newroots.containsKey("")) {
            this.scandir(this.basedir, "", true);
        } else {
            Enumeration enum2 = newroots.keys();
            File canonBase = null;
            try {
                canonBase = this.basedir.getCanonicalFile();
            } catch (IOException ex) {
                throw this.createUserRuntimeException(ex);
            }
            String currentelement;
            String originalpattern;
            File myfile;
            while (enum2.hasMoreElements()) {
                currentelement = (String)enum2.nextElement();
                originalpattern = (String)newroots.get(currentelement);
                myfile = new File(this.basedir, currentelement);
                if (myfile.exists()) {
                    try {
                        File canonFile = myfile.getCanonicalFile();
                        String path = this.FILE_UTILS.removeLeadingPath(canonBase, canonFile);
                        if (!path.equals(currentelement)) {
                            myfile = this.findFile(this.basedir, currentelement, true);
                            if (myfile != null) {
                                currentelement = this.FILE_UTILS.removeLeadingPath(this.basedir, myfile);
                            }
                        }
                    } catch (IOException ex) {
                        throw this.createUserRuntimeException(ex);
                    }
                }
                if ((myfile == null || !myfile.exists()) && !this.isCaseSensitive()) {
                    File f = this.findFile(this.basedir, currentelement, false);
                    if (f != null && f.exists()) {
                        currentelement = this.FILE_UTILS.removeLeadingPath(this.basedir, f);
                        myfile = f;
                    }
                }
                if (myfile != null && myfile.exists()) {
                    if (!this.followSymlinks && this.isSymlink(this.basedir, currentelement)) {
                        continue;
                    }
                    if (myfile.isDirectory()) {
                        if (this.isIncluded(currentelement) && currentelement.length() > 0) {
                            this.accountForIncludedDir(currentelement, myfile, true);
                        } else {
                            if (currentelement.length() > 0) {
                                if (currentelement.charAt(currentelement.length() - 1) != File.separatorChar) {
                                    currentelement = currentelement + File.separatorChar;
                                }
                            }
                            this.scandir(myfile, currentelement, true);
                        }
                    } else {
                        boolean included = this.isCaseSensitive() ? originalpattern.equals(currentelement) : originalpattern.equalsIgnoreCase(currentelement);
                        if (included) {
                            this.accountForIncludedFile(currentelement, myfile);
                        }
                        continue;
                    }
                }
            }
        }
    }
    
    protected synchronized void clearResults() {
        this.filesIncluded = new Vector();
        this.filesNotIncluded = new Vector();
        this.filesExcluded = new Vector();
        this.filesDeselected = new Vector();
        this.dirsIncluded = new Vector();
        this.dirsNotIncluded = new Vector();
        this.dirsExcluded = new Vector();
        this.dirsDeselected = new Vector();
        this.everythingIncluded = (this.basedir != null);
        this.scannedDirs.clear();
    }
    
    protected void slowScan() {
        synchronized (this.slowScanLock) {
            if (this.haveSlowResults) {
                return;
            }
            if (this.slowScanning) {
                while (this.slowScanning) {
                    try {
                        this.slowScanLock.wait();
                    }
                    catch (final InterruptedException ex) {}
                }
                return;
            }
            this.slowScanning = true;
        }
        try {
            synchronized (this) {
                final boolean b = this.includes == null;
                this.includes = (b ? new String[] { "**" } : this.includes);
                final boolean b2 = this.excludes == null;
                this.excludes = (b2 ? new String[0] : this.excludes);
                final String[] array = new String[this.dirsExcluded.size()];
                this.dirsExcluded.copyInto(array);
                final String[] array2 = new String[this.dirsNotIncluded.size()];
                this.dirsNotIncluded.copyInto(array2);
                for (int i = 0; i < array.length; ++i) {
                    if (!this.couldHoldIncluded(array[i])) {
                        this.scandir(new File(this.basedir, array[i]), array[i] + File.separator, false);
                    }
                }
                for (int j = 0; j < array2.length; ++j) {
                    if (!this.couldHoldIncluded(array2[j])) {
                        this.scandir(new File(this.basedir, array2[j]), array2[j] + File.separator, false);
                    }
                }
                this.clearCaches();
                this.includes = b ? null : this.includes;
                this.excludes = b2 ? null : this.excludes;
            }
        }
        finally {
            synchronized (this.slowScanLock) {
                this.haveSlowResults = true;
                this.slowScanning = false;
                this.slowScanLock.notifyAll();
            }
        }
    }
    
    protected void scandir(final File file, final String s, final boolean b) {
        if (file == null) {
            throw this.createUserRuntimeException("dir must not be null.");
        }
        if (!file.exists()) {
            throw this.createUserRuntimeException(file + " doesn't exists.");
        }
        if (!file.isDirectory()) {
            throw this.createUserRuntimeException(file + " is not a directory.");
        }
        if (b && this.hasBeenScanned(s)) {
            return;
        }
        String[] list = file.list();
        if (list == null) {
            throw this.createUserRuntimeException("IO error scanning directory " + file.getAbsolutePath());
        }
        if (!this.followSymlinks) {
            final Vector vector = new Vector();
            for (int i = 0; i < list.length; ++i) {
                try {
                    if (this.FILE_UTILS.isSymbolicLink(file, list[i])) {
                        final String name = s + list[i];
                        final File file3 = new File(file, list[i]);
                        (file3.isDirectory() ? this.dirsExcluded : this.filesExcluded).addElement(name);
                    }
                    else {
                        vector.addElement(list[i]);
                    }
                }
                catch (final IOException ex) {
                    String msg = "IOException caught while checking for links, couldn't get canonical path!";
                    System.err.println(msg);
                    vector.addElement(list[i]);
                }
            }
            list = new String[vector.size()];
            vector.copyInto(list);
        }
        for (int j = 0; j < list.length; ++j) {
            final String string = s + list[j];
            final File file2 = new File(file, list[j]);
            if (file2.isDirectory()) {
                if (this.isIncluded(string)) {
                    this.accountForIncludedDir(string, file2, b);
                }
                else {
                    this.everythingIncluded = false;
                    this.dirsNotIncluded.addElement(string);
                    if (b && this.couldHoldIncluded(string)) {
                        this.scandir(file2, string + File.separator, b);
                    }
                }
                if (!b) {
                    this.scandir(file2, string + File.separator, b);
                }
            }
            else if (file2.isFile()) {
                if (this.isIncluded(string)) {
                    this.accountForIncludedFile(string, file2);
                }
                else {
                    this.everythingIncluded = false;
                    this.filesNotIncluded.addElement(string);
                }
            }
        }
    }
    
    private void accountForIncludedFile(final String s, final File file) {
        if (this.filesIncluded.contains(s) || this.filesExcluded.contains(s) || this.filesDeselected.contains(s)) {
            return;
        }
        boolean b = false;
        if (this.isExcluded(s)) {
            this.filesExcluded.addElement(s);
        }
        else if (this.isSelected(s, file)) {
            b = true;
            this.filesIncluded.addElement(s);
        }
        else {
            this.filesDeselected.addElement(s);
        }
        this.everythingIncluded &= b;
    }
    
    private void accountForIncludedDir(final String s, final File file, final boolean b) {
        if (this.dirsIncluded.contains(s) || this.dirsExcluded.contains(s) || this.dirsDeselected.contains(s)) {
            return;
        }
        boolean b2 = false;
        if (this.isExcluded(s)) {
            this.dirsExcluded.addElement(s);
        }
        else if (this.isSelected(s, file)) {
            b2 = true;
            this.dirsIncluded.addElement(s);
        }
        else {
            this.dirsDeselected.addElement(s);
        }
        this.everythingIncluded &= b2;
        if (b && this.couldHoldIncluded(s) && !this.contentsExcluded(s)) {
            this.scandir(file, s + File.separator, b);
        }
    }
    
    protected boolean isIncluded(String string) {
        this.ensureNonPatternSetsReady();
        if (this.isCaseSensitive() ? this.includeNonPatterns.contains((Object)string) : this.includeNonPatterns.contains((Object)string.toUpperCase())) {
            return true;
        }
        int n = 0;
        while (n < this.includePatterns.length) {
            if (DirectoryScanner.matchPath((String)this.includePatterns[n], (String)string, (boolean)this.isCaseSensitive())) {
                return true;
            }
            ++n;
        }
        return false;
    }
    
    protected boolean couldHoldIncluded(final String s) {
        for (int i = 0; i < this.includes.length; ++i) {
            if (matchPatternStart(this.includes[i], s, this.isCaseSensitive()) && this.isMorePowerfulThanExcludes(s, this.includes[i]) && this.isDeeper(this.includes[i], s)) {
                return true;
            }
        }
        return false;
    }
    
    private boolean isDeeper(final String s, final String s2) {
        final Vector tokenizePath = SelectorUtils.tokenizePath(s);
        final Vector tokenizePath2 = SelectorUtils.tokenizePath(s2);
        return tokenizePath.contains("**") || tokenizePath.size() > tokenizePath2.size();
    }
    
    private boolean isMorePowerfulThanExcludes(final String s, final String s2) {
        final String string = s + File.separator + "**";
        for (int i = 0; i < this.excludes.length; ++i) {
            if (this.excludes[i].equals(string)) {
                return false;
            }
        }
        return true;
    }
    
    private boolean contentsExcluded(String s) {
        s = (s.endsWith(File.separator) ? s : (s + File.separator));
        for (int i = 0; i < this.excludes.length; ++i) {
            final String s2 = this.excludes[i];
            if (s2.endsWith("**") && SelectorUtils.matchPath(s2.substring(0, s2.length() - 2), s, this.isCaseSensitive())) {
                return true;
            }
        }
        return false;
    }
    
    protected boolean isExcluded(String string) {
        this.ensureNonPatternSetsReady();
        if (this.isCaseSensitive() ? this.excludeNonPatterns.contains((Object)string) : this.excludeNonPatterns.contains((Object)string.toUpperCase())) {
            return true;
        }
        int n = 0;
        while (n < this.excludePatterns.length) {
            if (DirectoryScanner.matchPath((String)this.excludePatterns[n], (String)string, (boolean)this.isCaseSensitive())) {
                return true;
            }
            ++n;
        }
        return false;
    }
    
    protected boolean isSelected(final String s, final File file) {
        return true;
    }
    
    public synchronized String[] getIncludedFiles() {
        if (this.filesIncluded == null) {
            throw new IllegalStateException();
        }
        final String[] array = new String[this.filesIncluded.size()];
        this.filesIncluded.copyInto(array);
        Arrays.sort(array);
        return array;
    }
    
    public synchronized int getIncludedFilesCount() {
        if (this.filesIncluded == null) {
            throw new IllegalStateException();
        }
        return this.filesIncluded.size();
    }
    
    public synchronized String[] getNotIncludedFiles() {
        this.slowScan();
        final String[] array = new String[this.filesNotIncluded.size()];
        this.filesNotIncluded.copyInto(array);
        return array;
    }
    
    public synchronized String[] getExcludedFiles() {
        this.slowScan();
        final String[] array = new String[this.filesExcluded.size()];
        this.filesExcluded.copyInto(array);
        return array;
    }
    
    public synchronized String[] getDeselectedFiles() {
        this.slowScan();
        final String[] array = new String[this.filesDeselected.size()];
        this.filesDeselected.copyInto(array);
        return array;
    }
    
    public synchronized String[] getIncludedDirectories() {
        if (this.dirsIncluded == null) {
            throw new IllegalStateException();
        }
        final String[] array = new String[this.dirsIncluded.size()];
        this.dirsIncluded.copyInto(array);
        Arrays.sort(array);
        return array;
    }
    
    public synchronized int getIncludedDirsCount() {
        if (this.dirsIncluded == null) {
            throw new IllegalStateException();
        }
        return this.dirsIncluded.size();
    }
    
    public synchronized String[] getNotIncludedDirectories() {
        this.slowScan();
        final String[] array = new String[this.dirsNotIncluded.size()];
        this.dirsNotIncluded.copyInto(array);
        return array;
    }
    
    public synchronized String[] getExcludedDirectories() {
        this.slowScan();
        final String[] array = new String[this.dirsExcluded.size()];
        this.dirsExcluded.copyInto(array);
        return array;
    }
    
    public synchronized String[] getDeselectedDirectories() {
        this.slowScan();
        final String[] array = new String[this.dirsDeselected.size()];
        this.dirsDeselected.copyInto(array);
        return array;
    }
    
    public synchronized void addDefaultExcludes() {
        final int n = (this.excludes == null) ? 0 : this.excludes.length;
        final String[] excludes = new String[n + DirectoryScanner.defaultExcludes.size()];
        if (n > 0) {
            System.arraycopy(this.excludes, 0, (Object)excludes, 0, n);
        }
        final String[] defaultExcludes = getDefaultExcludes();
        for (int i = 0; i < defaultExcludes.length; ++i) {
            excludes[i + n] = defaultExcludes[i].replace('/', File.separatorChar).replace('\\', File.separatorChar);
        }
        this.excludes = excludes;
    }
    
    private String[] list(final File file) {
        String[] list = (String[])(Object)this.fileListMap.get(file);
        if (list == null) {
            list = file.list();
            if (list != null) {
                this.fileListMap.put(file, list);
            }
        }
        return list;
    }
    
    private File findFile(final File file, final String s, final boolean b) {
        return this.findFile(file, SelectorUtils.tokenizePath(s), b);
    }
    
    private File findFile(File file, Vector vector, boolean bl) {
        if (vector.size() == 0) {
            return file;
        }
        if (!file.isDirectory()) {
            return null;
        }
        String[] stringArray = this.list(file);
        if (stringArray == null) {
            throw this.createUserRuntimeException("IO error scanning directory " + file.getAbsolutePath());
        }
        String string = (String)vector.remove(0);
        boolean[] blArray = bl ? CS_SCAN_ONLY : CS_THEN_NON_CS;
        for (int i = 0; i < blArray.length; ++i) {
            for (int j = 0; j < stringArray.length; ++j) {
                if (blArray[i] ? stringArray[j].equals(string) : stringArray[j].equalsIgnoreCase(string)) {
                    return this.findFile(new File(file, stringArray[j]), vector, bl);
                }
            }
        }
        return null;
    }
    
    private boolean isSymlink(final File file, final String s) {
        return this.isSymlink(file, SelectorUtils.tokenizePath(s));
    }
    
    private boolean isSymlink(File file, Vector vector) {
        if (vector.size() > 0) {
            String string = (String)vector.remove(0);
            try {
                return this.FILE_UTILS.isSymbolicLink(file, string) || this.isSymlink(new File(file, string), vector);
            }
            catch (IOException iOException) {
                String string2 = "IOException caught while checking for links, couldn't get canonical path!";
                System.err.println(string2);
            }
        }
        return false;
    }
    
    private boolean hasBeenScanned(final String s) {
        return !this.scannedDirs.add(s);
    }
    
    Set getScannedDirs() {
        return this.scannedDirs;
    }
    
    private synchronized void clearCaches() {
        this.fileListMap.clear();
        this.includeNonPatterns.clear();
        this.excludeNonPatterns.clear();
        this.includePatterns = null;
        this.excludePatterns = null;
        this.areNonPatternSetsReady = false;
    }
    
    private synchronized void ensureNonPatternSetsReady() {
        if (!this.areNonPatternSetsReady) {
            this.includePatterns = this.fillNonPatternSet(this.includeNonPatterns, this.includes);
            this.excludePatterns = this.fillNonPatternSet(this.excludeNonPatterns, this.excludes);
            this.areNonPatternSetsReady = true;
        }
    }
    
    private String[] fillNonPatternSet(final Set set, final String[] array) {
        final ArrayList list = new ArrayList(array.length);
        for (int i = 0; i < array.length; ++i) {
            if (!SelectorUtils.hasWildcards(array[i])) {
                set.add(this.isCaseSensitive() ? array[i] : array[i].toUpperCase());
            }
            else {
                list.add(array[i]);
            }
        }
        return (set.size() == 0) ? array : (String[])(Object)list.toArray(new String[list.size()]);
    }
    
    protected RuntimeException createUserRuntimeException(final String s) {
        if (this.errorDelegator != null) {
            return this.errorDelegator.createRuntimeException(s);
        }
        return new IllegalStateException(s);
    }
    
    protected RuntimeException createUserRuntimeException(final Throwable t) {
        if (this.errorDelegator != null) {
            return this.errorDelegator.createRuntimeException(t);
        }
        if (t == null) {
            return new IllegalStateException();
        }
        return new IllegalStateException(t.getMessage());
    }
    
    static {
        DEFAULTEXCLUDES = new String[] { "**/*~", "**/#*#", "**/.#*", "**/%*%", "**/._*", "**/CVS", "**/CVS/**", "**/.cvsignore", "**/SCCS", "**/SCCS/**", "**/vssver.scc", "**/.svn", "**/.svn/**", "**/.DS_Store" };
        CS_SCAN_ONLY = new boolean[] { true };
        CS_THEN_NON_CS = new boolean[] { true, false };
        DirectoryScanner.defaultExcludes = new Vector();
        resetDefaultExcludes();
    }
}

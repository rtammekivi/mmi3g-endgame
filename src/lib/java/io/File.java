// 
// Decompiled by Procyon v0.6.0
// 

package java.io;

import java.net.MalformedURLException;
import java.net.URLStreamHandler;
import java.net.URL;
import java.util.Random;
import java.security.PrivilegedAction;
import java.security.AccessController;
import com.ibm.oti.util.PriviAction;
import java.util.Vector;
import com.ibm.oti.util.DeleteOnExit;
import com.ibm.oti.util.Msg;
import com.ibm.oti.util.Util;

public class File implements Serializable, Comparable
{
    private static final long serialVersionUID = 301077366599181567L;
    private String path;
    byte[] properPath;
    public static final char separatorChar;
    public static final String separator;
    public static final char pathSeparatorChar;
    public static final String pathSeparator;
    private static int counter;
    private static boolean caseSensitive;
    
    static {
        oneTimeInitialization();
        separatorChar = System.getProperty("file.separator", "\\").charAt(0);
        pathSeparatorChar = System.getProperty("path.separator", ";").charAt(0);
        separator = new String(new char[] { File.separatorChar }, 0, 1);
        pathSeparator = new String(new char[] { File.pathSeparatorChar }, 0, 1);
        File.caseSensitive = isCaseSensitiveImpl();
    }
    
    private static native void oneTimeInitialization();
    
    public File(final File file, final String path) {
        if (path != null) {
            if (file == null) {
                this.path = path;
            }
            else {
                this.path = this.calculatePath(file.getPath(), path);
            }
            return;
        }
        throw new NullPointerException();
    }
    
    public File(final String s) {
        this.path = this.fixSlashes(s);
    }
    
    public File(final String s, final String path) {
        if (path != null) {
            if (s == null) {
                this.path = path;
            }
            else {
                this.path = this.calculatePath(s, path);
            }
            return;
        }
        throw new NullPointerException();
    }
    
    private String calculatePath(String fixSlashes, String s) {
        for (s = this.fixSlashes(s); s.length() > 0 && s.charAt(0) == File.separatorChar; s = s.substring(1, s.length())) {}
        fixSlashes = this.fixSlashes(fixSlashes);
        if (fixSlashes.length() > 0 && fixSlashes.charAt(fixSlashes.length() - 1) == File.separatorChar) {
            return String.valueOf(fixSlashes) + s;
        }
        return String.valueOf(fixSlashes) + File.separatorChar + s;
    }
    
    private static native byte[][] rootsImpl();
    
    private static native boolean isCaseSensitiveImpl();
    
    public static File[] listRoots() {
        final byte[][] rootsImpl = rootsImpl();
        if (rootsImpl == null) {
            return new File[0];
        }
        final File[] array = new File[rootsImpl.length];
        for (int i = 0; i < rootsImpl.length; ++i) {
            array[i] = new File(Util.toString(rootsImpl[i]));
        }
        return array;
    }
    
    private String fixSlashes(final String s) {
        int n = 1;
        final int length = s.length();
        int n2 = 0;
        if (File.separatorChar == '/') {
            n = 0;
        }
        else if (length > 2 && s.charAt(1) == ':') {
            n = 2;
        }
        int n3 = 0;
        final char[] charArray = s.toCharArray();
        for (int i = 0; i < length; ++i) {
            final char c = charArray[i];
            if (c == '\\' || c == '/') {
                if ((n3 != 0 && i == n) || n3 == 0) {
                    charArray[n2++] = File.separatorChar;
                    n3 = 1;
                }
            }
            else {
                if (c == ':' && n > 0 && (n2 == 2 || (n2 == 3 && charArray[1] == File.separatorChar)) && charArray[0] == File.separatorChar) {
                    charArray[0] = charArray[n2 - 1];
                    n2 = 1;
                    n = 2;
                }
                charArray[n2++] = c;
                n3 = 0;
            }
        }
        if (n3 != 0 && (n2 > n + 1 || (n2 == 2 && charArray[0] != File.separatorChar))) {
            --n2;
        }
        final String s2 = new String(charArray, 0, n2);
        if (!s2.equals(s)) {
            return s2;
        }
        return s;
    }
    
    public boolean canRead() {
        final SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkRead(this.path);
        }
        return this.exists() && !this.isWriteOnlyImpl(this.properPath(true));
    }
    
    public boolean canWrite() {
        final SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkWrite(this.path);
        }
        boolean existsImpl = false;
        if (this.path.length() > 0) {
            existsImpl = this.existsImpl(this.properPath(true));
        }
        return existsImpl && !this.isReadOnlyImpl(this.properPath(true));
    }
    
    public int compareTo(final Object o) {
        if (this.getClass() == o.getClass()) {
            return this.getPath().compareTo(((File)o).getPath());
        }
        throw new ClassCastException(Msg.getString("K0069"));
    }
    
    public int compareTo(final File file) {
        if (File.caseSensitive) {
            return this.getPath().compareTo(file.getPath());
        }
        return this.getPath().compareToIgnoreCase(file.getPath());
    }
    
    public boolean delete() {
        final SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkDelete(this.path);
        }
        boolean directoryImpl = false;
        if (this.path.length() > 0) {
            directoryImpl = this.isDirectoryImpl(this.properPath(true));
        }
        return directoryImpl ? this.deleteDirImpl(this.properPath(true)) : this.deleteFileImpl(this.properPath(true));
    }
    
    private native boolean deleteDirImpl(final byte[] p0);
    
    private native boolean deleteFileImpl(final byte[] p0);
    
    public void deleteOnExit() {
        final SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkDelete(this.path);
        }
        DeleteOnExit.addFile(Util.toString(this.properPath(true)));
    }
    
    public boolean equals(final Object o) {
        if (!(o instanceof File)) {
            return false;
        }
        if (!File.caseSensitive) {
            return this.path.equalsIgnoreCase(((File)o).getPath());
        }
        return this.path.equals(((File)o).getPath());
    }
    
    public boolean exists() {
        if (this.path.length() == 0) {
            return false;
        }
        final SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkRead(this.path);
        }
        return this.existsImpl(this.properPath(true));
    }
    
    private native boolean existsImpl(final byte[] p0);
    
   	public String getAbsolutePath() {
   		byte[] absolute = properPath(false);
   		return com.ibm.oti.util.Util.toString(absolute);
   	}
    
    public File getAbsoluteFile() {
        return new File(this.getAbsolutePath());
    }
    
   	public String getCanonicalPath() throws IOException {
   		byte[] result = properPath(false);
   
   		boolean exists = false;
   		byte[] pathBytes = result;
   		do {
   			byte[] linkBytes = getLinkImpl(pathBytes);
   			if (linkBytes == pathBytes)
   				break;
   			if (linkBytes[0] == separatorChar) {
   				pathBytes = linkBytes;
   			} else {
   				int index = pathBytes.length - 1;
   				while (pathBytes[index] != separatorChar)
   					index--;
   				byte[] temp = new byte[index + 1 + linkBytes.length];
   				System.arraycopy(pathBytes, 0, temp, 0, index + 1);
   				System.arraycopy(linkBytes, 0, temp, index + 1,
   						linkBytes.length);
   				pathBytes = temp;
   			}
   			exists = existsImpl(pathBytes);
   		} while (exists);
   		if (exists)
   			result = pathBytes;
   
   		int numSeparators = 1;
   		for (int i = 0; i < result.length; i++)
   			if (result[i] == separatorChar)
   				numSeparators++;
   		int sepLocations[] = new int[numSeparators];
   		int rootLoc = 0;
   		if (separatorChar != '/')
   			if (result[0] == '\\')
   				rootLoc = (result.length > 1 && result[1] == '\\') ? 1 : 0;
   			else
   				rootLoc = 2; // skip drive i.e. c:
   		byte newResult[] = new byte[result.length + 1];
   		int newLength = 0, lastSlash = 0, foundDots = 0;
   		sepLocations[lastSlash] = rootLoc;
   		for (int i = 0; i <= result.length; i++) {
   			if (i < rootLoc)
   				newResult[newLength++] = result[i];
   			else {
   				if (i == result.length || result[i] == separatorChar) {
   					if (i == result.length && foundDots == 0)
   						break;
   					if (foundDots == 1) {
   						/* Don't write anything, just reset and continue */
   						foundDots = 0;
   						continue;
   					}
   					if (foundDots > 1) {
   						/* Go back N levels */
   						lastSlash = lastSlash > (foundDots - 1) ? lastSlash
   								- (foundDots - 1) : 0;
   						newLength = sepLocations[lastSlash] + 1;
   						foundDots = 0;
   						continue;
   					}
   					sepLocations[++lastSlash] = newLength;
   					newResult[newLength++] = (byte) separatorChar;
   					continue;
   				}
   				if (result[i] == '.') {
   					foundDots++;
   					continue;
   				}
   				/* Found some dots within text, write them out */
   				if (foundDots > 0)
   					for (int j = 0; j < foundDots; j++)
   						newResult[newLength++] = (byte) '.';
   				newResult[newLength++] = result[i];
   				foundDots = 0;
   			}
   		}
   		// remove trailing slash
   		if (newLength > (rootLoc + 1)
   				&& newResult[newLength - 1] == separatorChar)
   			newLength--;
   		newResult[newLength] = 0;
   		newResult = getCanonImpl(newResult);
   		newLength = newResult.length;
   		return com.ibm.oti.util.Util.toString(newResult, 0, newLength);
   	}
    
    public File getCanonicalFile() throws IOException {
        return new File(this.getCanonicalPath());
    }
    
    private native byte[] getCanonImpl(final byte[] p0);
    
    public String getName() {
        final int lastIndex = this.path.lastIndexOf(File.separator);
        return (lastIndex < 0) ? this.path : this.path.substring(lastIndex + 1, this.path.length());
    }
    
    public String getParent() {
        final int length = this.path.length();
        int n = 0;
        if (File.separatorChar == '\\' && length > 2 && this.path.charAt(1) == ':') {
            n = 2;
        }
        int lastIndex = this.path.lastIndexOf(File.separatorChar);
        if (lastIndex == -1 && n > 0) {
            lastIndex = 2;
        }
        if (lastIndex == -1 || this.path.charAt(length - 1) == File.separatorChar) {
            return null;
        }
        if (this.path.indexOf(File.separatorChar) == lastIndex && this.path.charAt(n) == File.separatorChar) {
            return this.path.substring(0, lastIndex + 1);
        }
        return this.path.substring(0, lastIndex);
    }
    
    public File getParentFile() {
        final String parent = this.getParent();
        if (parent == null) {
            return null;
        }
        return new File(parent);
    }
    
    public String getPath() {
        return this.path;
    }
    
    public int hashCode() {
        if (File.caseSensitive) {
            return this.path.hashCode() ^ 0x12D591;
        }
        return this.path.toLowerCase().hashCode() ^ 0x12D591;
    }
    
    public boolean isAbsolute() {
        return this.isAbsoluteImpl(Util.getBytes(this.path));
    }
    
    private native boolean isAbsoluteImpl(final byte[] p0);
    
    public boolean isDirectory() {
        if (this.path.length() == 0) {
            return false;
        }
        final SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkRead(this.path);
        }
        return this.isDirectoryImpl(this.properPath(true));
    }
    
    private native boolean isDirectoryImpl(final byte[] p0);
    
    public boolean isFile() {
        if (this.path.length() == 0) {
            return false;
        }
        final SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkRead(this.path);
        }
        return this.isFileImpl(this.properPath(true));
    }
    
    private native boolean isFileImpl(final byte[] p0);
    
    public boolean isHidden() {
        if (this.path.length() == 0) {
            return false;
        }
        final SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkRead(this.path);
        }
        return this.isHiddenImpl(this.properPath(true));
    }
    
    private native boolean isHiddenImpl(final byte[] p0);
    
    private native boolean isReadOnlyImpl(final byte[] p0);
    
    private native boolean isWriteOnlyImpl(final byte[] p0);
    
    private native byte[] getLinkImpl(final byte[] p0);
    
    public long lastModified() {
        final SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkRead(this.path);
        }
        final long lastModifiedImpl = this.lastModifiedImpl(this.properPath(true));
        if (lastModifiedImpl == -1L || lastModifiedImpl == 0L) {
            return 0L;
        }
        return lastModifiedImpl * 1000L;
    }
    
    private native long lastModifiedImpl(final byte[] p0);
    
    public boolean setLastModified(final long n) {
        if (n >= 0L) {
            final SecurityManager securityManager = System.getSecurityManager();
            if (securityManager != null) {
                securityManager.checkWrite(this.path);
            }
            return this.setLastModifiedImpl(this.properPath(true), n);
        }
        throw new IllegalArgumentException(Msg.getString("K006a"));
    }
    
    private native boolean setLastModifiedImpl(final byte[] p0, final long p1);
    
    public boolean setReadOnly() {
        final SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkWrite(this.path);
        }
        return this.setReadOnlyImpl(this.properPath(true));
    }
    
    private native boolean setReadOnlyImpl(final byte[] p0);
    
    public long length() {
        final SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkRead(this.path);
        }
        return this.lengthImpl(this.properPath(true));
    }
    
    private native long lengthImpl(final byte[] p0);
    
    public String[] list() {
        final SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkRead(this.path);
        }
        if (!this.isDirectory()) {
            return null;
        }
        final byte[][] listImpl = listImpl(this.properPath(true));
        if (listImpl == null) {
            return new String[0];
        }
        final String[] array = new String[listImpl.length];
        for (int i = 0; i < listImpl.length; ++i) {
            array[i] = Util.toString(listImpl[i]);
        }
        return array;
    }
    
    public File[] listFiles() {
        final String[] list = this.list();
        if (list == null) {
            return null;
        }
        final int length = list.length;
        final File[] array = new File[length];
        for (int i = 0; i < length; ++i) {
            array[i] = new File(this, list[i]);
        }
        return array;
    }
    
    public File[] listFiles(final FilenameFilter filenameFilter) {
        final String[] list = this.list(filenameFilter);
        if (list == null) {
            return null;
        }
        final int length = list.length;
        final File[] array = new File[length];
        for (int i = 0; i < length; ++i) {
            array[i] = new File(this, list[i]);
        }
        return array;
    }
    
    public File[] listFiles(final FileFilter fileFilter) {
        final SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkRead(this.path);
        }
        if (!this.isDirectory()) {
            return null;
        }
        final byte[][] listImpl = listImpl(this.properPath(true));
        if (listImpl == null) {
            return new File[0];
        }
        final Vector vector = new Vector();
        for (int i = 0; i < listImpl.length; ++i) {
            final File file = new File(this, Util.toString(listImpl[i]));
            if (fileFilter == null || fileFilter.accept(file)) {
                vector.addElement(file);
            }
        }
        final File[] array = new File[vector.size()];
        vector.copyInto(array);
        return array;
    }
    
    public String[] list(final FilenameFilter filenameFilter) {
        final SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkRead(this.path);
        }
        if (!this.isDirectory()) {
            return null;
        }
        final byte[][] listImpl = listImpl(this.properPath(true));
        if (listImpl == null) {
            return new String[0];
        }
        final Vector vector = new Vector();
        for (int i = 0; i < listImpl.length; ++i) {
            final String string = Util.toString(listImpl[i]);
            if (filenameFilter == null || filenameFilter.accept(this, string)) {
                vector.addElement(string);
            }
        }
        final String[] array = new String[vector.size()];
        vector.copyInto(array);
        return array;
    }
    
    private static synchronized native byte[][] listImpl(final byte[] p0);
    
    public boolean mkdir() {
        final SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkWrite(this.path);
        }
        return this.mkdirImpl(this.properPath(true));
    }
    
    private native boolean mkdirImpl(final byte[] p0);
    
    public boolean mkdirs() {
        if (this.exists()) {
            return false;
        }
        if (this.mkdir()) {
            return true;
        }
        final String parent = this.getParent();
        return parent != null && new File(parent).mkdirs() && this.mkdir();
    }
    
    public boolean createNewFile() throws IOException {
        final SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkWrite(this.path);
        }
        switch (this.newFileImpl(this.properPath(true))) {
            case 0: {
                return true;
            }
            case 1: {
                return false;
            }
            case 3: {
                throw new IOException(Msg.getString("K01c1"));
            }
            default: {
                throw new IOException(Msg.getString("K01c2", this.path));
            }
        }
    }
    
    private native int newFileImpl(final byte[] p0);
    
    public static File createTempFile(final String s, final String s2) throws IOException {
        return createTempFile(s, s2, null);
    }
    
    public static File createTempFile(final String s, final String s2, final File file) throws IOException {
        if (s == null) {
            throw new NullPointerException();
        }
        if (s.length() >= 3) {
            final String s3 = (s2 == null) ? ".tmp" : s2;
            final String s4 = (String)AccessController.doPrivileged(new PriviAction("java.io.tmpdir", "."));
            final File file2 = (file == null) ? new File(s4) : file;
            File genTempFile;
            do {
                genTempFile = genTempFile(s, s3, file2);
            } while (!genTempFile.createNewFile());
            return genTempFile;
        }
        throw new IllegalArgumentException(Msg.getString("K006b"));
    }
    
    private static File genTempFile(final String s, final String s2, final File file) {
        if (File.counter == 0) {
            File.counter = (new Random().nextInt() / 65535 & 0xFFFF) + 10000;
        }
        final StringBuffer sb = new StringBuffer();
        sb.append(s);
        sb.append(File.counter++);
        sb.append(s2);
        return new File(file, sb.toString());
    }
    
    byte[] properPath(final boolean b) {
        if (this.properPath != null) {
            return this.properPath;
        }
        final byte[] bytes = Util.getBytes(this.path);
        if (this.isAbsoluteImpl(bytes)) {
            return this.properPath = bytes;
        }
        String property;
        if (b) {
            property = (String)AccessController.doPrivileged(new PriviAction("user.dir"));
        }
        else {
            property = System.getProperty("user.dir");
        }
        final byte[] properPathImpl = properPathImpl(bytes);
        this.properPath = properPathImpl;
        if (properPathImpl != null) {
            return this.properPath;
        }
        if (this.path.length() == 0) {
            return this.properPath = Util.getBytes(property);
        }
        final int length = property.length();
        if (this.path.charAt(0) == '\\') {
            if (length > 1 && property.charAt(1) == ':') {
                return this.properPath = Util.getBytes(String.valueOf(property.substring(0, 2)) + this.path);
            }
            if (length > 0 && property.charAt(length - 1) == File.separatorChar) {
                return this.properPath = Util.getBytes(String.valueOf(property) + this.path.substring(1));
            }
            return this.properPath = Util.getBytes(String.valueOf(property) + this.path);
        }
        else {
            if (length > 0 && property.charAt(length - 1) == File.separatorChar) {
                return this.properPath = Util.getBytes(String.valueOf(property) + this.path);
            }
            return this.properPath = Util.getBytes(String.valueOf(property) + File.separator + this.path);
        }
    }
    
    private static native byte[] properPathImpl(final byte[] p0);
    
    public boolean renameTo(final File file) {
        final SecurityManager securityManager = System.getSecurityManager();
        if (securityManager != null) {
            securityManager.checkWrite(this.path);
            securityManager.checkWrite(file.path);
        }
        return this.renameToImpl(this.properPath(true), file.properPath(true));
    }
    
    private native boolean renameToImpl(final byte[] p0, final byte[] p1);
    
    public String toString() {
        return this.path.toString();
    }
    
    public URL toURL() throws MalformedURLException {
        final String absoluteName = this.getAbsoluteName();
        if (!absoluteName.startsWith("/")) {
            return new URL("file", "", -1, new StringBuffer(absoluteName.length() + 1).append('/').append(absoluteName).toString(), null);
        }
        if (absoluteName.startsWith("//")) {
            return new URL("file:" + absoluteName);
        }
        return new URL("file", "", -1, absoluteName, null);
    }
    
    private String getAbsoluteName() {
        String s = this.getAbsolutePath();
        if (this.isDirectory() && s.charAt(s.length() - 1) != File.separatorChar) {
            s = new StringBuffer(s.length() + 1).append(s).append('/').toString();
        }
        if (File.separatorChar != '/') {
            s = s.replace(File.separatorChar, '/');
        }
        return s;
    }
    
    private void writeObject(final ObjectOutputStream objectOutputStream) throws IOException {
        objectOutputStream.defaultWriteObject();
        objectOutputStream.writeChar(File.separatorChar);
    }
    
   	private void readObject(ObjectInputStream stream) throws IOException,
   			ClassNotFoundException {
   		stream.defaultReadObject();
   		char inSeparator = stream.readChar();
   		path = path.replace(inSeparator, separatorChar);
   	}
}

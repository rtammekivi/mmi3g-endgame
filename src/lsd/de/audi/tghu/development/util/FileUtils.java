// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.development.util;

import java.io.OutputStream;
import java.io.Writer;
import java.text.StringCharacterIterator;
import java.io.Reader;
import java.io.BufferedReader;
import java.io.FileReader;
import java.io.InputStream;
import java.io.BufferedInputStream;
import java.io.FileInputStream;
import java.io.IOException;
import java.text.DecimalFormat;
import java.util.Stack;
import java.util.StringTokenizer;
import java.net.MalformedURLException;
import java.net.URL;
import java.io.File;
import java.util.Random;
import de.audi.tghu.development.util.IErrorTypeDelegate;
import java.util.Vector;

public class FileUtils
{
    private static final FileUtils PRIMARY_INSTANCE;
    private static final String PATH_SEP;
    private static boolean onDos;
    private static Random rand;
    private static final int BUF_SIZE = 8192;
    private static boolean[] isSpecial;
    private static char[] escapedChar1;
    private static char[] escapedChar2;
    private IErrorTypeDelegate errorDelegator;
    
    public static FileUtils newFileUtils(final IErrorTypeDelegate errorTypeDelegate) {
        return new FileUtils(errorTypeDelegate);
    }
    
    public static FileUtils getFileUtils() {
        return FileUtils.PRIMARY_INSTANCE;
    }
    
    protected FileUtils(final IErrorTypeDelegate errorDelegator) {
        this.errorDelegator = errorDelegator;
    }
    
    public URL getFileURL(final File file) throws MalformedURLException {
        return new URL(this.toURI(file.getAbsolutePath()));
    }
    
    public void setFileLastModified(final File file, final long n) {
        file.setLastModified((n < 0L) ? System.currentTimeMillis() : n);
    }
    
    public File resolveFile(File file, String string) {
        if (FileUtils.isAbsolutePath(string = string.replace('/', File.separatorChar).replace('\\', File.separatorChar))) {
            return this.normalize(string);
        }
        if (file == null) {
            return new File(string);
        }
        File file2 = new File(file.getAbsolutePath());
        StringTokenizer stringTokenizer = new StringTokenizer(string, File.separator);
        String string2;
        while (stringTokenizer.hasMoreTokens()) {
            string2 = stringTokenizer.nextToken();
            if (string2.equals("..")) {
                if ((file2 = file2.getParentFile()) == null) {
                    String string3 = "The file or path you specified (" + string + ") is invalid relative to " + file.getPath();
                    throw this.createUserRuntimeException(string3);
                }
            }
            else if (string2.equals(".")) {
            }
            else {
                file2 = new File(file2, string2);
            }
        }
        return new File(file2.getAbsolutePath());
    }
    
    public static boolean isAbsolutePath(String string) {
        if (string.startsWith(File.separator)) {
            return true;
        }
        if (onDos && string.length() >= 2 && Character.isLetter(string.charAt(0)) && string.charAt(1) == ':') {
            return true;
        }
        return false;
    }
    
    public File normalize(String s) {
        final String s2 = s;
        s = s.replace('/', File.separatorChar).replace('\\', File.separatorChar);
        final int index = s.indexOf(":");
        if (!isAbsolutePath(s)) {
            String msg = s + " is not an absolute path";
            throw this.createUserRuntimeException(msg);
        }
        boolean b = false;
        String s3 = null;
        if (FileUtils.onDos && s.length() >= 2 && Character.isLetter(s.charAt(0)) && s.charAt(1) == ':') {
            b = true;
            final char[] charArray = s.replace('/', '\\').toCharArray();
            final StringBuffer sb = new StringBuffer();
            for (int i = 0; i < index; ++i) {
                sb.append(Character.toUpperCase(charArray[i]));
            }
            sb.append(':');
            if (index + 1 < s.length()) {
                sb.append(File.separatorChar);
            }
            s3 = sb.toString();
            final StringBuffer sb2 = new StringBuffer();
            for (int i = index + 1; i < charArray.length; ++i) {
                if (charArray[i] != '\\' || (charArray[i] == '\\' && charArray[i - 1] != '\\')) {
                    sb2.append(charArray[i]);
                }
            }
            s = sb2.toString().replace('\\', File.separatorChar);
        }
        else {
            if (s.length() == 1) {
                s3 = File.separator;
                s = "";
            }
            else if (s.charAt(1) == File.separatorChar) {
                s3 = File.separator + File.separator;
                s = s.substring(2);
            }
            else {
                s3 = File.separator;
                s = s.substring(1);
            }
        }
        final Stack stack = new Stack();
        stack.push(s3);
        final StringTokenizer stringTokenizer = new StringTokenizer(s, File.separator);
        {
            String nextToken;
            while (stringTokenizer.hasMoreTokens()) {
                nextToken = stringTokenizer.nextToken();
                if (".".equals(nextToken)) {
                    continue;
                }
                else if ("..".equals(nextToken)) {
                    if (stack.size() < 2) {
                        throw this.createUserRuntimeException("Cannot resolve path " + s2);
                    }
                    else {
                        stack.pop();
                    }
                }
                else {
                    stack.push(nextToken);
                }
            }
        }
        final StringBuffer sb3 = new StringBuffer();
        for (int i = 0; i < stack.size(); ++i) {
            if (i > 1) {
                sb3.append(File.separatorChar);
            }
            sb3.append(stack.elementAt(i));
        }
        s = sb3.toString();
        if (b) {
            s = s.replace('/', '\\');
        }
        return new File(s);
    }
    
    public String toVMSPath(File file) {
        String string5;
        String string = this.normalize(file.getAbsolutePath()).getPath();
        String string2 = file.getName();
        boolean bl = string.charAt(0) == File.separatorChar;
        boolean bl2 = file.isDirectory() && !string2.regionMatches(true, string2.length() - 4, ".DIR", 0, 4);
        String string3 = null;
        StringBuffer stringBuffer = null;
        String string4 = null;
        int n = 0;
        if (bl) {
            n = string.indexOf(File.separatorChar, 1);
            if (n == -1) {
                return string.substring(1) + ":[000000]";
            }
            string3 = string.substring(1, n++);
        }
        if (bl2) {
            stringBuffer = new StringBuffer(string.substring(n).replace(File.separatorChar, '.'));
        } else {
            int n2 = string.lastIndexOf(File.separatorChar, string.length());
            if (n2 == -1 || n2 < n) {
                string4 = string.substring(n);
            } else {
                stringBuffer = new StringBuffer(string.substring(n, n2).replace(File.separatorChar, '.'));
                n = n2 + 1;
                if (string.length() > n) {
                    string4 = string.substring(n);
                }
            }
        }
        if (!bl && stringBuffer != null) {
            stringBuffer.insert(0, '.');
        }
        string5 = (string3 != null ? string3 + ":" : "") + (stringBuffer != null ? "[" + stringBuffer + "]" : "") + (string4 != null ? string4 : "");
        return string5;
    }
    
    public File createTempFile(final String s, final String s2, final File file) {
        File file2 = null;
        final String s3 = (file == null) ? System.getProperty("java.io.tmpdir") : file.getPath();
        final DecimalFormat decimalFormat = new DecimalFormat("#####");
        synchronized (FileUtils.rand) {
            do {
                file2 = new File(s3, s + decimalFormat.format(Math.abs(FileUtils.rand.nextInt())) + s2);
            } while (file2.exists());
        }
        return file2;
    }
    
    public boolean contentEquals(final File file, final File file2) throws IOException {
        return this.contentEquals(file, file2, false);
    }
    
    public boolean contentEquals(File file, File file2, boolean bl) throws IOException {
        if (file.exists() != file2.exists()) {
            return false;
        }
        if (!file.exists()) {
            return true;
        }
        if (file.isDirectory() || file2.isDirectory()) {
            return false;
        }
        if (this.fileNameEquals(file, file2)) {
            return true;
        }
        return bl ? this.textEquals(file, file2) : this.binaryEquals(file, file2);
    }
    
    private boolean binaryEquals(final File file, final File file2) throws IOException {
        if (file.length() != file2.length()) {
            return false;
        }
        InputStream inputStream = null;
        InputStream inputStream2 = null;
        try {
            inputStream = new BufferedInputStream(new FileInputStream(file));
            inputStream2 = new BufferedInputStream(new FileInputStream(file2));
            int i = inputStream.read();
            while (i != -1) {
                if (i != inputStream2.read()) {
                    return false;
                }
                i = inputStream.read();
            }
            if (inputStream2.read() != -1) {
                return false;
            }
            return true;
        }
        finally {
            close(inputStream);
            close(inputStream2);
        }
    }
    
    private boolean textEquals(final File file, final File file2) throws IOException {
        BufferedReader bufferedReader = null;
        BufferedReader bufferedReader2 = null;
        try {
            bufferedReader = new BufferedReader(new FileReader(file));
            bufferedReader2 = new BufferedReader(new FileReader(file2));
            String s = bufferedReader.readLine();
            while (s != null) {
                if (!s.equals(bufferedReader2.readLine())) {
                    return false;
                }
                s = bufferedReader.readLine();
            }
            if (bufferedReader2.readLine() != null) {
                return false;
            }
            return true;
        }
        finally {
            close(bufferedReader);
            close(bufferedReader2);
        }
    }
    
    public File getParentFile(final File file) {
        return (file == null) ? null : file.getParentFile();
    }
    
    public static final String readFully(final Reader reader) throws IOException {
        return readFully(reader, 8192);
    }
    
    public static final String readFully(final Reader reader, final int n) throws IOException {
        if (n <= 0) {
            throw new IllegalArgumentException("Buffer size must be greater than 0");
        }
        final char[] array = new char[n];
        int i = 0;
        StringBuffer sb = null;
        while (i != -1) {
            i = reader.read(array);
            if (i > 0) {
                sb = ((sb == null) ? new StringBuffer() : sb);
                sb.append(new String(array, 0, i));
            }
        }
        return (sb == null) ? null : sb.toString();
    }
    
    public boolean createNewFile(final File file) throws IOException {
        return file.createNewFile();
    }
    
    public boolean createNewFile(final File file, final boolean b) throws IOException {
        final File parentFile = file.getParentFile();
        if (b && !parentFile.exists()) {
            parentFile.mkdirs();
        }
        return file.createNewFile();
    }
    
    public boolean isSymbolicLink(File parentFile, String name) throws IOException {
        if (parentFile == null) {
            final File file = new File(name);
            parentFile = file.getParentFile();
            name = file.getName();
        }
        final File file2 = new File(parentFile.getCanonicalPath(), name);
        return !file2.getAbsolutePath().equals(file2.getCanonicalPath());
    }
    
    public String removeLeadingPath(final File file, final File file2) {
        String s = this.normalize(file.getAbsolutePath()).getAbsolutePath();
        final String absolutePath = this.normalize(file2.getAbsolutePath()).getAbsolutePath();
        if (s.equals(absolutePath)) {
            return "";
        }
        if (!s.endsWith(File.separator)) {
            s += File.separator;
        }
        return absolutePath.startsWith(s) ? absolutePath.substring(s.length()) : absolutePath;
    }
    
    public String toURI(String s) {
        final boolean directory = new File(s).isDirectory();
        final StringBuffer sb = new StringBuffer("file:");
        try {
            s = this.normalize(s).getAbsolutePath();
            sb.append("//");
            if (!s.startsWith(File.separator)) {
                sb.append("/");
            }
        }
        catch (final RuntimeException ex) {}
        s = s.replace('\\', '/');
        final java.text.CharacterIterator stringCharacterIterator = new StringCharacterIterator(s);
        for (char c = stringCharacterIterator.first(); c != '\uffff'; c = stringCharacterIterator.next()) {
            if (c < '\u0100' && FileUtils.isSpecial[c]) {
                sb.append('%');
                sb.append(FileUtils.escapedChar1[c]);
                sb.append(FileUtils.escapedChar2[c]);
            }
            else {
                sb.append(c);
            }
        }
        if (directory && !s.endsWith("/")) {
            sb.append('/');
        }
        return sb.toString();
    }
    
    public boolean fileNameEquals(final File file, final File file2) {
        return this.normalize(file.getAbsolutePath()).equals(this.normalize(file2.getAbsolutePath()));
    }
    
    public static void close(final Writer writer) {
        if (writer != null) {
            try {
                writer.close();
            }
            catch (final IOException ex) {}
        }
    }
    
    public static void close(final Reader reader) {
        if (reader != null) {
            try {
                reader.close();
            }
            catch (final IOException ex) {}
        }
    }
    
    public static void close(final OutputStream outputStream) {
        if (outputStream != null) {
            try {
                outputStream.close();
            }
            catch (final IOException ex) {}
        }
    }
    
    public static void close(final InputStream inputStream) {
        if (inputStream != null) {
            try {
                inputStream.close();
            }
            catch (final IOException ex) {}
        }
    }
    
    public static void delete(final File file) {
        if (file != null) {
            file.delete();
        }
    }
    
    protected RuntimeException createUserRuntimeException(final String s) {
        if (this.errorDelegator != null) {
            return this.errorDelegator.createRuntimeException(s);
        }
        return new IllegalStateException(s);
    }
    
    static {
        PRIMARY_INSTANCE = new FileUtils(null);
        PATH_SEP = System.getProperty("path.separator");
        FileUtils.onDos = FileUtils.PATH_SEP.equals(";");
        FileUtils.rand = new Random(System.currentTimeMillis() + Runtime.getRuntime().freeMemory());
        FileUtils.isSpecial = new boolean[256];
        FileUtils.escapedChar1 = new char[256];
        FileUtils.escapedChar2 = new char[256];
        for (int i = 0; i <= 32; ++i) {
            FileUtils.isSpecial[i] = true;
            FileUtils.escapedChar1[i] = Character.forDigit(i >> 4, 16);
            FileUtils.escapedChar2[i] = Character.forDigit(i & 0xF, 16);
        }
        FileUtils.isSpecial[127] = true;
        FileUtils.escapedChar1[127] = '7';
        FileUtils.escapedChar2[127] = 'F';
        final char[] array = { '<', '>', '#', '%', '\"', '{', '}', '|', '\\', '^', '~', '[', ']', '`' };
        final int length = array.length;
        char c;
        for (int j = 0; j < length; ++j) {
            c = array[j];
            FileUtils.isSpecial[c] = true;
            FileUtils.escapedChar1[c] = Character.forDigit(c >> 4, 16);
            FileUtils.escapedChar2[c] = Character.forDigit(c & '\u000f', 16);
        }
    }
}

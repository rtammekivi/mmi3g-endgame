// 
// Decompiled by Procyon v0.6.0
// 

package java.util;

import java.io.ObjectInputStream;
import java.io.ObjectOutputStream;
import java.security.Permission;
import com.ibm.oti.locale.Language;
import com.ibm.oti.locale.Country;
import java.security.AccessController;
import java.security.PrivilegedAction;
import com.ibm.oti.util.PriviAction;
import java.util.zip.ZipEntry;
import java.util.zip.ZipFile;
import java.io.IOException;
import com.ibm.oti.vm.JxeUtil;
import java.io.File;
import java.io.FilenameFilter;
import java.io.ObjectStreamField;
import java.io.Serializable;

public final class Locale implements Cloneable, Serializable
{
    private static final long serialVersionUID = 9149081749638150636L;
    private transient String countryCode;
    private transient String languageCode;
    private transient String variantCode;
    private static Locale[] availableLocales;
    private static Locale defaultLocale;
    public static final Locale CANADA;
    public static final Locale CANADA_FRENCH;
    public static final Locale CHINA;
    public static final Locale CHINESE;
    public static final Locale ENGLISH;
    public static final Locale FRANCE;
    public static final Locale FRENCH;
    public static final Locale GERMAN;
    public static final Locale GERMANY;
    public static final Locale ITALIAN;
    public static final Locale ITALY;
    public static final Locale JAPAN;
    public static final Locale JAPANESE;
    public static final Locale KOREA;
    public static final Locale KOREAN;
    public static final Locale PRC;
    public static final Locale SIMPLIFIED_CHINESE;
    public static final Locale TAIWAN;
    public static final Locale TRADITIONAL_CHINESE;
    public static final Locale UK;
    public static final Locale US;
    private static final PropertyPermission setLocalePermission;
    private static final ObjectStreamField[] serialPersistentFields;
    
    static {
        defaultLocale = new Locale();
        CANADA = new Locale("en", "CA");
        CANADA_FRENCH = new Locale("fr", "CA");
        CHINA = new Locale("zh", "CN");
        CHINESE = new Locale("zh", "");
        ENGLISH = new Locale("en", "");
        FRANCE = new Locale("fr", "FR");
        FRENCH = new Locale("fr", "");
        GERMAN = new Locale("de", "");
        GERMANY = new Locale("de", "DE");
        ITALIAN = new Locale("it", "");
        ITALY = new Locale("it", "IT");
        JAPAN = new Locale("ja", "JP");
        JAPANESE = new Locale("ja", "");
        KOREA = new Locale("ko", "KR");
        KOREAN = new Locale("ko", "");
        PRC = new Locale("zh", "CN");
        SIMPLIFIED_CHINESE = new Locale("zh", "CN");
        TAIWAN = new Locale("zh", "TW");
        TRADITIONAL_CHINESE = new Locale("zh", "TW");
        UK = new Locale("en", "GB");
        US = new Locale("en", "US");
        setLocalePermission = new PropertyPermission("user.language", "write");
        String string = (String)AccessController.doPrivileged(new PriviAction("user.language", "en"));
        String string2 = (String)AccessController.doPrivileged(new PriviAction("user.region", "US"));
        String string3 = (String)AccessController.doPrivileged(new PriviAction("user.variant", ""));
        defaultLocale = new Locale(string, string2, string3);
        ObjectStreamField[] objectStreamFieldArray = new ObjectStreamField[4];
        objectStreamFieldArray[0] = new ObjectStreamField("country", String.class);
        objectStreamFieldArray[1] = new ObjectStreamField("hashcode", Integer.TYPE);
        objectStreamFieldArray[2] = new ObjectStreamField("language", String.class);
        objectStreamFieldArray[3] = new ObjectStreamField("variant", String.class);
        serialPersistentFields = objectStreamFieldArray;
    }
    
    private Locale() {
        this.languageCode = "en";
        this.countryCode = "US";
        this.variantCode = "";
    }
    
    public Locale(final String s, final String s2) {
        this(s, s2, "");
    }
    
    public Locale(final String s, final String s2, final String s3) {
        this.languageCode = s.toLowerCase();
        if (this.languageCode.equals("he")) {
            this.languageCode = "iw";
        }
        else if (this.languageCode.equals("id")) {
            this.languageCode = "in";
        }
        else if (this.languageCode.equals("yi")) {
            this.languageCode = "ji";
        }
        this.countryCode = s2.toUpperCase();
        this.variantCode = s3.toUpperCase();
    }
    
    public Object clone() {
        try {
            return super.clone();
        }
        catch (final CloneNotSupportedException ex) {
            return null;
        }
    }
    
    public boolean equals(final Object o) {
        if (o == this) {
            return true;
        }
        if (o instanceof Locale) {
            final Locale locale = (Locale)o;
            return this.languageCode.equals(locale.languageCode) && this.countryCode.equals(locale.countryCode) && this.variantCode.equals(locale.variantCode);
        }
        return false;
    }
    
    static Locale[] find(final String s) {
        final int lastIndex = s.lastIndexOf(47);
        final String substring = s.substring(0, lastIndex + 1);
        final FilenameFilter filenameFilter = new FilenameFilter() {
            private final /* synthetic */ String val$classPrefix = s.substring(lastIndex + 1, s.length());
            
            public boolean accept(final File file, final String s) {
                return s.startsWith(this.val$classPrefix);
            }
        };
        final Vector vector = new Vector();
        final StringTokenizer stringTokenizer = new StringTokenizer(System.getProperty("com.ibm.oti.system.class.path", ""), System.getProperty("path.separator", ";"));
        while (stringTokenizer.hasMoreTokens()) {
            final String nextToken = stringTokenizer.nextToken();
            final String[] classList = JxeUtil.getClassList(nextToken);
            if (classList != null && classList.length > 0) {
                for (int i = 0; i < classList.length; ++i) {
                    final String string = String.valueOf(classList[i]) + ".class";
                    if (string.startsWith(s)) {
                        vector.addElement(string);
                    }
                }
            }
            else {
                final File file = new File(nextToken);
                if (!file.exists()) {
                    continue;
                }
                if (file.isDirectory()) {
                    try {
                        final String canonicalPath;
                        final String s2 = canonicalPath = file.getCanonicalPath();
                        File file2;
                        if (canonicalPath.charAt(canonicalPath.length() - 1) == File.separatorChar) {
                            file2 = new File(String.valueOf(s2) + substring);
                        }
                        else {
                            file2 = new File(String.valueOf(s2) + File.separatorChar + substring);
                        }
                        if (!file2.isDirectory()) {
                            continue;
                        }
                        final String[] list = file2.list(filenameFilter);
                        for (int j = 0; j < list.length; ++j) {
                            vector.addElement(list[j]);
                        }
                    }
                    catch (final IOException ex) {}
                }
                else {
                    try {
                        final ZipFile zipFile = new ZipFile(file);
                        final Enumeration entries = zipFile.entries();
                        while (entries.hasMoreElements()) {
                            final String name = ((ZipEntry)entries.nextElement()).getName();
                            if (name.startsWith(s) && name.endsWith(".class")) {
                                vector.addElement(name);
                            }
                        }
                        zipFile.close();
                    }
                    catch (final IOException ex2) {}
                }
            }
        }
        final Locale[] array = new Locale[vector.size()];
        for (int k = 0; k < vector.size(); ++k) {
            final String s3 = (String)vector.elementAt(k);
            final String substring2 = s3.substring(0, s3.length() - 6);
            final int index = substring2.indexOf(95);
            final int index2 = substring2.indexOf(95, index + 1);
            if (index2 == -1) {
                array[k] = new Locale(substring2.substring(index + 1, substring2.length()), "");
            }
            else {
                final String substring3 = substring2.substring(index + 1, index2);
                int n = substring2.indexOf(95, index2 + 1);
                String substring4;
                if (n == -1) {
                    substring4 = "";
                    n = substring2.length();
                }
                else {
                    substring4 = substring2.substring(n + 1, substring2.length());
                }
                array[k] = new Locale(substring3, substring2.substring(index2 + 1, n), substring4);
            }
        }
        return array;
    }
    
    public static Locale[] getAvailableLocales() {
        if (Locale.availableLocales == null) {
            Locale.availableLocales = (Locale[])AccessController.doPrivileged(new PrivilegedAction() {
                public Object run() {
                    return Locale.find("com/ibm/oti/locale/Locale_");
                }
            });
        }
        return (Locale[])Locale.availableLocales.clone();
    }
    
    public String getCountry() {
        return this.countryCode;
    }
    
    public static Locale getDefault() {
        return Locale.defaultLocale;
    }
    
    public final String getDisplayCountry() {
        return this.getDisplayCountry(getDefault());
    }
    
    public String getDisplayCountry(final Locale locale) {
        if (this.countryCode.length() == 0) {
            return this.countryCode;
        }
        try {
            ResourceBundle resourceBundle = getBundle("Country", locale);
            final String s = (String)resourceBundle.handleGetObject(this.countryCode);
            if (s != null) {
                return s;
            }
            if (locale != getDefault()) {
                resourceBundle = getBundle("Country", getDefault());
            }
            return resourceBundle.getString(this.countryCode);
        }
        catch (final MissingResourceException ex) {
            return this.countryCode;
        }
    }
    
    public final String getDisplayLanguage() {
        return this.getDisplayLanguage(getDefault());
    }
    
    public String getDisplayLanguage(final Locale locale) {
        if (this.languageCode.length() == 0) {
            return this.languageCode;
        }
        try {
            ResourceBundle resourceBundle = getBundle("Language", locale);
            final String s = (String)resourceBundle.handleGetObject(this.languageCode);
            if (s != null) {
                return s;
            }
            if (locale != getDefault()) {
                resourceBundle = getBundle("Language", getDefault());
            }
            return resourceBundle.getString(this.languageCode);
        }
        catch (final MissingResourceException ex) {
            return this.languageCode;
        }
    }
    
    public final String getDisplayName() {
        return this.getDisplayName(getDefault());
    }
    
    public String getDisplayName(final Locale locale) {
        int n = 0;
        final StringBuffer sb = new StringBuffer();
        if (this.languageCode.length() > 0) {
            sb.append(this.getDisplayLanguage(locale));
            ++n;
        }
        if (this.countryCode.length() > 0) {
            if (n == 1) {
                sb.append(" (");
            }
            sb.append(this.getDisplayCountry(locale));
            ++n;
        }
        if (this.variantCode.length() > 0) {
            if (n == 1) {
                sb.append(" (");
            }
            else if (n == 2) {
                sb.append(",");
            }
            sb.append(this.getDisplayVariant(locale));
            ++n;
        }
        if (n > 1) {
            sb.append(")");
        }
        return sb.toString();
    }
    
    public final String getDisplayVariant() {
        return this.getDisplayVariant(getDefault());
    }
    
    public String getDisplayVariant(final Locale locale) {
        if (this.variantCode.length() == 0) {
            return this.variantCode;
        }
        ResourceBundle bundle;
        try {
            bundle = getBundle("Variant", locale);
        }
        catch (final MissingResourceException ex) {
            return this.variantCode.replace('_', ',');
        }
        final StringBuffer sb = new StringBuffer();
        final StringTokenizer stringTokenizer = new StringTokenizer(this.variantCode, "_");
        while (stringTokenizer.hasMoreTokens()) {
            final String nextToken = stringTokenizer.nextToken();
            String string;
            try {
                string = bundle.getString(nextToken);
            }
            catch (final MissingResourceException ex2) {
                string = nextToken;
            }
            sb.append(string);
            if (stringTokenizer.hasMoreTokens()) {
                sb.append(',');
            }
        }
        return sb.toString();
    }
    
    public String getISO3Country() throws MissingResourceException {
        if (this.countryCode.length() == 0) {
            return "";
        }
        return getBundle("ISO3Countries", this).getString(this.countryCode);
    }
    
    public String getISO3Language() throws MissingResourceException {
        if (this.languageCode.length() == 0) {
            return "";
        }
        return getBundle("ISO3Languages", this).getString(this.languageCode);
    }
    
    public static String[] getISOCountries() {
        final Country country = new Country();
        boolean b = false;
        try {
            country.getString("CS");
            b = true;
        }
        catch (final MissingResourceException ex) {}
        final Enumeration keys = country.getKeys();
        int size = ((ListResourceBundle)country).table.size();
        if (b) {
            --size;
        }
        final String[] array = new String[size];
        int n = 0;
        while (keys.hasMoreElements()) {
            final String s = (String)keys.nextElement();
            if (!s.equals("CS")) {
                array[n++] = s;
            }
        }
        return array;
    }
    
    public static String[] getISOLanguages() {
        final Language language = new Language();
        final Enumeration keys = language.getKeys();
        final String[] array = new String[((ListResourceBundle)language).table.size()];
        int n = 0;
        while (keys.hasMoreElements()) {
            array[n++] = (String)keys.nextElement();
        }
        return array;
    }
    
    public String getLanguage() {
        return this.languageCode;
    }
    
    public String getVariant() {
        return this.variantCode;
    }
    
    public synchronized int hashCode() {
        return this.countryCode.hashCode() + this.languageCode.hashCode() + this.variantCode.hashCode();
    }
    
    public static synchronized void setDefault(final Locale defaultLocale) {
        if (defaultLocale != null) {
            final SecurityManager securityManager = System.getSecurityManager();
            if (securityManager != null) {
                securityManager.checkPermission(Locale.setLocalePermission);
            }
            Locale.defaultLocale = defaultLocale;
            return;
        }
        throw new NullPointerException();
    }
    
    public final String toString() {
        final StringBuffer sb = new StringBuffer();
        sb.append(this.languageCode);
        if (this.countryCode.length() > 0) {
            sb.append('_');
            sb.append(this.countryCode);
        }
        if (this.variantCode.length() > 0 && sb.length() > 0) {
            if (this.countryCode.length() == 0) {
                sb.append("__");
            }
            else {
                sb.append('_');
            }
            sb.append(this.variantCode);
        }
        return sb.toString();
    }
    
    static ResourceBundle getBundle(final String s, final Locale locale) {
        return (ResourceBundle)AccessController.doPrivileged(new PrivilegedAction() {
            public Object run() {
                return ResourceBundle.getBundle("com.ibm.oti.locale." + s, locale);
            }
        });
    }
    
    private void writeObject(final ObjectOutputStream objectOutputStream) throws IOException {
        final ObjectOutputStream.PutField putFields = objectOutputStream.putFields();
        putFields.put("country", this.countryCode);
        putFields.put("hashcode", -1);
        putFields.put("language", this.languageCode);
        putFields.put("variant", this.variantCode);
        objectOutputStream.writeFields();
    }
    
    private void readObject(final ObjectInputStream objectInputStream) throws IOException, ClassNotFoundException {
        final ObjectInputStream.GetField fields = objectInputStream.readFields();
        this.countryCode = (String)fields.get("country", "");
        this.languageCode = (String)fields.get("language", "");
        this.variantCode = (String)fields.get("variant", "");
    }
}

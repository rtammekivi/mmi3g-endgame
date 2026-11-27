// 
// Decompiled by Procyon v0.6.0
// 

package java.util;

import java.io.IOException;
import java.security.AccessController;
import java.security.PrivilegedAction;
import java.io.InputStream;
import java.lang.reflect.InvocationTargetException;
import com.ibm.oti.vm.VM;
import java.lang.reflect.Method;

public abstract class ResourceBundle
{
    protected ResourceBundle parent;
    private Locale locale;
    private static ResourceBundle MISSING;
    private static ResourceBundle MISSINGBASE;
    private static Hashtable bootCache;
    private static Method getCacheMethod;
    
    static {
        ResourceBundle.MISSING = new MissingBundle();
        ResourceBundle.MISSINGBASE = new MissingBundle();
        ResourceBundle.bootCache = new Hashtable();
        ResourceBundle.getCacheMethod = initGetCacheMethod();
    }
    
    public static final ResourceBundle getBundle(final String s) throws MissingResourceException {
        return getBundleImpl(s, Locale.getDefault(), VM.callerClassLoader());
    }
    
    public static final ResourceBundle getBundle(final String s, final Locale locale) {
        return getBundleImpl(s, locale, VM.callerClassLoader());
    }
    
    public static ResourceBundle getBundle(final String s, final Locale locale, final ClassLoader classLoader) throws MissingResourceException {
        if (classLoader == null) {
            throw new NullPointerException();
        }
        if (s == null) {
            throw new NullPointerException();
        }
        if (!locale.equals(Locale.getDefault())) {
            final ResourceBundle handleGetBundle = handleGetBundle(s, "_" + locale, false, classLoader);
            if (handleGetBundle != null) {
                return handleGetBundle;
            }
        }
        final ResourceBundle handleGetBundle2 = handleGetBundle(s, "_" + Locale.getDefault(), true, classLoader);
        if (handleGetBundle2 != null) {
            return handleGetBundle2;
        }
        throw new MissingResourceException(null, s, "");
    }
    
    private static ResourceBundle getBundleImpl(final String s, final Locale locale, final ClassLoader classLoader) throws MissingResourceException {
        if (s == null) {
            throw new NullPointerException();
        }
        if (!locale.equals(Locale.getDefault())) {
            String s2 = locale.toString();
            if (s2.length() > 0) {
                s2 = "_" + s2;
            }
            final ResourceBundle handleGetBundle = handleGetBundle(s, s2, false, classLoader);
            if (handleGetBundle != null) {
                return handleGetBundle;
            }
        }
        String s3 = Locale.getDefault().toString();
        if (s3.length() > 0) {
            s3 = "_" + s3;
        }
        final ResourceBundle handleGetBundle2 = handleGetBundle(s, s3, true, classLoader);
        if (handleGetBundle2 != null) {
            return handleGetBundle2;
        }
        throw new MissingResourceException(null, s, "");
    }
    
    public abstract Enumeration getKeys();
    
    public Locale getLocale() {
        return this.locale;
    }
    
    public final Object getObject(final String s) throws MissingResourceException {
        ResourceBundle parent = this;
        ResourceBundle resourceBundle;
        do {
            final Object handleGetObject = parent.handleGetObject(s);
            if (handleGetObject != null) {
                return handleGetObject;
            }
            resourceBundle = parent;
            parent = parent.parent;
        } while (parent != null);
        throw new MissingResourceException(null, resourceBundle.getClass().getName(), s);
    }
    
    public final String getString(final String s) throws MissingResourceException {
        return (String)this.getObject(s);
    }
    
    public final String[] getStringArray(final String s) throws MissingResourceException {
        return (String[])this.getObject(s);
    }
    
    private static ResourceBundle handleGetBundle(final String s, final String s2, final boolean b, final ClassLoader classLoader) {
        Object o = null;
        final String string = String.valueOf(s) + s2;
        Hashtable bootCache = null;
        if (classLoader == null) {
            bootCache = ResourceBundle.bootCache;
        }
        else {
            try {
                bootCache = (Hashtable)ResourceBundle.getCacheMethod.invoke(classLoader, new Object[0]);
            }
            catch (final IllegalAccessException ex) {}
            catch (final InvocationTargetException ex2) {}
        }
        final ResourceBundle resourceBundle = (ResourceBundle)bootCache.get(string);
        if (resourceBundle != null) {
            if (resourceBundle == ResourceBundle.MISSINGBASE) {
                return null;
            }
            if (resourceBundle != ResourceBundle.MISSING) {
                return resourceBundle;
            }
            if (!b) {
                return null;
            }
            final String strip = strip(s2);
            if (strip == null) {
                return null;
            }
            return handleGetBundle(s, strip, b, classLoader);
        }
        else {
            try {
                o = Class.forName(string, true, classLoader).newInstance();
                ((ResourceBundle)o).setLocale(s2);
            }
            catch (final Exception ex3) {}
            catch (final LinkageError linkageError) {}
            if (o == null) {
                final InputStream inputStream = (InputStream)AccessController.doPrivileged(new PrivilegedAction() {
                    private final /* synthetic */ String val$fileName = string.replace('.', '/');
                    
                    public Object run() {
                        return (classLoader == null) ? ClassLoader.getSystemResourceAsStream(String.valueOf(this.val$fileName) + ".properties") : classLoader.getResourceAsStream(String.valueOf(this.val$fileName) + ".properties");
                    }
                });
                if (inputStream != null) {
                    try {
                        try {
                            o = new PropertyResourceBundle(inputStream);
                        }
                        finally {
                            inputStream.close();
                        }
                        inputStream.close();
                        ((ResourceBundle)o).setLocale(s2);
                    }
                    catch (final IOException ex4) {}
                }
            }
            final String strip2 = strip(s2);
            if (o != null) {
                if (strip2 != null) {
                    final ResourceBundle handleGetBundle = handleGetBundle(s, strip2, true, classLoader);
                    if (handleGetBundle != null) {
                        ((ResourceBundle)o).setParent(handleGetBundle);
                    }
                }
                bootCache.put(string, o);
                return (ResourceBundle)o;
            }
            if (strip2 != null && (b || strip2.length() > 0)) {
                final ResourceBundle handleGetBundle2 = handleGetBundle(s, strip2, b, classLoader);
                if (handleGetBundle2 != null) {
                    bootCache.put(string, handleGetBundle2);
                    return handleGetBundle2;
                }
            }
            bootCache.put(string, b ? ResourceBundle.MISSINGBASE : ResourceBundle.MISSING);
            return null;
        }
    }
    
    private static Method initGetCacheMethod() {
        return (Method)AccessController.doPrivileged(new PrivilegedAction() {
            public Object run() {
                try {
                    Class clazz$0 = java.lang.ClassLoader.class;
                    final Method declaredMethod = clazz$0.getDeclaredMethod("getBundleCache", new Class[0]);
                    declaredMethod.setAccessible(true);
                    return declaredMethod;
                }
                catch (final NoSuchMethodException ex2) {
                    return null;
                }
            }
        });
    }
    
    protected abstract Object handleGetObject(final String p0) throws MissingResourceException;
    
    protected void setParent(final ResourceBundle parent) {
        this.parent = parent;
    }
    
    private static String strip(final String s) {
        final int lastIndex = s.lastIndexOf(95);
        if (lastIndex != -1) {
            return s.substring(0, lastIndex);
        }
        return null;
    }
    
    private void setLocale(final String s) {
        String substring = "";
        String substring2 = "";
        String substring3 = "";
        if (s.length() > 1) {
            int n = s.indexOf(95, 1);
            if (n == -1) {
                n = s.length();
            }
            substring = s.substring(1, n);
            if (n + 1 < s.length()) {
                final int n2 = n;
                int n3 = s.indexOf(95, n + 1);
                if (n3 == -1) {
                    n3 = s.length();
                }
                substring2 = s.substring(n2 + 1, n3);
                if (n3 + 1 < s.length()) {
                    substring3 = s.substring(n3 + 1, s.length());
                }
            }
        }
        this.locale = new Locale(substring, substring2, substring3);
    }
    
    static class MissingBundle extends ResourceBundle
    {
        public Enumeration getKeys() {
            return null;
        }
        
        public Object handleGetObject(final String s) {
            return null;
        }
    }
}

// 
// Decompiled by Procyon v0.6.0
// 

package de.dreisoft.lsd;

import org.osgi.framework.Bundle;
import java.io.File;
import java.util.ResourceBundle;
import java.util.Locale;
import java.lang.reflect.InvocationTargetException;
import org.osgi.framework.BundleException;

public class LSD
{
    public static final boolean DEBUG = false;
    private static final String PROP_BUNDLES = "lsd.bundles";
    private static final String RESOURCE_FILE = "resources/bundles";
    
    private static ClassLoader getResourceClassLoader(final Object o) {
        return (o.getClass().getClassLoader() != null) ? o.getClass().getClassLoader() : ClassLoader.getSystemClassLoader();
    }
    
    private static Throwable getRootCause(final Throwable t) {
        if (t instanceof BundleException) {
            final Throwable nestedException = ((BundleException)t).getNestedException();
            if (nestedException == null) {
                return t;
            }
            return getRootCause(nestedException);
        }
        else {
            if (!(t instanceof InvocationTargetException)) {
                return t;
            }
            final Throwable targetException = ((InvocationTargetException)t).getTargetException();
            if (targetException == null) {
                return t;
            }
            return getRootCause(targetException);
        }
    }
    
    public static void main(final String[] array) {
        try {
            ServiceRegistry.getInstance();
            final BundleRegistry instance = BundleRegistry.getInstance();
            final String property = System.getProperty("lsd.bundles");
            if (property == null) {
                instance.load(ResourceBundle.getBundle("resources/bundles", Locale.GERMANY, getResourceClassLoader(instance)));
            }
            else {
                final File file = new File(property);
                if (file.exists() && file.canRead()) {
                    System.out.println("[LSD] Using " + property);
                    instance.load(file);
                }
                else {
                    instance.load(ResourceBundle.getBundle("resources/bundles", Locale.GERMANY, getResourceClassLoader(instance)));
                }
            }
            final Bundle[] autostartBundles = instance.getAutostartBundles();
            for (int i = 0; i < autostartBundles.length; ++i) {
                final Bundle bundle = autostartBundles[i];
                try {
                    bundle.start();
                }
                catch (final NullPointerException ex) {
                    LSDLogService.getInstance().log(1, "An Autostart-Bundle can't be found!");
                }
                catch (final BundleException ex2) {
                    final StringBuffer sb = new StringBuffer(64);
                    sb.append("unable to start bundle ");
                    sb.append(bundle.getBundleId());
                    sb.append(" '").append(bundle.getHeaders().get("Bundle-Name")).append("' ");
                    LSDLogService.getInstance().log(1, sb.toString(), ex2.getNestedException());
                }
            }
        }
        catch (final Exception ex3) {
            System.err.println(ex3.getMessage());
            getRootCause(ex3).printStackTrace();
        }
    }
}

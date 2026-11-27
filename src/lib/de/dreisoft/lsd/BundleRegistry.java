/*
 * Decompiled with CFR 0.152.
 */
package de.dreisoft.lsd;

import de.dreisoft.lsd.BundleInfo;
import de.dreisoft.lsd.LSDLogService;
import java.io.BufferedInputStream;
import java.io.File;
import java.io.FileInputStream;
import java.io.IOException;
import java.io.InputStream;
import java.util.ArrayList;
import java.util.Dictionary;
import java.util.Enumeration;
import java.util.Hashtable;
import java.util.Properties;
import java.util.ResourceBundle;
import java.util.StringTokenizer;
import org.osgi.framework.Bundle;
import org.osgi.framework.BundleException;

public final class BundleRegistry {
    private final String keyActivator;
    private final String keyName;
    private final int maxID;
    private String autostartBundleIds = "";
    private BundleInfo[] bundles;

    private BundleRegistry() {
        this.keyActivator = "Bundle.Activator.";
        this.keyName = "Bundle.Name.";
        this.maxID = 100;
    }

    protected void load(ResourceBundle resourceBundle) throws BundleException {
        Enumeration enumeration = resourceBundle.getKeys();
        Properties properties = new Properties();
        while (true) {
            if (!enumeration.hasMoreElements()) {
                this.bundles = this.load((Properties)properties);
                return;
            }
            String string = (String)enumeration.nextElement();
            String string2 = resourceBundle.getString((String)string);
            properties.setProperty((String)string, (String)string2);
        }
    }

    protected void load(File file) throws BundleException {
        try {
            Properties properties = new Properties();
            BufferedInputStream bufferedInputStream = new BufferedInputStream((InputStream)new FileInputStream((File)file));
            properties.load((InputStream)bufferedInputStream);
            bufferedInputStream.close();
            this.bundles = this.load((Properties)properties);
            return;
        }
        catch (IOException iOException) {
            throw new BundleException((String)iOException.toString(), (Throwable)iOException);
        }
    }

    private BundleInfo[] load(Properties properties) throws BundleException {
        int n = properties.size();
        this.autostartBundleIds = this.getValue((Properties)properties, (String)"Bundle.Startup.Autostart");
        ArrayList arrayList = new ArrayList((int)100);
        int n2 = 2;
        for (int i = 0; i < 100 && n2 != n; ++i) {
            String string = properties.getProperty((String)("Bundle.Name." + i));
            if (string == null) continue;
            String string2 = this.getValue((Properties)properties, (String)("Bundle.Activator." + i));
            Dictionary dictionary = this.createHeader((String)string, (String)string2);
            BundleInfo bundleInfo = new BundleInfo((int)i, (Dictionary)dictionary);
            arrayList.add((Object)bundleInfo);
            ++n2;
        }
        BundleInfo[] objectArray = new BundleInfo[arrayList.size()];
        arrayList.toArray((Object[])objectArray);
        return objectArray;
    }

    private Dictionary createHeader(String string, String string2) {
        Hashtable hashtable = new Hashtable();
        ((Dictionary)hashtable).put((Object)"Bundle-Name", (Object)string);
        ((Dictionary)hashtable).put((Object)"Bundle-Activator", (Object)string2);
        return hashtable;
    }

    private String getValue(Properties properties, String string) throws BundleException {
        String string2 = properties.getProperty((String)string);
        if (string2 != null) return string2;
        throw new BundleException((String)("Key \"" + string + "\" not found!"));
    }

    protected Bundle[] getBundles() {
        return this.bundles;
    }

    protected Bundle getBundle(String string) {
        if (string == null) {
            return null;
        }
        int n = 0;
        while (n < this.bundles.length) {
            BundleInfo bundleInfo = this.bundles[n];
            String string2 = bundleInfo.getProperty((String)"Bundle-Name");
            if (string.equals((Object)string2)) {
                return bundleInfo;
            }
            ++n;
        }
        return null;
    }

    protected Bundle getBundle(int n) {
        int n2 = 0;
        while (true) {
            if (n2 >= this.bundles.length) {
                LSDLogService.getInstance().log((int)1, (String)("Bundle " + n + " not defined in properties file!"));
                return null;
            }
            BundleInfo bundleInfo = this.bundles[n2];
            if (bundleInfo.getBundleId() == (long)n) {
                return bundleInfo;
            }
            ++n2;
        }
    }

    protected Bundle[] getAutostartBundles() throws BundleException {
        if (this.autostartBundleIds == null) {
            throw new BundleException((String)"At least the StartupBundles has to be specified with Bundle.Startup.Autostart!");
        }
        StringTokenizer stringTokenizer = new StringTokenizer((String)this.autostartBundleIds, (String)",");
        Bundle[] bundleArray = new Bundle[stringTokenizer.countTokens()];
        if (bundleArray.length == 0) {
            throw new BundleException((String)"At least the StartupBundles has to be specified with Bundle.Startup.Autostart!");
        }
        int n = 0;
        while (n < bundleArray.length) {
            bundleArray[n] = this.getBundle((int)Integer.parseInt((String)stringTokenizer.nextToken()));
            ++n;
        }
        return bundleArray;
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer();
        int n = 0;
        while (n < this.bundles.length) {
            stringBuffer.append((String)this.bundles[n].toString());
            stringBuffer.append((char)'\n');
            ++n;
        }
        return stringBuffer.toString();
    }

    static BundleRegistry getInstance() {
        return SingletonHolder.instance;
    }

    private static class SingletonHolder {
        static final BundleRegistry instance = new BundleRegistry();

        private SingletonHolder() {
        }
    }
}


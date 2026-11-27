/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.base;

import de.audi.atip.base.AbstractActivator;
import de.audi.atip.hmi.HMIBundle;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.Screen;
import de.audi.atip.i18n.I18NTarget;
import java.io.InputStream;
import java.util.Dictionary;
import java.util.Hashtable;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceRegistration;

public abstract class AbstractHMIActivator
extends AbstractActivator
implements HMIBundle,
I18NTarget {
    private final int moduleId;
    private final String appName;
    private final String skinName;
    private final String name;
    private ServiceRegistration registry;

    protected AbstractHMIActivator(int n, String string, String string2) {
        this.moduleId = n;
        this.appName = string;
        this.skinName = string2;
        this.name = "HMI" + string + string2;
    }

    public String getName() {
        return this.name;
    }

    public void start(BundleContext bundleContext) throws Exception {
        super.start(bundleContext);
        this.logTimestamp("before Activator");
        Hashtable hashtable = new Hashtable();
        hashtable.put("ApplicationName", this.appName);
        hashtable.put("Skin", this.getSkin());
        this.registry = bundleContext.registerService((de.audi.atip.hmi.HMIBundle.class).getName(), (Object)this, (Dictionary)hashtable);
        this.logTimestamp("after Activator");
    }

    public void stop(BundleContext bundleContext) throws Exception {
        if (this.registry != null) {
            this.registry.unregister();
            this.registry = null;
        }
        super.stop(bundleContext);
    }

    public String getSkin() {
        return this.skinName;
    }

    public int getId() {
        return this.moduleId;
    }

    protected abstract AbstractScreenFactory getScreenFactory();

    public InputStream getImageInputStream(int n) {
        return this.getScreenFactory().getImageInputStream(n);
    }

    public InputStream getImageInputStream(int n, int n2) {
        return this.getScreenFactory().getImageInputStream(n, n2);
    }

    public String getImagePath(int n, int n2) {
        return this.getScreenFactory().getImagePath(n, n2);
    }

    public String getText(int n) {
        return this.getScreenFactory().getText(n);
    }

    public Screen getScreen(int n) {
        return this.getScreenFactory().getScreen(n);
    }

    public void setLanguage(int n) {
        this.getScreenFactory().setLanguage(n);
    }

}


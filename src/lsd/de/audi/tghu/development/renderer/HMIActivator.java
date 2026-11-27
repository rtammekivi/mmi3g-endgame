/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.development.renderer;

import de.audi.atip.base.AbstractActivator;
import de.audi.atip.hmi.HMIBundle;
import de.audi.atip.hmi.view.Screen;
import de.audi.atip.i18n.I18NTarget;
import de.audi.tghu.development.renderer.DevelopmentScreenFactory;
import java.io.InputStream;
import java.util.Dictionary;
import java.util.Hashtable;
import java.util.Locale;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceRegistration;

public class HMIActivator
extends AbstractActivator
implements HMIBundle,
I18NTarget {
    private static final int MODULE_ID = 16;
    private ServiceRegistration svcRegClassic;
    private ServiceRegistration svcRegEvolution;
    private ServiceRegistration svcRegBasic;

    public void start(BundleContext bundleContext) throws Exception {
        super.start(bundleContext);
        this.logTimestamp("before Activator");
        Hashtable hashtable = new Hashtable();
        hashtable.put("ApplicationName", "Development");
        hashtable.put("Skin", "Classic");
        this.svcRegClassic = bundleContext.registerService((de.audi.atip.hmi.HMIBundle.class).getName(), (Object)this, (Dictionary)hashtable);
        Hashtable hashtable2 = new Hashtable();
        hashtable2.put("ApplicationName", "Development");
        hashtable2.put("Skin", "Evolution");
        this.svcRegEvolution = bundleContext.registerService((de.audi.atip.hmi.HMIBundle.class).getName(), (Object)this, (Dictionary)hashtable2);
        Hashtable hashtable3 = new Hashtable();
        hashtable3.put("ApplicationName", "Development");
        hashtable3.put("Skin", "Basic");
        this.svcRegBasic = bundleContext.registerService((de.audi.atip.hmi.HMIBundle.class).getName(), (Object)this, (Dictionary)hashtable3);
        this.logTimestamp("after Activator");
    }

    public void stop(BundleContext bundleContext) throws Exception {
        if (this.svcRegClassic != null) {
            this.svcRegClassic.unregister();
            this.svcRegClassic = null;
        }
        if (this.svcRegEvolution != null) {
            this.svcRegEvolution.unregister();
            this.svcRegEvolution = null;
        }
        if (this.svcRegBasic != null) {
            this.svcRegBasic.unregister();
            this.svcRegBasic = null;
        }
        super.stop(bundleContext);
    }

    public Screen getScreen(int n) {
        return DevelopmentScreenFactory.getInstance().getScreen(n);
    }

    public String getSkin() {
        return "Standard";
    }

    public int getId() {
        return 16;
    }

    public InputStream getImageInputStream(int n) {
        return DevelopmentScreenFactory.getInstance().getImageInputStream(n);
    }

    public String getText(int n) {
        return DevelopmentScreenFactory.getInstance().getText(n);
    }

    public void setLanguage(int n) {
    }

    public void resetLocale(Locale locale) {
    }

    public InputStream getImageInputStream(int n, int n2) {
        return null;
    }

    public String getImagePath(int n, int n2) {
        return null;
    }

}


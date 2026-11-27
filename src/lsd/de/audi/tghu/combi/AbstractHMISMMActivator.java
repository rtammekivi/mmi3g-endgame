/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.combi;

import de.audi.atip.base.AbstractActivator;
import de.audi.atip.hmi.HMIBundle;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.hmi.view.Screen;
import de.audi.atip.i18n.I18NTarget;
import de.audi.atip.statemachine.ActionProxy;
import de.audi.tghu.statemachine.ATIPServices;
import de.audi.tghu.statemachine.AbstractSMM;
import java.io.InputStream;
import java.util.Dictionary;
import java.util.Hashtable;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceReference;
import org.osgi.framework.ServiceRegistration;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public abstract class AbstractHMISMMActivator
extends AbstractActivator
implements ServiceTrackerCustomizer,
HMIBundle,
I18NTarget {
    protected static final boolean DEBUG_MODE = false;
    private ServiceTracker apTracker;
    protected int[] reqActionProxies;
    protected AbstractSMM[] smmList;
    private ServiceRegistration[] smmSvcRegList;
    private ServiceRegistration registry;
    private ServiceRegistration registry2;
    private ServiceRegistration registry3;
    private final int moduleId;
    private final String appName;
    private final String skinName;
    private final String name;

    public AbstractHMISMMActivator() {
        this.moduleId = 19;
        this.appName = "Combi";
        this.skinName = "Standard";
        this.name = "HMICombiStandard";
    }

    public String getName() {
        return "HMICombiStandard";
    }

    public String getSkin() {
        return "Standard";
    }

    public int getId() {
        return 19;
    }

    protected abstract AbstractScreenFactory getScreenFactory();

    public InputStream getImageInputStream(int n) {
        return this.getScreenFactory().getImageInputStream((int)n);
    }

    public InputStream getImageInputStream(int n, int n2) {
        return this.getScreenFactory().getImageInputStream((int)n, (int)n2);
    }

    public String getImagePath(int n, int n2) {
        return this.getScreenFactory().getImagePath((int)n, (int)n2);
    }

    public String getText(int n) {
        return this.getScreenFactory().getText((int)n);
    }

    public Screen getScreen(int n) {
        return this.getScreenFactory().getScreen((int)n);
    }

    public void setLanguage(int n) {
        this.getScreenFactory().setLanguage((int)n);
    }

    public abstract void init();

    public void start(BundleContext bundleContext) throws Exception {
        super.start((BundleContext)bundleContext);
        this.logTimestamp((String)"before Activator");
        this.init();
        if (this.reqActionProxies.length > 0) {
            this.apTracker = new ServiceTracker((BundleContext)this.bundleContext, (String)(de.audi.atip.statemachine.ActionProxy.class).getName(), (ServiceTrackerCustomizer)this);
            this.apTracker.open();
        }
        Hashtable hashtable = new Hashtable();
        ((Dictionary)hashtable).put((Object)"ApplicationName", (Object)"Combi");
        ((Dictionary)hashtable).put((Object)"Skin", (Object)"Classic");
        this.registry = bundleContext.registerService((String)(de.audi.atip.hmi.HMIBundle.class).getName(), (Object)this, (Dictionary)hashtable);
        hashtable = new Hashtable();
        ((Dictionary)hashtable).put((Object)"ApplicationName", (Object)"Combi");
        ((Dictionary)hashtable).put((Object)"Skin", (Object)"Evolution");
        this.registry2 = bundleContext.registerService((String)(de.audi.atip.hmi.HMIBundle.class).getName(), (Object)this, (Dictionary)hashtable);
        hashtable = new Hashtable();
        ((Dictionary)hashtable).put((Object)"ApplicationName", (Object)"Combi");
        ((Dictionary)hashtable).put((Object)"Skin", (Object)"Basic");
        this.registry3 = bundleContext.registerService((String)(de.audi.atip.hmi.HMIBundle.class).getName(), (Object)this, (Dictionary)hashtable);
        this.smmSvcRegList = new ServiceRegistration[this.smmList.length];
        de.audi.atip.statemachine.SMModule abstractSMM;
        for (int i = 0; i < this.smmList.length; ++i) {
            abstractSMM = this.smmList[i];
            hashtable = new Hashtable();
            ((Dictionary)hashtable).put((Object)"smID", (Object)new Integer((int)abstractSMM.getTerminalID()));
            ((Dictionary)hashtable).put((Object)"smName", (Object)abstractSMM.getTerminalName());
            this.smmSvcRegList[i] = this.bundleContext.registerService((String)(de.audi.atip.statemachine.SMModule.class).getName(), (Object)abstractSMM, (Dictionary)hashtable);
        }
        this.logTimestamp((String)"after Activator");
    }

    public void stop(BundleContext bundleContext) throws Exception {
        for (int i = 0; i < this.smmSvcRegList.length; ++i) {
            if (this.smmSvcRegList[i] != null) {
                this.smmSvcRegList[i].unregister();
            }
        }
        if (this.apTracker != null) {
            this.apTracker.close();
            this.apTracker = null;
        }
        this.reqActionProxies = null;
        this.smmList = null;
        this.smmSvcRegList = null;
        if (this.registry != null) {
            this.registry.unregister();
            this.registry = null;
        }
        if (this.registry2 != null) {
            this.registry2.unregister();
            this.registry2 = null;
        }
        if (this.registry3 != null) {
            this.registry3.unregister();
            this.registry3 = null;
        }
        super.stop((BundleContext)bundleContext);
    }

    public Object addingService(ServiceReference serviceReference) {
        try {
            int n = ((Integer)serviceReference.getProperty((String)"moduleID")).intValue();
            ActionProxy actionProxy;
            boolean bl = false;
            for (int i = 0; i < this.reqActionProxies.length; ++i) {
                if (this.reqActionProxies[i] == n) {
                    actionProxy = (ActionProxy)this.bundleContext.getService((ServiceReference)serviceReference);
                    for (int j = 0; j < this.smmList.length; ++j) {
                        bl = bl || this.smmList[j].addActionProxy((int)n, (ActionProxy)actionProxy) != null;
                    }
                    if (!bl) {
                        this.bundleContext.ungetService((ServiceReference)serviceReference);
                        actionProxy = null;
                    }
                    return actionProxy;
                }
            }
        }
        catch (NullPointerException nullPointerException) {
            return null;
        }
        catch (ClassCastException classCastException) {
            return null;
        }
        return null;
    }

    public void modifiedService(ServiceReference serviceReference, Object object) {
    }

    public void removedService(ServiceReference serviceReference, Object object) {
        int n = ((Integer)serviceReference.getProperty((String)"moduleID")).intValue();
        for (int i = 0; i < this.smmList.length; ++i) {
            this.smmList[i].removeActionProxy((int)n, (ActionProxy)((ActionProxy)object));
        }
        this.bundleContext.ungetService((ServiceReference)serviceReference);
    }

    static {
        ATIPServices.init();
    }
}


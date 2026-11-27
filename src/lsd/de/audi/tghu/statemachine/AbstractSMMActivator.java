/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.statemachine;

import de.audi.atip.base.AbstractActivator;
import de.audi.atip.base.Framework;
import de.audi.atip.error.DumpInfoProvider;
import de.audi.atip.statemachine.ActionProxy;
import de.audi.tghu.statemachine.ATIPServices;
import de.audi.tghu.statemachine.AbstractSMM;
import de.audi.tghu.statemachine.SMMInfoProvider;
import java.util.Dictionary;
import java.util.Hashtable;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceReference;
import org.osgi.framework.ServiceRegistration;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public abstract class AbstractSMMActivator
extends AbstractActivator
implements ServiceTrackerCustomizer {
    protected static final boolean DEBUG_MODE = false;
    private static SMMInfoProvider smmInfo;
    private ServiceTracker apTracker;
    protected int[] reqActionProxies;
    protected AbstractSMM[] smmList;
    private ServiceRegistration[] smmSvcRegList;

    public abstract void init();

    public void start(BundleContext bundleContext) throws Exception {
        super.start((BundleContext)bundleContext);
        this.logTimestamp((String)"before Activator");
        smmInfo.addSMM((String)this.getName());
        smmInfo.addSMMInfo((String)this.getName(), (String)"before Init");
        this.init();
        smmInfo.addSMMInfo((String)this.getName(), (String)"after Init");
        if (this.reqActionProxies.length > 0) {
            smmInfo.addSMMInfo((String)this.getName(), (String)"before ActionProxy Tracker");
            this.apTracker = new ServiceTracker((BundleContext)this.bundleContext, (String)(de.audi.atip.statemachine.ActionProxy.class).getName(), (ServiceTrackerCustomizer)this);
            this.apTracker.open();
            smmInfo.addSMMInfo((String)this.getName(), (String)"after ActionProxy Tracker");
        } else {
            smmInfo.addSMMInfo((String)this.getName(), (String)"no ActionProxies required");
        }
        smmInfo.addSMMInfo((String)this.getName(), (String)"before registering services");
        this.smmSvcRegList = new ServiceRegistration[this.smmList.length];
        Hashtable hashtable;
        de.audi.atip.statemachine.SMModule abstractSMM;
        for (int i = 0; i < this.smmList.length; ++i) {
            abstractSMM = this.smmList[i];
            hashtable = new Hashtable();
            ((Dictionary)hashtable).put((Object)"smID", (Object)new Integer((int)abstractSMM.getTerminalID()));
            ((Dictionary)hashtable).put((Object)"smName", (Object)abstractSMM.getTerminalName());
            smmInfo.addSMMInfo((String)this.getName(), (String)("  registering service: " + (de.audi.atip.statemachine.SMModule.class).getName() + " " + abstractSMM.getTerminalName()));
            this.smmSvcRegList[i] = this.bundleContext.registerService((String)(de.audi.atip.statemachine.SMModule.class).getName(), (Object)abstractSMM, (Dictionary)hashtable);
        }
        smmInfo.addSMMInfo((String)this.getName(), (String)"after registering services");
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
        super.stop((BundleContext)bundleContext);
    }

    public Object addingService(ServiceReference serviceReference) {
        smmInfo.addSMMInfo((String)this.getName(), (String)"  before adding service");
        try {
            int n = ((Integer)serviceReference.getProperty((String)"moduleID")).intValue();
            ActionProxy actionProxy;
            boolean bl = false;
            for (int i = 0; i < this.reqActionProxies.length; ++i) {
                if (this.reqActionProxies[i] == n) {
                    actionProxy = (ActionProxy)this.bundleContext.getService((ServiceReference)serviceReference);
                    smmInfo.addSMMInfo((String)this.getName(), (String)("    adding ActionProxy: moduleID: " + n));
                    for (int j = 0; j < this.smmList.length; ++j) {
                        bl = bl || this.smmList[j].addActionProxy((int)n, (ActionProxy)actionProxy) != null;
                    }
                    if (!bl) {
                        this.bundleContext.ungetService((ServiceReference)serviceReference);
                        actionProxy = null;
                    }
                    smmInfo.addSMMInfo((String)this.getName(), (String)"  after adding service");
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
        smmInfo.addSMMInfo((String)this.getName(), (String)"  after adding service");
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
        smmInfo = new SMMInfoProvider();
        Framework.getErrorManager().registerDumpInfoProvider((DumpInfoProvider)smmInfo);
    }
}


/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.smi;

import de.audi.atip.activator.AbstractFrameworkActivator;
import de.audi.atip.base.Framework;
import de.audi.atip.diag.sw.SwDiagnosisGateway;
import de.audi.atip.statemachine.SMModule;
import de.audi.tghu.smi.SMI;
import de.audi.tghu.smi.SMIDiagnosis;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceReference;
import org.osgi.framework.ServiceRegistration;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;
import de.audi.atip.statemachine.SMInterpreter;
import java.util.Dictionary;

public class SMIActivator
extends AbstractFrameworkActivator
implements ServiceTrackerCustomizer {
    private static SMIActivator activator = null;
    private static final String[] SMI_SVC = new String[]{de.audi.atip.statemachine.SMInterpreter.class.getName()};
    private ServiceTracker smmTracker;
    private SMI smi;
    private ServiceRegistration smiSvcReg;
    private SwDiagnosisGateway diagnosisGW;
    private ServiceRegistration diagnosisGWSvcReg;

    public SMIActivator() {
        super((String)"FwSMI");
    }

    public static synchronized SMIActivator getActivator() throws Exception {
        if (activator == null) {
            activator = new SMIActivator();
            activator.startLastMode(Framework.getBundleContext());
        }
        return activator;
    }

    public static synchronized SMI getService() throws Exception {
        return (SMI)SMIActivator.getActivator().getServiceInstance();
    }

    public void startLastMode(BundleContext bundleContext) throws Exception {
        super.startLastMode((BundleContext)bundleContext);
        this.smi = new SMI();
        this.smmTracker = new ServiceTracker((BundleContext)bundleContext, (String)de.audi.atip.statemachine.SMModule.class.getName(), (ServiceTrackerCustomizer)this);
        this.smmTracker.open();
        this.smiSvcReg = bundleContext.registerService(SMI_SVC, (Object)this.smi, null);
        this.logTimestamp((String)"After LastMode-Activator");
    }

    public void start(BundleContext bundleContext) throws Exception {
        super.start((BundleContext)bundleContext);
        this.diagnosisGW = new SMIDiagnosis((SMI)this.smi);
        this.diagnosisGWSvcReg = bundleContext.registerService((String)de.audi.atip.diag.sw.SwDiagnosisGateway.class.getName(), (Object)this.diagnosisGW, null);
        this.logTimestamp((String)"After Activator");
    }

    public void stop(BundleContext bundleContext) throws Exception {
        if (this.diagnosisGWSvcReg != null) {
            this.diagnosisGWSvcReg.unregister();
        }
        this.diagnosisGW = null;
        this.diagnosisGWSvcReg = null;
        if (this.smiSvcReg != null) {
            this.smiSvcReg.unregister();
        }
        this.smi.stopStateMachines();
        this.smi.removeAllSMMs();
        if (this.smmTracker != null) {
            this.smmTracker.close();
            this.smmTracker = null;
        }
        this.smi = null;
        super.stop((BundleContext)bundleContext);
    }

    public Object getServiceInstance() {
        return this.smi;
    }

    public Object addingService(ServiceReference serviceReference) {
        SMModule sMModule;
        int n;
        String string;
        try {
            n = ((Integer)serviceReference.getProperty((String)"smID")).intValue();
            string = (String)serviceReference.getProperty((String)"smName");
        }
        catch (ClassCastException classCastException) {
            this.smi.getLogger().smi.log((int)10000, (int)2032808);
            return null;
        }
        catch (NullPointerException nullPointerException) {
            this.smi.getLogger().smi.log((int)10000, (String)"SMM tracker received an invalid service (missing property smID)");
            return null;
        }
        if (string == null) {
            this.smi.getLogger().smi.log((int)10000, (String)"SMM tracker received an invalid service (missing property smName)");
            return null;
        }
        sMModule = (SMModule)this.bc.getService((ServiceReference)serviceReference);
        if (sMModule == null) {
            this.smi.getLogger().smi.log((int)10000, (int)2032809);
            return null;
        }
        if (!this.smi.addSMM((int)n, (String)string, (SMModule)sMModule)) {
            this.smi.getLogger().smi.log((int)10000, (int)2032810);
            this.bc.ungetService((ServiceReference)serviceReference);
            return null;
        }
        return sMModule;
    }

    public void modifiedService(ServiceReference serviceReference, Object object) {
    }

    public void removedService(ServiceReference serviceReference, Object object) {
        SMModule sMModule;
        int n;
        try {
            n = ((Integer)serviceReference.getProperty((String)"smID")).intValue();
        }
        catch (ClassCastException classCastException) {
            this.smi.getLogger().smi.log((int)10000, (int)2032808);
            return;
        }
        catch (NullPointerException nullPointerException) {
            this.smi.getLogger().smi.log((int)10000, (String)"SMM tracker received an invalid service (missing property smID)");
            return;
        }
        sMModule = (SMModule)object;
        this.smi.removeSMM((int)n, (SMModule)sMModule);
        this.bc.ungetService((ServiceReference)serviceReference);
    }

}


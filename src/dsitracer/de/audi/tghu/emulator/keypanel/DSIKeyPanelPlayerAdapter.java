/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIBase
 *  org.dsi.ifc.base.DSIFatalException
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.base.DSINonFatalException
 *  org.dsi.ifc.keypanel.DSIKeyPanel
 *  org.dsi.ifc.keypanel.DSIKeyPanelListener
 *  org.dsi.ifc.keypanel.EncoderInfo
 *  org.dsi.ifc.keypanel.KeyInfo
 *  org.osgi.framework.BundleContext
 *  org.osgi.framework.ServiceReference
 *  org.osgi.util.tracker.ServiceTracker
 *  org.osgi.util.tracker.ServiceTrackerCustomizer
 */
package de.audi.tghu.emulator.keypanel;

import de.audi.tghu.dsitrace.NullDSIKeyPanelAdapter;
import de.audi.tghu.emulator.DSIBaseAdapter;
import de.audi.tghu.emulator.DSIListenerTracker;
import de.audi.tghu.emulator.EmptyEnumerator;
import de.audi.tghu.emulator.ISimulationController;
import de.audi.tghu.emulator.ListenerList;
import java.util.Dictionary;
import java.util.Enumeration;
import java.util.Vector;
import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.keypanel.DSIKeyPanel;
import org.dsi.ifc.keypanel.DSIKeyPanelListener;
import org.dsi.ifc.keypanel.EncoderInfo;
import org.dsi.ifc.keypanel.KeyInfo;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceReference;
import org.osgi.util.tracker.ServiceTracker;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public class DSIKeyPanelPlayerAdapter
extends NullDSIKeyPanelAdapter
implements DSIBaseAdapter,
DSIKeyPanel {
    {
        this.instanceId = -1;
    }
    protected Vector trackingListenerList = new Vector();
    protected ListenerList attrKey_ListenerList = new ListenerList(5);
    protected ListenerList attrEncoder_ListenerList = new ListenerList(5);
    private int instanceId;
    private DSIKeyPanel filteredService;
    private ServiceTracker tracker;
    private Dictionary config;
    protected static Enumeration emptyEnumerator = new EmptyEnumerator("DSIListener Enumerator");
    private static short[] ALL_ATTR = new short[]{1, 2};

    public void configure(int n, DSIBase dSIBase, Dictionary dictionary) throws Exception {
        this.config = dictionary;
        this.instanceId = n;
        if (dSIBase != null && dSIBase instanceof DSIKeyPanel) {
            this.filteredService = (DSIKeyPanel)dSIBase;
        }
    }

    public Object getConfigProperty(String string) {
        return this.config.get(string);
    }

    public int getInstanceId() {
        return this.instanceId;
    }

    public String getDeviceName() {
        return org.dsi.ifc.keypanel.DSIKeyPanel.class.getName();
    }

    public boolean hasFilteredService() {
        return this.filteredService != null;
    }

    public boolean addDSIListener(DSIListener dSIListener) {
        if (dSIListener != null && dSIListener instanceof DSIKeyPanelListener) {
            this.trackingListenerList.addElement(dSIListener);
            return true;
        }
        return false;
    }

    public boolean removeDSIListener(DSIListener dSIListener) {
        return this.trackingListenerList.remove(dSIListener);
    }

    public Enumeration getDSIListener(Class clazz) {
        if (clazz == null || clazz != org.dsi.ifc.keypanel.DSIKeyPanelListener.class) {
            return emptyEnumerator;
        }
        return this.trackingListenerList.elements();
    }

    public ServiceTracker getServiceTracker(BundleContext bundleContext) {
        if (this.tracker == null) {
            this.tracker = new ServiceTracker(bundleContext, org.dsi.ifc.base.DSIListener.class.getName(), (ServiceTrackerCustomizer)new DSIListenerTracker(this, bundleContext, org.dsi.ifc.keypanel.DSIKeyPanelListener.class.getName(), this.getInstanceId()));
        }
        return this.tracker;
    }

    public static void closeTracker(BundleContext bundleContext, ServiceTracker serviceTracker) {
        if (serviceTracker != null) {
            ServiceReference[] serviceReferenceArray = serviceTracker.getServiceReferences();
            if (serviceReferenceArray != null) {
                for (int i = 0; i < serviceReferenceArray.length; ++i) {
                    try {
                        bundleContext.ungetService(serviceReferenceArray[i]);
                        continue;
                    }
                    catch (IllegalStateException illegalStateException) {
                        // empty catch block
                    }
                }
            }
            serviceTracker.close();
        }
    }

    public void sendUpdateKey(KeyInfo keyInfo, int n) {
        Object[] objectArray = this.attrKey_ListenerList.getListeners();
        for (int i = 0; i < objectArray.length; ++i) {
            ((DSIKeyPanelListener)objectArray[i]).updateKey(keyInfo, n);
        }
    }

    public void sendUpdateEncoder(EncoderInfo encoderInfo, int n) {
        Object[] objectArray = this.attrKey_ListenerList.getListeners();
        for (int i = 0; i < objectArray.length; ++i) {
            ((DSIKeyPanelListener)objectArray[i]).updateEncoder(encoderInfo, n);
        }
    }

    public void setIllumination(int n, int n2, boolean bl) throws DSINonFatalException, DSIFatalException {
        if (this.hasFilteredService()) {
            this.filteredService.setIllumination(n, n2, bl);
        }
    }

    public String getServiceAdapterVersion() {
        return "DSIKeyPanelPlayerAdapter-1.0.0";
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        if (sArray != null) {
            for (int i = 0; i < sArray.length; ++i) {
                this.setNotification(sArray[i], dSIListener);
            }
        }
    }

    public void setNotification(short s, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        if (dSIListener instanceof DSIKeyPanelListener) {
            switch (s) {
                case 1: {
                    this.attrKey_ListenerList.add(dSIListener);
                    break;
                }
                case 2: {
                    this.attrEncoder_ListenerList.add(dSIListener);
                }
            }
        }
        if (this.hasFilteredService()) {
            this.filteredService.setNotification(s, dSIListener);
        }
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(ALL_ATTR, dSIListener);
    }

    public void clearNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        if (sArray != null) {
            for (int i = 0; i < sArray.length; ++i) {
                this.clearNotification(sArray[i], dSIListener);
            }
        }
    }

    public void clearNotification(short s, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        if (dSIListener instanceof DSIKeyPanelListener) {
            switch (s) {
                case 1: {
                    this.attrKey_ListenerList.remove(dSIListener);
                    break;
                }
                case 2: {
                    this.attrEncoder_ListenerList.remove(dSIListener);
                }
            }
        }
        if (this.hasFilteredService()) {
            this.filteredService.clearNotification(s, dSIListener);
        }
    }

    public void clearNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.clearNotification(ALL_ATTR, dSIListener);
    }

    public String getName() {
        return org.dsi.ifc.keypanel.DSIKeyPanel.class.getName();
    }

    public static void sendAsyncException(DSIBaseAdapter dSIBaseAdapter, int n, String string, int n2) {
        Enumeration enumeration = dSIBaseAdapter.getDSIListener(org.dsi.ifc.keypanel.DSIKeyPanelListener.class);
        while (enumeration.hasMoreElements()) {
            DSIKeyPanelListener dSIKeyPanelListener = (DSIKeyPanelListener)enumeration.nextElement();
            dSIKeyPanelListener.asyncException(n, string, n2);
        }
    }

    public void addController(ISimulationController iSimulationController) {
    }

    public void removeController(ISimulationController iSimulationController) {
    }

    public void invokeSendMethod(String string, Object[] objectArray) throws Exception {
        throw new UnsupportedOperationException();
    }

}


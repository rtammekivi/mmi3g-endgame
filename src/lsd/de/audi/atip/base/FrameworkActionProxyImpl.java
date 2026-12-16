/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.base;

import de.audi.atip.base.Framework;
import de.audi.atip.base.StartupManager;
import de.audi.atip.log.LogChannel;
import de.audi.atip.statemachine.ap.FrameworkActionProxy;
import de.audi.atip.sysapp.SysConst;
import java.util.Dictionary;
import java.util.Hashtable;
import org.osgi.framework.BundleActivator;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceRegistration;

public class FrameworkActionProxyImpl
implements FrameworkActionProxy,
BundleActivator {
    public static final int AP_ID = 20;
    private static FrameworkActionProxyImpl instance;
    private static boolean isB8orQ5;
    private ServiceRegistration sRegAP;

    private FrameworkActionProxyImpl() {
    }

    public static FrameworkActionProxyImpl getInstance() {
        if (instance == null) {
            instance = new FrameworkActionProxyImpl();
        }
        return instance;
    }

    public void hkSetupDuringPowerPopup() {
        if (isB8orQ5) {
            Framework.getPowerManager().displayButtonTyped();
        }
    }

    public void start(BundleContext bundleContext) {
        if (this.sRegAP == null) {
            Hashtable hashtable = new Hashtable();
            hashtable.put("moduleID", new Integer(20));
            this.sRegAP = bundleContext.registerService((de.audi.atip.statemachine.ActionProxy.class).getName(), (Object)instance, (Dictionary)hashtable);
        }
    }

    public void stop(BundleContext bundleContext) {
        if (this.sRegAP != null) {
            this.sRegAP.unregister();
            this.sRegAP = null;
        }
        instance = null;
    }

    public void activeApplication(int n) {
        LogChannel logChannel = Framework.getLogChannel("Fw.Framework");
        logChannel.log(1000000, "FrameworkActionProxy.activeApplication(%1)", (long)n);
        Framework.getSysApp().getModelBank().activeApplicationChoiceChoice.setValue(n);
        StartupManager startupManager = Framework.getStartupManager();
        if (startupManager.isValidLastmode(n)) {
            startupManager.setLastmode(n, true);
        }
    }

    public void activeAudio(int n) {
        LogChannel logChannel = Framework.getLogChannel("Fw.Framework");
        logChannel.log(1000000, "FrameworkActionProxy.activeAudio(%1)", (long)n);
        Framework.getStartupManager().setLastmodeAudio(n, true);
    }

    static {
        int n = SysConst.getSysConst(30);
        isB8orQ5 = n == 3 || n == 4;
    }
}


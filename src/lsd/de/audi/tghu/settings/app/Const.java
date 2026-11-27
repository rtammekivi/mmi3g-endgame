// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.settings.app;

import de.audi.atip.diag.sw.SwDiagnosisGateway;
import de.audi.atip.statemachine.ActionProxy;
import de.audi.atip.hmi.HMIApplication;

final class Const
{
    static final boolean DEBUG_DEV = false;
    static final String LOGCH_OSGI = "App.Settings.OSGI";
    static final String HMI_APPLICATION_NAME;
    static final String ACTION_PROXY_NAME;
    static final String DIAG_GATEWAY_NAME;
    static final int SETTINGS_APP_MODULE_ID = 11;
    
    static {
        HMI_APPLICATION_NAME = HMIApplication.class.getName();
        ACTION_PROXY_NAME = ActionProxy.class.getName();
        DIAG_GATEWAY_NAME = SwDiagnosisGateway.class.getName();
    }
}

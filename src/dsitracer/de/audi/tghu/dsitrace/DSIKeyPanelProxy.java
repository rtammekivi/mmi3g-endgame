/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIBase
 *  org.dsi.ifc.base.DSIFatalException
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.base.DSINonFatalException
 *  org.dsi.ifc.keypanel.DSIKeyPanel
 *  org.osgi.framework.BundleContext
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractBaseTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.DSIKeyPanelListenerProxy;
import de.audi.tghu.dsitrace.IDSIListenerFacade;
import de.audi.tghu.dsitrace.IExtensionPointRegistry;
import de.audi.tghu.dsitrace.ILifecycleOwner;
import de.audi.tghu.dsitrace.IRunnableExtension;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.extension.EmulatorExtension;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.keypanel.DSIKeyPanel;
import org.osgi.framework.BundleContext;

public final class DSIKeyPanelProxy
extends AbstractBaseTraceProxy
implements DSIKeyPanel,
ILifecycleOwner {
    private EmulatorExtension yyEmulator;

    public DSIKeyPanelProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.keypanel.DSIKeyPanel.class.getName());
        this.yyConfigureFilterService(object, n, "DSIKeyPanelEx");
    }

    protected IDSIListenerFacade yyGetListenerFacade(DSIListener dSIListener) {
        IDSIListenerFacade iDSIListenerFacade = this.yyRegistry.getListenerFacade(dSIListener, org.dsi.ifc.keypanel.DSIKeyPanelListener.class.getName());
        if (iDSIListenerFacade == null) {
            iDSIListenerFacade = new DSIKeyPanelListenerProxy(this.yyRegistry, dSIListener, this.yyTraceMode);
            this.yyRegistry.registerListenerFacade(iDSIListenerFacade);
        }
        return iDSIListenerFacade;
    }

    public void setIllumination(int n, int n2, boolean bl) throws DSINonFatalException, DSIFatalException {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setIllumination");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIKeyPanel)this.yyDestService).setIllumination(n, n2, bl);
    }

    protected void yyConfigureFilterService(Object object, int n, String string) {
        try {
            if (this.yyRegistry instanceof IExtensionPointRegistry) {
                IRunnableExtension iRunnableExtension = ((IExtensionPointRegistry)((Object)this.yyRegistry)).getExtension(string, de.audi.tghu.dsitrace.extension.EmulatorExtension.class);
                if (iRunnableExtension != null) {
                    EmulatorExtension emulatorExtension = (EmulatorExtension)iRunnableExtension;
                    DSIBase dSIBase = emulatorExtension.getFilterService(n, (DSIBase)object);
                    if (dSIBase != null) {
                        this.yyDestService = dSIBase;
                        this.yyEmulator = emulatorExtension;
                    }
                }
            }
        }
        catch (Exception exception) {
            // empty catch block
        }
    }

    public void start(BundleContext bundleContext) throws Exception {
        if (this.yyEmulator != null) {
            this.yyEmulator.start(bundleContext);
        }
    }

    public void stop(BundleContext bundleContext) throws Exception {
        if (this.yyEmulator != null) {
            this.yyEmulator.stop(bundleContext);
        }
    }

}


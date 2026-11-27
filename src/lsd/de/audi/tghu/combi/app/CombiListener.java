// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.combi.app;

import org.dsi.ifc.datadisplay.CVersion;
import de.audi.tghu.combi.app.commandqueue.CombiCommandQueue;
import org.dsi.ifc.datadisplay.CFrameStatus;
import de.audi.atip.base.Framework;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import org.dsi.ifc.datadisplay.DSIDataDisplayListener;

public class CombiListener implements DSIDataDisplayListener
{
    public static CombiListener combiListener;
    private CombiActivator combiActivator;
    
    public static synchronized CombiListener getInstance() {
        if (CombiListener.combiListener == null) {
            CombiListener.combiListener = new CombiListener();
        }
        return CombiListener.combiListener;
    }
    
    public void setActivator(final CombiActivator combiActivator) {
        this.combiActivator = combiActivator;
    }
    
    public void updateCombiState(final int n, final int n2) {
        Logger.getInstance().COMBI_DSI.log(10000000, "[CombiListener#updateCombiState] combiState: %1, ValidFlag: %2", n, n2);
        final ChoiceModelApp choiceModelApp = (ChoiceModelApp)Framework.getHMIService().getModel(295);
        if (n2 == 1) {
            switch (n) {
                case 0: {
                    Logger.getInstance().COMBI_DSI.log(10000, 1245224);
                    break;
                }
                case 3: {
                    Logger.getInstance().COMBI_DSI.log(1000, 1245225);
                    choiceModelApp.setValue(0);
                    if (CombiDisplayStatus.getInstance().status != 2) {
                        CombiDriver.getInstance().errorOccured();
                        break;
                    }
                    break;
                }
                case 2: {
                    Logger.getInstance().COMBI_DSI.log(10000000, 1245226);
                    choiceModelApp.setValue(1);
                    if (CombiDisplayStatus.getInstance().status == 0) {
                        Logger.getInstance().COMBI_DSI.log(10000000, 1245227);
                        CombiDriver.getInstance().initialize_complete();
                    }
                    else if (CombiDisplayStatus.getInstance().status == 2 || CombiDisplayStatus.getInstance().status == 3) {
                        Logger.getInstance().COMBI_DSI.log(1000000, "[CombiListener#updateCombiState] CombiState 'ON' delivered after an FATAL ERROR or OFF. status: %1", CombiDisplayStatus.getInstance().status);
                        CombiDriver.getInstance().reinitialze();
                    }
                    this.combiActivator.registerProvidedServices();
                    break;
                }
                case 1: {
                    choiceModelApp.setValue(0);
                    Logger.getInstance().COMBI_DSI.log(10000000, 1245228);
                    CombiDriver.getInstance().combi_off();
                    break;
                }
                default: {
                    Logger.getInstance().COMBI_DSI.log(10000, 1245229);
                    break;
                }
            }
        }
        else {
            Logger.getInstance().COMBI_DSI.log(10000000, 1245230);
        }
    }
    
    public void updateNumOfStateLines(final byte combiInfoNumOfStateLines, final int n) {
        Logger.getInstance().COMBI_DSI.log(10000000, "[CombiListener#updateNumOfStateLines] numOfStateLines: %1, valid: %2", combiInfoNumOfStateLines, n);
        if (n == 1) {
            CombiDisplayStatus.getInstance().combiInfoNumOfStateLines = combiInfoNumOfStateLines;
        }
        else {
            Logger.getInstance().COMBI_DSI.log(10000000, 1245231);
        }
    }
    
    public void updateNumOfListLines(final byte combiInfoNumOfListLines, final int n) {
        Logger.getInstance().COMBI_DSI.log(10000000, "[CombiListener#updateNumOfLines] numOfListLines: %1, valid: %2", combiInfoNumOfListLines, n);
        if (n == 1) {
            CombiDisplayStatus.getInstance().combiInfoNumOfListLines = combiInfoNumOfListLines;
        }
        else {
            Logger.getInstance().COMBI_DSI.log(10000000, 1245232);
        }
    }
    
    public void updateStateLineFrame(final CFrameStatus cFrameStatus, final int n) {
        Logger.getInstance().COMBI_DSI.log(10000000, "[CombiListener#updateStateLineFrame] visibilityState: %1, reason: %2, valid: %3", cFrameStatus.visibility, cFrameStatus.reason, n);
        if (n == 1) {
            CombiDisplayStatus.getInstance().setStatusFrameState(cFrameStatus.visibility, cFrameStatus.reason);
        }
        else {
            Logger.getInstance().COMBI_DSI.log(10000000, 1245233);
        }
    }
    
    public void updateListFrame(final CFrameStatus cFrameStatus, final int n) {
        Logger.getInstance().COMBI_DSI.log(10000000, "[CombiListener#updateListFrame] visibilityState: %1, reason: %2, valid: %3", cFrameStatus.visibility, cFrameStatus.reason, n);
        if (n == 1) {
            CombiDisplayStatus.getInstance().setListFrameState(cFrameStatus.visibility, cFrameStatus.reason);
        }
        else {
            Logger.getInstance().COMBI_DSI.log(10000000, 1245234);
        }
    }
    
    public void updateRouteGuidanceFrame(final CFrameStatus cFrameStatus, final int n) {
        Logger.getInstance().COMBI_DSI.log(10000000, "[CombiListener#updateRouteGuidanceFrame] visibilityState: %1, reason: %2, valid: %3", cFrameStatus.visibility, cFrameStatus.reason, n);
        if (n == 1) {
            CombiDisplayStatus.getInstance().setNaviFrameState(cFrameStatus.visibility, cFrameStatus.reason);
        }
        else {
            Logger.getInstance().COMBI_DSI.log(10000000, 1245235);
        }
    }
    
    public void frameState(final int n) {
        Logger.getInstance().COMBI_DSI.log(10000000, "[CombiListener#frameState] responseState: %1", n);
        if (CombiCommandQueue.getInstance().getActiveCommand() != null) {
            try {
                CombiCommandQueue.getInstance().getActiveCommand().dsiResponse(n);
            }
            catch (final Exception ex) {
                Logger.getInstance().COMBI_DSI.log(10000, 1245236);
            }
        }
        else {
            Logger.getInstance().COMBI_DSI.log(10000000, 1245237);
        }
    }
    
    public void updateCombiVersion(final CVersion combiInfoVersion, final int n) {
        if (n == 1) {
            CombiDisplayStatus.getInstance().combiInfoVersion = combiInfoVersion;
            if (combiInfoVersion.interfaceMajorVersion == 0 && combiInfoVersion.interfaceMinorVersion == 2) {
                CombiWidgetConnector.getInstance().setSignSetVersion(2);
            }
            else if (combiInfoVersion.interfaceMajorVersion < 2) {
                CombiWidgetConnector.getInstance().setSignSetVersion(1);
            }
            else if (combiInfoVersion.interfaceMajorVersion < 3) {
                CombiWidgetConnector.getInstance().setSignSetVersion(2);
            }
            Logger.getInstance().COMBI_DSI.log(10000000, "[CombiListener#updateCombiVersion] Combi Version delivered; SignSet Version (interface): %1.%2", combiInfoVersion.interfaceMajorVersion, combiInfoVersion.interfaceMinorVersion);
        }
        else {
            Logger.getInstance().COMBI_DSI.log(10000000, 1245238);
        }
    }
    
    public void asyncException(final int n, final String s, final int n2) {
        Logger.getInstance().COMBI_DSI.log(10000, 1245239, s, n, n2);
    }
}

/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.iconrenderer;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.iconrenderer.IconRenderer;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.iconrenderer.DSIIconrenderer;
import org.dsi.ifc.iconrenderer.TextRenderingInfo;

public class IconRendererSimulation
implements DSIIconrenderer {
    private IconRenderer iconHandler;
    private LogChannel logCh;
    private static final int RESOURCE_ID = 100000001;

    public IconRendererSimulation(IconRenderer iconRenderer, LogChannel logChannel) {
        this.iconHandler = iconRenderer;
        this.logCh = logChannel;
    }

    public void renderingInformationForRoadIcon(int n, int n2) throws DSINonFatalException, DSIFatalException {
        this.logCh.log(10000000, 2032530);
        this.iconHandler.renderingInformationForRoadIcon(100000001, new TextRenderingInfo(0, 0, 0, 0, 0));
    }

    public void resourceIdForPOIIcon(int n, int n2) throws DSINonFatalException, DSIFatalException {
        this.logCh.log(10000000, 2032530);
        Thread thread = new Thread(){

            public void run() {
                IconRendererSimulation.this.iconHandler.resourceIdForPOIIcon(100000001);
            }
        };
        thread.start();
    }

    public void resourceIdForTMCEventIcon(int n, int n2) throws DSINonFatalException, DSIFatalException {
        this.logCh.log(10000000, 2032530);
        this.iconHandler.resourceIdForTMCEventIcon(100000001);
    }

    public void clearNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
    }

    public void clearNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
    }

    public void clearNotification(short s, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
    }

    public String getName() {
        return null;
    }

    public String getServiceAdapterVersion() {
        return null;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
    }

    public void setNotification(short s, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
    }

    public void resourceIdForRoadClassIcon(int n, int n2) throws DSINonFatalException, DSIFatalException {
    }

    public void resourceIdForTargetIcon(int n) throws DSINonFatalException, DSIFatalException {
    }

    public void resourceIdForTrafficRegulationIcon(int n, int n2) throws DSINonFatalException, DSIFatalException {
    }
}


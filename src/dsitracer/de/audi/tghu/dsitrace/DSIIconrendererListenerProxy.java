/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.iconrenderer.DSIIconrendererListener
 *  org.dsi.ifc.iconrenderer.TextRenderingInfo
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractListenerTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_iconrenderer;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.iconrenderer.DSIIconrendererListener;
import org.dsi.ifc.iconrenderer.TextRenderingInfo;

public final class DSIIconrendererListenerProxy
extends AbstractListenerTraceProxy
implements DSIIconrendererListener {

    public DSIIconrendererListenerProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.iconrenderer.DSIIconrendererListener.class.getName());
    }

    public DSIIconrendererListenerProxy(ITraceRegistry iTraceRegistry, DSIListener dSIListener, int n) {
        super(iTraceRegistry, dSIListener, n);
        this.yySetTypeName(org.dsi.ifc.iconrenderer.DSIIconrendererListener.class.getName());
    }

    public void resourceIdForTMCEventIcon(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "resourceIdForTMCEventIcon");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIIconrendererListener)this.yyDestService).resourceIdForTMCEventIcon(n);
    }

    public void resourceIdForPOIIcon(int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "resourceIdForPOIIcon");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIIconrendererListener)this.yyDestService).resourceIdForPOIIcon(n);
    }

    public void renderingInformationForRoadIcon(int n, TextRenderingInfo textRenderingInfo) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "renderingInformationForRoadIcon");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    Transport_iconrenderer.packTextRenderingInfo(buffer, textRenderingInfo);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIIconrendererListener)this.yyDestService).renderingInformationForRoadIcon(n, textRenderingInfo);
    }

}


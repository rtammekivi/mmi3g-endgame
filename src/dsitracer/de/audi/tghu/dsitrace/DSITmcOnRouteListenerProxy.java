/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.tmc.DSITmcOnRouteListener
 *  org.dsi.ifc.tmc.TmcMessageExt
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractListenerTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_tmc;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.tmc.DSITmcOnRouteListener;
import org.dsi.ifc.tmc.TmcMessageExt;

public final class DSITmcOnRouteListenerProxy
extends AbstractListenerTraceProxy
implements DSITmcOnRouteListener {

    public DSITmcOnRouteListenerProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.tmc.DSITmcOnRouteListener.class.getName());
    }

    public DSITmcOnRouteListenerProxy(ITraceRegistry iTraceRegistry, DSIListener dSIListener, int n) {
        super(iTraceRegistry, dSIListener, n);
        this.yySetTypeName(org.dsi.ifc.tmc.DSITmcOnRouteListener.class.getName());
    }

    public void updateTmcMessagesAhead(TmcMessageExt[] tmcMessageExtArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateTmcMessagesAhead");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_tmc.packTmcMessageExtArray(buffer, tmcMessageExtArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITmcOnRouteListener)this.yyDestService).updateTmcMessagesAhead(tmcMessageExtArray, n);
    }

    public void updateUrgentMessages(TmcMessageExt[] tmcMessageExtArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateUrgentMessages");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_tmc.packTmcMessageExtArray(buffer, tmcMessageExtArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITmcOnRouteListener)this.yyDestService).updateUrgentMessages(tmcMessageExtArray, n);
    }

    public void tmcMessage(TmcMessageExt tmcMessageExt) {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "tmcMessage");
                if (n == 2) {
                    buffer.append("|");
                    Transport_tmc.packTmcMessageExt(buffer, tmcMessageExt);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSITmcOnRouteListener)this.yyDestService).tmcMessage(tmcMessageExt);
    }

}


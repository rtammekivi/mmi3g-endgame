/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.infotainmentrecorder.DSIInfotainmentRecorderListener
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractListenerTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.infotainmentrecorder.DSIInfotainmentRecorderListener;

public final class DSIInfotainmentRecorderListenerProxy
extends AbstractListenerTraceProxy
implements DSIInfotainmentRecorderListener {

    public DSIInfotainmentRecorderListenerProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.infotainmentrecorder.DSIInfotainmentRecorderListener.class.getName());
    }

    public DSIInfotainmentRecorderListenerProxy(ITraceRegistry iTraceRegistry, DSIListener dSIListener, int n) {
        super(iTraceRegistry, dSIListener, n);
        this.yySetTypeName(org.dsi.ifc.infotainmentrecorder.DSIInfotainmentRecorderListener.class.getName());
    }

    public void updateEnabledTriggers(boolean[] blArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateEnabledTriggers");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packBooleanArray(buffer, blArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIInfotainmentRecorderListener)this.yyDestService).updateEnabledTriggers(blArray, n);
    }

    public void updateAvailableFids(int[] nArray, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAvailableFids");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packIntArray(buffer, nArray);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIInfotainmentRecorderListener)this.yyDestService).updateAvailableFids(nArray, n);
    }

}


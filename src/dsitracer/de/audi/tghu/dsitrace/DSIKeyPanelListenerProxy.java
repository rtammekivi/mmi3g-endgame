/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.keypanel.DSIKeyPanelListener
 *  org.dsi.ifc.keypanel.EncoderInfo
 *  org.dsi.ifc.keypanel.KeyInfo
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractListenerTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_keypanel;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.keypanel.DSIKeyPanelListener;
import org.dsi.ifc.keypanel.EncoderInfo;
import org.dsi.ifc.keypanel.KeyInfo;

public final class DSIKeyPanelListenerProxy
extends AbstractListenerTraceProxy
implements DSIKeyPanelListener {

    public DSIKeyPanelListenerProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.keypanel.DSIKeyPanelListener.class.getName());
    }

    public DSIKeyPanelListenerProxy(ITraceRegistry iTraceRegistry, DSIListener dSIListener, int n) {
        super(iTraceRegistry, dSIListener, n);
        this.yySetTypeName(org.dsi.ifc.keypanel.DSIKeyPanelListener.class.getName());
    }

    public void updateKey(KeyInfo keyInfo, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateKey");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_keypanel.packKeyInfo(buffer, keyInfo);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIKeyPanelListener)this.yyDestService).updateKey(keyInfo, n);
    }

    public void updateEncoder(EncoderInfo encoderInfo, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateEncoder");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_keypanel.packEncoderInfo(buffer, encoderInfo);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIKeyPanelListener)this.yyDestService).updateEncoder(encoderInfo, n);
    }

}


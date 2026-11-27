/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.cardriverassistance.ACCCapabilities
 *  org.dsi.ifc.cardriverassistance.AWVCapabilities
 *  org.dsi.ifc.cardriverassistance.DSICarDriverAssistanceListener
 *  org.dsi.ifc.cardriverassistance.LDWCapabilities
 *  org.dsi.ifc.cardriverassistance.SWACapabilities
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractListenerTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_cardriverassistance;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.cardriverassistance.ACCCapabilities;
import org.dsi.ifc.cardriverassistance.AWVCapabilities;
import org.dsi.ifc.cardriverassistance.DSICarDriverAssistanceListener;
import org.dsi.ifc.cardriverassistance.LDWCapabilities;
import org.dsi.ifc.cardriverassistance.SWACapabilities;

public final class DSICarDriverAssistanceListenerProxy
extends AbstractListenerTraceProxy
implements DSICarDriverAssistanceListener {

    public DSICarDriverAssistanceListenerProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.cardriverassistance.DSICarDriverAssistanceListener.class.getName());
    }

    public DSICarDriverAssistanceListenerProxy(ITraceRegistry iTraceRegistry, DSIListener dSIListener, int n) {
        super(iTraceRegistry, dSIListener, n);
        this.yySetTypeName(org.dsi.ifc.cardriverassistance.DSICarDriverAssistanceListener.class.getName());
    }

    public void updateATTR_LDW_CAPABILITIES(LDWCapabilities lDWCapabilities, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_LDW_CAPABILITIES");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_cardriverassistance.packLDWCapabilities(buffer, lDWCapabilities);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarDriverAssistanceListener)this.yyDestService).updateATTR_LDW_CAPABILITIES(lDWCapabilities, n);
    }

    public void updateATTR_LDW_WARNING_TIME(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_LDW_WARNING_TIME");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarDriverAssistanceListener)this.yyDestService).updateATTR_LDW_WARNING_TIME(n, n2);
    }

    public void updateATTR_LDW_STEERING_WHEEL_VIBRATION(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_LDW_STEERING_WHEEL_VIBRATION");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarDriverAssistanceListener)this.yyDestService).updateATTR_LDW_STEERING_WHEEL_VIBRATION(n, n2);
    }

    public void updateATTR_LDW_SYSTEM(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_LDW_SYSTEM");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarDriverAssistanceListener)this.yyDestService).updateATTR_LDW_SYSTEM(n, n2);
    }

    public void updateATTR_SWA_CAPABILITIES(SWACapabilities sWACapabilities, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_SWA_CAPABILITIES");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_cardriverassistance.packSWACapabilities(buffer, sWACapabilities);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarDriverAssistanceListener)this.yyDestService).updateATTR_SWA_CAPABILITIES(sWACapabilities, n);
    }

    public void updateATTR_SWA_SYSTEM(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_SWA_SYSTEM");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarDriverAssistanceListener)this.yyDestService).updateATTR_SWA_SYSTEM(n, n2);
    }

    public void updateATTR_SWA_WARNING_TIME(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_SWA_WARNING_TIME");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarDriverAssistanceListener)this.yyDestService).updateATTR_SWA_WARNING_TIME(n, n2);
    }

    public void updateATTR_SWA_BRIGHTNESS(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_SWA_BRIGHTNESS");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarDriverAssistanceListener)this.yyDestService).updateATTR_SWA_BRIGHTNESS(n, n2);
    }

    public void updateATTR_SWA_FREQUENCE(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_SWA_FREQUENCE");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarDriverAssistanceListener)this.yyDestService).updateATTR_SWA_FREQUENCE(n, n2);
    }

    public void updateATTR_ACC_CAPABILITIES(ACCCapabilities aCCCapabilities, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_ACC_CAPABILITIES");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_cardriverassistance.packACCCapabilities(buffer, aCCCapabilities);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarDriverAssistanceListener)this.yyDestService).updateATTR_ACC_CAPABILITIES(aCCCapabilities, n);
    }

    public void updateATTR_ACC_GONG_VOLUME(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_ACC_GONG_VOLUME");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarDriverAssistanceListener)this.yyDestService).updateATTR_ACC_GONG_VOLUME(n, n2);
    }

    public void updateATTR_ACC_TIME_GAP(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_ACC_TIME_GAP");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarDriverAssistanceListener)this.yyDestService).updateATTR_ACC_TIME_GAP(n, n2);
    }

    public void updateATTR_ACC_DRIVING_PROGRAM(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_ACC_DRIVING_PROGRAM");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarDriverAssistanceListener)this.yyDestService).updateATTR_ACC_DRIVING_PROGRAM(n, n2);
    }

    public void updateATTR_AWV_CAPABILITIES(AWVCapabilities aWVCapabilities, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_AWV_CAPABILITIES");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_cardriverassistance.packAWVCapabilities(buffer, aWVCapabilities);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarDriverAssistanceListener)this.yyDestService).updateATTR_AWV_CAPABILITIES(aWVCapabilities, n);
    }

    public void updateATTR_AWV_SYSTEM(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_AWV_SYSTEM");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarDriverAssistanceListener)this.yyDestService).updateATTR_AWV_SYSTEM(n, n2);
    }

    public void updateATTR_AWV_WARNING(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_AWV_WARNING");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarDriverAssistanceListener)this.yyDestService).updateATTR_AWV_WARNING(n, n2);
    }

}


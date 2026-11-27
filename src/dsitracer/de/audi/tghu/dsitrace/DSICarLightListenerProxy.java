/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.carlight.DSICarLightListener
 *  org.dsi.ifc.carlight.ExtLightCapabilities
 *  org.dsi.ifc.carlight.IntLightCapabilities
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractListenerTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_carlight;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.carlight.DSICarLightListener;
import org.dsi.ifc.carlight.ExtLightCapabilities;
import org.dsi.ifc.carlight.IntLightCapabilities;

public final class DSICarLightListenerProxy
extends AbstractListenerTraceProxy
implements DSICarLightListener {

    public DSICarLightListenerProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.carlight.DSICarLightListener.class.getName());
    }

    public DSICarLightListenerProxy(ITraceRegistry iTraceRegistry, DSIListener dSIListener, int n) {
        super(iTraceRegistry, dSIListener, n);
        this.yySetTypeName(org.dsi.ifc.carlight.DSICarLightListener.class.getName());
    }

    public void updateATTR_INTLIGHT_CAPABILITIES(IntLightCapabilities intLightCapabilities, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_INTLIGHT_CAPABILITIES");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carlight.packIntLightCapabilities(buffer, intLightCapabilities);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarLightListener)this.yyDestService).updateATTR_INTLIGHT_CAPABILITIES(intLightCapabilities, n);
    }

    public void updateATTR_INTLIGHT_ACTIVE_PROFILE(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_INTLIGHT_ACTIVE_PROFILE");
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
        ((DSICarLightListener)this.yyDestService).updateATTR_INTLIGHT_ACTIVE_PROFILE(n, n2);
    }

    public void updateATTR_INTLIGHT_STANDARD(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_INTLIGHT_STANDARD");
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
        ((DSICarLightListener)this.yyDestService).updateATTR_INTLIGHT_STANDARD(n, n2);
    }

    public void updateATTR_INTLIGHT_HIGHWAY(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_INTLIGHT_HIGHWAY");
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
        ((DSICarLightListener)this.yyDestService).updateATTR_INTLIGHT_HIGHWAY(n, n2);
    }

    public void updateATTR_INTLIGHT_CITY(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_INTLIGHT_CITY");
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
        ((DSICarLightListener)this.yyDestService).updateATTR_INTLIGHT_CITY(n, n2);
    }

    public void updateATTR_INTLIGHT_COCKPIT(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_INTLIGHT_COCKPIT");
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
        ((DSICarLightListener)this.yyDestService).updateATTR_INTLIGHT_COCKPIT(n, n2);
    }

    public void updateATTR_INTLIGHT_FOND(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_INTLIGHT_FOND");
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
        ((DSICarLightListener)this.yyDestService).updateATTR_INTLIGHT_FOND(n, n2);
    }

    public void updateATTR_INTLIGHT_ADDON1(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_INTLIGHT_ADDON1");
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
        ((DSICarLightListener)this.yyDestService).updateATTR_INTLIGHT_ADDON1(n, n2);
    }

    public void updateATTR_INTLIGHT_ADDON2(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_INTLIGHT_ADDON2");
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
        ((DSICarLightListener)this.yyDestService).updateATTR_INTLIGHT_ADDON2(n, n2);
    }

    public void updateATTR_EXTLIGHT_CAPABILITIES(ExtLightCapabilities extLightCapabilities, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_EXTLIGHT_CAPABILITIES");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carlight.packExtLightCapabilities(buffer, extLightCapabilities);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarLightListener)this.yyDestService).updateATTR_EXTLIGHT_CAPABILITIES(extLightCapabilities, n);
    }

    public void updateATTR_EXTLIGHT_COMING_HOME(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_EXTLIGHT_COMING_HOME");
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
        ((DSICarLightListener)this.yyDestService).updateATTR_EXTLIGHT_COMING_HOME(n, n2);
    }

    public void updateATTR_EXTLIGHT_LEAVING_HOME(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_EXTLIGHT_LEAVING_HOME");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarLightListener)this.yyDestService).updateATTR_EXTLIGHT_LEAVING_HOME(bl, n);
    }

    public void updateATTR_EXTLIGHT_SWITCH_ON_SENSITIVITY(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_EXTLIGHT_SWITCH_ON_SENSITIVITY");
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
        ((DSICarLightListener)this.yyDestService).updateATTR_EXTLIGHT_SWITCH_ON_SENSITIVITY(n, n2);
    }

    public void updateATTR_EXTLIGHT_FULL_BEAM(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_EXTLIGHT_FULL_BEAM");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarLightListener)this.yyDestService).updateATTR_EXTLIGHT_FULL_BEAM(bl, n);
    }

    public void updateATTR_EXTLIGHT_DAYLIGHT(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_EXTLIGHT_DAYLIGHT");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarLightListener)this.yyDestService).updateATTR_EXTLIGHT_DAYLIGHT(bl, n);
    }

    public void updateATTR_EXTLIGHT_TOURIST_LIGHT(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateATTR_EXTLIGHT_TOURIST_LIGHT");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarLightListener)this.yyDestService).updateATTR_EXTLIGHT_TOURIST_LIGHT(bl, n);
    }

}


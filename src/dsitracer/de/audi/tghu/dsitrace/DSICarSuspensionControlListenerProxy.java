/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.carsuspensioncontrol.AirSuspensionCapabilities
 *  org.dsi.ifc.carsuspensioncontrol.CharismaCapabilities
 *  org.dsi.ifc.carsuspensioncontrol.DSICarSuspensionControlListener
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractListenerTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_carsuspensioncontrol;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.carsuspensioncontrol.AirSuspensionCapabilities;
import org.dsi.ifc.carsuspensioncontrol.CharismaCapabilities;
import org.dsi.ifc.carsuspensioncontrol.DSICarSuspensionControlListener;

public final class DSICarSuspensionControlListenerProxy
extends AbstractListenerTraceProxy
implements DSICarSuspensionControlListener {

    public DSICarSuspensionControlListenerProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.carsuspensioncontrol.DSICarSuspensionControlListener.class.getName());
    }

    public DSICarSuspensionControlListenerProxy(ITraceRegistry iTraceRegistry, DSIListener dSIListener, int n) {
        super(iTraceRegistry, dSIListener, n);
        this.yySetTypeName(org.dsi.ifc.carsuspensioncontrol.DSICarSuspensionControlListener.class.getName());
    }

    public void updateCharismaCapabilities(CharismaCapabilities charismaCapabilities, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateCharismaCapabilities");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carsuspensioncontrol.packCharismaCapabilities(buffer, charismaCapabilities);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarSuspensionControlListener)this.yyDestService).updateCharismaCapabilities(charismaCapabilities, n);
    }

    public void updateCharismaDriveConcept(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateCharismaDriveConcept");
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
        ((DSICarSuspensionControlListener)this.yyDestService).updateCharismaDriveConcept(n, n2);
    }

    public void updateCharismaSteering(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateCharismaSteering");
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
        ((DSICarSuspensionControlListener)this.yyDestService).updateCharismaSteering(n, n2);
    }

    public void updateCharismaSuspensionControl(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateCharismaSuspensionControl");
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
        ((DSICarSuspensionControlListener)this.yyDestService).updateCharismaSuspensionControl(n, n2);
    }

    public void updateCharismaQuattroSport(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateCharismaQuattroSport");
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
        ((DSICarSuspensionControlListener)this.yyDestService).updateCharismaQuattroSport(n, n2);
    }

    public void updateCharismaActiveProfile(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateCharismaActiveProfile");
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
        ((DSICarSuspensionControlListener)this.yyDestService).updateCharismaActiveProfile(n, n2);
    }

    public void updateAirSuspensionCapabilities(AirSuspensionCapabilities airSuspensionCapabilities, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAirSuspensionCapabilities");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carsuspensioncontrol.packAirSuspensionCapabilities(buffer, airSuspensionCapabilities);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarSuspensionControlListener)this.yyDestService).updateAirSuspensionCapabilities(airSuspensionCapabilities, n);
    }

    public void updateAirSuspensionActiveProfile(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAirSuspensionActiveProfile");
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
        ((DSICarSuspensionControlListener)this.yyDestService).updateAirSuspensionActiveProfile(n, n2);
    }

    public void updateAirSuspensionActualNiveau(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAirSuspensionActualNiveau");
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
        ((DSICarSuspensionControlListener)this.yyDestService).updateAirSuspensionActualNiveau(n, n2);
    }

    public void updateAirSuspensionTargetNiveau(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAirSuspensionTargetNiveau");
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
        ((DSICarSuspensionControlListener)this.yyDestService).updateAirSuspensionTargetNiveau(n, n2);
    }

    public void updateAirSuspensionLiftVehicle(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAirSuspensionLiftVehicle");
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
        ((DSICarSuspensionControlListener)this.yyDestService).updateAirSuspensionLiftVehicle(bl, n);
    }

    public void updateAirSuspensionSinkVehicle(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAirSuspensionSinkVehicle");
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
        ((DSICarSuspensionControlListener)this.yyDestService).updateAirSuspensionSinkVehicle(bl, n);
    }

    public void updateAirSuspensionLoadingMode(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAirSuspensionLoadingMode");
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
        ((DSICarSuspensionControlListener)this.yyDestService).updateAirSuspensionLoadingMode(bl, n);
    }

    public void updateAirSuspensionTrailerMode(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAirSuspensionTrailerMode");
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
        ((DSICarSuspensionControlListener)this.yyDestService).updateAirSuspensionTrailerMode(bl, n);
    }

    public void updateAirSuspensionCarJackMode(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateAirSuspensionCarJackMode");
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
        ((DSICarSuspensionControlListener)this.yyDestService).updateAirSuspensionCarJackMode(bl, n);
    }

}


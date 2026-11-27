/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.carcomfort.DSICarComfortListener
 *  org.dsi.ifc.carcomfort.DoorLockingCapabilities
 *  org.dsi.ifc.carcomfort.DoorLockingComfort
 *  org.dsi.ifc.carcomfort.DoorLockingFunctionality
 *  org.dsi.ifc.carcomfort.RDKCapabilities
 *  org.dsi.ifc.carcomfort.RDKCurrentPressures
 *  org.dsi.ifc.carcomfort.RDKCurrentTemperatures
 *  org.dsi.ifc.carcomfort.RDKSensorStatus
 *  org.dsi.ifc.carcomfort.RDKTargetPressures
 *  org.dsi.ifc.carcomfort.RDKTireStatus
 *  org.dsi.ifc.carcomfort.SeatMemory
 *  org.dsi.ifc.carcomfort.SeatmemoryCapabilities
 *  org.dsi.ifc.carcomfort.WiperCapabilities
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractListenerTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_carcomfort;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.carcomfort.DSICarComfortListener;
import org.dsi.ifc.carcomfort.DoorLockingCapabilities;
import org.dsi.ifc.carcomfort.DoorLockingComfort;
import org.dsi.ifc.carcomfort.DoorLockingFunctionality;
import org.dsi.ifc.carcomfort.RDKCapabilities;
import org.dsi.ifc.carcomfort.RDKCurrentPressures;
import org.dsi.ifc.carcomfort.RDKCurrentTemperatures;
import org.dsi.ifc.carcomfort.RDKSensorStatus;
import org.dsi.ifc.carcomfort.RDKTargetPressures;
import org.dsi.ifc.carcomfort.RDKTireStatus;
import org.dsi.ifc.carcomfort.SeatMemory;
import org.dsi.ifc.carcomfort.SeatmemoryCapabilities;
import org.dsi.ifc.carcomfort.WiperCapabilities;

public final class DSICarComfortListenerProxy
extends AbstractListenerTraceProxy
implements DSICarComfortListener {

    public DSICarComfortListenerProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.carcomfort.DSICarComfortListener.class.getName());
    }

    public DSICarComfortListenerProxy(ITraceRegistry iTraceRegistry, DSIListener dSIListener, int n) {
        super(iTraceRegistry, dSIListener, n);
        this.yySetTypeName(org.dsi.ifc.carcomfort.DSICarComfortListener.class.getName());
    }

    public void updateSeatMemoryCapabilities(SeatmemoryCapabilities seatmemoryCapabilities, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSeatMemoryCapabilities");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carcomfort.packSeatmemoryCapabilities(buffer, seatmemoryCapabilities);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarComfortListener)this.yyDestService).updateSeatMemoryCapabilities(seatmemoryCapabilities, n);
    }

    public void updateSeatMemorySpecialPosition(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSeatMemorySpecialPosition");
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
        ((DSICarComfortListener)this.yyDestService).updateSeatMemorySpecialPosition(n, n2);
    }

    public void updateSeatMemoryFrontLeftStopButton(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSeatMemoryFrontLeftStopButton");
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
        ((DSICarComfortListener)this.yyDestService).updateSeatMemoryFrontLeftStopButton(bl, n);
    }

    public void updateSeatMemoryFrontRightStopButton(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSeatMemoryFrontRightStopButton");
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
        ((DSICarComfortListener)this.yyDestService).updateSeatMemoryFrontRightStopButton(bl, n);
    }

    public void updateSeatMemoryRearLeftStopButton(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSeatMemoryRearLeftStopButton");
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
        ((DSICarComfortListener)this.yyDestService).updateSeatMemoryRearLeftStopButton(bl, n);
    }

    public void updateSeatMemoryRearRightStopButton(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSeatMemoryRearRightStopButton");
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
        ((DSICarComfortListener)this.yyDestService).updateSeatMemoryRearRightStopButton(bl, n);
    }

    public void updateSeatMemoryCoDriverDisplacement(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSeatMemoryCoDriverDisplacement");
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
        ((DSICarComfortListener)this.yyDestService).updateSeatMemoryCoDriverDisplacement(bl, n);
    }

    public void updateSeatMemoryEasyEntryRearLeft(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSeatMemoryEasyEntryRearLeft");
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
        ((DSICarComfortListener)this.yyDestService).updateSeatMemoryEasyEntryRearLeft(bl, n);
    }

    public void updateSeatMemoryEasyEntryRearRight(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSeatMemoryEasyEntryRearRight");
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
        ((DSICarComfortListener)this.yyDestService).updateSeatMemoryEasyEntryRearRight(bl, n);
    }

    public void updateSeatMemoryRadioKeyMode(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSeatMemoryRadioKeyMode");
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
        ((DSICarComfortListener)this.yyDestService).updateSeatMemoryRadioKeyMode(n, n2);
    }

    public void updateSeatMemoryRadioKeyPos(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSeatMemoryRadioKeyPos");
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
        ((DSICarComfortListener)this.yyDestService).updateSeatMemoryRadioKeyPos(n, n2);
    }

    public void updateSeatMemoryRadioKeyAutomatic(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSeatMemoryRadioKeyAutomatic");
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
        ((DSICarComfortListener)this.yyDestService).updateSeatMemoryRadioKeyAutomatic(bl, n);
    }

    public void updateSeatMemoryFPIAutomatic(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSeatMemoryFPIAutomatic");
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
        ((DSICarComfortListener)this.yyDestService).updateSeatMemoryFPIAutomatic(bl, n);
    }

    public void updateSeatMemory(SeatMemory seatMemory, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSeatMemory");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carcomfort.packSeatMemory(buffer, seatMemory);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarComfortListener)this.yyDestService).updateSeatMemory(seatMemory, n);
    }

    public void updateRDKCapabilities(RDKCapabilities rDKCapabilities, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRDKCapabilities");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carcomfort.packRDKCapabilities(buffer, rDKCapabilities);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarComfortListener)this.yyDestService).updateRDKCapabilities(rDKCapabilities, n);
    }

    public void updateRDKCurrentPressures(RDKCurrentPressures rDKCurrentPressures, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRDKCurrentPressures");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carcomfort.packRDKCurrentPressures(buffer, rDKCurrentPressures);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarComfortListener)this.yyDestService).updateRDKCurrentPressures(rDKCurrentPressures, n);
    }

    public void updateRDKTargetPressures(RDKTargetPressures rDKTargetPressures, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRDKTargetPressures");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carcomfort.packRDKTargetPressures(buffer, rDKTargetPressures);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarComfortListener)this.yyDestService).updateRDKTargetPressures(rDKTargetPressures, n);
    }

    public void updateRDKCurrentTemperatures(RDKCurrentTemperatures rDKCurrentTemperatures, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRDKCurrentTemperatures");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carcomfort.packRDKCurrentTemperatures(buffer, rDKCurrentTemperatures);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarComfortListener)this.yyDestService).updateRDKCurrentTemperatures(rDKCurrentTemperatures, n);
    }

    public void updateRDKTireStatus(RDKTireStatus rDKTireStatus, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRDKTireStatus");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carcomfort.packRDKTireStatus(buffer, rDKTireStatus);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarComfortListener)this.yyDestService).updateRDKTireStatus(rDKTireStatus, n);
    }

    public void updateRDKSensorStatus(RDKSensorStatus rDKSensorStatus, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRDKSensorStatus");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carcomfort.packRDKSensorStatus(buffer, rDKSensorStatus);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarComfortListener)this.yyDestService).updateRDKSensorStatus(rDKSensorStatus, n);
    }

    public void updateRDKStatus(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateRDKStatus");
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
        ((DSICarComfortListener)this.yyDestService).updateRDKStatus(bl, n);
    }

    public void updateDoorLockingCapabilities(DoorLockingCapabilities doorLockingCapabilities, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateDoorLockingCapabilities");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carcomfort.packDoorLockingCapabilities(buffer, doorLockingCapabilities);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarComfortListener)this.yyDestService).updateDoorLockingCapabilities(doorLockingCapabilities, n);
    }

    public void updateDoorLockingTheftWarning(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateDoorLockingTheftWarning");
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
        ((DSICarComfortListener)this.yyDestService).updateDoorLockingTheftWarning(bl, n);
    }

    public void updateDoorLockingMirrorProtection(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateDoorLockingMirrorProtection");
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
        ((DSICarComfortListener)this.yyDestService).updateDoorLockingMirrorProtection(bl, n);
    }

    public void updateDoorLockingHeckLock(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateDoorLockingHeckLock");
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
        ((DSICarComfortListener)this.yyDestService).updateDoorLockingHeckLock(bl, n);
    }

    public void updateDoorLockingAutoLock(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateDoorLockingAutoLock");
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
        ((DSICarComfortListener)this.yyDestService).updateDoorLockingAutoLock(bl, n);
    }

    public void updateDoorLockingFunctionality(DoorLockingFunctionality doorLockingFunctionality, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateDoorLockingFunctionality");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carcomfort.packDoorLockingFunctionality(buffer, doorLockingFunctionality);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarComfortListener)this.yyDestService).updateDoorLockingFunctionality(doorLockingFunctionality, n);
    }

    public void updateDoorLockingHeckrollo(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateDoorLockingHeckrollo");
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
        ((DSICarComfortListener)this.yyDestService).updateDoorLockingHeckrollo(bl, n);
    }

    public void updateDoorLockingSunRoof(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateDoorLockingSunRoof");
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
        ((DSICarComfortListener)this.yyDestService).updateDoorLockingSunRoof(bl, n);
    }

    public void updateDoorLockingComfort(DoorLockingComfort doorLockingComfort, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateDoorLockingComfort");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carcomfort.packDoorLockingComfort(buffer, doorLockingComfort);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarComfortListener)this.yyDestService).updateDoorLockingComfort(doorLockingComfort, n);
    }

    public void updateWiperCapabilities(WiperCapabilities wiperCapabilities, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateWiperCapabilities");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_carcomfort.packWiperCapabilities(buffer, wiperCapabilities);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarComfortListener)this.yyDestService).updateWiperCapabilities(wiperCapabilities, n);
    }

    public void updateWiperServicePosition(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateWiperServicePosition");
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
        ((DSICarComfortListener)this.yyDestService).updateWiperServicePosition(bl, n);
    }

    public void updateWiperWinterPosition(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateWiperWinterPosition");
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
        ((DSICarComfortListener)this.yyDestService).updateWiperWinterPosition(bl, n);
    }

    public void updateWiperTearsWiping(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateWiperTearsWiping");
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
        ((DSICarComfortListener)this.yyDestService).updateWiperTearsWiping(bl, n);
    }

    public void updateWiperRearWiping(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateWiperRearWiping");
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
        ((DSICarComfortListener)this.yyDestService).updateWiperRearWiping(bl, n);
    }

    public void updateWiperRainSensor(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateWiperRainSensor");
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
        ((DSICarComfortListener)this.yyDestService).updateWiperRainSensor(bl, n);
    }

    public void updateWiperRainSensorConfig(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateWiperRainSensorConfig");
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
        ((DSICarComfortListener)this.yyDestService).updateWiperRainSensorConfig(n, n2);
    }

    public void acknowledgeRDKEducateSensors() {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "acknowledgeRDKEducateSensors");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarComfortListener)this.yyDestService).acknowledgeRDKEducateSensors();
    }

    public void acknowledgeRDKSavePressures() {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "acknowledgeRDKSavePressures");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSICarComfortListener)this.yyDestService).acknowledgeRDKSavePressures();
    }

}


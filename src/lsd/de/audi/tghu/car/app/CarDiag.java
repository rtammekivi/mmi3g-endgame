/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.car.app;

import de.audi.atip.base.Framework;
import de.audi.atip.diag.sw.SwDiagnosisGateway;
import de.audi.atip.hmi.HMIServicePopin;
import de.audi.tghu.car.app.CarMenus;
import org.dsi.ifc.carclimate.ACAirVolume;
import org.dsi.ifc.carclimate.ACConfiguration;
import org.dsi.ifc.carclimate.ACPopupRequest;
import org.dsi.ifc.carservice.SClampSignal;

public class CarDiag
implements SwDiagnosisGateway {
    private CarMenus carMenus;
    String[] diagnosisKeys = new String[]{"ModelBank"};
    private static final String[] cmds = new String[]{"SHOW_POPUP", "HIDE_POPUP", "ACK_POPUP", "AC_Distribution", "AC_Temperature", "AC_Volume", "AC_SeatHeater", "AC_SeatVentilation", "SHOW_POPIN", "HIDE_POPIN", "SPEED_01", "MOTOR_STOP_TF", "CLAMP15_01", "REVOLUTION_01", "TEMP_IN_SZ_TF", "CHARISMA_ACTIVE_PROFILE"};

    public CarDiag(CarMenus carMenus) {
        this.carMenus = carMenus;
    }

    public int getId() {
        return this.carMenus.getId();
    }

    public String[] getKeys() {
        return this.diagnosisKeys;
    }

    public String getName() {
        return "AppCar";
    }

    public Object getValue(String string) {
        if ("ModelBank".equals(string)) {
            return this.carMenus.modelBank;
        }
        return null;
    }

    public String[] getCommands() {
        return cmds;
    }

    public int processCommand(String string, Object object) {
        if (string.equals("SHOW_POPUP")) {
            if (((String)object).toLowerCase().indexOf("opsinrv") != -1) {
                this.carMenus.parkingProcessor.updateActiveOpsRvcMode(3, 1);
            } else if (((String)object).toLowerCase().indexOf("rv") != -1) {
                this.carMenus.parkingProcessor.updateActiveOpsRvcMode(2, 1);
            } else if (((String)object).toLowerCase().indexOf("ops") != -1) {
                this.carMenus.parkingProcessor.updateActiveOpsRvcMode(1, 1);
            } else if (((String)object).toLowerCase().indexOf("pi") != -1) {
                System.err.println("##### SHOW_POPUP: PopIn");
                this.carMenus.climateProcessor.requestPopup(0, 5, 2, 2);
            } else if (((String)object).toLowerCase().indexOf("popin") != -1) {
                ((HMIServicePopin)((Object)Framework.getHMIService())).showPopin(0, 60099);
                ((HMIServicePopin)((Object)Framework.getHMIService())).showPopin(0, 60108);
            } else if (((String)object).toLowerCase().indexOf("p2") != -1) {
                System.err.println("##### SHOW_POPUP: PopIn2");
                this.carMenus.climateProcessor.requestPopup(0, 2, 2, 2);
            } else if (((String)object).toLowerCase().indexOf("sv") != -1) {
                this.carMenus.parkingProcessor.updateActiveSvcMode(1, 1);
            } else {
                int n;
                try {
                    n = Integer.parseInt((String)object);
                    Framework.getHMIService().showPopup(n);
                }
                catch (Exception exception) {
                    exception.printStackTrace();
                }
            }
        } else if (string.equals("HIDE_POPUP")) {
            if (((String)object).toLowerCase().indexOf("opsinrv") != -1) {
                this.carMenus.parkingProcessor.cancelPopup(3);
            } else if (((String)object).toLowerCase().indexOf("rv") != -1) {
                this.carMenus.parkingProcessor.cancelPopup(2);
            } else if (((String)object).toLowerCase().indexOf("ops") != -1) {
                this.carMenus.parkingProcessor.cancelPopup(1);
            } else if (((String)object).toLowerCase().indexOf("pi") != -1) {
                this.carMenus.climateProcessor.cancelPopup(2, 2, 2, 2);
            } else if (((String)object).toLowerCase().indexOf("sv") != -1) {
                this.carMenus.parkingProcessor.cancelPopupSvc(1);
            } else if (((String)object).toLowerCase().indexOf("popin") != -1) {
                ((HMIServicePopin)((Object)Framework.getHMIService())).removePopin(0, 60099);
                ((HMIServicePopin)((Object)Framework.getHMIService())).removePopin(0, 60108);
            } else {
                int n;
                try {
                    n = Integer.parseInt((String)object);
                    Framework.getHMIService().removePopup(n);
                }
                catch (Exception exception) {
                    exception.printStackTrace();
                }
            }
        } else if (string.equals("ACK_POPUP")) {
            if (((String)object).toLowerCase().indexOf("opsinrv") != -1) {
                this.carMenus.parkingProcessor.acknowledgePopup(3);
            } else if (((String)object).toLowerCase().indexOf("rv") != -1) {
                this.carMenus.parkingProcessor.acknowledgePopup(2);
            } else if (((String)object).toLowerCase().indexOf("ops") != -1) {
                this.carMenus.parkingProcessor.acknowledgePopup(1);
            } else if (((String)object).toLowerCase().indexOf("sv") != -1) {
                this.carMenus.parkingProcessor.acknowledgePopupSvc(1);
            }
        } else if (string.equals("SHOW_POPIN")) {
            if (((String)object).toLowerCase().indexOf("rsh") != -1) {
                this.carMenus.climateProcessor.updateACRequestPopupMode(new ACPopupRequest(0, 0, 3, 0), 1);
            } else if (((String)object).toLowerCase().indexOf("rsv") != -1) {
                this.carMenus.climateProcessor.updateACRequestPopupMode(new ACPopupRequest(0, 0, 4, 0), 1);
            } else if (((String)object).toLowerCase().indexOf("rd") != -1) {
                this.carMenus.climateProcessor.updateACRequestPopupMode(new ACPopupRequest(0, 0, 1, 0), 1);
            } else if (((String)object).toLowerCase().indexOf("rt") != -1) {
                this.carMenus.climateProcessor.updateACRequestPopupMode(new ACPopupRequest(0, 0, 0, 2), 1);
            } else if (((String)object).toLowerCase().indexOf("rv") != -1) {
                this.carMenus.climateProcessor.updateACRequestPopupMode(new ACPopupRequest(0, 0, 5, 0), 1);
            } else if (((String)object).toLowerCase().indexOf("sh2") != -1) {
                this.carMenus.climateProcessor.updateACRequestPopupMode(new ACPopupRequest(3, 3, 2, 2), 1);
            } else if (((String)object).toLowerCase().indexOf("sv2") != -1) {
                this.carMenus.climateProcessor.updateACRequestPopupMode(new ACPopupRequest(4, 4, 2, 2), 1);
            } else if (((String)object).toLowerCase().indexOf("d2") != -1) {
                this.carMenus.climateProcessor.updateACRequestPopupMode(new ACPopupRequest(1, 1, 0, 0), 1);
            } else if (((String)object).toLowerCase().indexOf("t2") != -1) {
                this.carMenus.climateProcessor.updateACRequestPopupMode(new ACPopupRequest(2, 2, 0, 0), 1);
            } else if (((String)object).toLowerCase().indexOf("v2") != -1) {
                this.carMenus.climateProcessor.updateACRequestPopupMode(new ACPopupRequest(5, 5, 0, 0), 1);
            } else if (((String)object).toLowerCase().indexOf("sh") != -1) {
                this.carMenus.climateProcessor.updateACRequestPopupMode(new ACPopupRequest(3, 0, 2, 2), 1);
            } else if (((String)object).toLowerCase().indexOf("sv") != -1) {
                this.carMenus.climateProcessor.updateACRequestPopupMode(new ACPopupRequest(4, 0, 2, 2), 1);
            } else if (((String)object).toLowerCase().indexOf("d") != -1) {
                this.carMenus.climateProcessor.updateACRequestPopupMode(new ACPopupRequest(1, 0, 0, 0), 1);
            } else if (((String)object).toLowerCase().indexOf("t") != -1) {
                this.carMenus.climateProcessor.updateACRequestPopupMode(new ACPopupRequest(2, 0, 0, 0), 1);
            } else if (((String)object).toLowerCase().indexOf("v") != -1) {
                this.carMenus.climateProcessor.updateACRequestPopupMode(new ACPopupRequest(5, 0, 0, 0), 1);
            } else if (((String)object).toLowerCase().indexOf("popin") != -1) {
                ((HMIServicePopin)((Object)Framework.getHMIService())).showPopin(0, 60099);
                ((HMIServicePopin)((Object)Framework.getHMIService())).showPopin(0, 60108);
            } else if (((String)object).toLowerCase().indexOf("p2") != -1) {
                this.carMenus.climateProcessor.requestPopup(0, 2, 2, 2);
            }
        } else if (string.equals("HIDE_POPIN")) {
            this.carMenus.climateProcessor.cancelPopup(2, 2, 2, 2);
        } else if (string.equals("AC_Temperature")) {
            int n = 0;
            try {
                n = Integer.parseInt((String)object);
                if (n < 0 || n > 26) {
                    n = 0;
                }
            }
            catch (Exception exception) {
                exception.printStackTrace();
            }
            this.carMenus.climateProcessor.updateACTempFrontLeft(n, 1);
            this.carMenus.climateProcessor.updateACTempFrontRight(n, 1);
            this.carMenus.climateProcessor.updateACTempRearLeft(n, 1);
            this.carMenus.climateProcessor.updateACTempRearRight(n, 1);
        } else if (string.equals("AC_Volume")) {
            int n = 0;
            try {
                n = Integer.parseInt((String)object);
                if (n < 0 || n > 12) {
                    n = 0;
                }
            }
            catch (Exception exception) {
                exception.printStackTrace();
            }
            this.carMenus.climateProcessor.updateACAirVolumeFrontLeft(new ACAirVolume(n, true, 5), 1);
            this.carMenus.climateProcessor.updateACAirVolumeFrontRight(new ACAirVolume(n, true, 10), 1);
            this.carMenus.climateProcessor.updateACAirVolumeRearLeft(new ACAirVolume(n, false, 10), 1);
            this.carMenus.climateProcessor.updateACAirVolumeRearRight(new ACAirVolume(n, false, 10), 1);
        } else if (string.equals("AC_Distribution")) {
            int n = 0;
            try {
                n = Integer.parseInt((String)object);
                if (n < 0 || n > 8) {
                    n = 0;
                }
            }
            catch (Exception exception) {
                exception.printStackTrace();
            }
            this.carMenus.climateProcessor.updateACAirDistributionFrontLeft(n, 1);
            this.carMenus.climateProcessor.updateACAirDistributionFrontRight(n, 1);
            this.carMenus.climateProcessor.updateACAirDistributionRearLeft(n, 1);
            this.carMenus.climateProcessor.updateACAirDistributionRearRight(n, 1);
        } else if (string.equals("AC_SeatHeater")) {
            int n = 0;
            try {
                n = Integer.parseInt((String)object);
                if (n < 0 || n > 6) {
                    n = 0;
                }
            }
            catch (Exception exception) {
                exception.printStackTrace();
            }
            this.carMenus.climateProcessor.updateSEATHeaterFrontLeft(n, 1);
            this.carMenus.climateProcessor.updateSEATHeaterFrontRight(n, 1);
            this.carMenus.climateProcessor.updateSEATHeaterRearLeft(n, 1);
            this.carMenus.climateProcessor.updateSEATHeaterRearRight(n, 1);
        } else if (string.equals("AC_SeatVentilation")) {
            int n = 0;
            try {
                n = Integer.parseInt((String)object);
                if (n < 0 || n > 6) {
                    n = 0;
                }
            }
            catch (Exception exception) {
                exception.printStackTrace();
            }
            this.carMenus.climateProcessor.updateSEATVentilationFrontLeft(n, 1);
            this.carMenus.climateProcessor.updateSEATVentilationFrontRight(n, 1);
            this.carMenus.climateProcessor.updateSEATVentilationRearLeft(n, 1);
            this.carMenus.climateProcessor.updateSEATVentilationRearRight(n, 1);
        } else if (string.equals("SPEED_01")) {
            int n = 0;
            try {
                n = Integer.parseInt((String)object);
                if (n > 0) {
                    n = 1;
                }
            }
            catch (Exception exception) {
                exception.printStackTrace();
            }
            this.carMenus.serviceProcessor.updateCarVelocityThreshold(n == 0 ? false : true, 1);
            Framework.getSysApp().updateCarVelocityThreshold(n == 0 ? false : true, 1);
            Framework.getSysApp().updateTVVelocityThreshold(n == 0 ? false : true, 1);
        } else if (string.equals("MOTOR_STOP_TF")) {
            boolean bl = ((String)object).toUpperCase().indexOf(84) != -1;
            this.carMenus.serviceProcessor.updateMotorDataStopFlag(bl, 1);
            Framework.getSysApp().updateMotorDataStopFlag(bl, 1);
        } else if (string.equals("REVOLUTION_01")) {
            int n = 0;
            try {
                n = Integer.parseInt((String)object);
                if (n > 0) {
                    n = 1;
                }
            }
            catch (Exception exception) {
                exception.printStackTrace();
            }
            this.carMenus.serviceProcessor.updateRevolution(n, 1);
            Framework.getSysApp().updateRevolution(n, 1);
        } else if (string.equals("CLAMP15_01")) {
            int n = 0;
            try {
                n = Integer.parseInt((String)object);
                if (n > 0) {
                    n = 1;
                }
            }
            catch (Exception exception) {
                exception.printStackTrace();
            }
            boolean bl = false;
            Framework.getSysApp().updateClampSignal(new SClampSignal(true, n == 0 ? false : true, true, true), 1);
        } else if (string.equals("TEMP_IN_SZ_TF")) {
            boolean bl = ((String)object).toUpperCase().indexOf(84) != -1;
            this.carMenus.carViewOptionAirCond = 31;
            if (bl) {
                this.carMenus.climateProcessor.updateACStgONOffState(true, 1);
                this.carMenus.climateProcessor.updateACConfiguration(new ACConfiguration(0, 1, false), 1);
            } else {
                this.carMenus.climateProcessor.updateACStgONOffState(false, 1);
                this.carMenus.climateProcessor.updateACConfiguration(new ACConfiguration(0, 2, true), 1);
            }
        } else if (string.equals("CHARISMA_ACTIVE_PROFILE")) {
            int n = 0;
            try {
                n = Integer.parseInt((String)object);
            }
            catch (Exception exception) {
                exception.printStackTrace();
            }
            this.carMenus.suspensionControlProcessor.updateCharismaActiveProfile(n, 1);
        }
        return 0;
    }
}


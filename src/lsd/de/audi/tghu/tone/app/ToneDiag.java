/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.app;

import de.audi.atip.base.Framework;
import de.audi.atip.diag.sw.SwDiagnosisGateway;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.tone.app.ToneAppFull;
import java.util.StringTokenizer;
import org.dsi.ifc.carparkingsystem.ParkingSystemCapabilities;
import org.dsi.ifc.sound.AmplifierInfo;

public class ToneDiag
implements SwDiagnosisGateway {
    private static final String KEY_DSI_SOUND = "DSISound";
    private static final String KEY_DSI_AUDIO = "DSIAudioManagement";
    private static final String KEY_TONE_MODELBANK = "ModelBank";
    private static final String KEY_CONNECTIONS_OVERVIEW = "Connections Overview";
    private static String[] keys = new String[]{"DSIAudioManagement", "DSISound", "ModelBank", "Connections Overview"};
    private static final String CMD_AMPLIFIER = "amplifier";
    private static final String CMD_POPUP = "Popup (show|hide ID)";
    private static final String CMD_EOLFLAG = "EOLFLAG (int id)";
    private static final String CMD_UPDATE_VOLUME = "update.volume";
    private static final String CMD_MUTEPIN_STATE = "mutepin.state";
    private static final String CMD_APS_AVAILABLE = "aps.available_boolean";
    private static final String CMD_REQUEST_CONNECTION = "request.connection";
    private static final String CMD_RELEASE_CONNECTION = "release.connection";
    private static final String CMD_FADETO_CONNECTION = "fadeto.connection";
    private static final String CMD_START_CONNECTION = "start.connection";
    private static final String CMD_STOP_CONNECTION = "stop.connection";
    private static final String CMD_AM_AVAILABLE = "am.available";
    private final ToneAppFull tone;

    protected ToneDiag(ToneAppFull toneAppFull) {
        this.tone = toneAppFull;
    }

    public int getId() {
        return 10;
    }

    public String[] getKeys() {
        return keys;
    }

    public String getName() {
        return "AppTone";
    }

    public Object getValue(String string) {
        try {
            if (string.equals((Object)KEY_DSI_AUDIO)) {
                return this.tone.dsi.dsiAudio;
            }
            if (string.equals((Object)KEY_DSI_SOUND)) {
                return this.tone.dsi.dsiSound;
            }
            if (string.equals((Object)KEY_TONE_MODELBANK)) {
                return this.tone.modelBank;
            }
            if (string.equals((Object)KEY_CONNECTIONS_OVERVIEW)) {
                return this.tone.connStore;
            }
            return null;
        }
        catch (Exception exception) {
            return exception;
        }
    }

    public String[] getCommands() {
        return new String[]{CMD_AMPLIFIER, CMD_POPUP, CMD_REQUEST_CONNECTION, CMD_RELEASE_CONNECTION, CMD_FADETO_CONNECTION, CMD_START_CONNECTION, CMD_STOP_CONNECTION, CMD_EOLFLAG, CMD_UPDATE_VOLUME, CMD_MUTEPIN_STATE, CMD_APS_AVAILABLE, CMD_AM_AVAILABLE};
    }

    public int processCommand(String string, Object object) {
        this.log((String)"processCommand", (String)(string + "," + object));
        try {
            if (string.equals((Object)CMD_APS_AVAILABLE)) {
                return this.processAPSAvailable((Object)object);
            }
            if (string.equals((Object)CMD_MUTEPIN_STATE)) {
                return this.processMutePinState((Object)object);
            }
            if (string.equals((Object)CMD_AMPLIFIER)) {
                return this.processChangeAmplifier((Object)object);
            }
            if (string.equals((Object)CMD_POPUP)) {
                return this.processPopup((Object)object);
            }
            if (string.equals((Object)CMD_REQUEST_CONNECTION)) {
                return this.requestConnection((Object)object);
            }
            if (string.equals((Object)CMD_RELEASE_CONNECTION)) {
                return this.releaseConnection((Object)object);
            }
            if (string.equals((Object)CMD_FADETO_CONNECTION)) {
                return this.fadeToConnection((Object)object);
            }
            if (string.equals((Object)CMD_EOLFLAG)) {
                return this.processEOLFlag((Object)object);
            }
            if (string.equals((Object)CMD_UPDATE_VOLUME)) {
                return this.processUpdateVolume((Object)object);
            }
            if (string.equals((Object)CMD_START_CONNECTION)) {
                return this.startConnection((Object)object);
            }
            if (string.equals((Object)CMD_STOP_CONNECTION)) {
                return this.stopConnection((Object)object);
            }
            if (string.equals((Object)CMD_AM_AVAILABLE)) {
                return this.updateAMAvailable((Object)object);
            }
        }
        catch (IllegalArgumentException illegalArgumentException) {
            this.log((String)"processCommand", (Object)(string + "," + object), (String)"Invalid parameter!");
            return -3;
        }
        this.log((String)"processCommand", (Object)(string + "," + object), (String)"Unknown command!");
        return -10;
    }

    private int processPopup(Object object) {
        try {
            String string = ((String)object).trim().toLowerCase();
            StringTokenizer stringTokenizer = new StringTokenizer((String)string, (String)" ");
            String string2 = stringTokenizer.nextToken();
            int n = Integer.parseInt((String)stringTokenizer.nextToken());
            if (string2.equals((Object)"show")) {
                this.tone.logger.app.log((int)1000, (int)655361, (long)((long)n));
                Framework.getHMIService().showPopup((int)n);
            } else {
                this.tone.logger.app.log((int)1000, (int)655362, (long)((long)n));
                Framework.getHMIService().removePopup((int)n);
            }
            return 0;
        }
        catch (Exception exception) {
            this.tone.logger.app.log((int)1000, (int)655363, (Object)object, (Throwable)exception);
            this.tone.logger.app.log((int)1000, (int)655364);
            return 1;
        }
    }

    private int processAPSAvailable(Object object) {
        boolean bl;
        try {
            bl = Boolean.valueOf((String)((String)object).trim()).booleanValue();
            this.log((String)"processAPSAvailable", (Object)object, null);
        }
        catch (Exception exception) {
            this.log((String)"processAPSAvailable", (Object)object, (String)"Wrong parameter - true|false!");
            return -3;
        }
        try {
            ParkingSystemCapabilities parkingSystemCapabilities = new ParkingSystemCapabilities();
            if (bl) {
                parkingSystemCapabilities.entertainmentVolume = 2;
            } else {
                parkingSystemCapabilities.entertainmentVolume = 0;
            }
            this.tone.dsiCarParkingSystemListener.updateParkingSystemCapabilities((ParkingSystemCapabilities)parkingSystemCapabilities, (int)1);
            return 0;
        }
        catch (Exception exception) {
            this.log((String)"processAPSAvailable", (Object)object, (String)"failed!", (Exception)exception);
            return -1;
        }
    }

    private int processChangeAmplifier(Object object) {
        int n;
        try {
            n = Integer.parseInt((String)((String)object).trim());
            System.err.println((String)("ToneDiag.processChangeAmplifier( " + n + " )"));
        }
        catch (Exception exception) {
            System.err.println((String)("ToneDiag.processChangeAmplifier( " + object + " ) Wrong parameter --> Use 0-8"));
            return -3;
        }
        try {
            AmplifierInfo amplifierInfo = new AmplifierInfo();
            amplifierInfo.Amplifier = n;
            this.tone.soundListener.updateActiveAmplifiers((AmplifierInfo)amplifierInfo, (int)1);
            return 0;
        }
        catch (Exception exception) {
            exception.printStackTrace();
            return -1;
        }
    }

    private int processEOLFlag(Object object) {
        int n;
        try {
            n = Integer.parseInt((String)((String)object).trim());
        }
        catch (Exception exception) {
            this.tone.logger.app.log((int)1000, (int)655374, (Object)object);
            return -3;
        }
        try {
            int n2 = SysConst.getSysConst((int)n);
            this.tone.logger.app.log((int)1000, (int)655375, (long)((long)n), (long)((long)n2));
            return 0;
        }
        catch (Exception exception) {
            this.tone.logger.app.log((int)1000, (int)655376, (Object)object, (Throwable)exception);
            return -1;
        }
    }

    private int processUpdateVolume(Object object) {
        short s;
        try {
            s = Short.parseShort((String)((String)object).trim());
        }
        catch (Exception exception) {
            this.tone.logger.app.log((int)1000, (int)655377, (Object)object);
            return -3;
        }
        int n = this.tone.connStore.getActiveEntertainmentConnection();
        this.tone.soundListener.updateVolume((int)n, (short)s, (int)1);
        return 0;
    }

    private int processMutePinState(Object object) {
        boolean bl = Boolean.valueOf((String)((String)object).trim()).booleanValue();
        this.tone.logger.app.log((int)1000, (int)655381, (boolean)bl);
        this.tone.soundListener.updateMutePinState((boolean)bl, (int)1);
        return 0;
    }

    private int updateAMAvailable(Object object) {
        boolean bl = this.toBoolean((Object)object);
        this.tone.audioListener.updateAMAvailable((boolean)bl, (int)1);
        return 0;
    }

    private int requestConnection(Object object) {
        int n = this.toInteger((Object)object);
        this.tone.dsi.requestConnection((int)n);
        return 0;
    }

    private int releaseConnection(Object object) {
        int n = this.toInteger((Object)object);
        this.tone.dsi.releaseConnection((int)n);
        return 0;
    }

    private int fadeToConnection(Object object) {
        int n = this.toInteger((Object)object);
        this.tone.dsi.fadeToConnection((int)n);
        return 0;
    }

    private int startConnection(Object object) {
        int n = this.toInteger((Object)object);
        this.tone.audioListener.startConnection((int)n);
        return 0;
    }

    private int stopConnection(Object object) {
        int n = this.toInteger((Object)object);
        this.tone.audioListener.stopConnection((int)n);
        return 0;
    }

    private void log(String string, Object object, String string2) {
        this.log((String)string, (Object)object, (String)string2, null);
    }

    private void log(String string, String string2) {
        this.log((String)string, null, (String)string2, null);
    }

    private void log(String string, Object object, String string2, Exception exception) {
        StringBuffer stringBuffer = new StringBuffer((int)100);
        stringBuffer.append((String)"ToneDiag.");
        stringBuffer.append((String)string);
        if (object != null) {
            stringBuffer.append((String)"( ");
            stringBuffer.append((Object)object);
            stringBuffer.append((String)" )");
        } else {
            stringBuffer.append((String)"()");
        }
        if (string2 != null) {
            stringBuffer.append((String)": ");
            stringBuffer.append((String)string2);
        }
        if (exception != null) {
            this.tone.logger.app.log((int)1000, (int)655382, (Object)stringBuffer.toString(), (Throwable)exception);
            System.err.println((String)stringBuffer.toString());
            exception.printStackTrace();
        } else {
            this.tone.logger.app.log((int)1000, (int)655383, (Object)stringBuffer.toString());
            System.err.println((String)stringBuffer.toString());
        }
    }

    private int toInteger(Object object) throws IllegalArgumentException {
        try {
            return Integer.valueOf((String)((String)object).trim()).intValue();
        }
        catch (Exception exception) {
            throw this.createException((Object)object, (Exception)exception);
        }
    }

    private boolean toBoolean(Object object) throws IllegalArgumentException {
        try {
            return Boolean.valueOf((String)((String)object).trim()).booleanValue();
        }
        catch (Exception exception) {
            throw this.createException((Object)object, (Exception)exception);
        }
    }

    private IllegalArgumentException createException(Object object, Exception exception) {
        exception.printStackTrace();
        return new IllegalArgumentException((String)("Invalid paramater: \"" + object + "\""));
    }
}


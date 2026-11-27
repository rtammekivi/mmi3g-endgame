// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.dsitrace;

import java.util.Vector;

public final class Version
{
    static final int MAJOR_VERSION = 1;
    static final int MINOR_VERSION = 2;
    static final int REVISION = 12;
    private static final String[] DSI_CLASSNAMES;
    private static final int[][] DSI_VERSIONS;
    
    public static int getVersion() {
        return 1002;
    }
    
    public static int getRevision() {
        return 12;
    }
    
    public static String asString() {
        return "DSITracer-1.2.12";
    }
    
    public static String getDSIIntegrationInfo() {
        return "MMI3G DSI-2009-45_45";
    }
    
    public static boolean isCompatible(final Vector vector) {
        vector.clear();
        for (int i = 0; i < Version.DSI_CLASSNAMES.length; ++i) {
            try {
                final Class forName = Class.forName(Version.DSI_CLASSNAMES[i]);
                if (DSIVersion.equalsVersion(forName, Version.DSI_VERSIONS[i])) {
                    vector.add(forName.getName());
                }
            }
            catch (final Throwable t) {}
        }
        return vector.size() > 0;
    }
    
    public static String[] getVersionInfo() {
        final String[] array = new String[Version.DSI_CLASSNAMES.length];
        for (int i = 0; i < Version.DSI_CLASSNAMES.length; ++i) {
            try {
                final Class forName = Class.forName(Version.DSI_CLASSNAMES[i]);
                final int[] intArray = DSIVersion.asIntArray(forName);
                if (DSIVersion.equalsVersion(intArray, Version.DSI_VERSIONS[i])) {
                    array[i] = DSIVersion.asString(intArray, Version.DSI_CLASSNAMES[i], false);
                }
                else {
                    array[i] = DSIVersion.asString(intArray, Version.DSI_CLASSNAMES[i], true) + " but " + DSIVersion.asString(Version.DSI_VERSIONS[i], null, false) + " expected";
                }
            }
            catch (final Throwable t) {
                final String substring = Version.DSI_CLASSNAMES[i].substring(Version.DSI_CLASSNAMES[i].lastIndexOf(46) + 1);
                array[i] = "no " + substring + " but " + DSIVersion.asString(Version.DSI_VERSIONS[i], null, false) + " expected";
            }
        }
        return array;
    }
    
    static {
        DSI_CLASSNAMES = new String[] { "org.dsi.ifc.addressbook.DSIAddressbook", "org.dsi.ifc.amfmtuner.DSIAMFMTuner", "org.dsi.ifc.audiomanagement.DSIAudioManagement", "org.dsi.ifc.bluetooth.DSIBluetooth", "org.dsi.ifc.browser.DSIBrowser", "org.dsi.ifc.calllists.DSICallLists", "org.dsi.ifc.carclimate.DSICarClimate", "org.dsi.ifc.carcomfort.DSICarComfort", "org.dsi.ifc.cardriverassistance.DSICarDriverAssistance", "org.dsi.ifc.carkombi.DSICarKombi", "org.dsi.ifc.carlight.DSICarLight", "org.dsi.ifc.carparkingsystem.DSICarParkingSystem", "org.dsi.ifc.carservice.DSICarService", "org.dsi.ifc.carsuspensioncontrol.DSICarSuspensionControl", "org.dsi.ifc.dabtuner.DSIDABTuner", "org.dsi.ifc.datadisplay.DSIDataDisplay", "org.dsi.ifc.diaghmiattribs.DSIDiagHMIAttribs", "org.dsi.ifc.displaymanagement.DSIDisplayManagement", "org.dsi.ifc.iconrenderer.DSIIconrenderer", "org.dsi.ifc.infotainmentrecorder.DSIInfotainmentRecorder", "org.dsi.ifc.keypanel.DSIKeyPanel", "org.dsi.ifc.mapviewer.DSIMapViewer", "org.dsi.ifc.media.DSIMedia", "org.dsi.ifc.mediarecorder.DSIMediaRecorder", "org.dsi.ifc.mostinfo.DSIMOSTInfo", "org.dsi.ifc.navigation.DSINavigation", "org.dsi.ifc.obexauthentication.DSIObexAuthentication", "org.dsi.ifc.persistence.DSIPersistence", "org.dsi.ifc.phonoconv.DSIPhonoConv", "org.dsi.ifc.powermanagement.DSIPowerManagement", "org.dsi.ifc.profilemanager.DSIProfileManager", "org.dsi.ifc.sdarstuner.DSISDARSTuner", "org.dsi.ifc.sms.DSISMS", "org.dsi.ifc.sound.DSISound", "org.dsi.ifc.sss.DSISSS", "org.dsi.ifc.startup.DSIStartup", "org.dsi.ifc.swdldeviceinfo.DSISwdlDeviceInfo", "org.dsi.ifc.swdllogging.DSISwdlLogging", "org.dsi.ifc.swdlprogress.DSISwdlProgress", "org.dsi.ifc.swdlselection.DSISwdlSelection", "org.dsi.ifc.telephone.DSITelephone", "org.dsi.ifc.timtuner.DSITIMTuner", "org.dsi.ifc.tmc.DSITmc", "org.dsi.ifc.tmc.DSITmcOnRoute", "org.dsi.ifc.tts.DSITTS", "org.dsi.ifc.tunerannouncement.DSITunerAnnouncement", "org.dsi.ifc.tvtuner.DSITVTuner", "org.dsi.ifc.vcardexchange.DSIVCardExchange", "org.dsi.ifc.waveplayer.DSIWavePlayer" };
        DSI_VERSIONS = new int[][] { { 10000, 0, 1138, 3 }, { 8000, 0, 1138, 3 }, { 8001, 0, 1138, 3 }, { 4003, 0, 1138, 3 }, { 4000, 0, 1138, 3 }, { 3000, 0, 1138, 3 }, { 4000, 0, 1138, 3 }, { 3000, 0, 1138, 3 }, { 2000, 0, 1138, 3 }, { 4004, 0, 1138, 3 }, { 2000, 0, 1138, 3 }, { 2004, 0, 1138, 3 }, { 3002, 0, 1138, 3 }, { 1000, 0, 1138, 3 }, { 5003, 0, 1138, 3 }, { 5000, 0, 1138, 3 }, { 4000, 0, 1138, 3 }, { 9006, 0, 1138, 3 }, { 1000, 0, 1138, 3 }, { 2000, 0, 1138, 3 }, { 2003, 0, 1138, 3 }, { 18003, 0, 1138, 3 }, { 4006, 0, 1138, 3 }, { 1004, 0, 1138, 3 }, { 3000, 0, 1138, 3 }, { 72000, 0, 1138, 3 }, { 1000, 0, 1138, 3 }, { 10001, 0, 1138, 3 }, { 1000, 0, 1138, 3 }, { 3004, 0, 1138, 3 }, { 6000, 0, 1138, 3 }, { 2002, 0, 1138, 3 }, { 4001, 0, 1138, 3 }, { 8000, 0, 1138, 3 }, { 6002, 0, 1138, 3 }, { 1002, 0, 1138, 3 }, { 1001, 0, 1138, 3 }, { 1001, 0, 1138, 3 }, { 1002, 0, 1138, 3 }, { 2007, 0, 1138, 3 }, { 10000, 0, 1138, 3 }, { 2003, 0, 1138, 3 }, { 9001, 0, 1138, 3 }, { 6000, 0, 1138, 3 }, { 4000, 0, 1138, 3 }, { 1000, 0, 1138, 3 }, { 5002, 0, 1138, 3 }, { 5000, 0, 1138, 3 }, { 5002, 0, 1138, 3 } };
    }
}

// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.jdsi;

import org.dsi.ifc.waveplayer.DSIWavePlayerListener;
import org.dsi.ifc.vcardexchange.DSIVCardExchangeListener;
import org.dsi.ifc.tvtuner.DSITVTunerListener;
import org.dsi.ifc.tunerannouncement.DSITunerAnnouncementListener;
import org.dsi.ifc.tts.DSITTSListener;
import org.dsi.ifc.tmc.DSITmcOnRouteListener;
import org.dsi.ifc.tmc.DSITmcListener;
import org.dsi.ifc.timtuner.DSITIMTunerListener;
import org.dsi.ifc.telephone.DSITelephoneListener;
import org.dsi.ifc.swdlselection.DSISwdlSelectionListener;
import org.dsi.ifc.swdlprogress.DSISwdlProgressListener;
import org.dsi.ifc.swdllogging.DSISwdlLoggingListener;
import org.dsi.ifc.swdldeviceinfo.DSISwdlDeviceInfoListener;
import org.dsi.ifc.sss.DSISSSListener;
import org.dsi.ifc.sound.DSISoundListener;
import org.dsi.ifc.sms.DSISMSListener;
import org.dsi.ifc.sdarstuner.DSISDARSTunerListener;
import org.dsi.ifc.profilemanager.DSIProfileManagerListener;
import org.dsi.ifc.startup.DSIStartupListener;
import org.dsi.ifc.powermanagement.DSIPowerManagementListener;
import org.dsi.ifc.persistence.DSIPersistenceListener;
import org.dsi.ifc.phonoconv.DSIPhonoConvListener;
import org.dsi.ifc.obexauthentication.DSIObexAuthenticationListener;
import org.dsi.ifc.navigation.DSINavigationListener;
import org.dsi.ifc.mostinfo.DSIMOSTInfoListener;
import org.dsi.ifc.mediarecorder.DSIMediaRecorderListener;
import org.dsi.ifc.media.DSIMediaListener;
import org.dsi.ifc.mapviewer.DSIMapViewerListener;
import org.dsi.ifc.keypanel.DSIKeyPanelListener;
import org.dsi.ifc.infotainmentrecorder.DSIInfotainmentRecorderListener;
import org.dsi.ifc.displaymanagement.DSIDisplayManagementListener;
import org.dsi.ifc.datadisplay.DSIDataDisplayListener;
import org.dsi.ifc.iconrenderer.DSIIconrendererListener;
import org.dsi.ifc.diaghmiattribs.DSIDiagHMIAttribsListener;
import org.dsi.ifc.dabtuner.DSIDABTunerListener;
import org.dsi.ifc.carkombi.DSICarKombiListener;
import org.dsi.ifc.cardriverassistance.DSICarDriverAssistanceListener;
import org.dsi.ifc.carservice.DSICarServiceListener;
import org.dsi.ifc.carlight.DSICarLightListener;
import org.dsi.ifc.carsuspensioncontrol.DSICarSuspensionControlListener;
import org.dsi.ifc.carparkingsystem.DSICarParkingSystemListener;
import org.dsi.ifc.carcomfort.DSICarComfortListener;
import org.dsi.ifc.carclimate.DSICarClimateListener;
import org.dsi.ifc.calllists.DSICallListsListener;
import org.dsi.ifc.browser.DSIBrowserListener;
import org.dsi.ifc.bluetooth.DSIBluetoothListener;
import org.dsi.ifc.audiomanagement.DSIAudioManagementListener;
import org.dsi.ifc.amfmtuner.DSIAMFMTunerListener;
import org.dsi.ifc.addressbook.DSIAddressbookListener;
import org.dsi.ifc.shell.DSIShellListener;
import org.dsi.ifc.waveplayer.DSIWavePlayer;
import org.dsi.ifc.vcardexchange.DSIVCardExchange;
import org.dsi.ifc.tvtuner.DSITVTuner;
import org.dsi.ifc.tunerannouncement.DSITunerAnnouncement;
import org.dsi.ifc.tts.DSITTS;
import org.dsi.ifc.tmc.DSITmcOnRoute;
import org.dsi.ifc.tmc.DSITmc;
import org.dsi.ifc.timtuner.DSITIMTuner;
import org.dsi.ifc.telephone.DSITelephone;
import org.dsi.ifc.swdlselection.DSISwdlSelection;
import org.dsi.ifc.swdlprogress.DSISwdlProgress;
import org.dsi.ifc.swdllogging.DSISwdlLogging;
import org.dsi.ifc.swdldeviceinfo.DSISwdlDeviceInfo;
import org.dsi.ifc.sss.DSISSS;
import org.dsi.ifc.sound.DSISound;
import org.dsi.ifc.sms.DSISMS;
import org.dsi.ifc.sdarstuner.DSISDARSTuner;
import org.dsi.ifc.profilemanager.DSIProfileManager;
import org.dsi.ifc.startup.DSIStartup;
import org.dsi.ifc.powermanagement.DSIPowerManagement;
import org.dsi.ifc.persistence.DSIPersistence;
import org.dsi.ifc.phonoconv.DSIPhonoConv;
import org.dsi.ifc.obexauthentication.DSIObexAuthentication;
import org.dsi.ifc.navigation.DSINavigation;
import org.dsi.ifc.mostinfo.DSIMOSTInfo;
import org.dsi.ifc.mediarecorder.DSIMediaRecorder;
import org.dsi.ifc.media.DSIMedia;
import org.dsi.ifc.mapviewer.DSIMapViewer;
import org.dsi.ifc.keypanel.DSIKeyPanel;
import org.dsi.ifc.infotainmentrecorder.DSIInfotainmentRecorder;
import org.dsi.ifc.displaymanagement.DSIDisplayManagement;
import org.dsi.ifc.datadisplay.DSIDataDisplay;
import org.dsi.ifc.iconrenderer.DSIIconrenderer;
import org.dsi.ifc.diaghmiattribs.DSIDiagHMIAttribs;
import org.dsi.ifc.dabtuner.DSIDABTuner;
import org.dsi.ifc.carkombi.DSICarKombi;
import org.dsi.ifc.cardriverassistance.DSICarDriverAssistance;
import org.dsi.ifc.carservice.DSICarService;
import org.dsi.ifc.carlight.DSICarLight;
import org.dsi.ifc.carsuspensioncontrol.DSICarSuspensionControl;
import org.dsi.ifc.carparkingsystem.DSICarParkingSystem;
import org.dsi.ifc.carcomfort.DSICarComfort;
import org.dsi.ifc.carclimate.DSICarClimate;
import org.dsi.ifc.calllists.DSICallLists;
import org.dsi.ifc.browser.DSIBrowser;
import org.dsi.ifc.bluetooth.DSIBluetooth;
import org.dsi.ifc.audiomanagement.DSIAudioManagement;
import org.dsi.ifc.amfmtuner.DSIAMFMTuner;
import org.dsi.ifc.addressbook.DSIAddressbook;
import org.dsi.ifc.shell.DSIShell;
import java.io.StringWriter;
import com.harmanbecker.dsi.waveplayer.DSIWavePlayerListenerImpl;
import com.harmanbecker.dsi.waveplayer.DSIWavePlayerImpl;
import com.harmanbecker.dsi.vcardexchange.DSIVCardExchangeListenerImpl;
import com.harmanbecker.dsi.vcardexchange.DSIVCardExchangeImpl;
import com.harmanbecker.dsi.tvtuner.DSITVTunerListenerImpl;
import com.harmanbecker.dsi.tvtuner.DSITVTunerImpl;
import com.harmanbecker.dsi.tunerannouncement.DSITunerAnnouncementListenerImpl;
import com.harmanbecker.dsi.tunerannouncement.DSITunerAnnouncementImpl;
import com.harmanbecker.dsi.tts.DSITTSListenerImpl;
import com.harmanbecker.dsi.tts.DSITTSImpl;
import com.harmanbecker.dsi.tmc.DSITmcOnRouteListenerImpl;
import com.harmanbecker.dsi.tmc.DSITmcOnRouteImpl;
import com.harmanbecker.dsi.tmc.DSITmcListenerImpl;
import com.harmanbecker.dsi.tmc.DSITmcImpl;
import com.harmanbecker.dsi.timtuner.DSITIMTunerListenerImpl;
import com.harmanbecker.dsi.timtuner.DSITIMTunerImpl;
import com.harmanbecker.dsi.telephone.DSITelephoneListenerImpl;
import com.harmanbecker.dsi.telephone.DSITelephoneImpl;
import com.harmanbecker.dsi.swdlselection.DSISwdlSelectionListenerImpl;
import com.harmanbecker.dsi.swdlselection.DSISwdlSelectionImpl;
import com.harmanbecker.dsi.swdlprogress.DSISwdlProgressListenerImpl;
import com.harmanbecker.dsi.swdlprogress.DSISwdlProgressImpl;
import com.harmanbecker.dsi.swdllogging.DSISwdlLoggingListenerImpl;
import com.harmanbecker.dsi.swdllogging.DSISwdlLoggingImpl;
import com.harmanbecker.dsi.swdldeviceinfo.DSISwdlDeviceInfoListenerImpl;
import com.harmanbecker.dsi.swdldeviceinfo.DSISwdlDeviceInfoImpl;
import com.harmanbecker.dsi.sss.DSISSSListenerImpl;
import com.harmanbecker.dsi.sss.DSISSSImpl;
import com.harmanbecker.dsi.sound.DSISoundListenerImpl;
import com.harmanbecker.dsi.sound.DSISoundImpl;
import com.harmanbecker.dsi.sms.DSISMSListenerImpl;
import com.harmanbecker.dsi.sms.DSISMSImpl;
import com.harmanbecker.dsi.sdarstuner.DSISDARSTunerListenerImpl;
import com.harmanbecker.dsi.sdarstuner.DSISDARSTunerImpl;
import com.harmanbecker.dsi.profilemanager.DSIProfileManagerListenerImpl;
import com.harmanbecker.dsi.profilemanager.DSIProfileManagerImpl;
import com.harmanbecker.dsi.startup.DSIStartupListenerImpl;
import com.harmanbecker.dsi.startup.DSIStartupImpl;
import com.harmanbecker.dsi.powermanagement.DSIPowerManagementListenerImpl;
import com.harmanbecker.dsi.powermanagement.DSIPowerManagementImpl;
import com.harmanbecker.dsi.persistence.DSIPersistenceListenerImpl;
import com.harmanbecker.dsi.persistence.DSIPersistenceImpl;
import com.harmanbecker.dsi.phonoconv.DSIPhonoConvListenerImpl;
import com.harmanbecker.dsi.phonoconv.DSIPhonoConvImpl;
import com.harmanbecker.dsi.obexauthentication.DSIObexAuthenticationListenerImpl;
import com.harmanbecker.dsi.obexauthentication.DSIObexAuthenticationImpl;
import com.harmanbecker.dsi.navigation.DSINavigationListenerImpl;
import com.harmanbecker.dsi.navigation.DSINavigationImpl;
import com.harmanbecker.dsi.mostinfo.DSIMOSTInfoListenerImpl;
import com.harmanbecker.dsi.mostinfo.DSIMOSTInfoImpl;
import com.harmanbecker.dsi.mediarecorder.DSIMediaRecorderListenerImpl;
import com.harmanbecker.dsi.mediarecorder.DSIMediaRecorderImpl;
import com.harmanbecker.dsi.media.DSIMediaListenerImpl;
import com.harmanbecker.dsi.media.DSIMediaImpl;
import com.harmanbecker.dsi.mapviewer.DSIMapViewerListenerImpl;
import com.harmanbecker.dsi.mapviewer.DSIMapViewerImpl;
import com.harmanbecker.dsi.keypanel.DSIKeyPanelListenerImpl;
import com.harmanbecker.dsi.keypanel.DSIKeyPanelImpl;
import com.harmanbecker.dsi.infotainmentrecorder.DSIInfotainmentRecorderListenerImpl;
import com.harmanbecker.dsi.infotainmentrecorder.DSIInfotainmentRecorderImpl;
import com.harmanbecker.dsi.displaymanagement.DSIDisplayManagementListenerImpl;
import com.harmanbecker.dsi.displaymanagement.DSIDisplayManagementImpl;
import com.harmanbecker.dsi.datadisplay.DSIDataDisplayListenerImpl;
import com.harmanbecker.dsi.datadisplay.DSIDataDisplayImpl;
import com.harmanbecker.dsi.iconrenderer.DSIIconrendererListenerImpl;
import com.harmanbecker.dsi.iconrenderer.DSIIconrendererImpl;
import com.harmanbecker.dsi.diaghmiattribs.DSIDiagHMIAttribsListenerImpl;
import com.harmanbecker.dsi.diaghmiattribs.DSIDiagHMIAttribsImpl;
import com.harmanbecker.dsi.dabtuner.DSIDABTunerListenerImpl;
import com.harmanbecker.dsi.dabtuner.DSIDABTunerImpl;
import com.harmanbecker.dsi.carkombi.DSICarKombiListenerImpl;
import com.harmanbecker.dsi.carkombi.DSICarKombiImpl;
import com.harmanbecker.dsi.cardriverassistance.DSICarDriverAssistanceListenerImpl;
import com.harmanbecker.dsi.cardriverassistance.DSICarDriverAssistanceImpl;
import com.harmanbecker.dsi.carservice.DSICarServiceListenerImpl;
import com.harmanbecker.dsi.carservice.DSICarServiceImpl;
import com.harmanbecker.dsi.carlight.DSICarLightListenerImpl;
import com.harmanbecker.dsi.carlight.DSICarLightImpl;
import com.harmanbecker.dsi.carsuspensioncontrol.DSICarSuspensionControlListenerImpl;
import com.harmanbecker.dsi.carsuspensioncontrol.DSICarSuspensionControlImpl;
import com.harmanbecker.dsi.carparkingsystem.DSICarParkingSystemListenerImpl;
import com.harmanbecker.dsi.carparkingsystem.DSICarParkingSystemImpl;
import com.harmanbecker.dsi.carcomfort.DSICarComfortListenerImpl;
import com.harmanbecker.dsi.carcomfort.DSICarComfortImpl;
import com.harmanbecker.dsi.carclimate.DSICarClimateListenerImpl;
import com.harmanbecker.dsi.carclimate.DSICarClimateImpl;
import com.harmanbecker.dsi.calllists.DSICallListsListenerImpl;
import com.harmanbecker.dsi.calllists.DSICallListsImpl;
import com.harmanbecker.dsi.browser.DSIBrowserListenerImpl;
import com.harmanbecker.dsi.browser.DSIBrowserImpl;
import com.harmanbecker.dsi.bluetooth.DSIBluetoothListenerImpl;
import com.harmanbecker.dsi.bluetooth.DSIBluetoothImpl;
import com.harmanbecker.dsi.audiomanagement.DSIAudioManagementListenerImpl;
import com.harmanbecker.dsi.audiomanagement.DSIAudioManagementImpl;
import com.harmanbecker.dsi.amfmtuner.DSIAMFMTunerListenerImpl;
import com.harmanbecker.dsi.amfmtuner.DSIAMFMTunerImpl;
import com.harmanbecker.dsi.addressbook.DSIAddressbookListenerImpl;
import com.harmanbecker.dsi.addressbook.DSIAddressbookImpl;
import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.shell.DSIShellListenerImpl;
import com.harmanbecker.dsi.shell.DSIShellImpl;
import java.util.Hashtable;
import com.harmanbecker.dsi.base.DSIManager;

public class JDSIComponentList implements IDSIComponentList
{
    DSIManager parent;
    Hashtable componentTypes;
    public boolean isExternalComponentExist;
    public String externalComponent;
    public Object externalComponentInstance;
    public Class externalComponentClass;
    
    public JDSIComponentList(final DSIManager parent) {
        this.componentTypes = null;
        this.isExternalComponentExist = false;
        this.externalComponent = "com.harmanbecker.jdsi.external.JDSIExternalComponentList";
        this.externalComponentInstance = null;
        this.externalComponentClass = null;
        this.parent = parent;
        if (null == System.getProperty("jdsi.noExternalComponentCheck")) {
            final ClassLoader systemClassLoader = ClassLoader.getSystemClassLoader();
            try {
                this.externalComponentClass = systemClassLoader.loadClass(this.externalComponent);
                this.isExternalComponentExist = true;
                this.externalComponentInstance = this.externalComponentClass.newInstance();
                System.out.println("External Component Instance created");
            }
            catch (final ClassNotFoundException ex) {
                System.out.println("No External Component found");
            }
            catch (final IllegalAccessException ex2) {}
            catch (final InstantiationException ex3) {}
        }
    }
    
    public short getComponentType(final String s) {
        if (null == this.componentTypes) {
            this.componentTypes = new Hashtable();
            this.componentTypes.put(DSIShell.class.getName(), new Integer(2000));
            this.componentTypes.put(DSIAddressbook.class.getName(), new Integer(23));
            this.componentTypes.put(DSIAMFMTuner.class.getName(), new Integer(3));
            this.componentTypes.put(DSIAudioManagement.class.getName(), new Integer(4));
            this.componentTypes.put(DSIBluetooth.class.getName(), new Integer(18));
            this.componentTypes.put(DSIBrowser.class.getName(), new Integer(13));
            this.componentTypes.put(DSICallLists.class.getName(), new Integer(36));
            this.componentTypes.put(DSICarClimate.class.getName(), new Integer(30));
            this.componentTypes.put(DSICarComfort.class.getName(), new Integer(31));
            this.componentTypes.put(DSICarParkingSystem.class.getName(), new Integer(32));
            this.componentTypes.put(DSICarSuspensionControl.class.getName(), new Integer(33));
            this.componentTypes.put(DSICarLight.class.getName(), new Integer(52));
            this.componentTypes.put(DSICarService.class.getName(), new Integer(50));
            this.componentTypes.put(DSICarDriverAssistance.class.getName(), new Integer(53));
            this.componentTypes.put(DSICarKombi.class.getName(), new Integer(51));
            this.componentTypes.put(DSIDABTuner.class.getName(), new Integer(43));
            this.componentTypes.put(DSIDiagHMIAttribs.class.getName(), new Integer(60));
            this.componentTypes.put(DSIIconrenderer.class.getName(), new Integer(57));
            this.componentTypes.put(DSIDataDisplay.class.getName(), new Integer(20));
            this.componentTypes.put(DSIDisplayManagement.class.getName(), new Integer(24));
            this.componentTypes.put(DSIInfotainmentRecorder.class.getName(), new Integer(56));
            this.componentTypes.put(DSIKeyPanel.class.getName(), new Integer(8));
            this.componentTypes.put(DSIMapViewer.class.getName(), new Integer(17));
            this.componentTypes.put(DSIMedia.class.getName(), new Integer(55));
            this.componentTypes.put(DSIMediaRecorder.class.getName(), new Integer(28));
            this.componentTypes.put(DSIMOSTInfo.class.getName(), new Integer(58));
            this.componentTypes.put(DSINavigation.class.getName(), new Integer(11));
            this.componentTypes.put(DSIObexAuthentication.class.getName(), new Integer(62));
            this.componentTypes.put(DSIPhonoConv.class.getName(), new Integer(63));
            this.componentTypes.put(DSIPersistence.class.getName(), new Integer(12));
            this.componentTypes.put(DSIPowerManagement.class.getName(), new Integer(9));
            this.componentTypes.put(DSIStartup.class.getName(), new Integer(100));
            this.componentTypes.put(DSIProfileManager.class.getName(), new Integer(42));
            this.componentTypes.put(DSISDARSTuner.class.getName(), new Integer(44));
            this.componentTypes.put(DSISMS.class.getName(), new Integer(25));
            this.componentTypes.put(DSISound.class.getName(), new Integer(7));
            this.componentTypes.put(DSISSS.class.getName(), new Integer(19));
            this.componentTypes.put(DSISwdlDeviceInfo.class.getName(), new Integer(46));
            this.componentTypes.put(DSISwdlLogging.class.getName(), new Integer(47));
            this.componentTypes.put(DSISwdlProgress.class.getName(), new Integer(48));
            this.componentTypes.put(DSISwdlSelection.class.getName(), new Integer(49));
            this.componentTypes.put(DSITelephone.class.getName(), new Integer(10));
            this.componentTypes.put(DSITIMTuner.class.getName(), new Integer(22));
            this.componentTypes.put(DSITmc.class.getName(), new Integer(45));
            this.componentTypes.put(DSITmcOnRoute.class.getName(), new Integer(27));
            this.componentTypes.put(DSITTS.class.getName(), new Integer(26));
            this.componentTypes.put(DSITunerAnnouncement.class.getName(), new Integer(34));
            this.componentTypes.put(DSITVTuner.class.getName(), new Integer(35));
            this.componentTypes.put(DSIVCardExchange.class.getName(), new Integer(54));
            this.componentTypes.put(DSIWavePlayer.class.getName(), new Integer(21));
            if (this.isExternalComponentExist) {
                final Class[] array = { Hashtable.class };
                final Object[] array2 = { this.componentTypes };
                try {
                    this.externalComponentClass.getMethod("addExternalComponentTypes", array).invoke(this.externalComponentInstance, array2);
                }
                catch (final Exception ex) {
                    System.err.println("addExternalComponentTypes method not defined!");
                }
            }
        }
        if (null != this.componentTypes) {
            final Integer n = (Integer)this.componentTypes.get(s);
            if (null != n) {
                return n.shortValue();
            }
        }
        return 0;
    }
    
    public void addServices() {
        this.parent.addService((short)2000, 0, new DSIShellImpl(this.parent, 0, 0), DSIShellListener.class.getName(), new DSIShellListenerImpl(this.parent, 0));
        this.parent.addService((short)2000, 1, new DSIShellImpl(this.parent, 1, 1), DSIShellListener.class.getName(), new DSIShellListenerImpl(this.parent, 1));
        this.parent.addService((short)23, 0, new DSIAddressbookImpl(this.parent, 0, 0), DSIAddressbookListener.class.getName(), new DSIAddressbookListenerImpl(this.parent, 0));
        this.parent.addService((short)23, 1, new DSIAddressbookImpl(this.parent, 1, 0), DSIAddressbookListener.class.getName(), new DSIAddressbookListenerImpl(this.parent, 1));
        this.parent.addService((short)23, 2, new DSIAddressbookImpl(this.parent, 2, 0), DSIAddressbookListener.class.getName(), new DSIAddressbookListenerImpl(this.parent, 2));
        this.parent.addService((short)23, 3, new DSIAddressbookImpl(this.parent, 3, 0), DSIAddressbookListener.class.getName(), new DSIAddressbookListenerImpl(this.parent, 3));
        this.parent.addService((short)3, 0, new DSIAMFMTunerImpl(this.parent, 0, 0), DSIAMFMTunerListener.class.getName(), new DSIAMFMTunerListenerImpl(this.parent, 0));
        this.parent.addService((short)4, 0, new DSIAudioManagementImpl(this.parent, 0, 0), DSIAudioManagementListener.class.getName(), new DSIAudioManagementListenerImpl(this.parent, 0));
        this.parent.addService((short)18, 0, new DSIBluetoothImpl(this.parent, 0, 0), DSIBluetoothListener.class.getName(), new DSIBluetoothListenerImpl(this.parent, 0));
        this.parent.addService((short)13, 0, new DSIBrowserImpl(this.parent, 0, 0), DSIBrowserListener.class.getName(), new DSIBrowserListenerImpl(this.parent, 0));
        this.parent.addService((short)13, 1, new DSIBrowserImpl(this.parent, 1, 0), DSIBrowserListener.class.getName(), new DSIBrowserListenerImpl(this.parent, 1));
        this.parent.addService((short)13, 2, new DSIBrowserImpl(this.parent, 2, 0), DSIBrowserListener.class.getName(), new DSIBrowserListenerImpl(this.parent, 2));
        this.parent.addService((short)36, 0, new DSICallListsImpl(this.parent, 0, 0), DSICallListsListener.class.getName(), new DSICallListsListenerImpl(this.parent, 0));
        this.parent.addService((short)30, 0, new DSICarClimateImpl(this.parent, 0, 0), DSICarClimateListener.class.getName(), new DSICarClimateListenerImpl(this.parent, 0));
        this.parent.addService((short)31, 0, new DSICarComfortImpl(this.parent, 0, 0), DSICarComfortListener.class.getName(), new DSICarComfortListenerImpl(this.parent, 0));
        this.parent.addService((short)32, 0, new DSICarParkingSystemImpl(this.parent, 0, 0), DSICarParkingSystemListener.class.getName(), new DSICarParkingSystemListenerImpl(this.parent, 0));
        this.parent.addService((short)33, 0, new DSICarSuspensionControlImpl(this.parent, 0, 0), DSICarSuspensionControlListener.class.getName(), new DSICarSuspensionControlListenerImpl(this.parent, 0));
        this.parent.addService((short)52, 0, new DSICarLightImpl(this.parent, 0, 0), DSICarLightListener.class.getName(), new DSICarLightListenerImpl(this.parent, 0));
        this.parent.addService((short)50, 0, new DSICarServiceImpl(this.parent, 0, 0), DSICarServiceListener.class.getName(), new DSICarServiceListenerImpl(this.parent, 0));
        this.parent.addService((short)53, 0, new DSICarDriverAssistanceImpl(this.parent, 0, 0), DSICarDriverAssistanceListener.class.getName(), new DSICarDriverAssistanceListenerImpl(this.parent, 0));
        this.parent.addService((short)51, 0, new DSICarKombiImpl(this.parent, 0, 0), DSICarKombiListener.class.getName(), new DSICarKombiListenerImpl(this.parent, 0));
        this.parent.addService((short)43, 0, new DSIDABTunerImpl(this.parent, 0, 0), DSIDABTunerListener.class.getName(), new DSIDABTunerListenerImpl(this.parent, 0));
        this.parent.addService((short)60, 0, new DSIDiagHMIAttribsImpl(this.parent, 0, 0), DSIDiagHMIAttribsListener.class.getName(), new DSIDiagHMIAttribsListenerImpl(this.parent, 0));
        this.parent.addService((short)57, 0, new DSIIconrendererImpl(this.parent, 0, 0), DSIIconrendererListener.class.getName(), new DSIIconrendererListenerImpl(this.parent, 0));
        this.parent.addService((short)57, 1, new DSIIconrendererImpl(this.parent, 1, 0), DSIIconrendererListener.class.getName(), new DSIIconrendererListenerImpl(this.parent, 1));
        this.parent.addService((short)20, 0, new DSIDataDisplayImpl(this.parent, 0, 0), DSIDataDisplayListener.class.getName(), new DSIDataDisplayListenerImpl(this.parent, 0));
        this.parent.addService((short)24, 0, new DSIDisplayManagementImpl(this.parent, 0, 0), DSIDisplayManagementListener.class.getName(), new DSIDisplayManagementListenerImpl(this.parent, 0));
        this.parent.addService((short)56, 0, new DSIInfotainmentRecorderImpl(this.parent, 0, 0), DSIInfotainmentRecorderListener.class.getName(), new DSIInfotainmentRecorderListenerImpl(this.parent, 0));
        this.parent.addService((short)8, 0, new DSIKeyPanelImpl(this.parent, 0, 0), DSIKeyPanelListener.class.getName(), new DSIKeyPanelListenerImpl(this.parent, 0));
        this.parent.addService((short)17, 0, new DSIMapViewerImpl(this.parent, 0, 0), DSIMapViewerListener.class.getName(), new DSIMapViewerListenerImpl(this.parent, 0));
        this.parent.addService((short)55, 0, new DSIMediaImpl(this.parent, 0, 0), DSIMediaListener.class.getName(), new DSIMediaListenerImpl(this.parent, 0));
        this.parent.addService((short)28, 0, new DSIMediaRecorderImpl(this.parent, 0, 0), DSIMediaRecorderListener.class.getName(), new DSIMediaRecorderListenerImpl(this.parent, 0));
        this.parent.addService((short)58, 0, new DSIMOSTInfoImpl(this.parent, 0, 0), DSIMOSTInfoListener.class.getName(), new DSIMOSTInfoListenerImpl(this.parent, 0));
        this.parent.addService((short)11, 0, new DSINavigationImpl(this.parent, 0, 0), DSINavigationListener.class.getName(), new DSINavigationListenerImpl(this.parent, 0));
        this.parent.addService((short)62, 0, new DSIObexAuthenticationImpl(this.parent, 0, 0), DSIObexAuthenticationListener.class.getName(), new DSIObexAuthenticationListenerImpl(this.parent, 0));
        this.parent.addService((short)63, 0, new DSIPhonoConvImpl(this.parent, 0, 0), DSIPhonoConvListener.class.getName(), new DSIPhonoConvListenerImpl(this.parent, 0));
        this.parent.addService((short)12, 0, new DSIPersistenceImpl(this.parent, 0, 0), DSIPersistenceListener.class.getName(), new DSIPersistenceListenerImpl(this.parent, 0));
        this.parent.addService((short)9, 0, new DSIPowerManagementImpl(this.parent, 0, 0), DSIPowerManagementListener.class.getName(), new DSIPowerManagementListenerImpl(this.parent, 0));
        this.parent.addService((short)100, 0, new DSIStartupImpl(this.parent, 0, 0), DSIStartupListener.class.getName(), new DSIStartupListenerImpl(this.parent, 0));
        this.parent.addService((short)42, 0, new DSIProfileManagerImpl(this.parent, 0, 0), DSIProfileManagerListener.class.getName(), new DSIProfileManagerListenerImpl(this.parent, 0));
        this.parent.addService((short)44, 0, new DSISDARSTunerImpl(this.parent, 0, 0), DSISDARSTunerListener.class.getName(), new DSISDARSTunerListenerImpl(this.parent, 0));
        this.parent.addService((short)25, 0, new DSISMSImpl(this.parent, 0, 0), DSISMSListener.class.getName(), new DSISMSListenerImpl(this.parent, 0));
        this.parent.addService((short)7, 0, new DSISoundImpl(this.parent, 0, 0), DSISoundListener.class.getName(), new DSISoundListenerImpl(this.parent, 0));
        this.parent.addService((short)19, 0, new DSISSSImpl(this.parent, 0, 0), DSISSSListener.class.getName(), new DSISSSListenerImpl(this.parent, 0));
        this.parent.addService((short)46, 0, new DSISwdlDeviceInfoImpl(this.parent, 0, 0), DSISwdlDeviceInfoListener.class.getName(), new DSISwdlDeviceInfoListenerImpl(this.parent, 0));
        this.parent.addService((short)47, 0, new DSISwdlLoggingImpl(this.parent, 0, 0), DSISwdlLoggingListener.class.getName(), new DSISwdlLoggingListenerImpl(this.parent, 0));
        this.parent.addService((short)48, 0, new DSISwdlProgressImpl(this.parent, 0, 0), DSISwdlProgressListener.class.getName(), new DSISwdlProgressListenerImpl(this.parent, 0));
        this.parent.addService((short)49, 0, new DSISwdlSelectionImpl(this.parent, 0, 0), DSISwdlSelectionListener.class.getName(), new DSISwdlSelectionListenerImpl(this.parent, 0));
        this.parent.addService((short)10, 0, new DSITelephoneImpl(this.parent, 0, 0), DSITelephoneListener.class.getName(), new DSITelephoneListenerImpl(this.parent, 0));
        this.parent.addService((short)22, 0, new DSITIMTunerImpl(this.parent, 0, 0), DSITIMTunerListener.class.getName(), new DSITIMTunerListenerImpl(this.parent, 0));
        this.parent.addService((short)45, 0, new DSITmcImpl(this.parent, 0, 0), DSITmcListener.class.getName(), new DSITmcListenerImpl(this.parent, 0));
        this.parent.addService((short)27, 0, new DSITmcOnRouteImpl(this.parent, 0, 0), DSITmcOnRouteListener.class.getName(), new DSITmcOnRouteListenerImpl(this.parent, 0));
        this.parent.addService((short)26, 0, new DSITTSImpl(this.parent, 0, 0), DSITTSListener.class.getName(), new DSITTSListenerImpl(this.parent, 0));
        this.parent.addService((short)26, 1, new DSITTSImpl(this.parent, 1, 0), DSITTSListener.class.getName(), new DSITTSListenerImpl(this.parent, 1));
        this.parent.addService((short)34, 0, new DSITunerAnnouncementImpl(this.parent, 0, 0), DSITunerAnnouncementListener.class.getName(), new DSITunerAnnouncementListenerImpl(this.parent, 0));
        this.parent.addService((short)35, 0, new DSITVTunerImpl(this.parent, 0, 0), DSITVTunerListener.class.getName(), new DSITVTunerListenerImpl(this.parent, 0));
        this.parent.addService((short)54, 0, new DSIVCardExchangeImpl(this.parent, 0, 0), DSIVCardExchangeListener.class.getName(), new DSIVCardExchangeListenerImpl(this.parent, 0));
        this.parent.addService((short)21, 0, new DSIWavePlayerImpl(this.parent, 0, 0), DSIWavePlayerListener.class.getName(), new DSIWavePlayerListenerImpl(this.parent, 0));
        this.parent.addService((short)21, 1, new DSIWavePlayerImpl(this.parent, 1, 0), DSIWavePlayerListener.class.getName(), new DSIWavePlayerListenerImpl(this.parent, 1));
        if (this.isExternalComponentExist) {
            final Class[] array = { DSIManager.class };
            final Object[] array2 = { this.parent };
            try {
                this.externalComponentClass.getMethod("addServices", array).invoke(this.externalComponentInstance, array2);
            }
            catch (final Exception ex) {
                System.err.println("addServices method not defined!");
            }
        }
        this.showServiceInfo();
    }
    
    public void showServiceInfo() {
        final StringWriter stringWriter = new StringWriter();
        stringWriter.write("DSIAddressbook (0) - v10.0G1.138.3\n");
        stringWriter.write("DSIAddressbook (1) - v10.0G1.138.3\n");
        stringWriter.write("DSIAddressbook (2) - v10.0G1.138.3\n");
        stringWriter.write("DSIAddressbook (3) - v10.0G1.138.3\n");
        stringWriter.write("DSIAMFMTuner (0) - v8.0G1.138.3\n");
        stringWriter.write("DSIAudioManagement (0) - v8.1G1.138.3\n");
        stringWriter.write("DSIBluetooth (0) - v4.3G1.138.3\n");
        stringWriter.write("DSIBrowser (0) - v4.0G1.138.3\n");
        stringWriter.write("DSIBrowser (1) - v4.0G1.138.3\n");
        stringWriter.write("DSIBrowser (2) - v4.0G1.138.3\n");
        stringWriter.write("DSICallLists (0) - v3.0G1.138.3\n");
        stringWriter.write("DSICarClimate (0) - v4.0G1.138.3\n");
        stringWriter.write("DSICarComfort (0) - v3.0G1.138.3\n");
        stringWriter.write("DSICarParkingSystem (0) - v2.4G1.138.3\n");
        stringWriter.write("DSICarSuspensionControl (0) - v2.0G1.138.3\n");
        stringWriter.write("DSICarLight (0) - v2.0G1.138.3\n");
        stringWriter.write("DSICarService (0) - v3.2G1.138.3\n");
        stringWriter.write("DSICarDriverAssistance (0) - v3.0G1.138.3\n");
        stringWriter.write("DSICarKombi (0) - v4.4G1.138.3\n");
        stringWriter.write("DSIDABTuner (0) - v5.3G1.138.3\n");
        stringWriter.write("DSIDiagHMIAttribs (0) - v4.0G1.138.3\n");
        stringWriter.write("DSIIconrenderer (0) - v1.0G1.138.3\n");
        stringWriter.write("DSIIconrenderer (1) - v1.0G1.138.3\n");
        stringWriter.write("DSIDataDisplay (0) - v5.0G1.138.3\n");
        stringWriter.write("DSIDisplayManagement (0) - v9.6G1.138.3\n");
        stringWriter.write("DSIInfotainmentRecorder (0) - v2.0G1.138.3\n");
        stringWriter.write("DSIKeyPanel (0) - v2.4G1.138.3\n");
        stringWriter.write("DSIMapViewer (0) - v18.3G1.138.3\n");
        stringWriter.write("DSIMedia (0) - v4.6G1.138.3\n");
        stringWriter.write("DSIMediaRecorder (0) - v1.4G1.138.3\n");
        stringWriter.write("DSIMOSTInfo (0) - v3.0G1.138.3\n");
        stringWriter.write("DSINavigation (0) - v72.0G1.138.3\n");
        stringWriter.write("DSIObexAuthentication (0) - v1.0G1.138.3\n");
        stringWriter.write("DSIPhonoConv (0) - v1.0G1.138.3\n");
        stringWriter.write("DSIPersistence (0) - v10.1G1.138.3\n");
        stringWriter.write("DSIPowerManagement (0) - v3.4G1.138.3\n");
        stringWriter.write("DSIStartup (0) - v1.2G1.138.3\n");
        stringWriter.write("DSIProfileManager (0) - v6.0G1.138.3\n");
        stringWriter.write("DSISDARSTuner (0) - v2.2G1.138.3\n");
        stringWriter.write("DSISMS (0) - v4.1G1.138.3\n");
        stringWriter.write("DSISound (0) - v8.0G1.138.3\n");
        stringWriter.write("DSISSS (0) - v6.2G1.138.3\n");
        stringWriter.write("DSISwdlDeviceInfo (0) - v1.1G1.138.3\n");
        stringWriter.write("DSISwdlLogging (0) - v1.1G1.138.3\n");
        stringWriter.write("DSISwdlProgress (0) - v1.2G1.138.3\n");
        stringWriter.write("DSISwdlSelection (0) - v2.7G1.138.3\n");
        stringWriter.write("DSITelephone (0) - v10.0G1.138.3\n");
        stringWriter.write("DSITIMTuner (0) - v2.3G1.138.3\n");
        stringWriter.write("DSITmc (0) - v9.2G1.138.3\n");
        stringWriter.write("DSITmcOnRoute (0) - v6.0G1.138.3\n");
        stringWriter.write("DSITTS (0) - v4.0G1.138.3\n");
        stringWriter.write("DSITTS (1) - v4.0G1.138.3\n");
        stringWriter.write("DSITunerAnnouncement (0) - v1.0G1.138.3\n");
        stringWriter.write("DSITVTuner (0) - v5.2G1.138.3\n");
        stringWriter.write("DSIVCardExchange (0) - v5.0G1.138.3\n");
        stringWriter.write("DSIWavePlayer (0) - v5.2G1.138.3\n");
        stringWriter.write("DSIWavePlayer (1) - v5.2G1.138.3\n");
        System.out.println(stringWriter.toString());
    }
    
    public int getServicePrio(final short n, final int n2) {
        int n3 = 5;
        if (8 == n && 0 == n2) {
            n3 += 4;
        }
        if (n3 < 1) {
            n3 = 1;
        }
        if (n3 > 10) {
            n3 = 10;
        }
        return n3;
    }
}

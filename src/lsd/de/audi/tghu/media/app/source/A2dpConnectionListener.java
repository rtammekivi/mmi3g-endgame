package de.audi.tghu.media.app.source;

import de.audi.tghu.media.app.MediaPlayer;
import de.audi.tghu.media.app.MediaSource;
import java.util.Hashtable;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.bluetooth.DSIBluetooth;
import org.dsi.ifc.bluetooth.DSIBluetoothListener;
import org.dsi.ifc.bluetooth.DiscoveredDevice;
import org.dsi.ifc.bluetooth.MasterRoleRequestStruct;
import org.dsi.ifc.bluetooth.PasskeyStateStruct;
import org.dsi.ifc.bluetooth.RequestIncomingService;
import org.dsi.ifc.bluetooth.ServiceRequestStateStruct;
import org.dsi.ifc.bluetooth.TranslateElement;
import org.dsi.ifc.bluetooth.TrustedDevice;
import org.osgi.framework.BundleContext;
import org.osgi.framework.ServiceReference;
import org.osgi.util.tracker.ServiceTrackerCustomizer;

public class A2dpConnectionListener implements DSIBluetoothListener, ServiceTrackerCustomizer
{
    private static final int SERVICE_AUDIO_SOURCE = 1024;
    private static final int SERVICE_ACTIVE = 2;
    private static final int BLUETOOTH = 11;
    private final MediaPlayer mediaPlayer;
    private final BundleContext bundleContext;
    private final Hashtable connected = new Hashtable();

    public A2dpConnectionListener(final MediaPlayer mediaPlayer, final BundleContext bundleContext) {
        this.mediaPlayer = mediaPlayer;
        this.bundleContext = bundleContext;
    }

    public Object addingService(final ServiceReference serviceReference) {
        final DSIBluetooth dsiBluetooth = (DSIBluetooth)this.bundleContext.getService(serviceReference);
        try {
            dsiBluetooth.setNotification(new short[] { DSIBluetooth.ATTR_TRANSLATE }, (DSIListener)this);
        }
        catch (DSINonFatalException ex) {
        }
        catch (DSIFatalException ex2) {
        }
        return dsiBluetooth;
    }

    public void modifiedService(final ServiceReference serviceReference, final Object o) {
    }

    public void removedService(final ServiceReference serviceReference, final Object o) {
        try {
            ((DSIBluetooth)o).clearNotification((DSIListener)this);
        }
        catch (DSINonFatalException ex) {
        }
        catch (DSIFatalException ex2) {
        }
        this.bundleContext.ungetService(serviceReference);
    }

    public void updateTranslate(final TranslateElement[] array, final int n) {
        if (n != 1 || array == null) {
            return;
        }
        synchronized (this.connected) {
            for (int i = 0; i < array.length; ++i) {
                if (array[i] == null || array[i].getServiceType() != SERVICE_AUDIO_SOURCE || array[i].getDeviceAddress() == null) {
                    continue;
                }
                if (array[i].getServiceActive() == SERVICE_ACTIVE) {
                    this.connected.put(array[i].getDeviceAddress(), Boolean.TRUE);
                }
                else {
                    this.connected.remove(array[i].getDeviceAddress());
                }
            }
            final boolean a2dpConnected = !this.connected.isEmpty();
            if (a2dpConnected == ExternalSource.a2dpConnected) {
                return;
            }
            ExternalSource.a2dpConnected = a2dpConnected;
        }
        final MediaSource mediaSource = this.mediaPlayer.sourceCtrl.getSource(BLUETOOTH);
        if (mediaSource instanceof ExternalSource) {
            ((ExternalSource)mediaSource).updateA2dpConnection();
        }
    }

    public void asyncException(final int n, final String s, final int n2) {
    }

    public void updateAccessibleMode(final int n, final int n2) {
    }

    public void updateBTState(final int n, final int n2) {
    }

    public void updateDiscoveredDevices(final DiscoveredDevice discoveredDevice, final int n) {
    }

    public void updateTrustedDevices(final TrustedDevice[] array, final int n) {
    }

    public void updatePasskeyState(final PasskeyStateStruct passkeyStateStruct, final int n) {
    }

    public void updateServiceRequestState(final ServiceRequestStateStruct serviceRequestStateStruct, final int n) {
    }

    public void updateUserFriendlyName(final String s, final int n) {
    }

    public void updateReconnectIndicator(final long n, final int n2) {
    }

    public void updateIncomingServiceRequest(final RequestIncomingService requestIncomingService, final int n) {
    }

    public void updateSupportedBTProfiles(final long n, final int n2) {
    }

    public void updateCurrentSDPRecord(final long n, final int n2) {
    }

    public void updateMasterRoleRequestError(final MasterRoleRequestStruct masterRoleRequestStruct, final int n) {
    }

    public void responseConnectService(final String s, final String s2, final int n, final int n2) {
    }

    public void responseAbortConnectService(final int n) {
    }

    public void responseDisconnectService(final String s, final int n, final int n2) {
    }

    public void responseGetServices(final String s, final String s2, final int[] array, final int n) {
    }

    public void responseInquiry(final int n, final int n2) {
    }

    public void responseAbortInquiry(final int n) {
    }

    public void responsePasskeyResponse(final String s, final String s2, final int n) {
    }

    public void responseRemoveAuthentication(final String s, final String s2, final int n) {
    }

    public void responseSwitchBTState(final int n) {
    }

    public void responseReconnectAbort(final int n) {
    }

    public void responseReconnectContinue(final int n) {
    }

    public void responseRestoreFactorySettings(final int n) {
    }

    public void responseAcceptIncomingServiceRequest(final int n) {
    }

    public void responseSetCurrentSDPRecord(final int n) {
    }
}

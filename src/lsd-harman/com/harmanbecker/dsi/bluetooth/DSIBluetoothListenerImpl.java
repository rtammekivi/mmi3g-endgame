// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.dsi.bluetooth;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.bluetooth.MasterRoleRequestStruct;
import org.dsi.ifc.bluetooth.RequestIncomingService;
import org.dsi.ifc.bluetooth.ServiceRequestStateStruct;
import org.dsi.ifc.bluetooth.PasskeyStateStruct;
import org.dsi.ifc.bluetooth.TrustedDevice;
import org.dsi.ifc.bluetooth.TranslateElement;
import org.dsi.ifc.bluetooth.DiscoveredDevice;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.bluetooth.DSIBluetoothListener;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIListener;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.bluetooth.DiscoveredDeviceImpl;
import com.harmanbecker.dsi.bluetooth.MasterRoleRequestStructImpl;
import com.harmanbecker.dsi.bluetooth.PasskeyStateStructImpl;
import com.harmanbecker.dsi.bluetooth.RequestIncomingServiceImpl;
import com.harmanbecker.dsi.bluetooth.ServiceRequestStateStructImpl;
import com.harmanbecker.dsi.bluetooth.TranslateElementImpl;
import com.harmanbecker.dsi.bluetooth.TrustedDeviceImpl;

public class DSIBluetoothListenerImpl extends DSIListenerImpl
{
    public DSIBluetoothListenerImpl(final DSIManager dsiManager) {
        super(dsiManager, (short)18, 0);
    }
    
    public DSIBluetoothListenerImpl(final DSIManager dsiManager, final int n) {
        super(dsiManager, (short)18, n);
    }
    
    public void addListener(final DSIListener dsiListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dsiListener);
    }
    
    public void updateAccessibleMode(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateAccessibleMode(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIBluetoothListener dsiBluetoothListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiBluetoothListener = (DSIBluetoothListener)iterator.next();
            try {
                if (null != dsiBluetoothListener && this.isSetNotification(dsiBluetoothListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener.updateAccessibleMode(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateAccessibleMode' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateAccessibleMode' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAccessibleMode' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateAccessibleMode!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIBluetoothListener dsiBluetoothListener2 = dsiBluetoothListener;
                if (null != dsiBluetoothListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener2.asyncException(8101, "class cast exception in installed listeners of DSIBluetoothListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateBTState(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateBTState(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIBluetoothListener dsiBluetoothListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiBluetoothListener = (DSIBluetoothListener)iterator.next();
            try {
                if (null != dsiBluetoothListener && this.isSetNotification(dsiBluetoothListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener.updateBTState(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateBTState' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateBTState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateBTState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateBTState!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIBluetoothListener dsiBluetoothListener2 = dsiBluetoothListener;
                if (null != dsiBluetoothListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener2.asyncException(8101, "class cast exception in installed listeners of DSIBluetoothListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateDiscoveredDevices(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateDiscoveredDevices(...)");
        }
        final DiscoveredDeviceImpl discoveredDeviceImpl = new DiscoveredDeviceImpl();
        discoveredDeviceImpl.decodePayload(dsiStream);
        final DiscoveredDeviceImpl discoveredDeviceImpl2 = discoveredDeviceImpl;
        final int elementInt = dsiStream.getElementInt();
        DSIBluetoothListener dsiBluetoothListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiBluetoothListener = (DSIBluetoothListener)iterator.next();
            try {
                if (null != dsiBluetoothListener && this.isSetNotification(dsiBluetoothListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener.updateDiscoveredDevices(discoveredDeviceImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateDiscoveredDevices' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateDiscoveredDevices' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDiscoveredDevices' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateDiscoveredDevices!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIBluetoothListener dsiBluetoothListener2 = dsiBluetoothListener;
                if (null != dsiBluetoothListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener2.asyncException(8101, "class cast exception in installed listeners of DSIBluetoothListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateTranslate(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateTranslate(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final TranslateElementImpl[] array = new TranslateElementImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new TranslateElementImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final TranslateElementImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSIBluetoothListener dsiBluetoothListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiBluetoothListener = (DSIBluetoothListener)iterator.next();
            try {
                if (null != dsiBluetoothListener && this.isSetNotification(dsiBluetoothListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener.updateTranslate(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateTranslate' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateTranslate' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateTranslate' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateTranslate!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIBluetoothListener dsiBluetoothListener2 = dsiBluetoothListener;
                if (null != dsiBluetoothListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener2.asyncException(8101, "class cast exception in installed listeners of DSIBluetoothListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateTrustedDevices(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateTrustedDevices(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final TrustedDeviceImpl[] array = new TrustedDeviceImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new TrustedDeviceImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final TrustedDeviceImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSIBluetoothListener dsiBluetoothListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiBluetoothListener = (DSIBluetoothListener)iterator.next();
            try {
                if (null != dsiBluetoothListener && this.isSetNotification(dsiBluetoothListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener.updateTrustedDevices(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateTrustedDevices' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateTrustedDevices' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateTrustedDevices' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateTrustedDevices!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIBluetoothListener dsiBluetoothListener2 = dsiBluetoothListener;
                if (null != dsiBluetoothListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener2.asyncException(8101, "class cast exception in installed listeners of DSIBluetoothListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updatePasskeyState(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updatePasskeyState(...)");
        }
        final PasskeyStateStructImpl passkeyStateStructImpl = new PasskeyStateStructImpl();
        passkeyStateStructImpl.decodePayload(dsiStream);
        final PasskeyStateStructImpl passkeyStateStructImpl2 = passkeyStateStructImpl;
        final int elementInt = dsiStream.getElementInt();
        DSIBluetoothListener dsiBluetoothListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiBluetoothListener = (DSIBluetoothListener)iterator.next();
            try {
                if (null != dsiBluetoothListener && this.isSetNotification(dsiBluetoothListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener.updatePasskeyState(passkeyStateStructImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updatePasskeyState' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updatePasskeyState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updatePasskeyState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updatePasskeyState!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIBluetoothListener dsiBluetoothListener2 = dsiBluetoothListener;
                if (null != dsiBluetoothListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener2.asyncException(8101, "class cast exception in installed listeners of DSIBluetoothListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateServiceRequestState(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateServiceRequestState(...)");
        }
        final ServiceRequestStateStructImpl serviceRequestStateStructImpl = new ServiceRequestStateStructImpl();
        serviceRequestStateStructImpl.decodePayload(dsiStream);
        final ServiceRequestStateStructImpl serviceRequestStateStructImpl2 = serviceRequestStateStructImpl;
        final int elementInt = dsiStream.getElementInt();
        DSIBluetoothListener dsiBluetoothListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiBluetoothListener = (DSIBluetoothListener)iterator.next();
            try {
                if (null != dsiBluetoothListener && this.isSetNotification(dsiBluetoothListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener.updateServiceRequestState(serviceRequestStateStructImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateServiceRequestState' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateServiceRequestState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateServiceRequestState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateServiceRequestState!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIBluetoothListener dsiBluetoothListener2 = dsiBluetoothListener;
                if (null != dsiBluetoothListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener2.asyncException(8101, "class cast exception in installed listeners of DSIBluetoothListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateUserFriendlyName(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateUserFriendlyName(...)");
        }
        String elementString_;
        String elementString = elementString_ = dsiStream.getElementString();
        final int elementInt = dsiStream.getElementInt();
        DSIBluetoothListener dsiBluetoothListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiBluetoothListener = (DSIBluetoothListener)iterator.next();
            try {
                if (null != dsiBluetoothListener && this.isSetNotification(dsiBluetoothListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener.updateUserFriendlyName(elementString, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateUserFriendlyName' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateUserFriendlyName' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateUserFriendlyName' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateUserFriendlyName!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIBluetoothListener dsiBluetoothListener2 = dsiBluetoothListener;
                if (null != dsiBluetoothListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener2.asyncException(8101, "class cast exception in installed listeners of DSIBluetoothListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateReconnectIndicator(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateReconnectIndicator(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSIBluetoothListener dsiBluetoothListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiBluetoothListener = (DSIBluetoothListener)iterator.next();
            try {
                if (null != dsiBluetoothListener && this.isSetNotification(dsiBluetoothListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener.updateReconnectIndicator(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateReconnectIndicator' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateReconnectIndicator' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateReconnectIndicator' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateReconnectIndicator!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIBluetoothListener dsiBluetoothListener2 = dsiBluetoothListener;
                if (null != dsiBluetoothListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener2.asyncException(8101, "class cast exception in installed listeners of DSIBluetoothListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateIncomingServiceRequest(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateIncomingServiceRequest(...)");
        }
        final RequestIncomingServiceImpl requestIncomingServiceImpl = new RequestIncomingServiceImpl();
        requestIncomingServiceImpl.decodePayload(dsiStream);
        final RequestIncomingServiceImpl requestIncomingServiceImpl2 = requestIncomingServiceImpl;
        final int elementInt = dsiStream.getElementInt();
        DSIBluetoothListener dsiBluetoothListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiBluetoothListener = (DSIBluetoothListener)iterator.next();
            try {
                if (null != dsiBluetoothListener && this.isSetNotification(dsiBluetoothListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener.updateIncomingServiceRequest(requestIncomingServiceImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateIncomingServiceRequest' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateIncomingServiceRequest' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateIncomingServiceRequest' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateIncomingServiceRequest!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIBluetoothListener dsiBluetoothListener2 = dsiBluetoothListener;
                if (null != dsiBluetoothListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener2.asyncException(8101, "class cast exception in installed listeners of DSIBluetoothListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateSupportedBTProfiles(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSupportedBTProfiles(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSIBluetoothListener dsiBluetoothListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiBluetoothListener = (DSIBluetoothListener)iterator.next();
            try {
                if (null != dsiBluetoothListener && this.isSetNotification(dsiBluetoothListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener.updateSupportedBTProfiles(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateSupportedBTProfiles' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateSupportedBTProfiles' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSupportedBTProfiles' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateSupportedBTProfiles!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIBluetoothListener dsiBluetoothListener2 = dsiBluetoothListener;
                if (null != dsiBluetoothListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener2.asyncException(8101, "class cast exception in installed listeners of DSIBluetoothListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateCurrentSDPRecord(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateCurrentSDPRecord(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSIBluetoothListener dsiBluetoothListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiBluetoothListener = (DSIBluetoothListener)iterator.next();
            try {
                if (null != dsiBluetoothListener && this.isSetNotification(dsiBluetoothListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener.updateCurrentSDPRecord(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateCurrentSDPRecord' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateCurrentSDPRecord' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCurrentSDPRecord' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateCurrentSDPRecord!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIBluetoothListener dsiBluetoothListener2 = dsiBluetoothListener;
                if (null != dsiBluetoothListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener2.asyncException(8101, "class cast exception in installed listeners of DSIBluetoothListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateMasterRoleRequestError(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateMasterRoleRequestError(...)");
        }
        final MasterRoleRequestStructImpl masterRoleRequestStructImpl = new MasterRoleRequestStructImpl();
        masterRoleRequestStructImpl.decodePayload(dsiStream);
        final MasterRoleRequestStructImpl masterRoleRequestStructImpl2 = masterRoleRequestStructImpl;
        final int elementInt = dsiStream.getElementInt();
        DSIBluetoothListener dsiBluetoothListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiBluetoothListener = (DSIBluetoothListener)iterator.next();
            try {
                if (null != dsiBluetoothListener && this.isSetNotification(dsiBluetoothListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener.updateMasterRoleRequestError(masterRoleRequestStructImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateMasterRoleRequestError' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateMasterRoleRequestError' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateMasterRoleRequestError' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateMasterRoleRequestError!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIBluetoothListener dsiBluetoothListener2 = dsiBluetoothListener;
                if (null != dsiBluetoothListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener2.asyncException(8101, "class cast exception in installed listeners of DSIBluetoothListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void responseConnectService(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseConnectService(...)");
        }
        final String elementString = dsiStream.getElementString();
        final String elementString2 = dsiStream.getElementString();
        final int elementInt = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIBluetoothListener dsiBluetoothListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiBluetoothListener = (DSIBluetoothListener)super.listeners.get(i);
                if (null != dsiBluetoothListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener.responseConnectService(elementString, elementString2, elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseConnectService' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseConnectService' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseConnectService' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseConnectService!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIBluetoothListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void responseAbortConnectService(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseAbortConnectService(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIBluetoothListener dsiBluetoothListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiBluetoothListener = (DSIBluetoothListener)super.listeners.get(i);
                if (null != dsiBluetoothListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener.responseAbortConnectService(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseAbortConnectService' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseAbortConnectService' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseAbortConnectService' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseAbortConnectService!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIBluetoothListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void responseDisconnectService(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseDisconnectService(...)");
        }
        final String elementString = dsiStream.getElementString();
        final int elementInt = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIBluetoothListener dsiBluetoothListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiBluetoothListener = (DSIBluetoothListener)super.listeners.get(i);
                if (null != dsiBluetoothListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener.responseDisconnectService(elementString, elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseDisconnectService' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseDisconnectService' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseDisconnectService' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseDisconnectService!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIBluetoothListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void responseGetServices(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseGetServices(...)");
        }
        final String elementString = dsiStream.getElementString();
        final String elementString2 = dsiStream.getElementString();
        final int[] elementIntArray = dsiStream.getElementIntArray();
        final int elementInt = dsiStream.getElementInt();
        DSIBluetoothListener dsiBluetoothListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiBluetoothListener = (DSIBluetoothListener)super.listeners.get(i);
                if (null != dsiBluetoothListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener.responseGetServices(elementString, elementString2, elementIntArray, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseGetServices' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseGetServices' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseGetServices' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseGetServices!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIBluetoothListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void responseInquiry(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseInquiry(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIBluetoothListener dsiBluetoothListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiBluetoothListener = (DSIBluetoothListener)super.listeners.get(i);
                if (null != dsiBluetoothListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener.responseInquiry(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseInquiry' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseInquiry' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseInquiry' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseInquiry!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIBluetoothListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void responseAbortInquiry(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseAbortInquiry(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIBluetoothListener dsiBluetoothListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiBluetoothListener = (DSIBluetoothListener)super.listeners.get(i);
                if (null != dsiBluetoothListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener.responseAbortInquiry(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseAbortInquiry' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseAbortInquiry' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseAbortInquiry' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseAbortInquiry!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIBluetoothListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void responsePasskeyResponse(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responsePasskeyResponse(...)");
        }
        final String elementString = dsiStream.getElementString();
        final String elementString2 = dsiStream.getElementString();
        final int elementInt = dsiStream.getElementInt();
        DSIBluetoothListener dsiBluetoothListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiBluetoothListener = (DSIBluetoothListener)super.listeners.get(i);
                if (null != dsiBluetoothListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener.responsePasskeyResponse(elementString, elementString2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responsePasskeyResponse' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responsePasskeyResponse' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responsePasskeyResponse' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responsePasskeyResponse!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIBluetoothListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void responseRemoveAuthentication(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseRemoveAuthentication(...)");
        }
        final String elementString = dsiStream.getElementString();
        final String elementString2 = dsiStream.getElementString();
        final int elementInt = dsiStream.getElementInt();
        DSIBluetoothListener dsiBluetoothListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiBluetoothListener = (DSIBluetoothListener)super.listeners.get(i);
                if (null != dsiBluetoothListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener.responseRemoveAuthentication(elementString, elementString2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseRemoveAuthentication' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseRemoveAuthentication' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseRemoveAuthentication' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseRemoveAuthentication!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIBluetoothListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void responseSwitchBTState(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseSwitchBTState(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIBluetoothListener dsiBluetoothListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiBluetoothListener = (DSIBluetoothListener)super.listeners.get(i);
                if (null != dsiBluetoothListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener.responseSwitchBTState(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseSwitchBTState' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseSwitchBTState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseSwitchBTState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseSwitchBTState!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIBluetoothListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void responseReconnectAbort(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseReconnectAbort(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIBluetoothListener dsiBluetoothListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiBluetoothListener = (DSIBluetoothListener)super.listeners.get(i);
                if (null != dsiBluetoothListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener.responseReconnectAbort(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseReconnectAbort' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseReconnectAbort' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseReconnectAbort' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseReconnectAbort!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIBluetoothListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void responseReconnectContinue(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseReconnectContinue(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIBluetoothListener dsiBluetoothListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiBluetoothListener = (DSIBluetoothListener)super.listeners.get(i);
                if (null != dsiBluetoothListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener.responseReconnectContinue(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseReconnectContinue' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseReconnectContinue' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseReconnectContinue' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseReconnectContinue!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIBluetoothListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void responseRestoreFactorySettings(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseRestoreFactorySettings(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIBluetoothListener dsiBluetoothListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiBluetoothListener = (DSIBluetoothListener)super.listeners.get(i);
                if (null != dsiBluetoothListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener.responseRestoreFactorySettings(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseRestoreFactorySettings' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseRestoreFactorySettings' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseRestoreFactorySettings' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseRestoreFactorySettings!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIBluetoothListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void responseAcceptIncomingServiceRequest(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseAcceptIncomingServiceRequest(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIBluetoothListener dsiBluetoothListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiBluetoothListener = (DSIBluetoothListener)super.listeners.get(i);
                if (null != dsiBluetoothListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener.responseAcceptIncomingServiceRequest(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseAcceptIncomingServiceRequest' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseAcceptIncomingServiceRequest' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseAcceptIncomingServiceRequest' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseAcceptIncomingServiceRequest!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIBluetoothListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void responseSetCurrentSDPRecord(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseSetCurrentSDPRecord(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIBluetoothListener dsiBluetoothListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiBluetoothListener = (DSIBluetoothListener)super.listeners.get(i);
                if (null != dsiBluetoothListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiBluetoothListener.responseSetCurrentSDPRecord(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseSetCurrentSDPRecord' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseSetCurrentSDPRecord' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseSetCurrentSDPRecord' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseSetCurrentSDPRecord!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIBluetoothListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void processNotification(final DSIStream dsiStream) throws IOException {
        if (null != dsiStream) {
            switch (dsiStream.getSubType()) {
                case 1: {
                    this.updateAccessibleMode(dsiStream);
                    break;
                }
                case 2: {
                    this.updateBTState(dsiStream);
                    break;
                }
                case 3: {
                    this.updateDiscoveredDevices(dsiStream);
                    break;
                }
                case 4: {
                    this.updateTranslate(dsiStream);
                    break;
                }
                case 5: {
                    this.updateTrustedDevices(dsiStream);
                    break;
                }
                case 6: {
                    this.updatePasskeyState(dsiStream);
                    break;
                }
                case 7: {
                    this.updateServiceRequestState(dsiStream);
                    break;
                }
                case 8: {
                    this.updateUserFriendlyName(dsiStream);
                    break;
                }
                case 9: {
                    this.updateReconnectIndicator(dsiStream);
                    break;
                }
                case 10: {
                    this.updateIncomingServiceRequest(dsiStream);
                    break;
                }
                case 11: {
                    this.updateSupportedBTProfiles(dsiStream);
                    break;
                }
                case 12: {
                    this.updateCurrentSDPRecord(dsiStream);
                    break;
                }
                case 13: {
                    this.updateMasterRoleRequestError(dsiStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSIBluetooth listener error : unhandled notification type " + String.valueOf(dsiStream.getSubType()));
                    break;
                }
            }
        }
    }
    
    public void processResponse(final DSIStream dsiStream) {
        if (null != dsiStream) {
            try {
                switch (dsiStream.getSubType()) {
                    case 2000: {
                        this.responseConnectService(dsiStream);
                        break;
                    }
                    case 2001: {
                        this.responseAbortConnectService(dsiStream);
                        break;
                    }
                    case 2002: {
                        this.responseDisconnectService(dsiStream);
                        break;
                    }
                    case 2003: {
                        this.responseGetServices(dsiStream);
                        break;
                    }
                    case 2004: {
                        this.responseInquiry(dsiStream);
                        break;
                    }
                    case 2005: {
                        this.responseAbortInquiry(dsiStream);
                        break;
                    }
                    case 2006: {
                        this.responsePasskeyResponse(dsiStream);
                        break;
                    }
                    case 2007: {
                        this.responseRemoveAuthentication(dsiStream);
                        break;
                    }
                    case 2008: {
                        this.responseSwitchBTState(dsiStream);
                        break;
                    }
                    case 2009: {
                        this.responseReconnectAbort(dsiStream);
                        break;
                    }
                    case 2010: {
                        this.responseReconnectContinue(dsiStream);
                        break;
                    }
                    case 2011: {
                        this.responseRestoreFactorySettings(dsiStream);
                        break;
                    }
                    case 2012: {
                        this.responseAcceptIncomingServiceRequest(dsiStream);
                        break;
                    }
                    case 2013: {
                        this.responseSetCurrentSDPRecord(dsiStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSIBluetooth listener error : unhandled response type " + String.valueOf(dsiStream.getSubType()));
                        break;
                    }
                }
            }
            catch (final DSINonFatalException ex) {
                this.ERR(8011, ex.getMessage());
            }
            catch (final DSIFatalException ex2) {
                this.ERR(8012, ex2.getMessage());
            }
            catch (final IOException ex3) {
                this.ERR(8013, ex3.getMessage());
            }
        }
    }
    
    public boolean processStream(DSIStream dSIStream) throws IOException {
        if (this.componentType != dSIStream.getComponentType()) {
            return false;
        }
        if (this.instance != dSIStream.getInstanceNumber()) {
            return false;
        }
        return super.processStream(dSIStream);
    }
}

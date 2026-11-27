// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.dsi.telephone;

import org.dsi.ifc.telephone.FACData2;
import org.dsi.ifc.telephone.CFData2;
import org.dsi.ifc.telephone.CWResult;
import org.dsi.ifc.telephone.NetworkProvider;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.telephone.ServiceCodeTypeStruct;
import org.dsi.ifc.telephone.SuppServiceResponseStruct;
import org.dsi.ifc.telephone.CallDuration;
import org.dsi.ifc.telephone.CallInformation;
import org.dsi.ifc.telephone.NetworkIdentifiers;
import org.dsi.ifc.telephone.NetworkProviderName;
import org.dsi.ifc.telephone.RegisterStateStruct;
import org.dsi.ifc.telephone.LockStateStruct;
import org.dsi.ifc.telephone.NADTemperatureStruct;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.telephone.ActivationStateStruct;
import org.dsi.ifc.telephone.DSITelephoneListener;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIListener;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.telephone.ActivationStateStructImpl;
import com.harmanbecker.dsi.telephone.CFData2Impl;
import com.harmanbecker.dsi.telephone.CWResultImpl;
import com.harmanbecker.dsi.telephone.CallDurationImpl;
import com.harmanbecker.dsi.telephone.CallInformationImpl;
import com.harmanbecker.dsi.telephone.FACData2Impl;
import com.harmanbecker.dsi.telephone.LockStateStructImpl;
import com.harmanbecker.dsi.telephone.NADTemperatureStructImpl;
import com.harmanbecker.dsi.telephone.NetworkIdentifiersImpl;
import com.harmanbecker.dsi.telephone.NetworkProviderImpl;
import com.harmanbecker.dsi.telephone.NetworkProviderNameImpl;
import com.harmanbecker.dsi.telephone.RegisterStateStructImpl;
import com.harmanbecker.dsi.telephone.ServiceCodeTypeStructImpl;
import com.harmanbecker.dsi.telephone.SuppServiceResponseStructImpl;

public class DSITelephoneListenerImpl extends DSIListenerImpl
{
    public DSITelephoneListenerImpl(final DSIManager dsiManager) {
        super(dsiManager, (short)10, 0);
    }
    
    public DSITelephoneListenerImpl(final DSIManager dsiManager, final int n) {
        super(dsiManager, (short)10, n);
    }
    
    public void addListener(final DSIListener dsiListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dsiListener);
    }
    
    public void updateActivationState(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateActivationState(...)");
        }
        final ActivationStateStructImpl activationStateStructImpl = new ActivationStateStructImpl();
        activationStateStructImpl.decodePayload(dsiStream);
        final ActivationStateStructImpl activationStateStructImpl2 = activationStateStructImpl;
        final int elementInt = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTelephoneListener = (DSITelephoneListener)iterator.next();
            try {
                if (null != dsiTelephoneListener && this.isSetNotification(dsiTelephoneListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.updateActivationState(activationStateStructImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateActivationState' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateActivationState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateActivationState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateActivationState!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITelephoneListener dsiTelephoneListener2 = dsiTelephoneListener;
                if (null != dsiTelephoneListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener2.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void updateNADState(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateNADState(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTelephoneListener = (DSITelephoneListener)iterator.next();
            try {
                if (null != dsiTelephoneListener && this.isSetNotification(dsiTelephoneListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.updateNADState(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateNADState' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateNADState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateNADState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateNADState!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITelephoneListener dsiTelephoneListener2 = dsiTelephoneListener;
                if (null != dsiTelephoneListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener2.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void updateNADTemperature(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateNADTemperature(...)");
        }
        final NADTemperatureStructImpl nadTemperatureStructImpl = new NADTemperatureStructImpl();
        nadTemperatureStructImpl.decodePayload(dsiStream);
        final NADTemperatureStructImpl nadTemperatureStructImpl2 = nadTemperatureStructImpl;
        final int elementInt = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTelephoneListener = (DSITelephoneListener)iterator.next();
            try {
                if (null != dsiTelephoneListener && this.isSetNotification(dsiTelephoneListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.updateNADTemperature(nadTemperatureStructImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateNADTemperature' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateNADTemperature' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateNADTemperature' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateNADTemperature!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITelephoneListener dsiTelephoneListener2 = dsiTelephoneListener;
                if (null != dsiTelephoneListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener2.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void updateLockState(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateLockState(...)");
        }
        final LockStateStructImpl lockStateStructImpl = new LockStateStructImpl();
        lockStateStructImpl.decodePayload(dsiStream);
        final LockStateStructImpl lockStateStructImpl2 = lockStateStructImpl;
        final int elementInt = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTelephoneListener = (DSITelephoneListener)iterator.next();
            try {
                if (null != dsiTelephoneListener && this.isSetNotification(dsiTelephoneListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.updateLockState(lockStateStructImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateLockState' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateLockState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateLockState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateLockState!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITelephoneListener dsiTelephoneListener2 = dsiTelephoneListener;
                if (null != dsiTelephoneListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener2.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void updateSignalQuality(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSignalQuality(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTelephoneListener = (DSITelephoneListener)iterator.next();
            try {
                if (null != dsiTelephoneListener && this.isSetNotification(dsiTelephoneListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.updateSignalQuality(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateSignalQuality' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateSignalQuality' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSignalQuality' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateSignalQuality!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITelephoneListener dsiTelephoneListener2 = dsiTelephoneListener;
                if (null != dsiTelephoneListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener2.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void updateRegisterState(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRegisterState(...)");
        }
        final RegisterStateStructImpl registerStateStructImpl = new RegisterStateStructImpl();
        registerStateStructImpl.decodePayload(dsiStream);
        final RegisterStateStructImpl registerStateStructImpl2 = registerStateStructImpl;
        final int elementInt = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTelephoneListener = (DSITelephoneListener)iterator.next();
            try {
                if (null != dsiTelephoneListener && this.isSetNotification(dsiTelephoneListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.updateRegisterState(registerStateStructImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRegisterState' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRegisterState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRegisterState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRegisterState!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITelephoneListener dsiTelephoneListener2 = dsiTelephoneListener;
                if (null != dsiTelephoneListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener2.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void updateNetworkProvider(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateNetworkProvider(...)");
        }
        final NetworkProviderNameImpl networkProviderNameImpl = new NetworkProviderNameImpl();
        networkProviderNameImpl.decodePayload(dsiStream);
        final NetworkProviderNameImpl networkProviderNameImpl2 = networkProviderNameImpl;
        final int elementInt = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTelephoneListener = (DSITelephoneListener)iterator.next();
            try {
                if (null != dsiTelephoneListener && this.isSetNotification(dsiTelephoneListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.updateNetworkProvider(networkProviderNameImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateNetworkProvider' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateNetworkProvider' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateNetworkProvider' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateNetworkProvider!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITelephoneListener dsiTelephoneListener2 = dsiTelephoneListener;
                if (null != dsiTelephoneListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener2.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void updateNetworkType(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateNetworkType(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTelephoneListener = (DSITelephoneListener)iterator.next();
            try {
                if (null != dsiTelephoneListener && this.isSetNotification(dsiTelephoneListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.updateNetworkType(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateNetworkType' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateNetworkType' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateNetworkType' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateNetworkType!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITelephoneListener dsiTelephoneListener2 = dsiTelephoneListener;
                if (null != dsiTelephoneListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener2.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void updateNetworkIdentifiers(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateNetworkIdentifiers(...)");
        }
        final NetworkIdentifiersImpl networkIdentifiersImpl = new NetworkIdentifiersImpl();
        networkIdentifiersImpl.decodePayload(dsiStream);
        final NetworkIdentifiersImpl networkIdentifiersImpl2 = networkIdentifiersImpl;
        final int elementInt = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTelephoneListener = (DSITelephoneListener)iterator.next();
            try {
                if (null != dsiTelephoneListener && this.isSetNotification(dsiTelephoneListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.updateNetworkIdentifiers(networkIdentifiersImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateNetworkIdentifiers' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateNetworkIdentifiers' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateNetworkIdentifiers' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateNetworkIdentifiers!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITelephoneListener dsiTelephoneListener2 = dsiTelephoneListener;
                if (null != dsiTelephoneListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener2.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void updateCallList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateCallList(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final CallInformationImpl[] array = new CallInformationImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new CallInformationImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final CallInformationImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTelephoneListener = (DSITelephoneListener)iterator.next();
            try {
                if (null != dsiTelephoneListener && this.isSetNotification(dsiTelephoneListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.updateCallList(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateCallList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateCallList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCallList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateCallList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITelephoneListener dsiTelephoneListener2 = dsiTelephoneListener;
                if (null != dsiTelephoneListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener2.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void updateCallDurationList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateCallDurationList(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final CallDurationImpl[] array = new CallDurationImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new CallDurationImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final CallDurationImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTelephoneListener = (DSITelephoneListener)iterator.next();
            try {
                if (null != dsiTelephoneListener && this.isSetNotification(dsiTelephoneListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.updateCallDurationList(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateCallDurationList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateCallDurationList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCallDurationList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateCallDurationList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITelephoneListener dsiTelephoneListener2 = dsiTelephoneListener;
                if (null != dsiTelephoneListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener2.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void updateDisconnectReason(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateDisconnectReason(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTelephoneListener = (DSITelephoneListener)iterator.next();
            try {
                if (null != dsiTelephoneListener && this.isSetNotification(dsiTelephoneListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.updateDisconnectReason(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateDisconnectReason' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateDisconnectReason' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDisconnectReason' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateDisconnectReason!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITelephoneListener dsiTelephoneListener2 = dsiTelephoneListener;
                if (null != dsiTelephoneListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener2.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void updateHandsFreeMode(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateHandsFreeMode(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTelephoneListener = (DSITelephoneListener)iterator.next();
            try {
                if (null != dsiTelephoneListener && this.isSetNotification(dsiTelephoneListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.updateHandsFreeMode(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateHandsFreeMode' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateHandsFreeMode' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateHandsFreeMode' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateHandsFreeMode!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITelephoneListener dsiTelephoneListener2 = dsiTelephoneListener;
                if (null != dsiTelephoneListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener2.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void updateMICMuteState(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateMICMuteState(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTelephoneListener = (DSITelephoneListener)iterator.next();
            try {
                if (null != dsiTelephoneListener && this.isSetNotification(dsiTelephoneListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.updateMICMuteState(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateMICMuteState' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateMICMuteState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateMICMuteState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateMICMuteState!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITelephoneListener dsiTelephoneListener2 = dsiTelephoneListener;
                if (null != dsiTelephoneListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener2.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void updatePowerDownDelay(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updatePowerDownDelay(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTelephoneListener = (DSITelephoneListener)iterator.next();
            try {
                if (null != dsiTelephoneListener && this.isSetNotification(dsiTelephoneListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.updatePowerDownDelay(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updatePowerDownDelay' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updatePowerDownDelay' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updatePowerDownDelay' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updatePowerDownDelay!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITelephoneListener dsiTelephoneListener2 = dsiTelephoneListener;
                if (null != dsiTelephoneListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener2.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void updateSuppServiceResponse(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSuppServiceResponse(...)");
        }
        final SuppServiceResponseStructImpl suppServiceResponseStructImpl = new SuppServiceResponseStructImpl();
        suppServiceResponseStructImpl.decodePayload(dsiStream);
        final SuppServiceResponseStructImpl suppServiceResponseStructImpl2 = suppServiceResponseStructImpl;
        final int elementInt = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTelephoneListener = (DSITelephoneListener)iterator.next();
            try {
                if (null != dsiTelephoneListener && this.isSetNotification(dsiTelephoneListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.updateSuppServiceResponse(suppServiceResponseStructImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateSuppServiceResponse' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateSuppServiceResponse' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSuppServiceResponse' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateSuppServiceResponse!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITelephoneListener dsiTelephoneListener2 = dsiTelephoneListener;
                if (null != dsiTelephoneListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener2.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void updateServiceCodeType(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateServiceCodeType(...)");
        }
        final ServiceCodeTypeStructImpl serviceCodeTypeStructImpl = new ServiceCodeTypeStructImpl();
        serviceCodeTypeStructImpl.decodePayload(dsiStream);
        final ServiceCodeTypeStructImpl serviceCodeTypeStructImpl2 = serviceCodeTypeStructImpl;
        final int elementInt = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTelephoneListener = (DSITelephoneListener)iterator.next();
            try {
                if (null != dsiTelephoneListener && this.isSetNotification(dsiTelephoneListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.updateServiceCodeType(serviceCodeTypeStructImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateServiceCodeType' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateServiceCodeType' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateServiceCodeType' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateServiceCodeType!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITelephoneListener dsiTelephoneListener2 = dsiTelephoneListener;
                if (null != dsiTelephoneListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener2.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void updateCradlePlugInState(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateCradlePlugInState(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTelephoneListener = (DSITelephoneListener)iterator.next();
            try {
                if (null != dsiTelephoneListener && this.isSetNotification(dsiTelephoneListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.updateCradlePlugInState(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateCradlePlugInState' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateCradlePlugInState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCradlePlugInState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateCradlePlugInState!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITelephoneListener dsiTelephoneListener2 = dsiTelephoneListener;
                if (null != dsiTelephoneListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener2.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void updateConferenceCallID(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateConferenceCallID(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTelephoneListener = (DSITelephoneListener)iterator.next();
            try {
                if (null != dsiTelephoneListener && this.isSetNotification(dsiTelephoneListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.updateConferenceCallID(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateConferenceCallID' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateConferenceCallID' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateConferenceCallID' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateConferenceCallID!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITelephoneListener dsiTelephoneListener2 = dsiTelephoneListener;
                if (null != dsiTelephoneListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener2.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void updateTelEmerNumsAttr(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateTelEmerNumsAttr(...)");
        }
        String[] elementStringArray_;
        String[] elementStringArray = elementStringArray_ = dsiStream.getElementStringArray();
        final int elementInt = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTelephoneListener = (DSITelephoneListener)iterator.next();
            try {
                if (null != dsiTelephoneListener && this.isSetNotification(dsiTelephoneListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.updateTelEmerNumsAttr(elementStringArray, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateTelEmerNumsAttr' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateTelEmerNumsAttr' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateTelEmerNumsAttr' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateTelEmerNumsAttr!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITelephoneListener dsiTelephoneListener2 = dsiTelephoneListener;
                if (null != dsiTelephoneListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener2.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void updateCDMAThreeWayCallingSetting(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateCDMAThreeWayCallingSetting(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiTelephoneListener = (DSITelephoneListener)iterator.next();
            try {
                if (null != dsiTelephoneListener && this.isSetNotification(dsiTelephoneListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.updateCDMAThreeWayCallingSetting(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateCDMAThreeWayCallingSetting' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateCDMAThreeWayCallingSetting' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCDMAThreeWayCallingSetting' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateCDMAThreeWayCallingSetting!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITelephoneListener dsiTelephoneListener2 = dsiTelephoneListener;
                if (null != dsiTelephoneListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener2.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void responseNetworkRegistration(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseNetworkRegistration(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiTelephoneListener = (DSITelephoneListener)super.listeners.get(i);
                if (null != dsiTelephoneListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.responseNetworkRegistration(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseNetworkRegistration' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseNetworkRegistration' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseNetworkRegistration' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseNetworkRegistration!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void responseNetworkSearch(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseNetworkSearch(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final NetworkProviderImpl[] array = new NetworkProviderImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new NetworkProviderImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final int elementInt2 = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        for (int j = 0; j < super.listeners.size(); ++j) {
            try {
                dsiTelephoneListener = (DSITelephoneListener)super.listeners.get(j);
                if (null != dsiTelephoneListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.responseNetworkSearch(array, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseNetworkSearch' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseNetworkSearch' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseNetworkSearch' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseNetworkSearch!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(j);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void responseAbortNetworkRegistration(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseAbortNetworkRegistration(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiTelephoneListener = (DSITelephoneListener)super.listeners.get(i);
                if (null != dsiTelephoneListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.responseAbortNetworkRegistration(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseAbortNetworkRegistration' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseAbortNetworkRegistration' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseAbortNetworkRegistration' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseAbortNetworkRegistration!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void responseAbortNetworkSearch(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseAbortNetworkSearch(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiTelephoneListener = (DSITelephoneListener)super.listeners.get(i);
                if (null != dsiTelephoneListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.responseAbortNetworkSearch(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseAbortNetworkSearch' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseAbortNetworkSearch' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseAbortNetworkSearch' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseAbortNetworkSearch!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void responseDialNumber(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseDialNumber(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final SuppServiceResponseStructImpl suppServiceResponseStructImpl = new SuppServiceResponseStructImpl();
        suppServiceResponseStructImpl.decodePayload(dsiStream);
        DSITelephoneListener dsiTelephoneListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiTelephoneListener = (DSITelephoneListener)super.listeners.get(i);
                if (null != dsiTelephoneListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.responseDialNumber(elementInt, suppServiceResponseStructImpl);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseDialNumber' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseDialNumber' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseDialNumber' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseDialNumber!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void responseAcceptCall(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseAcceptCall(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiTelephoneListener = (DSITelephoneListener)super.listeners.get(i);
                if (null != dsiTelephoneListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.responseAcceptCall(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseAcceptCall' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseAcceptCall' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseAcceptCall' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseAcceptCall!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void responseHangupCall(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseHangupCall(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiTelephoneListener = (DSITelephoneListener)super.listeners.get(i);
                if (null != dsiTelephoneListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.responseHangupCall(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseHangupCall' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseHangupCall' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseHangupCall' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseHangupCall!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void responseSwapCalls(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseSwapCalls(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiTelephoneListener = (DSITelephoneListener)super.listeners.get(i);
                if (null != dsiTelephoneListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.responseSwapCalls(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseSwapCalls' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseSwapCalls' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseSwapCalls' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseSwapCalls!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void responseJoinCalls(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseJoinCalls(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiTelephoneListener = (DSITelephoneListener)super.listeners.get(i);
                if (null != dsiTelephoneListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.responseJoinCalls(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseJoinCalls' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseJoinCalls' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseJoinCalls' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseJoinCalls!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void responseSplitCall(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseSplitCall(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiTelephoneListener = (DSITelephoneListener)super.listeners.get(i);
                if (null != dsiTelephoneListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.responseSplitCall(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseSplitCall' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseSplitCall' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseSplitCall' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseSplitCall!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void responsePhoneEnable(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responsePhoneEnable(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiTelephoneListener = (DSITelephoneListener)super.listeners.get(i);
                if (null != dsiTelephoneListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.responsePhoneEnable(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responsePhoneEnable' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responsePhoneEnable' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responsePhoneEnable' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responsePhoneEnable!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void responseChangeCode(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseChangeCode(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiTelephoneListener = (DSITelephoneListener)super.listeners.get(i);
                if (null != dsiTelephoneListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.responseChangeCode(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseChangeCode' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseChangeCode' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseChangeCode' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseChangeCode!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
        DSITelephoneListener dsiTelephoneListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiTelephoneListener = (DSITelephoneListener)super.listeners.get(i);
                if (null != dsiTelephoneListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.responseRestoreFactorySettings(elementInt);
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
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void responseCallWaiting(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseCallWaiting(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final CWResultImpl[] array = new CWResultImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new CWResultImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final int elementInt2 = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        for (int j = 0; j < super.listeners.size(); ++j) {
            try {
                dsiTelephoneListener = (DSITelephoneListener)super.listeners.get(j);
                if (null != dsiTelephoneListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.responseCallWaiting(array, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseCallWaiting' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseCallWaiting' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseCallWaiting' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseCallWaiting!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(j);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void responseCallForward(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseCallForward(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final CFData2Impl[] array = new CFData2Impl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new CFData2Impl();
                array[i].decodePayload(dsiStream);
            }
        }
        final int elementInt2 = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        for (int j = 0; j < super.listeners.size(); ++j) {
            try {
                dsiTelephoneListener = (DSITelephoneListener)super.listeners.get(j);
                if (null != dsiTelephoneListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.responseCallForward(array, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseCallForward' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseCallForward' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseCallForward' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseCallForward!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(j);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void responseFacilityLock(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseFacilityLock(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final FACData2Impl[] array = new FACData2Impl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new FACData2Impl();
                array[i].decodePayload(dsiStream);
            }
        }
        final int elementInt2 = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        for (int j = 0; j < super.listeners.size(); ++j) {
            try {
                dsiTelephoneListener = (DSITelephoneListener)super.listeners.get(j);
                if (null != dsiTelephoneListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.responseFacilityLock(array, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseFacilityLock' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseFacilityLock' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseFacilityLock' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseFacilityLock!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(j);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void responseCLIR(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseCLIR(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        final int elementInt3 = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiTelephoneListener = (DSITelephoneListener)super.listeners.get(i);
                if (null != dsiTelephoneListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.responseCLIR(elementInt, elementInt2, elementInt3);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseCLIR' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseCLIR' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseCLIR' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseCLIR!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void responseTelPower(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseTelPower(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiTelephoneListener = (DSITelephoneListener)super.listeners.get(i);
                if (null != dsiTelephoneListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.responseTelPower(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseTelPower' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseTelPower' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseTelPower' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseTelPower!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void responseServiceCodeAbort(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseServiceCodeAbort(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiTelephoneListener = (DSITelephoneListener)super.listeners.get(i);
                if (null != dsiTelephoneListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.responseServiceCodeAbort(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseServiceCodeAbort' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseServiceCodeAbort' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseServiceCodeAbort' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseServiceCodeAbort!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
    
    public void responseEmergencyNumbers(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseEmergencyNumbers(...)");
        }
        final String[] elementStringArray = dsiStream.getElementStringArray();
        final int elementInt = dsiStream.getElementInt();
        DSITelephoneListener dsiTelephoneListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiTelephoneListener = (DSITelephoneListener)super.listeners.get(i);
                if (null != dsiTelephoneListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiTelephoneListener.responseEmergencyNumbers(elementStringArray, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseEmergencyNumbers' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseEmergencyNumbers' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseEmergencyNumbers' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseEmergencyNumbers!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITelephoneListener!", 0);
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
                    this.updateActivationState(dsiStream);
                    break;
                }
                case 2: {
                    this.updateNADState(dsiStream);
                    break;
                }
                case 3: {
                    this.updateNADTemperature(dsiStream);
                    break;
                }
                case 4: {
                    this.updateLockState(dsiStream);
                    break;
                }
                case 5: {
                    this.updateSignalQuality(dsiStream);
                    break;
                }
                case 6: {
                    this.updateRegisterState(dsiStream);
                    break;
                }
                case 7: {
                    this.updateNetworkProvider(dsiStream);
                    break;
                }
                case 8: {
                    this.updateNetworkType(dsiStream);
                    break;
                }
                case 9: {
                    this.updateNetworkIdentifiers(dsiStream);
                    break;
                }
                case 10: {
                    this.updateCallList(dsiStream);
                    break;
                }
                case 11: {
                    this.updateCallDurationList(dsiStream);
                    break;
                }
                case 12: {
                    this.updateDisconnectReason(dsiStream);
                    break;
                }
                case 13: {
                    this.updateHandsFreeMode(dsiStream);
                    break;
                }
                case 14: {
                    this.updateMICMuteState(dsiStream);
                    break;
                }
                case 15: {
                    this.updatePowerDownDelay(dsiStream);
                    break;
                }
                case 16: {
                    this.updateSuppServiceResponse(dsiStream);
                    break;
                }
                case 17: {
                    this.updateServiceCodeType(dsiStream);
                    break;
                }
                case 18: {
                    this.updateCradlePlugInState(dsiStream);
                    break;
                }
                case 19: {
                    this.updateConferenceCallID(dsiStream);
                    break;
                }
                case 20: {
                    this.updateTelEmerNumsAttr(dsiStream);
                    break;
                }
                case 21: {
                    this.updateCDMAThreeWayCallingSetting(dsiStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSITelephone listener error : unhandled notification type " + String.valueOf(dsiStream.getSubType()));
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
                        this.responseNetworkRegistration(dsiStream);
                        break;
                    }
                    case 2001: {
                        this.responseNetworkSearch(dsiStream);
                        break;
                    }
                    case 2002: {
                        this.responseAbortNetworkRegistration(dsiStream);
                        break;
                    }
                    case 2003: {
                        this.responseAbortNetworkSearch(dsiStream);
                        break;
                    }
                    case 2004: {
                        this.responseDialNumber(dsiStream);
                        break;
                    }
                    case 2005: {
                        this.responseAcceptCall(dsiStream);
                        break;
                    }
                    case 2006: {
                        this.responseHangupCall(dsiStream);
                        break;
                    }
                    case 2007: {
                        this.responseSwapCalls(dsiStream);
                        break;
                    }
                    case 2008: {
                        this.responseJoinCalls(dsiStream);
                        break;
                    }
                    case 2009: {
                        this.responseSplitCall(dsiStream);
                        break;
                    }
                    case 2010: {
                        this.responsePhoneEnable(dsiStream);
                        break;
                    }
                    case 2011: {
                        this.responseChangeCode(dsiStream);
                        break;
                    }
                    case 2012: {
                        this.responseRestoreFactorySettings(dsiStream);
                        break;
                    }
                    case 2013: {
                        this.responseCallWaiting(dsiStream);
                        break;
                    }
                    case 2014: {
                        this.responseCallForward(dsiStream);
                        break;
                    }
                    case 2015: {
                        this.responseFacilityLock(dsiStream);
                        break;
                    }
                    case 2016: {
                        this.responseCLIR(dsiStream);
                        break;
                    }
                    case 2017: {
                        this.responseTelPower(dsiStream);
                        break;
                    }
                    case 2018: {
                        this.responseServiceCodeAbort(dsiStream);
                        break;
                    }
                    case 2019: {
                        this.responseEmergencyNumbers(dsiStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSITelephone listener error : unhandled response type " + String.valueOf(dsiStream.getSubType()));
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

// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.dsi.sdarstuner;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.sdarstuner.RadioText;
import org.dsi.ifc.sdarstuner.CategoryInfo;
import org.dsi.ifc.sdarstuner.StationInfo;
import org.dsi.ifc.sdarstuner.SignalQuality;
import org.dsi.ifc.sdarstuner.ServiceStatus3;
import org.dsi.ifc.sdarstuner.ServiceStatus2;
import org.dsi.ifc.sdarstuner.ServiceStatus;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.sdarstuner.DSISDARSTunerListener;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIListener;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.sdarstuner.CategoryInfoImpl;
import com.harmanbecker.dsi.sdarstuner.RadioTextImpl;
import com.harmanbecker.dsi.sdarstuner.ServiceStatus2Impl;
import com.harmanbecker.dsi.sdarstuner.ServiceStatus3Impl;
import com.harmanbecker.dsi.sdarstuner.ServiceStatusImpl;
import com.harmanbecker.dsi.sdarstuner.SignalQualityImpl;
import com.harmanbecker.dsi.sdarstuner.StationInfoImpl;

public class DSISDARSTunerListenerImpl extends DSIListenerImpl
{
    public DSISDARSTunerListenerImpl(final DSIManager dsiManager) {
        super(dsiManager, (short)44, 0);
    }
    
    public DSISDARSTunerListenerImpl(final DSIManager dsiManager, final int n) {
        super(dsiManager, (short)44, n);
    }
    
    public void addListener(final DSIListener dsiListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dsiListener);
    }
    
    public void updateServiceProvider(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateServiceProvider(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSISDARSTunerListener dsisdarsTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsisdarsTunerListener = (DSISDARSTunerListener)iterator.next();
            try {
                if (null != dsisdarsTunerListener && this.isSetNotification(dsisdarsTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsisdarsTunerListener.updateServiceProvider(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateServiceProvider' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateServiceProvider' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateServiceProvider' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateServiceProvider!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISDARSTunerListener dsisdarsTunerListener2 = dsisdarsTunerListener;
                if (null != dsisdarsTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsisdarsTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSISDARSTunerListener!", 0);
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
    
    public void updateElectronicSerialCode(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateElectronicSerialCode(...)");
        }
        String elementString_;
        String elementString = elementString_ = dsiStream.getElementString();
        final int elementInt = dsiStream.getElementInt();
        DSISDARSTunerListener dsisdarsTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsisdarsTunerListener = (DSISDARSTunerListener)iterator.next();
            try {
                if (null != dsisdarsTunerListener && this.isSetNotification(dsisdarsTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsisdarsTunerListener.updateElectronicSerialCode(elementString, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateElectronicSerialCode' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateElectronicSerialCode' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateElectronicSerialCode' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateElectronicSerialCode!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISDARSTunerListener dsisdarsTunerListener2 = dsisdarsTunerListener;
                if (null != dsisdarsTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsisdarsTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSISDARSTunerListener!", 0);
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
    
    public void updateElectronicSerialCodeDataModule(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateElectronicSerialCodeDataModule(...)");
        }
        String elementString_;
        String elementString = elementString_ = dsiStream.getElementString();
        final int elementInt = dsiStream.getElementInt();
        DSISDARSTunerListener dsisdarsTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsisdarsTunerListener = (DSISDARSTunerListener)iterator.next();
            try {
                if (null != dsisdarsTunerListener && this.isSetNotification(dsisdarsTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsisdarsTunerListener.updateElectronicSerialCodeDataModule(elementString, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateElectronicSerialCodeDataModule' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateElectronicSerialCodeDataModule' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateElectronicSerialCodeDataModule' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateElectronicSerialCodeDataModule!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISDARSTunerListener dsisdarsTunerListener2 = dsisdarsTunerListener;
                if (null != dsisdarsTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsisdarsTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSISDARSTunerListener!", 0);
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
    
    public void updateServiceStatus(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateServiceStatus(...)");
        }
        final ServiceStatusImpl serviceStatusImpl = new ServiceStatusImpl();
        serviceStatusImpl.decodePayload(dsiStream);
        final ServiceStatusImpl serviceStatusImpl2 = serviceStatusImpl;
        final int elementInt = dsiStream.getElementInt();
        DSISDARSTunerListener dsisdarsTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsisdarsTunerListener = (DSISDARSTunerListener)iterator.next();
            try {
                if (null != dsisdarsTunerListener && this.isSetNotification(dsisdarsTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsisdarsTunerListener.updateServiceStatus(serviceStatusImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateServiceStatus' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateServiceStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateServiceStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateServiceStatus!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISDARSTunerListener dsisdarsTunerListener2 = dsisdarsTunerListener;
                if (null != dsisdarsTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsisdarsTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSISDARSTunerListener!", 0);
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
    
    public void updateServiceStatus2(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateServiceStatus2(...)");
        }
        final ServiceStatus2Impl serviceStatus2Impl = new ServiceStatus2Impl();
        serviceStatus2Impl.decodePayload(dsiStream);
        final ServiceStatus2Impl serviceStatus2Impl2 = serviceStatus2Impl;
        final int elementInt = dsiStream.getElementInt();
        DSISDARSTunerListener dsisdarsTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsisdarsTunerListener = (DSISDARSTunerListener)iterator.next();
            try {
                if (null != dsisdarsTunerListener && this.isSetNotification(dsisdarsTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsisdarsTunerListener.updateServiceStatus2(serviceStatus2Impl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateServiceStatus2' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateServiceStatus2' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateServiceStatus2' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateServiceStatus2!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISDARSTunerListener dsisdarsTunerListener2 = dsisdarsTunerListener;
                if (null != dsisdarsTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsisdarsTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSISDARSTunerListener!", 0);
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
    
    public void updateServiceStatus3(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateServiceStatus3(...)");
        }
        final ServiceStatus3Impl serviceStatus3Impl = new ServiceStatus3Impl();
        serviceStatus3Impl.decodePayload(dsiStream);
        final ServiceStatus3Impl serviceStatus3Impl2 = serviceStatus3Impl;
        final int elementInt = dsiStream.getElementInt();
        DSISDARSTunerListener dsisdarsTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsisdarsTunerListener = (DSISDARSTunerListener)iterator.next();
            try {
                if (null != dsisdarsTunerListener && this.isSetNotification(dsisdarsTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsisdarsTunerListener.updateServiceStatus3(serviceStatus3Impl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateServiceStatus3' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateServiceStatus3' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateServiceStatus3' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateServiceStatus3!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISDARSTunerListener dsisdarsTunerListener2 = dsisdarsTunerListener;
                if (null != dsisdarsTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsisdarsTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSISDARSTunerListener!", 0);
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
        final SignalQualityImpl signalQualityImpl = new SignalQualityImpl();
        signalQualityImpl.decodePayload(dsiStream);
        final SignalQualityImpl signalQualityImpl2 = signalQualityImpl;
        final int elementInt = dsiStream.getElementInt();
        DSISDARSTunerListener dsisdarsTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsisdarsTunerListener = (DSISDARSTunerListener)iterator.next();
            try {
                if (null != dsisdarsTunerListener && this.isSetNotification(dsisdarsTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsisdarsTunerListener.updateSignalQuality(signalQualityImpl2, elementInt);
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
                DSISDARSTunerListener dsisdarsTunerListener2 = dsisdarsTunerListener;
                if (null != dsisdarsTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsisdarsTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSISDARSTunerListener!", 0);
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
    
    public void updateSelectedStation(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSelectedStation(...)");
        }
        final StationInfoImpl stationInfoImpl = new StationInfoImpl();
        stationInfoImpl.decodePayload(dsiStream);
        final StationInfoImpl stationInfoImpl2 = stationInfoImpl;
        final int elementInt = dsiStream.getElementInt();
        DSISDARSTunerListener dsisdarsTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsisdarsTunerListener = (DSISDARSTunerListener)iterator.next();
            try {
                if (null != dsisdarsTunerListener && this.isSetNotification(dsisdarsTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsisdarsTunerListener.updateSelectedStation(stationInfoImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateSelectedStation' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateSelectedStation' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSelectedStation' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateSelectedStation!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISDARSTunerListener dsisdarsTunerListener2 = dsisdarsTunerListener;
                if (null != dsisdarsTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsisdarsTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSISDARSTunerListener!", 0);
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
    
    public void updateStationList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateStationList(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final StationInfoImpl[] array = new StationInfoImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new StationInfoImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final StationInfoImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSISDARSTunerListener dsisdarsTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsisdarsTunerListener = (DSISDARSTunerListener)iterator.next();
            try {
                if (null != dsisdarsTunerListener && this.isSetNotification(dsisdarsTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsisdarsTunerListener.updateStationList(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateStationList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateStationList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateStationList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateStationList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISDARSTunerListener dsisdarsTunerListener2 = dsisdarsTunerListener;
                if (null != dsisdarsTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsisdarsTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSISDARSTunerListener!", 0);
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
    
    public void updateCategoryList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateCategoryList(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final CategoryInfoImpl[] array = new CategoryInfoImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new CategoryInfoImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final CategoryInfoImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSISDARSTunerListener dsisdarsTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsisdarsTunerListener = (DSISDARSTunerListener)iterator.next();
            try {
                if (null != dsisdarsTunerListener && this.isSetNotification(dsisdarsTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsisdarsTunerListener.updateCategoryList(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateCategoryList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateCategoryList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCategoryList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateCategoryList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISDARSTunerListener dsisdarsTunerListener2 = dsisdarsTunerListener;
                if (null != dsisdarsTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsisdarsTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSISDARSTunerListener!", 0);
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
    
    public void updateRadioText(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRadioText(...)");
        }
        final RadioTextImpl radioTextImpl = new RadioTextImpl();
        radioTextImpl.decodePayload(dsiStream);
        final RadioTextImpl radioTextImpl2 = radioTextImpl;
        final int elementInt = dsiStream.getElementInt();
        DSISDARSTunerListener dsisdarsTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsisdarsTunerListener = (DSISDARSTunerListener)iterator.next();
            try {
                if (null != dsisdarsTunerListener && this.isSetNotification(dsisdarsTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsisdarsTunerListener.updateRadioText(radioTextImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRadioText' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRadioText' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRadioText' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRadioText!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISDARSTunerListener dsisdarsTunerListener2 = dsisdarsTunerListener;
                if (null != dsisdarsTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsisdarsTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSISDARSTunerListener!", 0);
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
    
    public void updateDetectedDevice(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateDetectedDevice(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSISDARSTunerListener dsisdarsTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsisdarsTunerListener = (DSISDARSTunerListener)iterator.next();
            try {
                if (null != dsisdarsTunerListener && this.isSetNotification(dsisdarsTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsisdarsTunerListener.updateDetectedDevice(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateDetectedDevice' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateDetectedDevice' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDetectedDevice' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateDetectedDevice!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSISDARSTunerListener dsisdarsTunerListener2 = dsisdarsTunerListener;
                if (null != dsisdarsTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsisdarsTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSISDARSTunerListener!", 0);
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
    
    public void responseSelectStation(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseSelectStation(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSISDARSTunerListener dsisdarsTunerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsisdarsTunerListener = (DSISDARSTunerListener)super.listeners.get(i);
                if (null != dsisdarsTunerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsisdarsTunerListener.responseSelectStation(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseSelectStation' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseSelectStation' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseSelectStation' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseSelectStation!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSISDARSTunerListener!", 0);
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
                    this.updateServiceProvider(dsiStream);
                    break;
                }
                case 2: {
                    this.updateElectronicSerialCode(dsiStream);
                    break;
                }
                case 3: {
                    this.updateElectronicSerialCodeDataModule(dsiStream);
                    break;
                }
                case 4: {
                    this.updateServiceStatus(dsiStream);
                    break;
                }
                case 5: {
                    this.updateServiceStatus2(dsiStream);
                    break;
                }
                case 6: {
                    this.updateServiceStatus3(dsiStream);
                    break;
                }
                case 7: {
                    this.updateSignalQuality(dsiStream);
                    break;
                }
                case 8: {
                    this.updateSelectedStation(dsiStream);
                    break;
                }
                case 9: {
                    this.updateStationList(dsiStream);
                    break;
                }
                case 10: {
                    this.updateCategoryList(dsiStream);
                    break;
                }
                case 11: {
                    this.updateRadioText(dsiStream);
                    break;
                }
                case 12: {
                    this.updateDetectedDevice(dsiStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSISDARSTuner listener error : unhandled notification type " + String.valueOf(dsiStream.getSubType()));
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
                        this.responseSelectStation(dsiStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSISDARSTuner listener error : unhandled response type " + String.valueOf(dsiStream.getSubType()));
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

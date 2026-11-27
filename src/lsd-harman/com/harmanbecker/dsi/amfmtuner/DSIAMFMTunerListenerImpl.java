// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.dsi.amfmtuner;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.amfmtuner.HDPSDInfo;
import org.dsi.ifc.amfmtuner.AdditionalStationInfo;
import org.dsi.ifc.amfmtuner.RadioText;
import org.dsi.ifc.amfmtuner.WavebandInfo;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.amfmtuner.Station;
import org.dsi.ifc.amfmtuner.DSIAMFMTunerListener;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIListener;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.amfmtuner.AdditionalStationInfoImpl;
import com.harmanbecker.dsi.amfmtuner.HDPSDInfoImpl;
import com.harmanbecker.dsi.amfmtuner.RadioTextImpl;
import com.harmanbecker.dsi.amfmtuner.StationImpl;
import com.harmanbecker.dsi.amfmtuner.WavebandInfoImpl;

public class DSIAMFMTunerListenerImpl extends DSIListenerImpl
{
    public DSIAMFMTunerListenerImpl(final DSIManager dsiManager) {
        super(dsiManager, (short)3, 0);
    }
    
    public DSIAMFMTunerListenerImpl(final DSIManager dsiManager, final int n) {
        super(dsiManager, (short)3, n);
    }
    
    public void addListener(final DSIListener dsiListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dsiListener);
    }
    
    public void updateSelectedStation(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSelectedStation(...)");
        }
        final StationImpl stationImpl = new StationImpl();
        stationImpl.decodePayload(dsiStream);
        final StationImpl stationImpl2 = stationImpl;
        final int elementInt = dsiStream.getElementInt();
        DSIAMFMTunerListener dsiamfmTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiamfmTunerListener = (DSIAMFMTunerListener)iterator.next();
            try {
                if (null != dsiamfmTunerListener && this.isSetNotification(dsiamfmTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener.updateSelectedStation(stationImpl2, elementInt);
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
                DSIAMFMTunerListener dsiamfmTunerListener2 = dsiamfmTunerListener;
                if (null != dsiamfmTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIAMFMTunerListener!", 0);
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
        final StationImpl[] array = new StationImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new StationImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final StationImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSIAMFMTunerListener dsiamfmTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiamfmTunerListener = (DSIAMFMTunerListener)iterator.next();
            try {
                if (null != dsiamfmTunerListener && this.isSetNotification(dsiamfmTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener.updateStationList(array2, elementInt2);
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
                DSIAMFMTunerListener dsiamfmTunerListener2 = dsiamfmTunerListener;
                if (null != dsiamfmTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIAMFMTunerListener!", 0);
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
    
    public void updateStationListMW(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateStationListMW(...)");
        }
        int[] elementIntArray_;
        int[] elementIntArray = elementIntArray_ = dsiStream.getElementIntArray();
        final int elementInt = dsiStream.getElementInt();
        DSIAMFMTunerListener dsiamfmTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiamfmTunerListener = (DSIAMFMTunerListener)iterator.next();
            try {
                if (null != dsiamfmTunerListener && this.isSetNotification(dsiamfmTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener.updateStationListMW(elementIntArray, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateStationListMW' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateStationListMW' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateStationListMW' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateStationListMW!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIAMFMTunerListener dsiamfmTunerListener2 = dsiamfmTunerListener;
                if (null != dsiamfmTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIAMFMTunerListener!", 0);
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
    
    public void updateStationListLW(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateStationListLW(...)");
        }
        int[] elementIntArray_;
        int[] elementIntArray = elementIntArray_ = dsiStream.getElementIntArray();
        final int elementInt = dsiStream.getElementInt();
        DSIAMFMTunerListener dsiamfmTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiamfmTunerListener = (DSIAMFMTunerListener)iterator.next();
            try {
                if (null != dsiamfmTunerListener && this.isSetNotification(dsiamfmTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener.updateStationListLW(elementIntArray, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateStationListLW' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateStationListLW' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateStationListLW' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateStationListLW!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIAMFMTunerListener dsiamfmTunerListener2 = dsiamfmTunerListener;
                if (null != dsiamfmTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIAMFMTunerListener!", 0);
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
    
    public void updateWavebandInfoList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateWavebandInfoList(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final WavebandInfoImpl[] array = new WavebandInfoImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new WavebandInfoImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final WavebandInfoImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSIAMFMTunerListener dsiamfmTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiamfmTunerListener = (DSIAMFMTunerListener)iterator.next();
            try {
                if (null != dsiamfmTunerListener && this.isSetNotification(dsiamfmTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener.updateWavebandInfoList(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateWavebandInfoList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateWavebandInfoList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateWavebandInfoList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateWavebandInfoList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIAMFMTunerListener dsiamfmTunerListener2 = dsiamfmTunerListener;
                if (null != dsiamfmTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIAMFMTunerListener!", 0);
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
        DSIAMFMTunerListener dsiamfmTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiamfmTunerListener = (DSIAMFMTunerListener)iterator.next();
            try {
                if (null != dsiamfmTunerListener && this.isSetNotification(dsiamfmTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener.updateRadioText(radioTextImpl2, elementInt);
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
                DSIAMFMTunerListener dsiamfmTunerListener2 = dsiamfmTunerListener;
                if (null != dsiamfmTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIAMFMTunerListener!", 0);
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
    
    public void updateAFSwitchStatus(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateAFSwitchStatus(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSIAMFMTunerListener dsiamfmTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiamfmTunerListener = (DSIAMFMTunerListener)iterator.next();
            try {
                if (null != dsiamfmTunerListener && this.isSetNotification(dsiamfmTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener.updateAFSwitchStatus(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateAFSwitchStatus' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateAFSwitchStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAFSwitchStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateAFSwitchStatus!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIAMFMTunerListener dsiamfmTunerListener2 = dsiamfmTunerListener;
                if (null != dsiamfmTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIAMFMTunerListener!", 0);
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
    
    public void updateREGSwitchStatus(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateREGSwitchStatus(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIAMFMTunerListener dsiamfmTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiamfmTunerListener = (DSIAMFMTunerListener)iterator.next();
            try {
                if (null != dsiamfmTunerListener && this.isSetNotification(dsiamfmTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener.updateREGSwitchStatus(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateREGSwitchStatus' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateREGSwitchStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateREGSwitchStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateREGSwitchStatus!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIAMFMTunerListener dsiamfmTunerListener2 = dsiamfmTunerListener;
                if (null != dsiamfmTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIAMFMTunerListener!", 0);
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
    
    public void updateLinkingUsageStatus(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateLinkingUsageStatus(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIAMFMTunerListener dsiamfmTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiamfmTunerListener = (DSIAMFMTunerListener)iterator.next();
            try {
                if (null != dsiamfmTunerListener && this.isSetNotification(dsiamfmTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener.updateLinkingUsageStatus(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateLinkingUsageStatus' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateLinkingUsageStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateLinkingUsageStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateLinkingUsageStatus!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIAMFMTunerListener dsiamfmTunerListener2 = dsiamfmTunerListener;
                if (null != dsiamfmTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIAMFMTunerListener!", 0);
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
        DSIAMFMTunerListener dsiamfmTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiamfmTunerListener = (DSIAMFMTunerListener)iterator.next();
            try {
                if (null != dsiamfmTunerListener && this.isSetNotification(dsiamfmTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener.updateDetectedDevice(elementInt, elementInt2);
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
                DSIAMFMTunerListener dsiamfmTunerListener2 = dsiamfmTunerListener;
                if (null != dsiamfmTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIAMFMTunerListener!", 0);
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
    
    public void updateAdditionalStationInfo(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateAdditionalStationInfo(...)");
        }
        final AdditionalStationInfoImpl additionalStationInfoImpl = new AdditionalStationInfoImpl();
        additionalStationInfoImpl.decodePayload(dsiStream);
        final AdditionalStationInfoImpl additionalStationInfoImpl2 = additionalStationInfoImpl;
        final int elementInt = dsiStream.getElementInt();
        DSIAMFMTunerListener dsiamfmTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiamfmTunerListener = (DSIAMFMTunerListener)iterator.next();
            try {
                if (null != dsiamfmTunerListener && this.isSetNotification(dsiamfmTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener.updateAdditionalStationInfo(additionalStationInfoImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateAdditionalStationInfo' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateAdditionalStationInfo' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAdditionalStationInfo' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateAdditionalStationInfo!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIAMFMTunerListener dsiamfmTunerListener2 = dsiamfmTunerListener;
                if (null != dsiamfmTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIAMFMTunerListener!", 0);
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
    
    public void updateHDMode(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateHDMode(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIAMFMTunerListener dsiamfmTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiamfmTunerListener = (DSIAMFMTunerListener)iterator.next();
            try {
                if (null != dsiamfmTunerListener && this.isSetNotification(dsiamfmTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener.updateHDMode(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateHDMode' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateHDMode' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateHDMode' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateHDMode!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIAMFMTunerListener dsiamfmTunerListener2 = dsiamfmTunerListener;
                if (null != dsiamfmTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIAMFMTunerListener!", 0);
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
    
    public void updateHDPSDInfo(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateHDPSDInfo(...)");
        }
        final HDPSDInfoImpl hdpsdInfoImpl = new HDPSDInfoImpl();
        hdpsdInfoImpl.decodePayload(dsiStream);
        final HDPSDInfoImpl hdpsdInfoImpl2 = hdpsdInfoImpl;
        final int elementInt = dsiStream.getElementInt();
        DSIAMFMTunerListener dsiamfmTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiamfmTunerListener = (DSIAMFMTunerListener)iterator.next();
            try {
                if (null != dsiamfmTunerListener && this.isSetNotification(dsiamfmTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener.updateHDPSDInfo(hdpsdInfoImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateHDPSDInfo' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateHDPSDInfo' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateHDPSDInfo' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateHDPSDInfo!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIAMFMTunerListener dsiamfmTunerListener2 = dsiamfmTunerListener;
                if (null != dsiamfmTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSIAMFMTunerListener!", 0);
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
    
    public void tuneWavebandStatus(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling tuneWavebandStatus(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIAMFMTunerListener dsiamfmTunerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiamfmTunerListener = (DSIAMFMTunerListener)super.listeners.get(i);
                if (null != dsiamfmTunerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener.tuneWavebandStatus(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'tuneWavebandStatus' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'tuneWavebandStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'tuneWavebandStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of tuneWavebandStatus!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIAMFMTunerListener!", 0);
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
    
    public void tuneFrequencyStepsStatus(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling tuneFrequencyStepsStatus(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIAMFMTunerListener dsiamfmTunerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiamfmTunerListener = (DSIAMFMTunerListener)super.listeners.get(i);
                if (null != dsiamfmTunerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener.tuneFrequencyStepsStatus(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'tuneFrequencyStepsStatus' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'tuneFrequencyStepsStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'tuneFrequencyStepsStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of tuneFrequencyStepsStatus!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIAMFMTunerListener!", 0);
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
    
    public void selectStationStatus(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling selectStationStatus(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIAMFMTunerListener dsiamfmTunerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiamfmTunerListener = (DSIAMFMTunerListener)super.listeners.get(i);
                if (null != dsiamfmTunerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener.selectStationStatus(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'selectStationStatus' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'selectStationStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'selectStationStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of selectStationStatus!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIAMFMTunerListener!", 0);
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
    
    public void seekStationStatus(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling seekStationStatus(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIAMFMTunerListener dsiamfmTunerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiamfmTunerListener = (DSIAMFMTunerListener)super.listeners.get(i);
                if (null != dsiamfmTunerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener.seekStationStatus(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'seekStationStatus' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'seekStationStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'seekStationStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of seekStationStatus!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIAMFMTunerListener!", 0);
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
    
    public void autostoreStatus(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling autostoreStatus(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIAMFMTunerListener dsiamfmTunerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiamfmTunerListener = (DSIAMFMTunerListener)super.listeners.get(i);
                if (null != dsiamfmTunerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiamfmTunerListener.autostoreStatus(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'autostoreStatus' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'autostoreStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'autostoreStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of autostoreStatus!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIAMFMTunerListener!", 0);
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
                    this.updateSelectedStation(dsiStream);
                    break;
                }
                case 2: {
                    this.updateStationList(dsiStream);
                    break;
                }
                case 3: {
                    this.updateStationListMW(dsiStream);
                    break;
                }
                case 4: {
                    this.updateStationListLW(dsiStream);
                    break;
                }
                case 5: {
                    this.updateWavebandInfoList(dsiStream);
                    break;
                }
                case 6: {
                    this.updateRadioText(dsiStream);
                    break;
                }
                case 7: {
                    this.updateAFSwitchStatus(dsiStream);
                    break;
                }
                case 8: {
                    this.updateREGSwitchStatus(dsiStream);
                    break;
                }
                case 9: {
                    this.updateLinkingUsageStatus(dsiStream);
                    break;
                }
                case 10: {
                    this.updateDetectedDevice(dsiStream);
                    break;
                }
                case 11: {
                    this.updateAdditionalStationInfo(dsiStream);
                    break;
                }
                case 12: {
                    this.updateHDMode(dsiStream);
                    break;
                }
                case 13: {
                    this.updateHDPSDInfo(dsiStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSIAMFMTuner listener error : unhandled notification type " + String.valueOf(dsiStream.getSubType()));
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
                        this.tuneWavebandStatus(dsiStream);
                        break;
                    }
                    case 2001: {
                        this.tuneFrequencyStepsStatus(dsiStream);
                        break;
                    }
                    case 2002: {
                        this.selectStationStatus(dsiStream);
                        break;
                    }
                    case 2003: {
                        this.seekStationStatus(dsiStream);
                        break;
                    }
                    case 2004: {
                        this.autostoreStatus(dsiStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSIAMFMTuner listener error : unhandled response type " + String.valueOf(dsiStream.getSubType()));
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

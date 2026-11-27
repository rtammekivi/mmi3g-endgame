/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carclimate;

import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.carclimate.ACAirVolumeImpl;
import com.harmanbecker.dsi.carclimate.ACCapabilitiesImpl;
import com.harmanbecker.dsi.carclimate.ACConfigurationImpl;
import com.harmanbecker.dsi.carclimate.ACPopupRequestImpl;
import com.harmanbecker.dsi.carclimate.ACSetupInfoImpl;
import com.harmanbecker.dsi.carclimate.ACTempMetricImpl;
import com.harmanbecker.dsi.carclimate.AUXHeaterCapabilitiesImpl;
import com.harmanbecker.dsi.carclimate.AUXTimerImpl;
import com.harmanbecker.dsi.carclimate.SEATCapabilitiesImpl;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.carclimate.DSICarClimateListener;

public class DSICarClimateListenerImpl
extends DSIListenerImpl {
    public DSICarClimateListenerImpl(DSIManager dSIManager) {
        super(dSIManager, (short)30, 0);
    }

    public DSICarClimateListenerImpl(DSIManager dSIManager, int n) {
        super(dSIManager, (short)30, n);
    }

    public void addListener(DSIListener dSIListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dSIListener);
    }

    public void updateACConfiguration(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateACConfiguration(...)");
        }
        ACConfigurationImpl aCConfigurationImpl = new ACConfigurationImpl();
        aCConfigurationImpl.decodePayload(dSIStream);
        ACConfigurationImpl aCConfigurationImpl2 = aCConfigurationImpl;
        int n = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateACConfiguration(aCConfigurationImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateACConfiguration' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateACConfiguration' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateACConfiguration' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateACConfiguration!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateACCapabilities(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateACCapabilities(...)");
        }
        ACCapabilitiesImpl aCCapabilitiesImpl = new ACCapabilitiesImpl();
        aCCapabilitiesImpl.decodePayload(dSIStream);
        ACCapabilitiesImpl aCCapabilitiesImpl2 = aCCapabilitiesImpl;
        int n = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateACCapabilities(aCCapabilitiesImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateACCapabilities' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateACCapabilities' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateACCapabilities' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateACCapabilities!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateACTempFrontLeft(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateACTempFrontLeft(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateACTempFrontLeft(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateACTempFrontLeft' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateACTempFrontLeft' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateACTempFrontLeft' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateACTempFrontLeft!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateACTempFrontRight(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateACTempFrontRight(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateACTempFrontRight(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateACTempFrontRight' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateACTempFrontRight' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateACTempFrontRight' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateACTempFrontRight!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateACTempRearLeft(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateACTempRearLeft(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateACTempRearLeft(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateACTempRearLeft' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateACTempRearLeft' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateACTempRearLeft' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateACTempRearLeft!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateACTempRearRight(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateACTempRearRight(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateACTempRearRight(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateACTempRearRight' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateACTempRearRight' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateACTempRearRight' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateACTempRearRight!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateACTempMetrics(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateACTempMetrics(...)");
        }
        ACTempMetricImpl aCTempMetricImpl = new ACTempMetricImpl();
        aCTempMetricImpl.decodePayload(dSIStream);
        ACTempMetricImpl aCTempMetricImpl2 = aCTempMetricImpl;
        int n = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateACTempMetrics(aCTempMetricImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateACTempMetrics' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateACTempMetrics' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateACTempMetrics' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateACTempMetrics!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateACAirDistributionFrontLeft(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateACAirDistributionFrontLeft(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateACAirDistributionFrontLeft(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateACAirDistributionFrontLeft' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateACAirDistributionFrontLeft' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateACAirDistributionFrontLeft' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateACAirDistributionFrontLeft!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateACAirDistributionFrontRight(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateACAirDistributionFrontRight(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateACAirDistributionFrontRight(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateACAirDistributionFrontRight' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateACAirDistributionFrontRight' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateACAirDistributionFrontRight' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateACAirDistributionFrontRight!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateACAirDistributionRearLeft(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateACAirDistributionRearLeft(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateACAirDistributionRearLeft(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateACAirDistributionRearLeft' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateACAirDistributionRearLeft' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateACAirDistributionRearLeft' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateACAirDistributionRearLeft!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateACAirDistributionRearRight(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateACAirDistributionRearRight(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateACAirDistributionRearRight(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateACAirDistributionRearRight' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateACAirDistributionRearRight' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateACAirDistributionRearRight' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateACAirDistributionRearRight!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateACAirVolumeFrontLeft(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateACAirVolumeFrontLeft(...)");
        }
        ACAirVolumeImpl aCAirVolumeImpl = new ACAirVolumeImpl();
        aCAirVolumeImpl.decodePayload(dSIStream);
        ACAirVolumeImpl aCAirVolumeImpl2 = aCAirVolumeImpl;
        int n = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateACAirVolumeFrontLeft(aCAirVolumeImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateACAirVolumeFrontLeft' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateACAirVolumeFrontLeft' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateACAirVolumeFrontLeft' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateACAirVolumeFrontLeft!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateACAirVolumeFrontRight(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateACAirVolumeFrontRight(...)");
        }
        ACAirVolumeImpl aCAirVolumeImpl = new ACAirVolumeImpl();
        aCAirVolumeImpl.decodePayload(dSIStream);
        ACAirVolumeImpl aCAirVolumeImpl2 = aCAirVolumeImpl;
        int n = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateACAirVolumeFrontRight(aCAirVolumeImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateACAirVolumeFrontRight' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateACAirVolumeFrontRight' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateACAirVolumeFrontRight' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateACAirVolumeFrontRight!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateACAirVolumeRearLeft(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateACAirVolumeRearLeft(...)");
        }
        ACAirVolumeImpl aCAirVolumeImpl = new ACAirVolumeImpl();
        aCAirVolumeImpl.decodePayload(dSIStream);
        ACAirVolumeImpl aCAirVolumeImpl2 = aCAirVolumeImpl;
        int n = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateACAirVolumeRearLeft(aCAirVolumeImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateACAirVolumeRearLeft' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateACAirVolumeRearLeft' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateACAirVolumeRearLeft' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateACAirVolumeRearLeft!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateACAirVolumeRearRight(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateACAirVolumeRearRight(...)");
        }
        ACAirVolumeImpl aCAirVolumeImpl = new ACAirVolumeImpl();
        aCAirVolumeImpl.decodePayload(dSIStream);
        ACAirVolumeImpl aCAirVolumeImpl2 = aCAirVolumeImpl;
        int n = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateACAirVolumeRearRight(aCAirVolumeImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateACAirVolumeRearRight' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateACAirVolumeRearRight' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateACAirVolumeRearRight' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateACAirVolumeRearRight!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateACEcon(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateACEcon(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateACEcon(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateACEcon' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateACEcon' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateACEcon' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateACEcon!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateACAircirculation(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateACAircirculation(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateACAircirculation(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateACAircirculation' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateACAircirculation' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateACAircirculation' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateACAircirculation!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateACMiddleExhaustion(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateACMiddleExhaustion(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateACMiddleExhaustion(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateACMiddleExhaustion' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateACMiddleExhaustion' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateACMiddleExhaustion' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateACMiddleExhaustion!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateACIndirectAirVentilation(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateACIndirectAirVentilation(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateACIndirectAirVentilation(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateACIndirectAirVentilation' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateACIndirectAirVentilation' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateACIndirectAirVentilation' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateACIndirectAirVentilation!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateACSolar(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateACSolar(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateACSolar(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateACSolar' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateACSolar' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateACSolar' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateACSolar!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateACSyncMode(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateACSyncMode(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateACSyncMode(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateACSyncMode' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateACSyncMode' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateACSyncMode' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateACSyncMode!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateACSetupInfo(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateACSetupInfo(...)");
        }
        ACSetupInfoImpl aCSetupInfoImpl = new ACSetupInfoImpl();
        aCSetupInfoImpl.decodePayload(dSIStream);
        ACSetupInfoImpl aCSetupInfoImpl2 = aCSetupInfoImpl;
        int n = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateACSetupInfo(aCSetupInfoImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateACSetupInfo' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateACSetupInfo' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateACSetupInfo' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateACSetupInfo!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateAUXHeaterCapabilities(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateAUXHeaterCapabilities(...)");
        }
        AUXHeaterCapabilitiesImpl aUXHeaterCapabilitiesImpl = new AUXHeaterCapabilitiesImpl();
        aUXHeaterCapabilitiesImpl.decodePayload(dSIStream);
        AUXHeaterCapabilitiesImpl aUXHeaterCapabilitiesImpl2 = aUXHeaterCapabilitiesImpl;
        int n = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateAUXHeaterCapabilities(aUXHeaterCapabilitiesImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAUXHeaterCapabilities' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAUXHeaterCapabilities' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAUXHeaterCapabilities' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAUXHeaterCapabilities!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateAUXAuxHeater(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateAUXAuxHeater(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateAUXAuxHeater(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAUXAuxHeater' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAUXAuxHeater' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAUXAuxHeater' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAUXAuxHeater!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateAUXVentilation(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateAUXVentilation(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateAUXVentilation(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAUXVentilation' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAUXVentilation' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAUXVentilation' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAUXVentilation!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateAUXEnginePreHeater(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateAUXEnginePreHeater(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateAUXEnginePreHeater(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAUXEnginePreHeater' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAUXEnginePreHeater' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAUXEnginePreHeater' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAUXEnginePreHeater!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateAUXHeater(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateAUXHeater(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateAUXHeater(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAUXHeater' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAUXHeater' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAUXHeater' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAUXHeater!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateAUXQuickheater(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateAUXQuickheater(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateAUXQuickheater(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAUXQuickheater' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAUXQuickheater' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAUXQuickheater' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAUXQuickheater!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateAUXOperationTime(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateAUXOperationTime(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateAUXOperationTime(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAUXOperationTime' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAUXOperationTime' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAUXOperationTime' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAUXOperationTime!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateAUXTimerStatus(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateAUXTimerStatus(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateAUXTimerStatus(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAUXTimerStatus' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAUXTimerStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAUXTimerStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAUXTimerStatus!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateSEATCapabilities(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSEATCapabilities(...)");
        }
        SEATCapabilitiesImpl sEATCapabilitiesImpl = new SEATCapabilitiesImpl();
        sEATCapabilitiesImpl.decodePayload(dSIStream);
        SEATCapabilitiesImpl sEATCapabilitiesImpl2 = sEATCapabilitiesImpl;
        int n = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateSEATCapabilities(sEATCapabilitiesImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSEATCapabilities' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSEATCapabilities' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSEATCapabilities' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSEATCapabilities!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateSEATHeaterFrontLeft(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateSEATHeaterFrontLeft(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateSEATHeaterFrontLeft(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSEATHeaterFrontLeft' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSEATHeaterFrontLeft' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSEATHeaterFrontLeft' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSEATHeaterFrontLeft!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateSEATHeaterFrontRight(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateSEATHeaterFrontRight(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateSEATHeaterFrontRight(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSEATHeaterFrontRight' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSEATHeaterFrontRight' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSEATHeaterFrontRight' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSEATHeaterFrontRight!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateSEATHeaterRearLeft(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateSEATHeaterRearLeft(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateSEATHeaterRearLeft(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSEATHeaterRearLeft' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSEATHeaterRearLeft' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSEATHeaterRearLeft' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSEATHeaterRearLeft!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateSEATHeaterRearRight(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateSEATHeaterRearRight(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateSEATHeaterRearRight(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSEATHeaterRearRight' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSEATHeaterRearRight' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSEATHeaterRearRight' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSEATHeaterRearRight!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateSEATVentilationFrontLeft(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateSEATVentilationFrontLeft(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateSEATVentilationFrontLeft(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSEATVentilationFrontLeft' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSEATVentilationFrontLeft' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSEATVentilationFrontLeft' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSEATVentilationFrontLeft!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateSEATVentilationFrontRight(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateSEATVentilationFrontRight(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateSEATVentilationFrontRight(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSEATVentilationFrontRight' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSEATVentilationFrontRight' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSEATVentilationFrontRight' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSEATVentilationFrontRight!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateSEATVentilationRearLeft(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateSEATVentilationRearLeft(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateSEATVentilationRearLeft(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSEATVentilationRearLeft' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSEATVentilationRearLeft' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSEATVentilationRearLeft' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSEATVentilationRearLeft!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateSEATVentilationRearRight(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateSEATVentilationRearRight(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateSEATVentilationRearRight(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSEATVentilationRearRight' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSEATVentilationRearRight' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSEATVentilationRearRight' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSEATVentilationRearRight!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateAUXTimer1(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateAUXTimer1(...)");
        }
        AUXTimerImpl aUXTimerImpl = new AUXTimerImpl();
        aUXTimerImpl.decodePayload(dSIStream);
        AUXTimerImpl aUXTimerImpl2 = aUXTimerImpl;
        int n = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateAUXTimer1(aUXTimerImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAUXTimer1' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAUXTimer1' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAUXTimer1' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAUXTimer1!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateAUXTimer2(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateAUXTimer2(...)");
        }
        AUXTimerImpl aUXTimerImpl = new AUXTimerImpl();
        aUXTimerImpl.decodePayload(dSIStream);
        AUXTimerImpl aUXTimerImpl2 = aUXTimerImpl;
        int n = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateAUXTimer2(aUXTimerImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAUXTimer2' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAUXTimer2' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAUXTimer2' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAUXTimer2!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateAUXTimer3(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateAUXTimer3(...)");
        }
        AUXTimerImpl aUXTimerImpl = new AUXTimerImpl();
        aUXTimerImpl.decodePayload(dSIStream);
        AUXTimerImpl aUXTimerImpl2 = aUXTimerImpl;
        int n = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateAUXTimer3(aUXTimerImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAUXTimer3' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAUXTimer3' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAUXTimer3' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAUXTimer3!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateACRequestPopupMode(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateACRequestPopupMode(...)");
        }
        ACPopupRequestImpl aCPopupRequestImpl = new ACPopupRequestImpl();
        aCPopupRequestImpl.decodePayload(dSIStream);
        ACPopupRequestImpl aCPopupRequestImpl2 = aCPopupRequestImpl;
        int n = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateACRequestPopupMode(aCPopupRequestImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateACRequestPopupMode' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateACRequestPopupMode' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateACRequestPopupMode' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateACRequestPopupMode!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateACStgONOffState(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateACStgONOffState(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateACStgONOffState(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateACStgONOffState' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateACStgONOffState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateACStgONOffState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateACStgONOffState!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateACTempMetricsRear(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateACTempMetricsRear(...)");
        }
        ACTempMetricImpl aCTempMetricImpl = new ACTempMetricImpl();
        aCTempMetricImpl.decodePayload(dSIStream);
        ACTempMetricImpl aCTempMetricImpl2 = aCTempMetricImpl;
        int n = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarClimateListener = (DSICarClimateListener)iterator.next();
            try {
                if (!(null == dSICarClimateListener || !this.isSetNotification(dSICarClimateListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.updateACTempMetricsRear(aCTempMetricImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateACTempMetricsRear' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateACTempMetricsRear' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateACTempMetricsRear' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateACTempMetricsRear!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarClimateListener dSICarClimateListener2 = dSICarClimateListener;
                if (null != dSICarClimateListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener2.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void responseAUXTimer(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseAUXTimer(...)");
        }
        int n = dSIStream.getElementInt();
        AUXTimerImpl aUXTimerImpl = new AUXTimerImpl();
        aUXTimerImpl.decodePayload(dSIStream);
        DSICarClimateListener dSICarClimateListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSICarClimateListener = (DSICarClimateListener)this.listeners.get(i);
                if (null != dSICarClimateListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.responseAUXTimer(n, aUXTimerImpl);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'responseAUXTimer' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'responseAUXTimer' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'responseAUXTimer' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of responseAUXTimer!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void requestPopup(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling requestPopup(...)");
        }
        int n = dSIStream.getElementInt();
        int n2 = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        int n4 = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSICarClimateListener = (DSICarClimateListener)this.listeners.get(i);
                if (null != dSICarClimateListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.requestPopup(n, n2, n3, n4);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'requestPopup' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'requestPopup' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'requestPopup' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of requestPopup!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void cancelPopup(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling cancelPopup(...)");
        }
        int n = dSIStream.getElementInt();
        int n2 = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        int n4 = dSIStream.getElementInt();
        DSICarClimateListener dSICarClimateListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSICarClimateListener = (DSICarClimateListener)this.listeners.get(i);
                if (null != dSICarClimateListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarClimateListener.cancelPopup(n, n2, n3, n4);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'cancelPopup' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'cancelPopup' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'cancelPopup' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of cancelPopup!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSICarClimateListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void processNotification(DSIStream dSIStream) throws IOException {
        if (null != dSIStream) {
            switch (dSIStream.getSubType()) {
                case 1: {
                    this.updateACConfiguration(dSIStream);
                    break;
                }
                case 2: {
                    this.updateACCapabilities(dSIStream);
                    break;
                }
                case 3: {
                    this.updateACTempFrontLeft(dSIStream);
                    break;
                }
                case 4: {
                    this.updateACTempFrontRight(dSIStream);
                    break;
                }
                case 5: {
                    this.updateACTempRearLeft(dSIStream);
                    break;
                }
                case 6: {
                    this.updateACTempRearRight(dSIStream);
                    break;
                }
                case 7: {
                    this.updateACTempMetrics(dSIStream);
                    break;
                }
                case 8: {
                    this.updateACAirDistributionFrontLeft(dSIStream);
                    break;
                }
                case 9: {
                    this.updateACAirDistributionFrontRight(dSIStream);
                    break;
                }
                case 10: {
                    this.updateACAirDistributionRearLeft(dSIStream);
                    break;
                }
                case 11: {
                    this.updateACAirDistributionRearRight(dSIStream);
                    break;
                }
                case 12: {
                    this.updateACAirVolumeFrontLeft(dSIStream);
                    break;
                }
                case 13: {
                    this.updateACAirVolumeFrontRight(dSIStream);
                    break;
                }
                case 14: {
                    this.updateACAirVolumeRearLeft(dSIStream);
                    break;
                }
                case 15: {
                    this.updateACAirVolumeRearRight(dSIStream);
                    break;
                }
                case 16: {
                    this.updateACEcon(dSIStream);
                    break;
                }
                case 17: {
                    this.updateACAircirculation(dSIStream);
                    break;
                }
                case 18: {
                    this.updateACMiddleExhaustion(dSIStream);
                    break;
                }
                case 19: {
                    this.updateACIndirectAirVentilation(dSIStream);
                    break;
                }
                case 20: {
                    this.updateACSolar(dSIStream);
                    break;
                }
                case 21: {
                    this.updateACSyncMode(dSIStream);
                    break;
                }
                case 22: {
                    this.updateACSetupInfo(dSIStream);
                    break;
                }
                case 23: {
                    this.updateAUXHeaterCapabilities(dSIStream);
                    break;
                }
                case 24: {
                    this.updateAUXAuxHeater(dSIStream);
                    break;
                }
                case 25: {
                    this.updateAUXVentilation(dSIStream);
                    break;
                }
                case 26: {
                    this.updateAUXEnginePreHeater(dSIStream);
                    break;
                }
                case 27: {
                    this.updateAUXHeater(dSIStream);
                    break;
                }
                case 28: {
                    this.updateAUXQuickheater(dSIStream);
                    break;
                }
                case 29: {
                    this.updateAUXOperationTime(dSIStream);
                    break;
                }
                case 30: {
                    this.updateAUXTimerStatus(dSIStream);
                    break;
                }
                case 31: {
                    this.updateSEATCapabilities(dSIStream);
                    break;
                }
                case 32: {
                    this.updateSEATHeaterFrontLeft(dSIStream);
                    break;
                }
                case 33: {
                    this.updateSEATHeaterFrontRight(dSIStream);
                    break;
                }
                case 34: {
                    this.updateSEATHeaterRearLeft(dSIStream);
                    break;
                }
                case 35: {
                    this.updateSEATHeaterRearRight(dSIStream);
                    break;
                }
                case 36: {
                    this.updateSEATVentilationFrontLeft(dSIStream);
                    break;
                }
                case 37: {
                    this.updateSEATVentilationFrontRight(dSIStream);
                    break;
                }
                case 38: {
                    this.updateSEATVentilationRearLeft(dSIStream);
                    break;
                }
                case 39: {
                    this.updateSEATVentilationRearRight(dSIStream);
                    break;
                }
                case 40: {
                    this.updateAUXTimer1(dSIStream);
                    break;
                }
                case 41: {
                    this.updateAUXTimer2(dSIStream);
                    break;
                }
                case 42: {
                    this.updateAUXTimer3(dSIStream);
                    break;
                }
                case 43: {
                    this.updateACRequestPopupMode(dSIStream);
                    break;
                }
                case 44: {
                    this.updateACStgONOffState(dSIStream);
                    break;
                }
                case 45: {
                    this.updateACTempMetricsRear(dSIStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSICarClimate listener error : unhandled notification type " + String.valueOf(dSIStream.getSubType()));
                }
            }
        }
    }

    public void processResponse(DSIStream dSIStream) {
        if (null != dSIStream) {
            try {
                switch (dSIStream.getSubType()) {
                    case 2000: {
                        this.responseAUXTimer(dSIStream);
                        break;
                    }
                    case 2001: {
                        this.requestPopup(dSIStream);
                        break;
                    }
                    case 2002: {
                        this.cancelPopup(dSIStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSICarClimate listener error : unhandled response type " + String.valueOf(dSIStream.getSubType()));
                        break;
                    }
                }
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.ERR(8011, dSINonFatalException.getMessage());
            }
            catch (DSIFatalException dSIFatalException) {
                this.ERR(8012, dSIFatalException.getMessage());
            }
            catch (IOException iOException) {
                this.ERR(8013, iOException.getMessage());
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


/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carparkingsystem;

import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.carparkingsystem.DistanceValuesFrontImpl;
import com.harmanbecker.dsi.carparkingsystem.DistanceValuesRearImpl;
import com.harmanbecker.dsi.carparkingsystem.ParkingSystemCapabilitiesImpl;
import com.harmanbecker.dsi.carparkingsystem.RVCInfoImpl;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.carparkingsystem.DSICarParkingSystemListener;

public class DSICarParkingSystemListenerImpl
extends DSIListenerImpl {
    public DSICarParkingSystemListenerImpl(DSIManager dSIManager) {
        super(dSIManager, (short)32, 0);
    }

    public DSICarParkingSystemListenerImpl(DSIManager dSIManager, int n) {
        super(dSIManager, (short)32, n);
    }

    public void addListener(DSIListener dSIListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dSIListener);
    }

    public void updateParkingSystemCapabilities(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateParkingSystemCapabilities(...)");
        }
        ParkingSystemCapabilitiesImpl parkingSystemCapabilitiesImpl = new ParkingSystemCapabilitiesImpl();
        parkingSystemCapabilitiesImpl.decodePayload(dSIStream);
        ParkingSystemCapabilitiesImpl parkingSystemCapabilitiesImpl2 = parkingSystemCapabilitiesImpl;
        int n = dSIStream.getElementInt();
        DSICarParkingSystemListener dSICarParkingSystemListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarParkingSystemListener = (DSICarParkingSystemListener)iterator.next();
            try {
                if (!(null == dSICarParkingSystemListener || !this.isSetNotification(dSICarParkingSystemListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener.updateParkingSystemCapabilities(parkingSystemCapabilitiesImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateParkingSystemCapabilities' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateParkingSystemCapabilities' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateParkingSystemCapabilities' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateParkingSystemCapabilities!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarParkingSystemListener dSICarParkingSystemListener2 = dSICarParkingSystemListener;
                if (null != dSICarParkingSystemListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener2.asyncException(8101, "class cast exception in installed listeners of DSICarParkingSystemListener!", 0);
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

    public void updateAPSDefaultParkingMode(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateAPSDefaultParkingMode(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarParkingSystemListener dSICarParkingSystemListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarParkingSystemListener = (DSICarParkingSystemListener)iterator.next();
            try {
                if (!(null == dSICarParkingSystemListener || !this.isSetNotification(dSICarParkingSystemListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener.updateAPSDefaultParkingMode(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAPSDefaultParkingMode' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAPSDefaultParkingMode' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAPSDefaultParkingMode' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAPSDefaultParkingMode!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarParkingSystemListener dSICarParkingSystemListener2 = dSICarParkingSystemListener;
                if (null != dSICarParkingSystemListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener2.asyncException(8101, "class cast exception in installed listeners of DSICarParkingSystemListener!", 0);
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

    public void updateAPSFrequenceFront(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateAPSFrequenceFront(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarParkingSystemListener dSICarParkingSystemListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarParkingSystemListener = (DSICarParkingSystemListener)iterator.next();
            try {
                if (!(null == dSICarParkingSystemListener || !this.isSetNotification(dSICarParkingSystemListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener.updateAPSFrequenceFront(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAPSFrequenceFront' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAPSFrequenceFront' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAPSFrequenceFront' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAPSFrequenceFront!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarParkingSystemListener dSICarParkingSystemListener2 = dSICarParkingSystemListener;
                if (null != dSICarParkingSystemListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener2.asyncException(8101, "class cast exception in installed listeners of DSICarParkingSystemListener!", 0);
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

    public void updateAPSFrequenceRear(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateAPSFrequenceRear(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarParkingSystemListener dSICarParkingSystemListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarParkingSystemListener = (DSICarParkingSystemListener)iterator.next();
            try {
                if (!(null == dSICarParkingSystemListener || !this.isSetNotification(dSICarParkingSystemListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener.updateAPSFrequenceRear(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAPSFrequenceRear' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAPSFrequenceRear' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAPSFrequenceRear' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAPSFrequenceRear!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarParkingSystemListener dSICarParkingSystemListener2 = dSICarParkingSystemListener;
                if (null != dSICarParkingSystemListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener2.asyncException(8101, "class cast exception in installed listeners of DSICarParkingSystemListener!", 0);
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

    public void updateAPSVolumeFront(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateAPSVolumeFront(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarParkingSystemListener dSICarParkingSystemListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarParkingSystemListener = (DSICarParkingSystemListener)iterator.next();
            try {
                if (!(null == dSICarParkingSystemListener || !this.isSetNotification(dSICarParkingSystemListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener.updateAPSVolumeFront(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAPSVolumeFront' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAPSVolumeFront' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAPSVolumeFront' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAPSVolumeFront!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarParkingSystemListener dSICarParkingSystemListener2 = dSICarParkingSystemListener;
                if (null != dSICarParkingSystemListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener2.asyncException(8101, "class cast exception in installed listeners of DSICarParkingSystemListener!", 0);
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

    public void updateAPSVolumeRear(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateAPSVolumeRear(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarParkingSystemListener dSICarParkingSystemListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarParkingSystemListener = (DSICarParkingSystemListener)iterator.next();
            try {
                if (!(null == dSICarParkingSystemListener || !this.isSetNotification(dSICarParkingSystemListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener.updateAPSVolumeRear(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAPSVolumeRear' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAPSVolumeRear' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAPSVolumeRear' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAPSVolumeRear!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarParkingSystemListener dSICarParkingSystemListener2 = dSICarParkingSystemListener;
                if (null != dSICarParkingSystemListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener2.asyncException(8101, "class cast exception in installed listeners of DSICarParkingSystemListener!", 0);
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

    public void updateTrailerHitched(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateTrailerHitched(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarParkingSystemListener dSICarParkingSystemListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarParkingSystemListener = (DSICarParkingSystemListener)iterator.next();
            try {
                if (!(null == dSICarParkingSystemListener || !this.isSetNotification(dSICarParkingSystemListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener.updateTrailerHitched(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateTrailerHitched' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateTrailerHitched' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateTrailerHitched' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateTrailerHitched!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarParkingSystemListener dSICarParkingSystemListener2 = dSICarParkingSystemListener;
                if (null != dSICarParkingSystemListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener2.asyncException(8101, "class cast exception in installed listeners of DSICarParkingSystemListener!", 0);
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

    public void updateDistanceValuesFront(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateDistanceValuesFront(...)");
        }
        DistanceValuesFrontImpl distanceValuesFrontImpl = new DistanceValuesFrontImpl();
        distanceValuesFrontImpl.decodePayload(dSIStream);
        DistanceValuesFrontImpl distanceValuesFrontImpl2 = distanceValuesFrontImpl;
        int n = dSIStream.getElementInt();
        DSICarParkingSystemListener dSICarParkingSystemListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarParkingSystemListener = (DSICarParkingSystemListener)iterator.next();
            try {
                if (!(null == dSICarParkingSystemListener || !this.isSetNotification(dSICarParkingSystemListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener.updateDistanceValuesFront(distanceValuesFrontImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDistanceValuesFront' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDistanceValuesFront' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDistanceValuesFront' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDistanceValuesFront!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarParkingSystemListener dSICarParkingSystemListener2 = dSICarParkingSystemListener;
                if (null != dSICarParkingSystemListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener2.asyncException(8101, "class cast exception in installed listeners of DSICarParkingSystemListener!", 0);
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

    public void updateDistanceValuesRear(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateDistanceValuesRear(...)");
        }
        DistanceValuesRearImpl distanceValuesRearImpl = new DistanceValuesRearImpl();
        distanceValuesRearImpl.decodePayload(dSIStream);
        DistanceValuesRearImpl distanceValuesRearImpl2 = distanceValuesRearImpl;
        int n = dSIStream.getElementInt();
        DSICarParkingSystemListener dSICarParkingSystemListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarParkingSystemListener = (DSICarParkingSystemListener)iterator.next();
            try {
                if (!(null == dSICarParkingSystemListener || !this.isSetNotification(dSICarParkingSystemListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener.updateDistanceValuesRear(distanceValuesRearImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDistanceValuesRear' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDistanceValuesRear' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDistanceValuesRear' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDistanceValuesRear!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarParkingSystemListener dSICarParkingSystemListener2 = dSICarParkingSystemListener;
                if (null != dSICarParkingSystemListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener2.asyncException(8101, "class cast exception in installed listeners of DSICarParkingSystemListener!", 0);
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

    public void updateAPSMute(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateAPSMute(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarParkingSystemListener dSICarParkingSystemListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarParkingSystemListener = (DSICarParkingSystemListener)iterator.next();
            try {
                if (!(null == dSICarParkingSystemListener || !this.isSetNotification(dSICarParkingSystemListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener.updateAPSMute(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAPSMute' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAPSMute' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAPSMute' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAPSMute!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarParkingSystemListener dSICarParkingSystemListener2 = dSICarParkingSystemListener;
                if (null != dSICarParkingSystemListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener2.asyncException(8101, "class cast exception in installed listeners of DSICarParkingSystemListener!", 0);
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

    public void updateRVCDefaultParkingMode(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateRVCDefaultParkingMode(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarParkingSystemListener dSICarParkingSystemListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarParkingSystemListener = (DSICarParkingSystemListener)iterator.next();
            try {
                if (!(null == dSICarParkingSystemListener || !this.isSetNotification(dSICarParkingSystemListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener.updateRVCDefaultParkingMode(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateRVCDefaultParkingMode' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateRVCDefaultParkingMode' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRVCDefaultParkingMode' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateRVCDefaultParkingMode!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarParkingSystemListener dSICarParkingSystemListener2 = dSICarParkingSystemListener;
                if (null != dSICarParkingSystemListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener2.asyncException(8101, "class cast exception in installed listeners of DSICarParkingSystemListener!", 0);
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

    public void updateRVCParkingMode(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateRVCParkingMode(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarParkingSystemListener dSICarParkingSystemListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarParkingSystemListener = (DSICarParkingSystemListener)iterator.next();
            try {
                if (!(null == dSICarParkingSystemListener || !this.isSetNotification(dSICarParkingSystemListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener.updateRVCParkingMode(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateRVCParkingMode' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateRVCParkingMode' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRVCParkingMode' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateRVCParkingMode!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarParkingSystemListener dSICarParkingSystemListener2 = dSICarParkingSystemListener;
                if (null != dSICarParkingSystemListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener2.asyncException(8101, "class cast exception in installed listeners of DSICarParkingSystemListener!", 0);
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

    public void updateRVCInfo(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRVCInfo(...)");
        }
        RVCInfoImpl rVCInfoImpl = new RVCInfoImpl();
        rVCInfoImpl.decodePayload(dSIStream);
        RVCInfoImpl rVCInfoImpl2 = rVCInfoImpl;
        int n = dSIStream.getElementInt();
        DSICarParkingSystemListener dSICarParkingSystemListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarParkingSystemListener = (DSICarParkingSystemListener)iterator.next();
            try {
                if (!(null == dSICarParkingSystemListener || !this.isSetNotification(dSICarParkingSystemListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener.updateRVCInfo(rVCInfoImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateRVCInfo' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateRVCInfo' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRVCInfo' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateRVCInfo!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarParkingSystemListener dSICarParkingSystemListener2 = dSICarParkingSystemListener;
                if (null != dSICarParkingSystemListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener2.asyncException(8101, "class cast exception in installed listeners of DSICarParkingSystemListener!", 0);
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

    public void updateActiveOpsRvcMode(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateActiveOpsRvcMode(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarParkingSystemListener dSICarParkingSystemListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarParkingSystemListener = (DSICarParkingSystemListener)iterator.next();
            try {
                if (!(null == dSICarParkingSystemListener || !this.isSetNotification(dSICarParkingSystemListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener.updateActiveOpsRvcMode(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateActiveOpsRvcMode' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateActiveOpsRvcMode' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateActiveOpsRvcMode' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateActiveOpsRvcMode!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarParkingSystemListener dSICarParkingSystemListener2 = dSICarParkingSystemListener;
                if (null != dSICarParkingSystemListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener2.asyncException(8101, "class cast exception in installed listeners of DSICarParkingSystemListener!", 0);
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

    public void updateActiveSvcMode(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateActiveSvcMode(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarParkingSystemListener dSICarParkingSystemListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarParkingSystemListener = (DSICarParkingSystemListener)iterator.next();
            try {
                if (!(null == dSICarParkingSystemListener || !this.isSetNotification(dSICarParkingSystemListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener.updateActiveSvcMode(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateActiveSvcMode' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateActiveSvcMode' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateActiveSvcMode' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateActiveSvcMode!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarParkingSystemListener dSICarParkingSystemListener2 = dSICarParkingSystemListener;
                if (null != dSICarParkingSystemListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener2.asyncException(8101, "class cast exception in installed listeners of DSICarParkingSystemListener!", 0);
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

    public void updateSvcRvcActivateSequence(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateSvcRvcActivateSequence(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarParkingSystemListener dSICarParkingSystemListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarParkingSystemListener = (DSICarParkingSystemListener)iterator.next();
            try {
                if (!(null == dSICarParkingSystemListener || !this.isSetNotification(dSICarParkingSystemListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener.updateSvcRvcActivateSequence(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSvcRvcActivateSequence' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSvcRvcActivateSequence' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSvcRvcActivateSequence' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSvcRvcActivateSequence!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarParkingSystemListener dSICarParkingSystemListener2 = dSICarParkingSystemListener;
                if (null != dSICarParkingSystemListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener2.asyncException(8101, "class cast exception in installed listeners of DSICarParkingSystemListener!", 0);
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

    public void cancelPopup(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling cancelPopup(...)");
        }
        int n = dSIStream.getElementInt();
        DSICarParkingSystemListener dSICarParkingSystemListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSICarParkingSystemListener = (DSICarParkingSystemListener)this.listeners.get(i);
                if (null != dSICarParkingSystemListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener.cancelPopup(n);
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
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSICarParkingSystemListener!", 0);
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

    public void acknowledgePopup(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling acknowledgePopup(...)");
        }
        int n = dSIStream.getElementInt();
        DSICarParkingSystemListener dSICarParkingSystemListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSICarParkingSystemListener = (DSICarParkingSystemListener)this.listeners.get(i);
                if (null != dSICarParkingSystemListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener.acknowledgePopup(n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'acknowledgePopup' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'acknowledgePopup' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'acknowledgePopup' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of acknowledgePopup!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSICarParkingSystemListener!", 0);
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

    public void cancelPopupSvc(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling cancelPopupSvc(...)");
        }
        int n = dSIStream.getElementInt();
        DSICarParkingSystemListener dSICarParkingSystemListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSICarParkingSystemListener = (DSICarParkingSystemListener)this.listeners.get(i);
                if (null != dSICarParkingSystemListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener.cancelPopupSvc(n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'cancelPopupSvc' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'cancelPopupSvc' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'cancelPopupSvc' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of cancelPopupSvc!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSICarParkingSystemListener!", 0);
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

    public void acknowledgePopupSvc(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling acknowledgePopupSvc(...)");
        }
        int n = dSIStream.getElementInt();
        DSICarParkingSystemListener dSICarParkingSystemListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSICarParkingSystemListener = (DSICarParkingSystemListener)this.listeners.get(i);
                if (null != dSICarParkingSystemListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarParkingSystemListener.acknowledgePopupSvc(n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'acknowledgePopupSvc' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'acknowledgePopupSvc' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'acknowledgePopupSvc' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of acknowledgePopupSvc!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSICarParkingSystemListener!", 0);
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
                    this.updateParkingSystemCapabilities(dSIStream);
                    break;
                }
                case 2: {
                    this.updateAPSDefaultParkingMode(dSIStream);
                    break;
                }
                case 3: {
                    this.updateAPSFrequenceFront(dSIStream);
                    break;
                }
                case 4: {
                    this.updateAPSFrequenceRear(dSIStream);
                    break;
                }
                case 5: {
                    this.updateAPSVolumeFront(dSIStream);
                    break;
                }
                case 6: {
                    this.updateAPSVolumeRear(dSIStream);
                    break;
                }
                case 7: {
                    this.updateTrailerHitched(dSIStream);
                    break;
                }
                case 8: {
                    this.updateDistanceValuesFront(dSIStream);
                    break;
                }
                case 9: {
                    this.updateDistanceValuesRear(dSIStream);
                    break;
                }
                case 10: {
                    this.updateAPSMute(dSIStream);
                    break;
                }
                case 11: {
                    this.updateRVCDefaultParkingMode(dSIStream);
                    break;
                }
                case 12: {
                    this.updateRVCParkingMode(dSIStream);
                    break;
                }
                case 13: {
                    this.updateRVCInfo(dSIStream);
                    break;
                }
                case 14: {
                    this.updateActiveOpsRvcMode(dSIStream);
                    break;
                }
                case 15: {
                    this.updateActiveSvcMode(dSIStream);
                    break;
                }
                case 16: {
                    this.updateSvcRvcActivateSequence(dSIStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSICarParkingSystem listener error : unhandled notification type " + String.valueOf(dSIStream.getSubType()));
                }
            }
        }
    }

    public void processResponse(DSIStream dSIStream) {
        if (null != dSIStream) {
            try {
                switch (dSIStream.getSubType()) {
                    case 2000: {
                        this.cancelPopup(dSIStream);
                        break;
                    }
                    case 2001: {
                        this.acknowledgePopup(dSIStream);
                        break;
                    }
                    case 2002: {
                        this.cancelPopupSvc(dSIStream);
                        break;
                    }
                    case 2003: {
                        this.acknowledgePopupSvc(dSIStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSICarParkingSystem listener error : unhandled response type " + String.valueOf(dSIStream.getSubType()));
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


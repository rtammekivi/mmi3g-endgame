/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carcomfort;

import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.carcomfort.DoorLockingCapabilitiesImpl;
import com.harmanbecker.dsi.carcomfort.DoorLockingComfortImpl;
import com.harmanbecker.dsi.carcomfort.DoorLockingFunctionalityImpl;
import com.harmanbecker.dsi.carcomfort.RDKCapabilitiesImpl;
import com.harmanbecker.dsi.carcomfort.RDKCurrentPressuresImpl;
import com.harmanbecker.dsi.carcomfort.RDKCurrentTemperaturesImpl;
import com.harmanbecker.dsi.carcomfort.RDKSensorStatusImpl;
import com.harmanbecker.dsi.carcomfort.RDKTargetPressuresImpl;
import com.harmanbecker.dsi.carcomfort.RDKTireStatusImpl;
import com.harmanbecker.dsi.carcomfort.SeatMemoryImpl;
import com.harmanbecker.dsi.carcomfort.SeatmemoryCapabilitiesImpl;
import com.harmanbecker.dsi.carcomfort.WiperCapabilitiesImpl;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.carcomfort.DSICarComfortListener;

public class DSICarComfortListenerImpl
extends DSIListenerImpl {
    public DSICarComfortListenerImpl(DSIManager dSIManager) {
        super(dSIManager, (short)31, 0);
    }

    public DSICarComfortListenerImpl(DSIManager dSIManager, int n) {
        super(dSIManager, (short)31, n);
    }

    public void addListener(DSIListener dSIListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dSIListener);
    }

    public void updateSeatMemoryCapabilities(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSeatMemoryCapabilities(...)");
        }
        SeatmemoryCapabilitiesImpl seatmemoryCapabilitiesImpl = new SeatmemoryCapabilitiesImpl();
        seatmemoryCapabilitiesImpl.decodePayload(dSIStream);
        SeatmemoryCapabilitiesImpl seatmemoryCapabilitiesImpl2 = seatmemoryCapabilitiesImpl;
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateSeatMemoryCapabilities(seatmemoryCapabilitiesImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSeatMemoryCapabilities' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSeatMemoryCapabilities' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSeatMemoryCapabilities' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSeatMemoryCapabilities!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateSeatMemorySpecialPosition(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateSeatMemorySpecialPosition(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateSeatMemorySpecialPosition(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSeatMemorySpecialPosition' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSeatMemorySpecialPosition' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSeatMemorySpecialPosition' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSeatMemorySpecialPosition!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateSeatMemoryFrontLeftStopButton(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateSeatMemoryFrontLeftStopButton(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateSeatMemoryFrontLeftStopButton(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSeatMemoryFrontLeftStopButton' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSeatMemoryFrontLeftStopButton' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSeatMemoryFrontLeftStopButton' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSeatMemoryFrontLeftStopButton!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateSeatMemoryFrontRightStopButton(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateSeatMemoryFrontRightStopButton(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateSeatMemoryFrontRightStopButton(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSeatMemoryFrontRightStopButton' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSeatMemoryFrontRightStopButton' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSeatMemoryFrontRightStopButton' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSeatMemoryFrontRightStopButton!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateSeatMemoryRearLeftStopButton(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateSeatMemoryRearLeftStopButton(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateSeatMemoryRearLeftStopButton(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSeatMemoryRearLeftStopButton' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSeatMemoryRearLeftStopButton' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSeatMemoryRearLeftStopButton' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSeatMemoryRearLeftStopButton!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateSeatMemoryRearRightStopButton(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateSeatMemoryRearRightStopButton(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateSeatMemoryRearRightStopButton(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSeatMemoryRearRightStopButton' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSeatMemoryRearRightStopButton' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSeatMemoryRearRightStopButton' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSeatMemoryRearRightStopButton!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateSeatMemoryCoDriverDisplacement(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateSeatMemoryCoDriverDisplacement(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateSeatMemoryCoDriverDisplacement(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSeatMemoryCoDriverDisplacement' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSeatMemoryCoDriverDisplacement' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSeatMemoryCoDriverDisplacement' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSeatMemoryCoDriverDisplacement!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateSeatMemoryEasyEntryRearLeft(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateSeatMemoryEasyEntryRearLeft(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateSeatMemoryEasyEntryRearLeft(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSeatMemoryEasyEntryRearLeft' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSeatMemoryEasyEntryRearLeft' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSeatMemoryEasyEntryRearLeft' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSeatMemoryEasyEntryRearLeft!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateSeatMemoryEasyEntryRearRight(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateSeatMemoryEasyEntryRearRight(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateSeatMemoryEasyEntryRearRight(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSeatMemoryEasyEntryRearRight' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSeatMemoryEasyEntryRearRight' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSeatMemoryEasyEntryRearRight' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSeatMemoryEasyEntryRearRight!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateSeatMemoryRadioKeyMode(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateSeatMemoryRadioKeyMode(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateSeatMemoryRadioKeyMode(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSeatMemoryRadioKeyMode' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSeatMemoryRadioKeyMode' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSeatMemoryRadioKeyMode' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSeatMemoryRadioKeyMode!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateSeatMemoryRadioKeyPos(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateSeatMemoryRadioKeyPos(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateSeatMemoryRadioKeyPos(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSeatMemoryRadioKeyPos' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSeatMemoryRadioKeyPos' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSeatMemoryRadioKeyPos' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSeatMemoryRadioKeyPos!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateSeatMemoryRadioKeyAutomatic(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateSeatMemoryRadioKeyAutomatic(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateSeatMemoryRadioKeyAutomatic(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSeatMemoryRadioKeyAutomatic' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSeatMemoryRadioKeyAutomatic' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSeatMemoryRadioKeyAutomatic' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSeatMemoryRadioKeyAutomatic!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateSeatMemoryFPIAutomatic(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateSeatMemoryFPIAutomatic(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateSeatMemoryFPIAutomatic(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSeatMemoryFPIAutomatic' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSeatMemoryFPIAutomatic' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSeatMemoryFPIAutomatic' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSeatMemoryFPIAutomatic!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateSeatMemory(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSeatMemory(...)");
        }
        SeatMemoryImpl seatMemoryImpl = new SeatMemoryImpl();
        seatMemoryImpl.decodePayload(dSIStream);
        SeatMemoryImpl seatMemoryImpl2 = seatMemoryImpl;
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateSeatMemory(seatMemoryImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSeatMemory' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSeatMemory' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSeatMemory' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSeatMemory!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateRDKCapabilities(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRDKCapabilities(...)");
        }
        RDKCapabilitiesImpl rDKCapabilitiesImpl = new RDKCapabilitiesImpl();
        rDKCapabilitiesImpl.decodePayload(dSIStream);
        RDKCapabilitiesImpl rDKCapabilitiesImpl2 = rDKCapabilitiesImpl;
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateRDKCapabilities(rDKCapabilitiesImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateRDKCapabilities' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateRDKCapabilities' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRDKCapabilities' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateRDKCapabilities!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateRDKCurrentPressures(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRDKCurrentPressures(...)");
        }
        RDKCurrentPressuresImpl rDKCurrentPressuresImpl = new RDKCurrentPressuresImpl();
        rDKCurrentPressuresImpl.decodePayload(dSIStream);
        RDKCurrentPressuresImpl rDKCurrentPressuresImpl2 = rDKCurrentPressuresImpl;
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateRDKCurrentPressures(rDKCurrentPressuresImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateRDKCurrentPressures' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateRDKCurrentPressures' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRDKCurrentPressures' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateRDKCurrentPressures!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateRDKTargetPressures(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRDKTargetPressures(...)");
        }
        RDKTargetPressuresImpl rDKTargetPressuresImpl = new RDKTargetPressuresImpl();
        rDKTargetPressuresImpl.decodePayload(dSIStream);
        RDKTargetPressuresImpl rDKTargetPressuresImpl2 = rDKTargetPressuresImpl;
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateRDKTargetPressures(rDKTargetPressuresImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateRDKTargetPressures' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateRDKTargetPressures' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRDKTargetPressures' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateRDKTargetPressures!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateRDKCurrentTemperatures(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRDKCurrentTemperatures(...)");
        }
        RDKCurrentTemperaturesImpl rDKCurrentTemperaturesImpl = new RDKCurrentTemperaturesImpl();
        rDKCurrentTemperaturesImpl.decodePayload(dSIStream);
        RDKCurrentTemperaturesImpl rDKCurrentTemperaturesImpl2 = rDKCurrentTemperaturesImpl;
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateRDKCurrentTemperatures(rDKCurrentTemperaturesImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateRDKCurrentTemperatures' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateRDKCurrentTemperatures' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRDKCurrentTemperatures' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateRDKCurrentTemperatures!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateRDKTireStatus(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRDKTireStatus(...)");
        }
        RDKTireStatusImpl rDKTireStatusImpl = new RDKTireStatusImpl();
        rDKTireStatusImpl.decodePayload(dSIStream);
        RDKTireStatusImpl rDKTireStatusImpl2 = rDKTireStatusImpl;
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateRDKTireStatus(rDKTireStatusImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateRDKTireStatus' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateRDKTireStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRDKTireStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateRDKTireStatus!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateRDKSensorStatus(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRDKSensorStatus(...)");
        }
        RDKSensorStatusImpl rDKSensorStatusImpl = new RDKSensorStatusImpl();
        rDKSensorStatusImpl.decodePayload(dSIStream);
        RDKSensorStatusImpl rDKSensorStatusImpl2 = rDKSensorStatusImpl;
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateRDKSensorStatus(rDKSensorStatusImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateRDKSensorStatus' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateRDKSensorStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRDKSensorStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateRDKSensorStatus!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateRDKStatus(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateRDKStatus(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateRDKStatus(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateRDKStatus' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateRDKStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRDKStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateRDKStatus!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateDoorLockingCapabilities(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateDoorLockingCapabilities(...)");
        }
        DoorLockingCapabilitiesImpl doorLockingCapabilitiesImpl = new DoorLockingCapabilitiesImpl();
        doorLockingCapabilitiesImpl.decodePayload(dSIStream);
        DoorLockingCapabilitiesImpl doorLockingCapabilitiesImpl2 = doorLockingCapabilitiesImpl;
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateDoorLockingCapabilities(doorLockingCapabilitiesImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDoorLockingCapabilities' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDoorLockingCapabilities' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDoorLockingCapabilities' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDoorLockingCapabilities!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateDoorLockingTheftWarning(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateDoorLockingTheftWarning(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateDoorLockingTheftWarning(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDoorLockingTheftWarning' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDoorLockingTheftWarning' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDoorLockingTheftWarning' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDoorLockingTheftWarning!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateDoorLockingMirrorProtection(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateDoorLockingMirrorProtection(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateDoorLockingMirrorProtection(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDoorLockingMirrorProtection' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDoorLockingMirrorProtection' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDoorLockingMirrorProtection' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDoorLockingMirrorProtection!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateDoorLockingHeckLock(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateDoorLockingHeckLock(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateDoorLockingHeckLock(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDoorLockingHeckLock' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDoorLockingHeckLock' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDoorLockingHeckLock' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDoorLockingHeckLock!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateDoorLockingAutoLock(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateDoorLockingAutoLock(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateDoorLockingAutoLock(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDoorLockingAutoLock' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDoorLockingAutoLock' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDoorLockingAutoLock' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDoorLockingAutoLock!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateDoorLockingFunctionality(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateDoorLockingFunctionality(...)");
        }
        DoorLockingFunctionalityImpl doorLockingFunctionalityImpl = new DoorLockingFunctionalityImpl();
        doorLockingFunctionalityImpl.decodePayload(dSIStream);
        DoorLockingFunctionalityImpl doorLockingFunctionalityImpl2 = doorLockingFunctionalityImpl;
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateDoorLockingFunctionality(doorLockingFunctionalityImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDoorLockingFunctionality' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDoorLockingFunctionality' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDoorLockingFunctionality' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDoorLockingFunctionality!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateDoorLockingHeckrollo(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateDoorLockingHeckrollo(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateDoorLockingHeckrollo(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDoorLockingHeckrollo' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDoorLockingHeckrollo' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDoorLockingHeckrollo' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDoorLockingHeckrollo!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateDoorLockingSunRoof(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateDoorLockingSunRoof(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateDoorLockingSunRoof(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDoorLockingSunRoof' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDoorLockingSunRoof' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDoorLockingSunRoof' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDoorLockingSunRoof!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateDoorLockingComfort(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateDoorLockingComfort(...)");
        }
        DoorLockingComfortImpl doorLockingComfortImpl = new DoorLockingComfortImpl();
        doorLockingComfortImpl.decodePayload(dSIStream);
        DoorLockingComfortImpl doorLockingComfortImpl2 = doorLockingComfortImpl;
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateDoorLockingComfort(doorLockingComfortImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDoorLockingComfort' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDoorLockingComfort' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDoorLockingComfort' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDoorLockingComfort!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateWiperCapabilities(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateWiperCapabilities(...)");
        }
        WiperCapabilitiesImpl wiperCapabilitiesImpl = new WiperCapabilitiesImpl();
        wiperCapabilitiesImpl.decodePayload(dSIStream);
        WiperCapabilitiesImpl wiperCapabilitiesImpl2 = wiperCapabilitiesImpl;
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateWiperCapabilities(wiperCapabilitiesImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateWiperCapabilities' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateWiperCapabilities' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateWiperCapabilities' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateWiperCapabilities!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateWiperServicePosition(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateWiperServicePosition(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateWiperServicePosition(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateWiperServicePosition' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateWiperServicePosition' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateWiperServicePosition' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateWiperServicePosition!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateWiperWinterPosition(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateWiperWinterPosition(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateWiperWinterPosition(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateWiperWinterPosition' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateWiperWinterPosition' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateWiperWinterPosition' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateWiperWinterPosition!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateWiperTearsWiping(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateWiperTearsWiping(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateWiperTearsWiping(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateWiperTearsWiping' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateWiperTearsWiping' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateWiperTearsWiping' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateWiperTearsWiping!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateWiperRearWiping(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateWiperRearWiping(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateWiperRearWiping(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateWiperRearWiping' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateWiperRearWiping' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateWiperRearWiping' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateWiperRearWiping!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateWiperRainSensor(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateWiperRainSensor(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateWiperRainSensor(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateWiperRainSensor' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateWiperRainSensor' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateWiperRainSensor' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateWiperRainSensor!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void updateWiperRainSensorConfig(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateWiperRainSensorConfig(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarComfortListener dSICarComfortListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarComfortListener = (DSICarComfortListener)iterator.next();
            try {
                if (!(null == dSICarComfortListener || !this.isSetNotification(dSICarComfortListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.updateWiperRainSensorConfig(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateWiperRainSensorConfig' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateWiperRainSensorConfig' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateWiperRainSensorConfig' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateWiperRainSensorConfig!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarComfortListener dSICarComfortListener2 = dSICarComfortListener;
                if (null != dSICarComfortListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener2.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void acknowledgeRDKEducateSensors(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling acknowledgeRDKEducateSensors(...)");
        }
        DSICarComfortListener dSICarComfortListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSICarComfortListener = (DSICarComfortListener)this.listeners.get(i);
                if (null != dSICarComfortListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.acknowledgeRDKEducateSensors();
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'acknowledgeRDKEducateSensors' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'acknowledgeRDKEducateSensors' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'acknowledgeRDKEducateSensors' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of acknowledgeRDKEducateSensors!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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

    public void acknowledgeRDKSavePressures(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling acknowledgeRDKSavePressures(...)");
        }
        DSICarComfortListener dSICarComfortListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSICarComfortListener = (DSICarComfortListener)this.listeners.get(i);
                if (null != dSICarComfortListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarComfortListener.acknowledgeRDKSavePressures();
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'acknowledgeRDKSavePressures' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'acknowledgeRDKSavePressures' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'acknowledgeRDKSavePressures' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of acknowledgeRDKSavePressures!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSICarComfortListener!", 0);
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
                    this.updateSeatMemoryCapabilities(dSIStream);
                    break;
                }
                case 2: {
                    this.updateSeatMemorySpecialPosition(dSIStream);
                    break;
                }
                case 3: {
                    this.updateSeatMemoryFrontLeftStopButton(dSIStream);
                    break;
                }
                case 4: {
                    this.updateSeatMemoryFrontRightStopButton(dSIStream);
                    break;
                }
                case 5: {
                    this.updateSeatMemoryRearLeftStopButton(dSIStream);
                    break;
                }
                case 6: {
                    this.updateSeatMemoryRearRightStopButton(dSIStream);
                    break;
                }
                case 7: {
                    this.updateSeatMemoryCoDriverDisplacement(dSIStream);
                    break;
                }
                case 8: {
                    this.updateSeatMemoryEasyEntryRearLeft(dSIStream);
                    break;
                }
                case 9: {
                    this.updateSeatMemoryEasyEntryRearRight(dSIStream);
                    break;
                }
                case 10: {
                    this.updateSeatMemoryRadioKeyMode(dSIStream);
                    break;
                }
                case 11: {
                    this.updateSeatMemoryRadioKeyPos(dSIStream);
                    break;
                }
                case 12: {
                    this.updateSeatMemoryRadioKeyAutomatic(dSIStream);
                    break;
                }
                case 13: {
                    this.updateSeatMemoryFPIAutomatic(dSIStream);
                    break;
                }
                case 14: {
                    this.updateSeatMemory(dSIStream);
                    break;
                }
                case 15: {
                    this.updateRDKCapabilities(dSIStream);
                    break;
                }
                case 16: {
                    this.updateRDKCurrentPressures(dSIStream);
                    break;
                }
                case 17: {
                    this.updateRDKTargetPressures(dSIStream);
                    break;
                }
                case 18: {
                    this.updateRDKCurrentTemperatures(dSIStream);
                    break;
                }
                case 19: {
                    this.updateRDKTireStatus(dSIStream);
                    break;
                }
                case 20: {
                    this.updateRDKSensorStatus(dSIStream);
                    break;
                }
                case 21: {
                    this.updateRDKStatus(dSIStream);
                    break;
                }
                case 22: {
                    this.updateDoorLockingCapabilities(dSIStream);
                    break;
                }
                case 23: {
                    this.updateDoorLockingTheftWarning(dSIStream);
                    break;
                }
                case 24: {
                    this.updateDoorLockingMirrorProtection(dSIStream);
                    break;
                }
                case 25: {
                    this.updateDoorLockingHeckLock(dSIStream);
                    break;
                }
                case 26: {
                    this.updateDoorLockingAutoLock(dSIStream);
                    break;
                }
                case 27: {
                    this.updateDoorLockingFunctionality(dSIStream);
                    break;
                }
                case 28: {
                    this.updateDoorLockingHeckrollo(dSIStream);
                    break;
                }
                case 29: {
                    this.updateDoorLockingSunRoof(dSIStream);
                    break;
                }
                case 30: {
                    this.updateDoorLockingComfort(dSIStream);
                    break;
                }
                case 31: {
                    this.updateWiperCapabilities(dSIStream);
                    break;
                }
                case 32: {
                    this.updateWiperServicePosition(dSIStream);
                    break;
                }
                case 33: {
                    this.updateWiperWinterPosition(dSIStream);
                    break;
                }
                case 34: {
                    this.updateWiperTearsWiping(dSIStream);
                    break;
                }
                case 35: {
                    this.updateWiperRearWiping(dSIStream);
                    break;
                }
                case 36: {
                    this.updateWiperRainSensor(dSIStream);
                    break;
                }
                case 37: {
                    this.updateWiperRainSensorConfig(dSIStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSICarComfort listener error : unhandled notification type " + String.valueOf(dSIStream.getSubType()));
                }
            }
        }
    }

    public void processResponse(DSIStream dSIStream) {
        if (null != dSIStream) {
            try {
                switch (dSIStream.getSubType()) {
                    case 2000: {
                        this.acknowledgeRDKEducateSensors(dSIStream);
                        break;
                    }
                    case 2001: {
                        this.acknowledgeRDKSavePressures(dSIStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSICarComfort listener error : unhandled response type " + String.valueOf(dSIStream.getSubType()));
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


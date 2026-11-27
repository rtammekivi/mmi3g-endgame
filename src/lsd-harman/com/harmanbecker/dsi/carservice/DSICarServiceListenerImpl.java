/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carservice;

import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.carservice.SBrightnessImpl;
import com.harmanbecker.dsi.carservice.SClampSignalImpl;
import com.harmanbecker.dsi.carservice.SOilLevelDataImpl;
import com.harmanbecker.dsi.carservice.SServiceCapabilitiesImpl;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.carservice.DSICarServiceListener;

public class DSICarServiceListenerImpl
extends DSIListenerImpl {
    public DSICarServiceListenerImpl(DSIManager dSIManager) {
        super(dSIManager, (short)50, 0);
    }

    public DSICarServiceListenerImpl(DSIManager dSIManager, int n) {
        super(dSIManager, (short)50, n);
    }

    public void addListener(DSIListener dSIListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dSIListener);
    }

    public void updateSwitchOffState(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateSwitchOffState(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarServiceListener dSICarServiceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarServiceListener = (DSICarServiceListener)iterator.next();
            try {
                if (!(null == dSICarServiceListener || !this.isSetNotification(dSICarServiceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener.updateSwitchOffState(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSwitchOffState' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSwitchOffState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSwitchOffState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSwitchOffState!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarServiceListener dSICarServiceListener2 = dSICarServiceListener;
                if (null != dSICarServiceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarServiceListener!", 0);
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

    public void updateBatteryChargeState(DSIStream dSIStream) throws IOException {
        short s;
        if (this.isDebugLevel()) {
            this.DBG("calling updateBatteryChargeState(...)");
        }
        short s2 = s = dSIStream.getElementShort();
        int n = dSIStream.getElementInt();
        DSICarServiceListener dSICarServiceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarServiceListener = (DSICarServiceListener)iterator.next();
            try {
                if (!(null == dSICarServiceListener || !this.isSetNotification(dSICarServiceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener.updateBatteryChargeState(s2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateBatteryChargeState' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateBatteryChargeState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateBatteryChargeState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateBatteryChargeState!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarServiceListener dSICarServiceListener2 = dSICarServiceListener;
                if (null != dSICarServiceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarServiceListener!", 0);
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

    public void updateVIN(DSIStream dSIStream) throws IOException {
        short[] sArray;
        if (this.isDebugLevel()) {
            this.DBG("calling updateVIN(...)");
        }
        short[] sArray2 = sArray = dSIStream.getElementShortArray();
        int n = dSIStream.getElementInt();
        DSICarServiceListener dSICarServiceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarServiceListener = (DSICarServiceListener)iterator.next();
            try {
                if (!(null == dSICarServiceListener || !this.isSetNotification(dSICarServiceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener.updateVIN(sArray2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateVIN' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateVIN' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateVIN' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateVIN!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarServiceListener dSICarServiceListener2 = dSICarServiceListener;
                if (null != dSICarServiceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarServiceListener!", 0);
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

    public void updateOilLevelLarge(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateOilLevelLarge(...)");
        }
        SOilLevelDataImpl sOilLevelDataImpl = new SOilLevelDataImpl();
        sOilLevelDataImpl.decodePayload(dSIStream);
        SOilLevelDataImpl sOilLevelDataImpl2 = sOilLevelDataImpl;
        int n = dSIStream.getElementInt();
        DSICarServiceListener dSICarServiceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarServiceListener = (DSICarServiceListener)iterator.next();
            try {
                if (!(null == dSICarServiceListener || !this.isSetNotification(dSICarServiceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener.updateOilLevelLarge(sOilLevelDataImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateOilLevelLarge' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateOilLevelLarge' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateOilLevelLarge' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateOilLevelLarge!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarServiceListener dSICarServiceListener2 = dSICarServiceListener;
                if (null != dSICarServiceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarServiceListener!", 0);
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

    public void updateOilLevelSmall(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateOilLevelSmall(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarServiceListener dSICarServiceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarServiceListener = (DSICarServiceListener)iterator.next();
            try {
                if (!(null == dSICarServiceListener || !this.isSetNotification(dSICarServiceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener.updateOilLevelSmall(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateOilLevelSmall' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateOilLevelSmall' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateOilLevelSmall' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateOilLevelSmall!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarServiceListener dSICarServiceListener2 = dSICarServiceListener;
                if (null != dSICarServiceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarServiceListener!", 0);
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

    public void updateOilLevelSource(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateOilLevelSource(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarServiceListener dSICarServiceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarServiceListener = (DSICarServiceListener)iterator.next();
            try {
                if (!(null == dSICarServiceListener || !this.isSetNotification(dSICarServiceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener.updateOilLevelSource(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateOilLevelSource' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateOilLevelSource' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateOilLevelSource' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateOilLevelSource!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarServiceListener dSICarServiceListener2 = dSICarServiceListener;
                if (null != dSICarServiceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarServiceListener!", 0);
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

    public void updateClampSignal(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateClampSignal(...)");
        }
        SClampSignalImpl sClampSignalImpl = new SClampSignalImpl();
        sClampSignalImpl.decodePayload(dSIStream);
        SClampSignalImpl sClampSignalImpl2 = sClampSignalImpl;
        int n = dSIStream.getElementInt();
        DSICarServiceListener dSICarServiceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarServiceListener = (DSICarServiceListener)iterator.next();
            try {
                if (!(null == dSICarServiceListener || !this.isSetNotification(dSICarServiceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener.updateClampSignal(sClampSignalImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateClampSignal' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateClampSignal' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateClampSignal' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateClampSignal!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarServiceListener dSICarServiceListener2 = dSICarServiceListener;
                if (null != dSICarServiceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarServiceListener!", 0);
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

    public void updateBrightness(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateBrightness(...)");
        }
        SBrightnessImpl sBrightnessImpl = new SBrightnessImpl();
        sBrightnessImpl.decodePayload(dSIStream);
        SBrightnessImpl sBrightnessImpl2 = sBrightnessImpl;
        int n = dSIStream.getElementInt();
        DSICarServiceListener dSICarServiceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarServiceListener = (DSICarServiceListener)iterator.next();
            try {
                if (!(null == dSICarServiceListener || !this.isSetNotification(dSICarServiceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener.updateBrightness(sBrightnessImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateBrightness' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateBrightness' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateBrightness' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateBrightness!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarServiceListener dSICarServiceListener2 = dSICarServiceListener;
                if (null != dSICarServiceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarServiceListener!", 0);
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

    public void updateFuelWarning(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateFuelWarning(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarServiceListener dSICarServiceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarServiceListener = (DSICarServiceListener)iterator.next();
            try {
                if (!(null == dSICarServiceListener || !this.isSetNotification(dSICarServiceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener.updateFuelWarning(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateFuelWarning' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateFuelWarning' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateFuelWarning' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateFuelWarning!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarServiceListener dSICarServiceListener2 = dSICarServiceListener;
                if (null != dSICarServiceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarServiceListener!", 0);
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

    public void updateMotorDataStopFlag(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateMotorDataStopFlag(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarServiceListener dSICarServiceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarServiceListener = (DSICarServiceListener)iterator.next();
            try {
                if (!(null == dSICarServiceListener || !this.isSetNotification(dSICarServiceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener.updateMotorDataStopFlag(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateMotorDataStopFlag' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateMotorDataStopFlag' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateMotorDataStopFlag' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateMotorDataStopFlag!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarServiceListener dSICarServiceListener2 = dSICarServiceListener;
                if (null != dSICarServiceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarServiceListener!", 0);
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

    public void updateVelocity(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateVelocity(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarServiceListener dSICarServiceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarServiceListener = (DSICarServiceListener)iterator.next();
            try {
                if (!(null == dSICarServiceListener || !this.isSetNotification(dSICarServiceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener.updateVelocity(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateVelocity' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateVelocity' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateVelocity' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateVelocity!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarServiceListener dSICarServiceListener2 = dSICarServiceListener;
                if (null != dSICarServiceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarServiceListener!", 0);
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

    public void updateRevolution(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateRevolution(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarServiceListener dSICarServiceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarServiceListener = (DSICarServiceListener)iterator.next();
            try {
                if (!(null == dSICarServiceListener || !this.isSetNotification(dSICarServiceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener.updateRevolution(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateRevolution' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateRevolution' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRevolution' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateRevolution!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarServiceListener dSICarServiceListener2 = dSICarServiceListener;
                if (null != dSICarServiceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarServiceListener!", 0);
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

    public void updateAudioParkingSystemActive(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateAudioParkingSystemActive(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarServiceListener dSICarServiceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarServiceListener = (DSICarServiceListener)iterator.next();
            try {
                if (!(null == dSICarServiceListener || !this.isSetNotification(dSICarServiceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener.updateAudioParkingSystemActive(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAudioParkingSystemActive' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAudioParkingSystemActive' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAudioParkingSystemActive' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAudioParkingSystemActive!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarServiceListener dSICarServiceListener2 = dSICarServiceListener;
                if (null != dSICarServiceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarServiceListener!", 0);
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

    public void updateServiceCapabilities(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateServiceCapabilities(...)");
        }
        SServiceCapabilitiesImpl sServiceCapabilitiesImpl = new SServiceCapabilitiesImpl();
        sServiceCapabilitiesImpl.decodePayload(dSIStream);
        SServiceCapabilitiesImpl sServiceCapabilitiesImpl2 = sServiceCapabilitiesImpl;
        int n = dSIStream.getElementInt();
        DSICarServiceListener dSICarServiceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarServiceListener = (DSICarServiceListener)iterator.next();
            try {
                if (!(null == dSICarServiceListener || !this.isSetNotification(dSICarServiceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener.updateServiceCapabilities(sServiceCapabilitiesImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateServiceCapabilities' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateServiceCapabilities' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateServiceCapabilities' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateServiceCapabilities!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarServiceListener dSICarServiceListener2 = dSICarServiceListener;
                if (null != dSICarServiceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarServiceListener!", 0);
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

    public void updateDisplayTurnMechStatus(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateDisplayTurnMechStatus(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarServiceListener dSICarServiceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarServiceListener = (DSICarServiceListener)iterator.next();
            try {
                if (!(null == dSICarServiceListener || !this.isSetNotification(dSICarServiceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener.updateDisplayTurnMechStatus(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDisplayTurnMechStatus' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDisplayTurnMechStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDisplayTurnMechStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDisplayTurnMechStatus!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarServiceListener dSICarServiceListener2 = dSICarServiceListener;
                if (null != dSICarServiceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarServiceListener!", 0);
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

    public void updateTVVelocityThreshold(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateTVVelocityThreshold(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarServiceListener dSICarServiceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarServiceListener = (DSICarServiceListener)iterator.next();
            try {
                if (!(null == dSICarServiceListener || !this.isSetNotification(dSICarServiceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener.updateTVVelocityThreshold(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateTVVelocityThreshold' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateTVVelocityThreshold' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateTVVelocityThreshold' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateTVVelocityThreshold!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarServiceListener dSICarServiceListener2 = dSICarServiceListener;
                if (null != dSICarServiceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarServiceListener!", 0);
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

    public void updateCarVelocityThreshold(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateCarVelocityThreshold(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarServiceListener dSICarServiceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarServiceListener = (DSICarServiceListener)iterator.next();
            try {
                if (!(null == dSICarServiceListener || !this.isSetNotification(dSICarServiceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener.updateCarVelocityThreshold(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateCarVelocityThreshold' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateCarVelocityThreshold' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCarVelocityThreshold' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateCarVelocityThreshold!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarServiceListener dSICarServiceListener2 = dSICarServiceListener;
                if (null != dSICarServiceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarServiceListener!", 0);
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

    public void updateExternLightActive(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateExternLightActive(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarServiceListener dSICarServiceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarServiceListener = (DSICarServiceListener)iterator.next();
            try {
                if (!(null == dSICarServiceListener || !this.isSetNotification(dSICarServiceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener.updateExternLightActive(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateExternLightActive' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateExternLightActive' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateExternLightActive' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateExternLightActive!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarServiceListener dSICarServiceListener2 = dSICarServiceListener;
                if (null != dSICarServiceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarServiceListener!", 0);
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

    public void updateDisplayTurnMechDiagState(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateDisplayTurnMechDiagState(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarServiceListener dSICarServiceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarServiceListener = (DSICarServiceListener)iterator.next();
            try {
                if (!(null == dSICarServiceListener || !this.isSetNotification(dSICarServiceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener.updateDisplayTurnMechDiagState(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDisplayTurnMechDiagState' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDisplayTurnMechDiagState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDisplayTurnMechDiagState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDisplayTurnMechDiagState!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarServiceListener dSICarServiceListener2 = dSICarServiceListener;
                if (null != dSICarServiceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarServiceListener!", 0);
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

    public void updateMovingIsActive(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateMovingIsActive(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarServiceListener dSICarServiceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarServiceListener = (DSICarServiceListener)iterator.next();
            try {
                if (!(null == dSICarServiceListener || !this.isSetNotification(dSICarServiceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener.updateMovingIsActive(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateMovingIsActive' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateMovingIsActive' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateMovingIsActive' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateMovingIsActive!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarServiceListener dSICarServiceListener2 = dSICarServiceListener;
                if (null != dSICarServiceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarServiceListener!", 0);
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

    public void updateHDDVelocityThreshold(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateHDDVelocityThreshold(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarServiceListener dSICarServiceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarServiceListener = (DSICarServiceListener)iterator.next();
            try {
                if (!(null == dSICarServiceListener || !this.isSetNotification(dSICarServiceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener.updateHDDVelocityThreshold(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateHDDVelocityThreshold' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateHDDVelocityThreshold' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateHDDVelocityThreshold' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateHDDVelocityThreshold!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarServiceListener dSICarServiceListener2 = dSICarServiceListener;
                if (null != dSICarServiceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarServiceListener!", 0);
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

    public void updateBrowserSlidesShowVelocityThreshold(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateBrowserSlidesShowVelocityThreshold(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarServiceListener dSICarServiceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarServiceListener = (DSICarServiceListener)iterator.next();
            try {
                if (!(null == dSICarServiceListener || !this.isSetNotification(dSICarServiceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener.updateBrowserSlidesShowVelocityThreshold(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateBrowserSlidesShowVelocityThreshold' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateBrowserSlidesShowVelocityThreshold' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateBrowserSlidesShowVelocityThreshold' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateBrowserSlidesShowVelocityThreshold!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarServiceListener dSICarServiceListener2 = dSICarServiceListener;
                if (null != dSICarServiceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarServiceListener!", 0);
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

    public void updateBrowserBordBookShowVelocityThreshold(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateBrowserBordBookShowVelocityThreshold(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarServiceListener dSICarServiceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarServiceListener = (DSICarServiceListener)iterator.next();
            try {
                if (!(null == dSICarServiceListener || !this.isSetNotification(dSICarServiceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener.updateBrowserBordBookShowVelocityThreshold(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateBrowserBordBookShowVelocityThreshold' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateBrowserBordBookShowVelocityThreshold' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateBrowserBordBookShowVelocityThreshold' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateBrowserBordBookShowVelocityThreshold!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarServiceListener dSICarServiceListener2 = dSICarServiceListener;
                if (null != dSICarServiceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarServiceListener!", 0);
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

    public void updateBrowserTravelAgentVelocityThreshold(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateBrowserTravelAgentVelocityThreshold(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarServiceListener dSICarServiceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarServiceListener = (DSICarServiceListener)iterator.next();
            try {
                if (!(null == dSICarServiceListener || !this.isSetNotification(dSICarServiceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener.updateBrowserTravelAgentVelocityThreshold(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateBrowserTravelAgentVelocityThreshold' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateBrowserTravelAgentVelocityThreshold' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateBrowserTravelAgentVelocityThreshold' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateBrowserTravelAgentVelocityThreshold!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarServiceListener dSICarServiceListener2 = dSICarServiceListener;
                if (null != dSICarServiceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarServiceListener!", 0);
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

    public void updateBrowseWebVelocityThreshold(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateBrowseWebVelocityThreshold(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarServiceListener dSICarServiceListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarServiceListener = (DSICarServiceListener)iterator.next();
            try {
                if (!(null == dSICarServiceListener || !this.isSetNotification(dSICarServiceListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener.updateBrowseWebVelocityThreshold(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateBrowseWebVelocityThreshold' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateBrowseWebVelocityThreshold' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateBrowseWebVelocityThreshold' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateBrowseWebVelocityThreshold!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarServiceListener dSICarServiceListener2 = dSICarServiceListener;
                if (null != dSICarServiceListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarServiceListener2.asyncException(8101, "class cast exception in installed listeners of DSICarServiceListener!", 0);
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

    public void processNotification(DSIStream dSIStream) throws IOException {
        if (null != dSIStream) {
            switch (dSIStream.getSubType()) {
                case 1: {
                    this.updateSwitchOffState(dSIStream);
                    break;
                }
                case 2: {
                    this.updateBatteryChargeState(dSIStream);
                    break;
                }
                case 3: {
                    this.updateVIN(dSIStream);
                    break;
                }
                case 4: {
                    this.updateOilLevelLarge(dSIStream);
                    break;
                }
                case 5: {
                    this.updateOilLevelSmall(dSIStream);
                    break;
                }
                case 6: {
                    this.updateOilLevelSource(dSIStream);
                    break;
                }
                case 7: {
                    this.updateClampSignal(dSIStream);
                    break;
                }
                case 8: {
                    this.updateBrightness(dSIStream);
                    break;
                }
                case 9: {
                    this.updateFuelWarning(dSIStream);
                    break;
                }
                case 10: {
                    this.updateMotorDataStopFlag(dSIStream);
                    break;
                }
                case 11: {
                    this.updateVelocity(dSIStream);
                    break;
                }
                case 12: {
                    this.updateRevolution(dSIStream);
                    break;
                }
                case 13: {
                    this.updateAudioParkingSystemActive(dSIStream);
                    break;
                }
                case 14: {
                    this.updateServiceCapabilities(dSIStream);
                    break;
                }
                case 15: {
                    this.updateDisplayTurnMechStatus(dSIStream);
                    break;
                }
                case 16: {
                    this.updateTVVelocityThreshold(dSIStream);
                    break;
                }
                case 17: {
                    this.updateCarVelocityThreshold(dSIStream);
                    break;
                }
                case 18: {
                    this.updateExternLightActive(dSIStream);
                    break;
                }
                case 19: {
                    this.updateDisplayTurnMechDiagState(dSIStream);
                    break;
                }
                case 20: {
                    this.updateMovingIsActive(dSIStream);
                    break;
                }
                case 21: {
                    this.updateHDDVelocityThreshold(dSIStream);
                    break;
                }
                case 22: {
                    this.updateBrowserSlidesShowVelocityThreshold(dSIStream);
                    break;
                }
                case 23: {
                    this.updateBrowserBordBookShowVelocityThreshold(dSIStream);
                    break;
                }
                case 24: {
                    this.updateBrowserTravelAgentVelocityThreshold(dSIStream);
                    break;
                }
                case 25: {
                    this.updateBrowseWebVelocityThreshold(dSIStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSICarService listener error : unhandled notification type " + String.valueOf(dSIStream.getSubType()));
                }
            }
        }
    }

    public void processResponse(DSIStream dSIStream) {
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


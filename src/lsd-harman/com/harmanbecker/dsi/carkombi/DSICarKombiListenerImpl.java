/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carkombi;

import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.carkombi.SBCCapabilitiesImpl;
import com.harmanbecker.dsi.carkombi.SBCMenueDisplayCapabilitiesImpl;
import com.harmanbecker.dsi.carkombi.SBCWarningSpeedImpl;
import com.harmanbecker.dsi.carkombi.SBordComputerDisplayDataImpl;
import com.harmanbecker.dsi.carkombi.SClockDateImpl;
import com.harmanbecker.dsi.carkombi.SClockModusImpl;
import com.harmanbecker.dsi.carkombi.SClockTimeImpl;
import com.harmanbecker.dsi.carkombi.SOilInspectionServiceImpl;
import com.harmanbecker.dsi.carkombi.SSIACapabilitiesImpl;
import com.harmanbecker.dsi.carkombi.SServiceInformationImpl;
import com.harmanbecker.dsi.carkombi.SSettingsCapabilitiesImpl;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.carkombi.DSICarKombiListener;

public class DSICarKombiListenerImpl
extends DSIListenerImpl {
    public DSICarKombiListenerImpl(DSIManager dSIManager) {
        super(dSIManager, (short)51, 0);
    }

    public DSICarKombiListenerImpl(DSIManager dSIManager, int n) {
        super(dSIManager, (short)51, n);
    }

    public void addListener(DSIListener dSIListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dSIListener);
    }

    public void updateSIAServiceData(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSIAServiceData(...)");
        }
        SServiceInformationImpl sServiceInformationImpl = new SServiceInformationImpl();
        sServiceInformationImpl.decodePayload(dSIStream);
        SServiceInformationImpl sServiceInformationImpl2 = sServiceInformationImpl;
        int n = dSIStream.getElementInt();
        DSICarKombiListener dSICarKombiListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarKombiListener = (DSICarKombiListener)iterator.next();
            try {
                if (!(null == dSICarKombiListener || !this.isSetNotification(dSICarKombiListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener.updateSIAServiceData(sServiceInformationImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSIAServiceData' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSIAServiceData' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSIAServiceData' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSIAServiceData!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarKombiListener dSICarKombiListener2 = dSICarKombiListener;
                if (null != dSICarKombiListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener2.asyncException(8101, "class cast exception in installed listeners of DSICarKombiListener!", 0);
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

    public void updateSIAOilInspection(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSIAOilInspection(...)");
        }
        SOilInspectionServiceImpl sOilInspectionServiceImpl = new SOilInspectionServiceImpl();
        sOilInspectionServiceImpl.decodePayload(dSIStream);
        SOilInspectionServiceImpl sOilInspectionServiceImpl2 = sOilInspectionServiceImpl;
        int n = dSIStream.getElementInt();
        DSICarKombiListener dSICarKombiListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarKombiListener = (DSICarKombiListener)iterator.next();
            try {
                if (!(null == dSICarKombiListener || !this.isSetNotification(dSICarKombiListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener.updateSIAOilInspection(sOilInspectionServiceImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSIAOilInspection' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSIAOilInspection' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSIAOilInspection' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSIAOilInspection!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarKombiListener dSICarKombiListener2 = dSICarKombiListener;
                if (null != dSICarKombiListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener2.asyncException(8101, "class cast exception in installed listeners of DSICarKombiListener!", 0);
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

    public void updateClockDate(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateClockDate(...)");
        }
        SClockDateImpl sClockDateImpl = new SClockDateImpl();
        sClockDateImpl.decodePayload(dSIStream);
        SClockDateImpl sClockDateImpl2 = sClockDateImpl;
        int n = dSIStream.getElementInt();
        DSICarKombiListener dSICarKombiListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarKombiListener = (DSICarKombiListener)iterator.next();
            try {
                if (!(null == dSICarKombiListener || !this.isSetNotification(dSICarKombiListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener.updateClockDate(sClockDateImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateClockDate' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateClockDate' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateClockDate' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateClockDate!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarKombiListener dSICarKombiListener2 = dSICarKombiListener;
                if (null != dSICarKombiListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener2.asyncException(8101, "class cast exception in installed listeners of DSICarKombiListener!", 0);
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

    public void updateClockTime(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateClockTime(...)");
        }
        SClockTimeImpl sClockTimeImpl = new SClockTimeImpl();
        sClockTimeImpl.decodePayload(dSIStream);
        SClockTimeImpl sClockTimeImpl2 = sClockTimeImpl;
        int n = dSIStream.getElementInt();
        DSICarKombiListener dSICarKombiListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarKombiListener = (DSICarKombiListener)iterator.next();
            try {
                if (!(null == dSICarKombiListener || !this.isSetNotification(dSICarKombiListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener.updateClockTime(sClockTimeImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateClockTime' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateClockTime' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateClockTime' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateClockTime!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarKombiListener dSICarKombiListener2 = dSICarKombiListener;
                if (null != dSICarKombiListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener2.asyncException(8101, "class cast exception in installed listeners of DSICarKombiListener!", 0);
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

    public void updateClockSource(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateClockSource(...)");
        }
        SClockModusImpl sClockModusImpl = new SClockModusImpl();
        sClockModusImpl.decodePayload(dSIStream);
        SClockModusImpl sClockModusImpl2 = sClockModusImpl;
        int n = dSIStream.getElementInt();
        DSICarKombiListener dSICarKombiListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarKombiListener = (DSICarKombiListener)iterator.next();
            try {
                if (!(null == dSICarKombiListener || !this.isSetNotification(dSICarKombiListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener.updateClockSource(sClockModusImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateClockSource' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateClockSource' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateClockSource' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateClockSource!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarKombiListener dSICarKombiListener2 = dSICarKombiListener;
                if (null != dSICarKombiListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener2.asyncException(8101, "class cast exception in installed listeners of DSICarKombiListener!", 0);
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

    public void updateBCDisplay(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateBCDisplay(...)");
        }
        SBordComputerDisplayDataImpl sBordComputerDisplayDataImpl = new SBordComputerDisplayDataImpl();
        sBordComputerDisplayDataImpl.decodePayload(dSIStream);
        SBordComputerDisplayDataImpl sBordComputerDisplayDataImpl2 = sBordComputerDisplayDataImpl;
        int n = dSIStream.getElementInt();
        DSICarKombiListener dSICarKombiListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarKombiListener = (DSICarKombiListener)iterator.next();
            try {
                if (!(null == dSICarKombiListener || !this.isSetNotification(dSICarKombiListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener.updateBCDisplay(sBordComputerDisplayDataImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateBCDisplay' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateBCDisplay' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateBCDisplay' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateBCDisplay!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarKombiListener dSICarKombiListener2 = dSICarKombiListener;
                if (null != dSICarKombiListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener2.asyncException(8101, "class cast exception in installed listeners of DSICarKombiListener!", 0);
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

    public void updateBCWarningVelocity(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateBCWarningVelocity(...)");
        }
        SBCWarningSpeedImpl sBCWarningSpeedImpl = new SBCWarningSpeedImpl();
        sBCWarningSpeedImpl.decodePayload(dSIStream);
        SBCWarningSpeedImpl sBCWarningSpeedImpl2 = sBCWarningSpeedImpl;
        int n = dSIStream.getElementInt();
        DSICarKombiListener dSICarKombiListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarKombiListener = (DSICarKombiListener)iterator.next();
            try {
                if (!(null == dSICarKombiListener || !this.isSetNotification(dSICarKombiListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener.updateBCWarningVelocity(sBCWarningSpeedImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateBCWarningVelocity' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateBCWarningVelocity' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateBCWarningVelocity' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateBCWarningVelocity!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarKombiListener dSICarKombiListener2 = dSICarKombiListener;
                if (null != dSICarKombiListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener2.asyncException(8101, "class cast exception in installed listeners of DSICarKombiListener!", 0);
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

    public void updateShiftUpIndicationStatus(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateShiftUpIndicationStatus(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarKombiListener dSICarKombiListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarKombiListener = (DSICarKombiListener)iterator.next();
            try {
                if (!(null == dSICarKombiListener || !this.isSetNotification(dSICarKombiListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener.updateShiftUpIndicationStatus(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateShiftUpIndicationStatus' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateShiftUpIndicationStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateShiftUpIndicationStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateShiftUpIndicationStatus!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarKombiListener dSICarKombiListener2 = dSICarKombiListener;
                if (null != dSICarKombiListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener2.asyncException(8101, "class cast exception in installed listeners of DSICarKombiListener!", 0);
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

    public void updateLanguage(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateLanguage(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarKombiListener dSICarKombiListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarKombiListener = (DSICarKombiListener)iterator.next();
            try {
                if (!(null == dSICarKombiListener || !this.isSetNotification(dSICarKombiListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener.updateLanguage(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateLanguage' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateLanguage' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateLanguage' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateLanguage!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarKombiListener dSICarKombiListener2 = dSICarKombiListener;
                if (null != dSICarKombiListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener2.asyncException(8101, "class cast exception in installed listeners of DSICarKombiListener!", 0);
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

    public void updateTemperatureUnit(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateTemperatureUnit(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarKombiListener dSICarKombiListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarKombiListener = (DSICarKombiListener)iterator.next();
            try {
                if (!(null == dSICarKombiListener || !this.isSetNotification(dSICarKombiListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener.updateTemperatureUnit(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateTemperatureUnit' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateTemperatureUnit' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateTemperatureUnit' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateTemperatureUnit!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarKombiListener dSICarKombiListener2 = dSICarKombiListener;
                if (null != dSICarKombiListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener2.asyncException(8101, "class cast exception in installed listeners of DSICarKombiListener!", 0);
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

    public void updateDistanceUnit(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateDistanceUnit(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarKombiListener dSICarKombiListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarKombiListener = (DSICarKombiListener)iterator.next();
            try {
                if (!(null == dSICarKombiListener || !this.isSetNotification(dSICarKombiListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener.updateDistanceUnit(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDistanceUnit' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDistanceUnit' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDistanceUnit' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDistanceUnit!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarKombiListener dSICarKombiListener2 = dSICarKombiListener;
                if (null != dSICarKombiListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener2.asyncException(8101, "class cast exception in installed listeners of DSICarKombiListener!", 0);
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

    public void updateDistanceSpeedUnit(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateDistanceSpeedUnit(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarKombiListener dSICarKombiListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarKombiListener = (DSICarKombiListener)iterator.next();
            try {
                if (!(null == dSICarKombiListener || !this.isSetNotification(dSICarKombiListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener.updateDistanceSpeedUnit(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDistanceSpeedUnit' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDistanceSpeedUnit' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDistanceSpeedUnit' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDistanceSpeedUnit!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarKombiListener dSICarKombiListener2 = dSICarKombiListener;
                if (null != dSICarKombiListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener2.asyncException(8101, "class cast exception in installed listeners of DSICarKombiListener!", 0);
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

    public void updatePressureUnit(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updatePressureUnit(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarKombiListener dSICarKombiListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarKombiListener = (DSICarKombiListener)iterator.next();
            try {
                if (!(null == dSICarKombiListener || !this.isSetNotification(dSICarKombiListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener.updatePressureUnit(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updatePressureUnit' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updatePressureUnit' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updatePressureUnit' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updatePressureUnit!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarKombiListener dSICarKombiListener2 = dSICarKombiListener;
                if (null != dSICarKombiListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener2.asyncException(8101, "class cast exception in installed listeners of DSICarKombiListener!", 0);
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

    public void updateVolumeUnit(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateVolumeUnit(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarKombiListener dSICarKombiListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarKombiListener = (DSICarKombiListener)iterator.next();
            try {
                if (!(null == dSICarKombiListener || !this.isSetNotification(dSICarKombiListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener.updateVolumeUnit(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateVolumeUnit' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateVolumeUnit' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateVolumeUnit' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateVolumeUnit!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarKombiListener dSICarKombiListener2 = dSICarKombiListener;
                if (null != dSICarKombiListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener2.asyncException(8101, "class cast exception in installed listeners of DSICarKombiListener!", 0);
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

    public void updateConsumptionUnit(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateConsumptionUnit(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarKombiListener dSICarKombiListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarKombiListener = (DSICarKombiListener)iterator.next();
            try {
                if (!(null == dSICarKombiListener || !this.isSetNotification(dSICarKombiListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener.updateConsumptionUnit(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateConsumptionUnit' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateConsumptionUnit' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateConsumptionUnit' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateConsumptionUnit!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarKombiListener dSICarKombiListener2 = dSICarKombiListener;
                if (null != dSICarKombiListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener2.asyncException(8101, "class cast exception in installed listeners of DSICarKombiListener!", 0);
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

    public void updateClockFormat(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateClockFormat(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarKombiListener dSICarKombiListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarKombiListener = (DSICarKombiListener)iterator.next();
            try {
                if (!(null == dSICarKombiListener || !this.isSetNotification(dSICarKombiListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener.updateClockFormat(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateClockFormat' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateClockFormat' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateClockFormat' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateClockFormat!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarKombiListener dSICarKombiListener2 = dSICarKombiListener;
                if (null != dSICarKombiListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener2.asyncException(8101, "class cast exception in installed listeners of DSICarKombiListener!", 0);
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

    public void updateDateFormat(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateDateFormat(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarKombiListener dSICarKombiListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarKombiListener = (DSICarKombiListener)iterator.next();
            try {
                if (!(null == dSICarKombiListener || !this.isSetNotification(dSICarKombiListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener.updateDateFormat(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDateFormat' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDateFormat' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDateFormat' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDateFormat!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarKombiListener dSICarKombiListener2 = dSICarKombiListener;
                if (null != dSICarKombiListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener2.asyncException(8101, "class cast exception in installed listeners of DSICarKombiListener!", 0);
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

    public void updateBCCapabilities(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateBCCapabilities(...)");
        }
        SBCCapabilitiesImpl sBCCapabilitiesImpl = new SBCCapabilitiesImpl();
        sBCCapabilitiesImpl.decodePayload(dSIStream);
        SBCCapabilitiesImpl sBCCapabilitiesImpl2 = sBCCapabilitiesImpl;
        int n = dSIStream.getElementInt();
        DSICarKombiListener dSICarKombiListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarKombiListener = (DSICarKombiListener)iterator.next();
            try {
                if (!(null == dSICarKombiListener || !this.isSetNotification(dSICarKombiListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener.updateBCCapabilities(sBCCapabilitiesImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateBCCapabilities' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateBCCapabilities' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateBCCapabilities' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateBCCapabilities!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarKombiListener dSICarKombiListener2 = dSICarKombiListener;
                if (null != dSICarKombiListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener2.asyncException(8101, "class cast exception in installed listeners of DSICarKombiListener!", 0);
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

    public void updateSIACapabilities(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSIACapabilities(...)");
        }
        SSIACapabilitiesImpl sSIACapabilitiesImpl = new SSIACapabilitiesImpl();
        sSIACapabilitiesImpl.decodePayload(dSIStream);
        SSIACapabilitiesImpl sSIACapabilitiesImpl2 = sSIACapabilitiesImpl;
        int n = dSIStream.getElementInt();
        DSICarKombiListener dSICarKombiListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarKombiListener = (DSICarKombiListener)iterator.next();
            try {
                if (!(null == dSICarKombiListener || !this.isSetNotification(dSICarKombiListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener.updateSIACapabilities(sSIACapabilitiesImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSIACapabilities' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSIACapabilities' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSIACapabilities' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSIACapabilities!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarKombiListener dSICarKombiListener2 = dSICarKombiListener;
                if (null != dSICarKombiListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener2.asyncException(8101, "class cast exception in installed listeners of DSICarKombiListener!", 0);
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

    public void updateSettingsCapabilites(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSettingsCapabilites(...)");
        }
        SSettingsCapabilitiesImpl sSettingsCapabilitiesImpl = new SSettingsCapabilitiesImpl();
        sSettingsCapabilitiesImpl.decodePayload(dSIStream);
        SSettingsCapabilitiesImpl sSettingsCapabilitiesImpl2 = sSettingsCapabilitiesImpl;
        int n = dSIStream.getElementInt();
        DSICarKombiListener dSICarKombiListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarKombiListener = (DSICarKombiListener)iterator.next();
            try {
                if (!(null == dSICarKombiListener || !this.isSetNotification(dSICarKombiListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener.updateSettingsCapabilites(sSettingsCapabilitiesImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSettingsCapabilites' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSettingsCapabilites' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSettingsCapabilites' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSettingsCapabilites!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarKombiListener dSICarKombiListener2 = dSICarKombiListener;
                if (null != dSICarKombiListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener2.asyncException(8101, "class cast exception in installed listeners of DSICarKombiListener!", 0);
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

    public void updateBCDisplayMenueCapabilities(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateBCDisplayMenueCapabilities(...)");
        }
        SBCMenueDisplayCapabilitiesImpl sBCMenueDisplayCapabilitiesImpl = new SBCMenueDisplayCapabilitiesImpl();
        sBCMenueDisplayCapabilitiesImpl.decodePayload(dSIStream);
        SBCMenueDisplayCapabilitiesImpl sBCMenueDisplayCapabilitiesImpl2 = sBCMenueDisplayCapabilitiesImpl;
        int n = dSIStream.getElementInt();
        DSICarKombiListener dSICarKombiListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarKombiListener = (DSICarKombiListener)iterator.next();
            try {
                if (!(null == dSICarKombiListener || !this.isSetNotification(dSICarKombiListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener.updateBCDisplayMenueCapabilities(sBCMenueDisplayCapabilitiesImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateBCDisplayMenueCapabilities' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateBCDisplayMenueCapabilities' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateBCDisplayMenueCapabilities' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateBCDisplayMenueCapabilities!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarKombiListener dSICarKombiListener2 = dSICarKombiListener;
                if (null != dSICarKombiListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener2.asyncException(8101, "class cast exception in installed listeners of DSICarKombiListener!", 0);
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

    public void updateBCLangauge(DSIStream dSIStream) throws IOException {
        String string;
        if (this.isDebugLevel()) {
            this.DBG("calling updateBCLangauge(...)");
        }
        String string2 = string = dSIStream.getElementString();
        int n = dSIStream.getElementInt();
        DSICarKombiListener dSICarKombiListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarKombiListener = (DSICarKombiListener)iterator.next();
            try {
                if (!(null == dSICarKombiListener || !this.isSetNotification(dSICarKombiListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener.updateBCLangauge(string2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateBCLangauge' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateBCLangauge' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateBCLangauge' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateBCLangauge!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarKombiListener dSICarKombiListener2 = dSICarKombiListener;
                if (null != dSICarKombiListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener2.asyncException(8101, "class cast exception in installed listeners of DSICarKombiListener!", 0);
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

    public void updateClockDateByUserIsChanged(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateClockDateByUserIsChanged(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarKombiListener dSICarKombiListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarKombiListener = (DSICarKombiListener)iterator.next();
            try {
                if (!(null == dSICarKombiListener || !this.isSetNotification(dSICarKombiListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener.updateClockDateByUserIsChanged(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateClockDateByUserIsChanged' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateClockDateByUserIsChanged' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateClockDateByUserIsChanged' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateClockDateByUserIsChanged!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarKombiListener dSICarKombiListener2 = dSICarKombiListener;
                if (null != dSICarKombiListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarKombiListener2.asyncException(8101, "class cast exception in installed listeners of DSICarKombiListener!", 0);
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
                    this.updateSIAServiceData(dSIStream);
                    break;
                }
                case 2: {
                    this.updateSIAOilInspection(dSIStream);
                    break;
                }
                case 3: {
                    this.updateClockDate(dSIStream);
                    break;
                }
                case 4: {
                    this.updateClockTime(dSIStream);
                    break;
                }
                case 5: {
                    this.updateClockSource(dSIStream);
                    break;
                }
                case 6: {
                    this.updateBCDisplay(dSIStream);
                    break;
                }
                case 7: {
                    this.updateBCWarningVelocity(dSIStream);
                    break;
                }
                case 8: {
                    this.updateShiftUpIndicationStatus(dSIStream);
                    break;
                }
                case 9: {
                    this.updateLanguage(dSIStream);
                    break;
                }
                case 10: {
                    this.updateTemperatureUnit(dSIStream);
                    break;
                }
                case 11: {
                    this.updateDistanceUnit(dSIStream);
                    break;
                }
                case 12: {
                    this.updateDistanceSpeedUnit(dSIStream);
                    break;
                }
                case 13: {
                    this.updatePressureUnit(dSIStream);
                    break;
                }
                case 14: {
                    this.updateVolumeUnit(dSIStream);
                    break;
                }
                case 15: {
                    this.updateConsumptionUnit(dSIStream);
                    break;
                }
                case 16: {
                    this.updateClockFormat(dSIStream);
                    break;
                }
                case 17: {
                    this.updateDateFormat(dSIStream);
                    break;
                }
                case 18: {
                    this.updateBCCapabilities(dSIStream);
                    break;
                }
                case 19: {
                    this.updateSIACapabilities(dSIStream);
                    break;
                }
                case 20: {
                    this.updateSettingsCapabilites(dSIStream);
                    break;
                }
                case 21: {
                    this.updateBCDisplayMenueCapabilities(dSIStream);
                    break;
                }
                case 22: {
                    this.updateBCLangauge(dSIStream);
                    break;
                }
                case 23: {
                    this.updateClockDateByUserIsChanged(dSIStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSICarKombi listener error : unhandled notification type " + String.valueOf(dSIStream.getSubType()));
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


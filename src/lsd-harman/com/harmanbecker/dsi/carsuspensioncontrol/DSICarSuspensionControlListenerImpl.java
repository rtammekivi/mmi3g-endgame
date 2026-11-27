/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.carsuspensioncontrol;

import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.carsuspensioncontrol.AirSuspensionCapabilitiesImpl;
import com.harmanbecker.dsi.carsuspensioncontrol.CharismaCapabilitiesImpl;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.carsuspensioncontrol.DSICarSuspensionControlListener;

public class DSICarSuspensionControlListenerImpl
extends DSIListenerImpl {
    public DSICarSuspensionControlListenerImpl(DSIManager dSIManager) {
        super(dSIManager, (short)33, 0);
    }

    public DSICarSuspensionControlListenerImpl(DSIManager dSIManager, int n) {
        super(dSIManager, (short)33, n);
    }

    public void addListener(DSIListener dSIListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dSIListener);
    }

    public void updateCharismaCapabilities(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateCharismaCapabilities(...)");
        }
        CharismaCapabilitiesImpl charismaCapabilitiesImpl = new CharismaCapabilitiesImpl();
        charismaCapabilitiesImpl.decodePayload(dSIStream);
        CharismaCapabilitiesImpl charismaCapabilitiesImpl2 = charismaCapabilitiesImpl;
        int n = dSIStream.getElementInt();
        DSICarSuspensionControlListener dSICarSuspensionControlListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarSuspensionControlListener = (DSICarSuspensionControlListener)iterator.next();
            try {
                if (!(null == dSICarSuspensionControlListener || !this.isSetNotification(dSICarSuspensionControlListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener.updateCharismaCapabilities(charismaCapabilitiesImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateCharismaCapabilities' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateCharismaCapabilities' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCharismaCapabilities' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateCharismaCapabilities!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarSuspensionControlListener dSICarSuspensionControlListener2 = dSICarSuspensionControlListener;
                if (null != dSICarSuspensionControlListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener2.asyncException(8101, "class cast exception in installed listeners of DSICarSuspensionControlListener!", 0);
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

    public void updateCharismaDriveConcept(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateCharismaDriveConcept(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarSuspensionControlListener dSICarSuspensionControlListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarSuspensionControlListener = (DSICarSuspensionControlListener)iterator.next();
            try {
                if (!(null == dSICarSuspensionControlListener || !this.isSetNotification(dSICarSuspensionControlListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener.updateCharismaDriveConcept(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateCharismaDriveConcept' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateCharismaDriveConcept' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCharismaDriveConcept' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateCharismaDriveConcept!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarSuspensionControlListener dSICarSuspensionControlListener2 = dSICarSuspensionControlListener;
                if (null != dSICarSuspensionControlListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener2.asyncException(8101, "class cast exception in installed listeners of DSICarSuspensionControlListener!", 0);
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

    public void updateCharismaSteering(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateCharismaSteering(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarSuspensionControlListener dSICarSuspensionControlListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarSuspensionControlListener = (DSICarSuspensionControlListener)iterator.next();
            try {
                if (!(null == dSICarSuspensionControlListener || !this.isSetNotification(dSICarSuspensionControlListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener.updateCharismaSteering(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateCharismaSteering' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateCharismaSteering' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCharismaSteering' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateCharismaSteering!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarSuspensionControlListener dSICarSuspensionControlListener2 = dSICarSuspensionControlListener;
                if (null != dSICarSuspensionControlListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener2.asyncException(8101, "class cast exception in installed listeners of DSICarSuspensionControlListener!", 0);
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

    public void updateCharismaSuspensionControl(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateCharismaSuspensionControl(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarSuspensionControlListener dSICarSuspensionControlListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarSuspensionControlListener = (DSICarSuspensionControlListener)iterator.next();
            try {
                if (!(null == dSICarSuspensionControlListener || !this.isSetNotification(dSICarSuspensionControlListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener.updateCharismaSuspensionControl(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateCharismaSuspensionControl' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateCharismaSuspensionControl' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCharismaSuspensionControl' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateCharismaSuspensionControl!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarSuspensionControlListener dSICarSuspensionControlListener2 = dSICarSuspensionControlListener;
                if (null != dSICarSuspensionControlListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener2.asyncException(8101, "class cast exception in installed listeners of DSICarSuspensionControlListener!", 0);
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

    public void updateCharismaQuattroSport(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateCharismaQuattroSport(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarSuspensionControlListener dSICarSuspensionControlListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarSuspensionControlListener = (DSICarSuspensionControlListener)iterator.next();
            try {
                if (!(null == dSICarSuspensionControlListener || !this.isSetNotification(dSICarSuspensionControlListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener.updateCharismaQuattroSport(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateCharismaQuattroSport' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateCharismaQuattroSport' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCharismaQuattroSport' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateCharismaQuattroSport!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarSuspensionControlListener dSICarSuspensionControlListener2 = dSICarSuspensionControlListener;
                if (null != dSICarSuspensionControlListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener2.asyncException(8101, "class cast exception in installed listeners of DSICarSuspensionControlListener!", 0);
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

    public void updateCharismaActiveProfile(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateCharismaActiveProfile(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarSuspensionControlListener dSICarSuspensionControlListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarSuspensionControlListener = (DSICarSuspensionControlListener)iterator.next();
            try {
                if (!(null == dSICarSuspensionControlListener || !this.isSetNotification(dSICarSuspensionControlListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener.updateCharismaActiveProfile(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateCharismaActiveProfile' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateCharismaActiveProfile' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCharismaActiveProfile' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateCharismaActiveProfile!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarSuspensionControlListener dSICarSuspensionControlListener2 = dSICarSuspensionControlListener;
                if (null != dSICarSuspensionControlListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener2.asyncException(8101, "class cast exception in installed listeners of DSICarSuspensionControlListener!", 0);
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

    public void updateCharismaAmbienceLight(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateCharismaAmbienceLight(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarSuspensionControlListener dSICarSuspensionControlListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarSuspensionControlListener = (DSICarSuspensionControlListener)iterator.next();
            try {
                if (!(null == dSICarSuspensionControlListener || !this.isSetNotification(dSICarSuspensionControlListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener.updateCharismaAmbienceLight(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateCharismaAmbienceLight' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateCharismaAmbienceLight' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCharismaAmbienceLight' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateCharismaAmbienceLight!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarSuspensionControlListener dSICarSuspensionControlListener2 = dSICarSuspensionControlListener;
                if (null != dSICarSuspensionControlListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener2.asyncException(8101, "class cast exception in installed listeners of DSICarSuspensionControlListener!", 0);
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

    public void updateCharismaActiveSeat(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateCharismaActiveSeat(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarSuspensionControlListener dSICarSuspensionControlListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarSuspensionControlListener = (DSICarSuspensionControlListener)iterator.next();
            try {
                if (!(null == dSICarSuspensionControlListener || !this.isSetNotification(dSICarSuspensionControlListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener.updateCharismaActiveSeat(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateCharismaActiveSeat' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateCharismaActiveSeat' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCharismaActiveSeat' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateCharismaActiveSeat!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarSuspensionControlListener dSICarSuspensionControlListener2 = dSICarSuspensionControlListener;
                if (null != dSICarSuspensionControlListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener2.asyncException(8101, "class cast exception in installed listeners of DSICarSuspensionControlListener!", 0);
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

    public void updateCharismaSteeringLight(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateCharismaSteeringLight(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarSuspensionControlListener dSICarSuspensionControlListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarSuspensionControlListener = (DSICarSuspensionControlListener)iterator.next();
            try {
                if (!(null == dSICarSuspensionControlListener || !this.isSetNotification(dSICarSuspensionControlListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener.updateCharismaSteeringLight(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateCharismaSteeringLight' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateCharismaSteeringLight' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCharismaSteeringLight' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateCharismaSteeringLight!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarSuspensionControlListener dSICarSuspensionControlListener2 = dSICarSuspensionControlListener;
                if (null != dSICarSuspensionControlListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener2.asyncException(8101, "class cast exception in installed listeners of DSICarSuspensionControlListener!", 0);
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

    public void updateCharismaSound(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateCharismaSound(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarSuspensionControlListener dSICarSuspensionControlListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarSuspensionControlListener = (DSICarSuspensionControlListener)iterator.next();
            try {
                if (!(null == dSICarSuspensionControlListener || !this.isSetNotification(dSICarSuspensionControlListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener.updateCharismaSound(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateCharismaSound' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateCharismaSound' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCharismaSound' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateCharismaSound!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarSuspensionControlListener dSICarSuspensionControlListener2 = dSICarSuspensionControlListener;
                if (null != dSICarSuspensionControlListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener2.asyncException(8101, "class cast exception in installed listeners of DSICarSuspensionControlListener!", 0);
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

    public void updateCharismaBeltPretensioner(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateCharismaBeltPretensioner(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarSuspensionControlListener dSICarSuspensionControlListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarSuspensionControlListener = (DSICarSuspensionControlListener)iterator.next();
            try {
                if (!(null == dSICarSuspensionControlListener || !this.isSetNotification(dSICarSuspensionControlListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener.updateCharismaBeltPretensioner(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateCharismaBeltPretensioner' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateCharismaBeltPretensioner' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCharismaBeltPretensioner' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateCharismaBeltPretensioner!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarSuspensionControlListener dSICarSuspensionControlListener2 = dSICarSuspensionControlListener;
                if (null != dSICarSuspensionControlListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener2.asyncException(8101, "class cast exception in installed listeners of DSICarSuspensionControlListener!", 0);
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

    public void updateCharismaACC(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateCharismaACC(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarSuspensionControlListener dSICarSuspensionControlListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarSuspensionControlListener = (DSICarSuspensionControlListener)iterator.next();
            try {
                if (!(null == dSICarSuspensionControlListener || !this.isSetNotification(dSICarSuspensionControlListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener.updateCharismaACC(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateCharismaACC' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateCharismaACC' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCharismaACC' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateCharismaACC!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarSuspensionControlListener dSICarSuspensionControlListener2 = dSICarSuspensionControlListener;
                if (null != dSICarSuspensionControlListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener2.asyncException(8101, "class cast exception in installed listeners of DSICarSuspensionControlListener!", 0);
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

    public void updateAirSuspensionCapabilities(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateAirSuspensionCapabilities(...)");
        }
        AirSuspensionCapabilitiesImpl airSuspensionCapabilitiesImpl = new AirSuspensionCapabilitiesImpl();
        airSuspensionCapabilitiesImpl.decodePayload(dSIStream);
        AirSuspensionCapabilitiesImpl airSuspensionCapabilitiesImpl2 = airSuspensionCapabilitiesImpl;
        int n = dSIStream.getElementInt();
        DSICarSuspensionControlListener dSICarSuspensionControlListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarSuspensionControlListener = (DSICarSuspensionControlListener)iterator.next();
            try {
                if (!(null == dSICarSuspensionControlListener || !this.isSetNotification(dSICarSuspensionControlListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener.updateAirSuspensionCapabilities(airSuspensionCapabilitiesImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAirSuspensionCapabilities' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAirSuspensionCapabilities' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAirSuspensionCapabilities' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAirSuspensionCapabilities!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarSuspensionControlListener dSICarSuspensionControlListener2 = dSICarSuspensionControlListener;
                if (null != dSICarSuspensionControlListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener2.asyncException(8101, "class cast exception in installed listeners of DSICarSuspensionControlListener!", 0);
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

    public void updateAirSuspensionActiveProfile(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateAirSuspensionActiveProfile(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarSuspensionControlListener dSICarSuspensionControlListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarSuspensionControlListener = (DSICarSuspensionControlListener)iterator.next();
            try {
                if (!(null == dSICarSuspensionControlListener || !this.isSetNotification(dSICarSuspensionControlListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener.updateAirSuspensionActiveProfile(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAirSuspensionActiveProfile' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAirSuspensionActiveProfile' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAirSuspensionActiveProfile' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAirSuspensionActiveProfile!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarSuspensionControlListener dSICarSuspensionControlListener2 = dSICarSuspensionControlListener;
                if (null != dSICarSuspensionControlListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener2.asyncException(8101, "class cast exception in installed listeners of DSICarSuspensionControlListener!", 0);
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

    public void updateAirSuspensionActualNiveau(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateAirSuspensionActualNiveau(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarSuspensionControlListener dSICarSuspensionControlListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarSuspensionControlListener = (DSICarSuspensionControlListener)iterator.next();
            try {
                if (!(null == dSICarSuspensionControlListener || !this.isSetNotification(dSICarSuspensionControlListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener.updateAirSuspensionActualNiveau(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAirSuspensionActualNiveau' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAirSuspensionActualNiveau' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAirSuspensionActualNiveau' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAirSuspensionActualNiveau!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarSuspensionControlListener dSICarSuspensionControlListener2 = dSICarSuspensionControlListener;
                if (null != dSICarSuspensionControlListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener2.asyncException(8101, "class cast exception in installed listeners of DSICarSuspensionControlListener!", 0);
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

    public void updateAirSuspensionTargetNiveau(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateAirSuspensionTargetNiveau(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSICarSuspensionControlListener dSICarSuspensionControlListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarSuspensionControlListener = (DSICarSuspensionControlListener)iterator.next();
            try {
                if (!(null == dSICarSuspensionControlListener || !this.isSetNotification(dSICarSuspensionControlListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener.updateAirSuspensionTargetNiveau(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAirSuspensionTargetNiveau' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAirSuspensionTargetNiveau' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAirSuspensionTargetNiveau' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAirSuspensionTargetNiveau!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarSuspensionControlListener dSICarSuspensionControlListener2 = dSICarSuspensionControlListener;
                if (null != dSICarSuspensionControlListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener2.asyncException(8101, "class cast exception in installed listeners of DSICarSuspensionControlListener!", 0);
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

    public void updateAirSuspensionLiftVehicle(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateAirSuspensionLiftVehicle(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarSuspensionControlListener dSICarSuspensionControlListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarSuspensionControlListener = (DSICarSuspensionControlListener)iterator.next();
            try {
                if (!(null == dSICarSuspensionControlListener || !this.isSetNotification(dSICarSuspensionControlListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener.updateAirSuspensionLiftVehicle(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAirSuspensionLiftVehicle' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAirSuspensionLiftVehicle' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAirSuspensionLiftVehicle' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAirSuspensionLiftVehicle!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarSuspensionControlListener dSICarSuspensionControlListener2 = dSICarSuspensionControlListener;
                if (null != dSICarSuspensionControlListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener2.asyncException(8101, "class cast exception in installed listeners of DSICarSuspensionControlListener!", 0);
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

    public void updateAirSuspensionSinkVehicle(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateAirSuspensionSinkVehicle(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarSuspensionControlListener dSICarSuspensionControlListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarSuspensionControlListener = (DSICarSuspensionControlListener)iterator.next();
            try {
                if (!(null == dSICarSuspensionControlListener || !this.isSetNotification(dSICarSuspensionControlListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener.updateAirSuspensionSinkVehicle(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAirSuspensionSinkVehicle' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAirSuspensionSinkVehicle' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAirSuspensionSinkVehicle' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAirSuspensionSinkVehicle!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarSuspensionControlListener dSICarSuspensionControlListener2 = dSICarSuspensionControlListener;
                if (null != dSICarSuspensionControlListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener2.asyncException(8101, "class cast exception in installed listeners of DSICarSuspensionControlListener!", 0);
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

    public void updateAirSuspensionLoadingMode(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateAirSuspensionLoadingMode(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarSuspensionControlListener dSICarSuspensionControlListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarSuspensionControlListener = (DSICarSuspensionControlListener)iterator.next();
            try {
                if (!(null == dSICarSuspensionControlListener || !this.isSetNotification(dSICarSuspensionControlListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener.updateAirSuspensionLoadingMode(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAirSuspensionLoadingMode' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAirSuspensionLoadingMode' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAirSuspensionLoadingMode' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAirSuspensionLoadingMode!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarSuspensionControlListener dSICarSuspensionControlListener2 = dSICarSuspensionControlListener;
                if (null != dSICarSuspensionControlListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener2.asyncException(8101, "class cast exception in installed listeners of DSICarSuspensionControlListener!", 0);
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

    public void updateAirSuspensionTrailerMode(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateAirSuspensionTrailerMode(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarSuspensionControlListener dSICarSuspensionControlListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarSuspensionControlListener = (DSICarSuspensionControlListener)iterator.next();
            try {
                if (!(null == dSICarSuspensionControlListener || !this.isSetNotification(dSICarSuspensionControlListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener.updateAirSuspensionTrailerMode(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAirSuspensionTrailerMode' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAirSuspensionTrailerMode' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAirSuspensionTrailerMode' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAirSuspensionTrailerMode!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarSuspensionControlListener dSICarSuspensionControlListener2 = dSICarSuspensionControlListener;
                if (null != dSICarSuspensionControlListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener2.asyncException(8101, "class cast exception in installed listeners of DSICarSuspensionControlListener!", 0);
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

    public void updateAirSuspensionCarJackMode(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateAirSuspensionCarJackMode(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSICarSuspensionControlListener dSICarSuspensionControlListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSICarSuspensionControlListener = (DSICarSuspensionControlListener)iterator.next();
            try {
                if (!(null == dSICarSuspensionControlListener || !this.isSetNotification(dSICarSuspensionControlListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener.updateAirSuspensionCarJackMode(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAirSuspensionCarJackMode' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAirSuspensionCarJackMode' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAirSuspensionCarJackMode' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAirSuspensionCarJackMode!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSICarSuspensionControlListener dSICarSuspensionControlListener2 = dSICarSuspensionControlListener;
                if (null != dSICarSuspensionControlListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSICarSuspensionControlListener2.asyncException(8101, "class cast exception in installed listeners of DSICarSuspensionControlListener!", 0);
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
                    this.updateCharismaCapabilities(dSIStream);
                    break;
                }
                case 2: {
                    this.updateCharismaDriveConcept(dSIStream);
                    break;
                }
                case 3: {
                    this.updateCharismaSteering(dSIStream);
                    break;
                }
                case 4: {
                    this.updateCharismaSuspensionControl(dSIStream);
                    break;
                }
                case 5: {
                    this.updateCharismaQuattroSport(dSIStream);
                    break;
                }
                case 6: {
                    this.updateCharismaActiveProfile(dSIStream);
                    break;
                }
                case 7: {
                    this.updateCharismaAmbienceLight(dSIStream);
                    break;
                }
                case 8: {
                    this.updateCharismaActiveSeat(dSIStream);
                    break;
                }
                case 9: {
                    this.updateCharismaSteeringLight(dSIStream);
                    break;
                }
                case 10: {
                    this.updateCharismaSound(dSIStream);
                    break;
                }
                case 11: {
                    this.updateCharismaBeltPretensioner(dSIStream);
                    break;
                }
                case 12: {
                    this.updateCharismaACC(dSIStream);
                    break;
                }
                case 13: {
                    this.updateAirSuspensionCapabilities(dSIStream);
                    break;
                }
                case 14: {
                    this.updateAirSuspensionActiveProfile(dSIStream);
                    break;
                }
                case 15: {
                    this.updateAirSuspensionActualNiveau(dSIStream);
                    break;
                }
                case 16: {
                    this.updateAirSuspensionTargetNiveau(dSIStream);
                    break;
                }
                case 17: {
                    this.updateAirSuspensionLiftVehicle(dSIStream);
                    break;
                }
                case 18: {
                    this.updateAirSuspensionSinkVehicle(dSIStream);
                    break;
                }
                case 19: {
                    this.updateAirSuspensionLoadingMode(dSIStream);
                    break;
                }
                case 20: {
                    this.updateAirSuspensionTrailerMode(dSIStream);
                    break;
                }
                case 21: {
                    this.updateAirSuspensionCarJackMode(dSIStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSICarSuspensionControl listener error : unhandled notification type " + String.valueOf(dSIStream.getSubType()));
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


/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.sound;

import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.sound.AmplifierInfoImpl;
import com.harmanbecker.dsi.sound.BalanceInfoImpl;
import com.harmanbecker.dsi.sound.BassInfoImpl;
import com.harmanbecker.dsi.sound.DynSoundControlInfoImpl;
import com.harmanbecker.dsi.sound.FaderInfoImpl;
import com.harmanbecker.dsi.sound.InputGainOffsetInfoImpl;
import com.harmanbecker.dsi.sound.LowerEntInfoImpl;
import com.harmanbecker.dsi.sound.RangeInfoImpl;
import com.harmanbecker.dsi.sound.SoundSetInfoImpl;
import com.harmanbecker.dsi.sound.SoundSetListInfoImpl;
import com.harmanbecker.dsi.sound.SubwooferInfoImpl;
import com.harmanbecker.dsi.sound.SurroundLevelInfoImpl;
import com.harmanbecker.dsi.sound.TrebleInfoImpl;
import com.harmanbecker.dsi.sound.VolumeInfoImpl;
import com.harmanbecker.dsi.sound.VolumeLevelInfoImpl;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.sound.DSISoundListener;

public class DSISoundListenerImpl
extends DSIListenerImpl {
    public DSISoundListenerImpl(DSIManager dSIManager) {
        super(dSIManager, (short)7, 0);
    }

    public DSISoundListenerImpl(DSIManager dSIManager, int n) {
        super(dSIManager, (short)7, n);
    }

    public void addListener(DSIListener dSIListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dSIListener);
    }

    public void updateLoweringEntertainment(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateLoweringEntertainment(...)");
        }
        LowerEntInfoImpl lowerEntInfoImpl = new LowerEntInfoImpl();
        lowerEntInfoImpl.decodePayload(dSIStream);
        int n = lowerEntInfoImpl.connection;
        int n2 = lowerEntInfoImpl.entType;
        short s = lowerEntInfoImpl.volume;
        int n3 = dSIStream.getElementInt();
        DSISoundListener dSISoundListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSISoundListener = (DSISoundListener)iterator.next();
            try {
                if (!(null == dSISoundListener || !this.isSetNotification(dSISoundListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener.updateLoweringEntertainment(n, n2, s, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateLoweringEntertainment' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateLoweringEntertainment' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateLoweringEntertainment' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateLoweringEntertainment!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSISoundListener dSISoundListener2 = dSISoundListener;
                if (null != dSISoundListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener2.asyncException(8101, "class cast exception in installed listeners of DSISoundListener!", 0);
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

    public void updateVolume(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateVolume(...)");
        }
        VolumeInfoImpl volumeInfoImpl = new VolumeInfoImpl();
        volumeInfoImpl.decodePayload(dSIStream);
        int n = volumeInfoImpl.connection;
        short s = volumeInfoImpl.volume;
        int n2 = dSIStream.getElementInt();
        DSISoundListener dSISoundListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSISoundListener = (DSISoundListener)iterator.next();
            try {
                if (!(null == dSISoundListener || !this.isSetNotification(dSISoundListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener.updateVolume(n, s, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateVolume' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateVolume' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateVolume' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateVolume!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSISoundListener dSISoundListener2 = dSISoundListener;
                if (null != dSISoundListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener2.asyncException(8101, "class cast exception in installed listeners of DSISoundListener!", 0);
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

    public void updateTreble(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateTreble(...)");
        }
        TrebleInfoImpl trebleInfoImpl = new TrebleInfoImpl();
        trebleInfoImpl.decodePayload(dSIStream);
        int n = trebleInfoImpl.connection;
        short s = trebleInfoImpl.treble;
        int n2 = dSIStream.getElementInt();
        DSISoundListener dSISoundListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSISoundListener = (DSISoundListener)iterator.next();
            try {
                if (!(null == dSISoundListener || !this.isSetNotification(dSISoundListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener.updateTreble(n, s, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateTreble' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateTreble' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateTreble' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateTreble!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSISoundListener dSISoundListener2 = dSISoundListener;
                if (null != dSISoundListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener2.asyncException(8101, "class cast exception in installed listeners of DSISoundListener!", 0);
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

    public void updateBass(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateBass(...)");
        }
        BassInfoImpl bassInfoImpl = new BassInfoImpl();
        bassInfoImpl.decodePayload(dSIStream);
        int n = bassInfoImpl.connection;
        short s = bassInfoImpl.bass;
        int n2 = dSIStream.getElementInt();
        DSISoundListener dSISoundListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSISoundListener = (DSISoundListener)iterator.next();
            try {
                if (!(null == dSISoundListener || !this.isSetNotification(dSISoundListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener.updateBass(n, s, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateBass' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateBass' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateBass' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateBass!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSISoundListener dSISoundListener2 = dSISoundListener;
                if (null != dSISoundListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener2.asyncException(8101, "class cast exception in installed listeners of DSISoundListener!", 0);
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

    public void updateBalance(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateBalance(...)");
        }
        BalanceInfoImpl balanceInfoImpl = new BalanceInfoImpl();
        balanceInfoImpl.decodePayload(dSIStream);
        int n = balanceInfoImpl.connection;
        short s = balanceInfoImpl.balance;
        int n2 = dSIStream.getElementInt();
        DSISoundListener dSISoundListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSISoundListener = (DSISoundListener)iterator.next();
            try {
                if (!(null == dSISoundListener || !this.isSetNotification(dSISoundListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener.updateBalance(n, s, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateBalance' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateBalance' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateBalance' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateBalance!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSISoundListener dSISoundListener2 = dSISoundListener;
                if (null != dSISoundListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener2.asyncException(8101, "class cast exception in installed listeners of DSISoundListener!", 0);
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

    public void updateFader(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateFader(...)");
        }
        FaderInfoImpl faderInfoImpl = new FaderInfoImpl();
        faderInfoImpl.decodePayload(dSIStream);
        int n = faderInfoImpl.connection;
        short s = faderInfoImpl.fader;
        int n2 = dSIStream.getElementInt();
        DSISoundListener dSISoundListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSISoundListener = (DSISoundListener)iterator.next();
            try {
                if (!(null == dSISoundListener || !this.isSetNotification(dSISoundListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener.updateFader(n, s, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateFader' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateFader' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateFader' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateFader!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSISoundListener dSISoundListener2 = dSISoundListener;
                if (null != dSISoundListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener2.asyncException(8101, "class cast exception in installed listeners of DSISoundListener!", 0);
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

    public void updateSubwoofer(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSubwoofer(...)");
        }
        SubwooferInfoImpl subwooferInfoImpl = new SubwooferInfoImpl();
        subwooferInfoImpl.decodePayload(dSIStream);
        int n = subwooferInfoImpl.connection;
        short s = subwooferInfoImpl.subwoofer;
        int n2 = dSIStream.getElementInt();
        DSISoundListener dSISoundListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSISoundListener = (DSISoundListener)iterator.next();
            try {
                if (!(null == dSISoundListener || !this.isSetNotification(dSISoundListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener.updateSubwoofer(n, s, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSubwoofer' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSubwoofer' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSubwoofer' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSubwoofer!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSISoundListener dSISoundListener2 = dSISoundListener;
                if (null != dSISoundListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener2.asyncException(8101, "class cast exception in installed listeners of DSISoundListener!", 0);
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

    public void updateDynSoundControl(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateDynSoundControl(...)");
        }
        DynSoundControlInfoImpl dynSoundControlInfoImpl = new DynSoundControlInfoImpl();
        dynSoundControlInfoImpl.decodePayload(dSIStream);
        int n = dynSoundControlInfoImpl.connection;
        short s = dynSoundControlInfoImpl.level;
        int n2 = dSIStream.getElementInt();
        DSISoundListener dSISoundListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSISoundListener = (DSISoundListener)iterator.next();
            try {
                if (!(null == dSISoundListener || !this.isSetNotification(dSISoundListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener.updateDynSoundControl(n, s, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateDynSoundControl' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateDynSoundControl' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDynSoundControl' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateDynSoundControl!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSISoundListener dSISoundListener2 = dSISoundListener;
                if (null != dSISoundListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener2.asyncException(8101, "class cast exception in installed listeners of DSISoundListener!", 0);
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

    public void updateSurroundLevel(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSurroundLevel(...)");
        }
        SurroundLevelInfoImpl surroundLevelInfoImpl = new SurroundLevelInfoImpl();
        surroundLevelInfoImpl.decodePayload(dSIStream);
        int n = surroundLevelInfoImpl.connection;
        short s = surroundLevelInfoImpl.level;
        int n2 = dSIStream.getElementInt();
        DSISoundListener dSISoundListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSISoundListener = (DSISoundListener)iterator.next();
            try {
                if (!(null == dSISoundListener || !this.isSetNotification(dSISoundListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener.updateSurroundLevel(n, s, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSurroundLevel' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSurroundLevel' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSurroundLevel' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSurroundLevel!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSISoundListener dSISoundListener2 = dSISoundListener;
                if (null != dSISoundListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener2.asyncException(8101, "class cast exception in installed listeners of DSISoundListener!", 0);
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

    public void updateVolumeLeveling(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateVolumeLeveling(...)");
        }
        VolumeLevelInfoImpl volumeLevelInfoImpl = new VolumeLevelInfoImpl();
        volumeLevelInfoImpl.decodePayload(dSIStream);
        int n = volumeLevelInfoImpl.connection;
        short s = volumeLevelInfoImpl.level;
        int n2 = dSIStream.getElementInt();
        DSISoundListener dSISoundListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSISoundListener = (DSISoundListener)iterator.next();
            try {
                if (!(null == dSISoundListener || !this.isSetNotification(dSISoundListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener.updateVolumeLeveling(n, s, n2);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateVolumeLeveling' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateVolumeLeveling' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateVolumeLeveling' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateVolumeLeveling!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSISoundListener dSISoundListener2 = dSISoundListener;
                if (null != dSISoundListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener2.asyncException(8101, "class cast exception in installed listeners of DSISoundListener!", 0);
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

    public void updateSoundSet(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSoundSet(...)");
        }
        SoundSetInfoImpl soundSetInfoImpl = new SoundSetInfoImpl();
        soundSetInfoImpl.decodePayload(dSIStream);
        int n = soundSetInfoImpl.connection;
        int n2 = soundSetInfoImpl.set;
        int n3 = dSIStream.getElementInt();
        DSISoundListener dSISoundListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSISoundListener = (DSISoundListener)iterator.next();
            try {
                if (!(null == dSISoundListener || !this.isSetNotification(dSISoundListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener.updateSoundSet(n, n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSoundSet' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSoundSet' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSoundSet' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSoundSet!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSISoundListener dSISoundListener2 = dSISoundListener;
                if (null != dSISoundListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener2.asyncException(8101, "class cast exception in installed listeners of DSISoundListener!", 0);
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

    public void updateInputGainOffset(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateInputGainOffset(...)");
        }
        InputGainOffsetInfoImpl inputGainOffsetInfoImpl = new InputGainOffsetInfoImpl();
        inputGainOffsetInfoImpl.decodePayload(dSIStream);
        InputGainOffsetInfoImpl inputGainOffsetInfoImpl2 = inputGainOffsetInfoImpl;
        int n = dSIStream.getElementInt();
        DSISoundListener dSISoundListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSISoundListener = (DSISoundListener)iterator.next();
            try {
                if (!(null == dSISoundListener || !this.isSetNotification(dSISoundListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener.updateInputGainOffset(inputGainOffsetInfoImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateInputGainOffset' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateInputGainOffset' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateInputGainOffset' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateInputGainOffset!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSISoundListener dSISoundListener2 = dSISoundListener;
                if (null != dSISoundListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener2.asyncException(8101, "class cast exception in installed listeners of DSISoundListener!", 0);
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

    public void updateVolumeRange(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateVolumeRange(...)");
        }
        RangeInfoImpl rangeInfoImpl = new RangeInfoImpl();
        rangeInfoImpl.decodePayload(dSIStream);
        RangeInfoImpl rangeInfoImpl2 = rangeInfoImpl;
        int n = dSIStream.getElementInt();
        DSISoundListener dSISoundListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSISoundListener = (DSISoundListener)iterator.next();
            try {
                if (!(null == dSISoundListener || !this.isSetNotification(dSISoundListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener.updateVolumeRange(rangeInfoImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateVolumeRange' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateVolumeRange' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateVolumeRange' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateVolumeRange!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSISoundListener dSISoundListener2 = dSISoundListener;
                if (null != dSISoundListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener2.asyncException(8101, "class cast exception in installed listeners of DSISoundListener!", 0);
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

    public void updateTrebleRange(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateTrebleRange(...)");
        }
        RangeInfoImpl rangeInfoImpl = new RangeInfoImpl();
        rangeInfoImpl.decodePayload(dSIStream);
        RangeInfoImpl rangeInfoImpl2 = rangeInfoImpl;
        int n = dSIStream.getElementInt();
        DSISoundListener dSISoundListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSISoundListener = (DSISoundListener)iterator.next();
            try {
                if (!(null == dSISoundListener || !this.isSetNotification(dSISoundListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener.updateTrebleRange(rangeInfoImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateTrebleRange' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateTrebleRange' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateTrebleRange' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateTrebleRange!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSISoundListener dSISoundListener2 = dSISoundListener;
                if (null != dSISoundListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener2.asyncException(8101, "class cast exception in installed listeners of DSISoundListener!", 0);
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

    public void updateBassRange(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateBassRange(...)");
        }
        RangeInfoImpl rangeInfoImpl = new RangeInfoImpl();
        rangeInfoImpl.decodePayload(dSIStream);
        RangeInfoImpl rangeInfoImpl2 = rangeInfoImpl;
        int n = dSIStream.getElementInt();
        DSISoundListener dSISoundListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSISoundListener = (DSISoundListener)iterator.next();
            try {
                if (!(null == dSISoundListener || !this.isSetNotification(dSISoundListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener.updateBassRange(rangeInfoImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateBassRange' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateBassRange' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateBassRange' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateBassRange!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSISoundListener dSISoundListener2 = dSISoundListener;
                if (null != dSISoundListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener2.asyncException(8101, "class cast exception in installed listeners of DSISoundListener!", 0);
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

    public void updateBalanceRange(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateBalanceRange(...)");
        }
        RangeInfoImpl rangeInfoImpl = new RangeInfoImpl();
        rangeInfoImpl.decodePayload(dSIStream);
        RangeInfoImpl rangeInfoImpl2 = rangeInfoImpl;
        int n = dSIStream.getElementInt();
        DSISoundListener dSISoundListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSISoundListener = (DSISoundListener)iterator.next();
            try {
                if (!(null == dSISoundListener || !this.isSetNotification(dSISoundListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener.updateBalanceRange(rangeInfoImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateBalanceRange' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateBalanceRange' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateBalanceRange' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateBalanceRange!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSISoundListener dSISoundListener2 = dSISoundListener;
                if (null != dSISoundListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener2.asyncException(8101, "class cast exception in installed listeners of DSISoundListener!", 0);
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

    public void updateFaderRange(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateFaderRange(...)");
        }
        RangeInfoImpl rangeInfoImpl = new RangeInfoImpl();
        rangeInfoImpl.decodePayload(dSIStream);
        RangeInfoImpl rangeInfoImpl2 = rangeInfoImpl;
        int n = dSIStream.getElementInt();
        DSISoundListener dSISoundListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSISoundListener = (DSISoundListener)iterator.next();
            try {
                if (!(null == dSISoundListener || !this.isSetNotification(dSISoundListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener.updateFaderRange(rangeInfoImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateFaderRange' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateFaderRange' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateFaderRange' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateFaderRange!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSISoundListener dSISoundListener2 = dSISoundListener;
                if (null != dSISoundListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener2.asyncException(8101, "class cast exception in installed listeners of DSISoundListener!", 0);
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

    public void updateSubwooferRange(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSubwooferRange(...)");
        }
        RangeInfoImpl rangeInfoImpl = new RangeInfoImpl();
        rangeInfoImpl.decodePayload(dSIStream);
        RangeInfoImpl rangeInfoImpl2 = rangeInfoImpl;
        int n = dSIStream.getElementInt();
        DSISoundListener dSISoundListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSISoundListener = (DSISoundListener)iterator.next();
            try {
                if (!(null == dSISoundListener || !this.isSetNotification(dSISoundListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener.updateSubwooferRange(rangeInfoImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSubwooferRange' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSubwooferRange' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSubwooferRange' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSubwooferRange!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSISoundListener dSISoundListener2 = dSISoundListener;
                if (null != dSISoundListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener2.asyncException(8101, "class cast exception in installed listeners of DSISoundListener!", 0);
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

    public void updateSurrLevelRange(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSurrLevelRange(...)");
        }
        RangeInfoImpl rangeInfoImpl = new RangeInfoImpl();
        rangeInfoImpl.decodePayload(dSIStream);
        RangeInfoImpl rangeInfoImpl2 = rangeInfoImpl;
        int n = dSIStream.getElementInt();
        DSISoundListener dSISoundListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSISoundListener = (DSISoundListener)iterator.next();
            try {
                if (!(null == dSISoundListener || !this.isSetNotification(dSISoundListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener.updateSurrLevelRange(rangeInfoImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSurrLevelRange' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSurrLevelRange' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSurrLevelRange' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSurrLevelRange!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSISoundListener dSISoundListener2 = dSISoundListener;
                if (null != dSISoundListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener2.asyncException(8101, "class cast exception in installed listeners of DSISoundListener!", 0);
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

    public void updateVolLevelRange(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateVolLevelRange(...)");
        }
        RangeInfoImpl rangeInfoImpl = new RangeInfoImpl();
        rangeInfoImpl.decodePayload(dSIStream);
        RangeInfoImpl rangeInfoImpl2 = rangeInfoImpl;
        int n = dSIStream.getElementInt();
        DSISoundListener dSISoundListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSISoundListener = (DSISoundListener)iterator.next();
            try {
                if (!(null == dSISoundListener || !this.isSetNotification(dSISoundListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener.updateVolLevelRange(rangeInfoImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateVolLevelRange' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateVolLevelRange' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateVolLevelRange' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateVolLevelRange!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSISoundListener dSISoundListener2 = dSISoundListener;
                if (null != dSISoundListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener2.asyncException(8101, "class cast exception in installed listeners of DSISoundListener!", 0);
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

    public void updateMutePinState(DSIStream dSIStream) throws IOException {
        boolean bl;
        if (this.isDebugLevel()) {
            this.DBG("calling updateMutePinState(...)");
        }
        boolean bl2 = bl = dSIStream.getElementBoolean();
        int n = dSIStream.getElementInt();
        DSISoundListener dSISoundListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSISoundListener = (DSISoundListener)iterator.next();
            try {
                if (!(null == dSISoundListener || !this.isSetNotification(dSISoundListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener.updateMutePinState(bl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateMutePinState' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateMutePinState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateMutePinState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateMutePinState!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSISoundListener dSISoundListener2 = dSISoundListener;
                if (null != dSISoundListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener2.asyncException(8101, "class cast exception in installed listeners of DSISoundListener!", 0);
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

    public void updateSoundSetList(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSoundSetList(...)");
        }
        SoundSetListInfoImpl soundSetListInfoImpl = new SoundSetListInfoImpl();
        soundSetListInfoImpl.decodePayload(dSIStream);
        SoundSetListInfoImpl soundSetListInfoImpl2 = soundSetListInfoImpl;
        int n = dSIStream.getElementInt();
        DSISoundListener dSISoundListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSISoundListener = (DSISoundListener)iterator.next();
            try {
                if (!(null == dSISoundListener || !this.isSetNotification(dSISoundListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener.updateSoundSetList(soundSetListInfoImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSoundSetList' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSoundSetList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSoundSetList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSoundSetList!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSISoundListener dSISoundListener2 = dSISoundListener;
                if (null != dSISoundListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener2.asyncException(8101, "class cast exception in installed listeners of DSISoundListener!", 0);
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

    public void updateActiveAmplifiers(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateActiveAmplifiers(...)");
        }
        AmplifierInfoImpl amplifierInfoImpl = new AmplifierInfoImpl();
        amplifierInfoImpl.decodePayload(dSIStream);
        AmplifierInfoImpl amplifierInfoImpl2 = amplifierInfoImpl;
        int n = dSIStream.getElementInt();
        DSISoundListener dSISoundListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSISoundListener = (DSISoundListener)iterator.next();
            try {
                if (!(null == dSISoundListener || !this.isSetNotification(dSISoundListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener.updateActiveAmplifiers(amplifierInfoImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateActiveAmplifiers' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateActiveAmplifiers' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateActiveAmplifiers' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateActiveAmplifiers!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSISoundListener dSISoundListener2 = dSISoundListener;
                if (null != dSISoundListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener2.asyncException(8101, "class cast exception in installed listeners of DSISoundListener!", 0);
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

    public void updateCurrentConnection(DSIStream dSIStream) throws IOException {
        int n;
        if (this.isDebugLevel()) {
            this.DBG("calling updateCurrentConnection(...)");
        }
        int n2 = n = dSIStream.getElementInt();
        int n3 = dSIStream.getElementInt();
        DSISoundListener dSISoundListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSISoundListener = (DSISoundListener)iterator.next();
            try {
                if (!(null == dSISoundListener || !this.isSetNotification(dSISoundListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener.updateCurrentConnection(n2, n3);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateCurrentConnection' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateCurrentConnection' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCurrentConnection' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateCurrentConnection!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSISoundListener dSISoundListener2 = dSISoundListener;
                if (null != dSISoundListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener2.asyncException(8101, "class cast exception in installed listeners of DSISoundListener!", 0);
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

    public void menuVolumeRange(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling menuVolumeRange(...)");
        }
        int n = dSIStream.getElementInt();
        RangeInfoImpl rangeInfoImpl = new RangeInfoImpl();
        rangeInfoImpl.decodePayload(dSIStream);
        DSISoundListener dSISoundListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSISoundListener = (DSISoundListener)this.listeners.get(i);
                if (null != dSISoundListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener.menuVolumeRange(n, rangeInfoImpl);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'menuVolumeRange' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'menuVolumeRange' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'menuVolumeRange' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of menuVolumeRange!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSISoundListener!", 0);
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

    public void inputGainOffsetRange(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling inputGainOffsetRange(...)");
        }
        int n = dSIStream.getElementInt();
        RangeInfoImpl rangeInfoImpl = new RangeInfoImpl();
        rangeInfoImpl.decodePayload(dSIStream);
        DSISoundListener dSISoundListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSISoundListener = (DSISoundListener)this.listeners.get(i);
                if (null != dSISoundListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener.inputGainOffsetRange(n, rangeInfoImpl);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'inputGainOffsetRange' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'inputGainOffsetRange' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'inputGainOffsetRange' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of inputGainOffsetRange!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSISoundListener!", 0);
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

    public void surroundOnOff(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling surroundOnOff(...)");
        }
        int n = dSIStream.getElementInt();
        boolean bl = dSIStream.getElementBoolean();
        DSISoundListener dSISoundListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSISoundListener = (DSISoundListener)this.listeners.get(i);
                if (null != dSISoundListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener.surroundOnOff(n, bl);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'surroundOnOff' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'surroundOnOff' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'surroundOnOff' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of surroundOnOff!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSISoundListener!", 0);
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

    public void menuVolEntRange(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling menuVolEntRange(...)");
        }
        int n = dSIStream.getElementInt();
        RangeInfoImpl rangeInfoImpl = new RangeInfoImpl();
        rangeInfoImpl.decodePayload(dSIStream);
        DSISoundListener dSISoundListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSISoundListener = (DSISoundListener)this.listeners.get(i);
                if (null != dSISoundListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener.menuVolEntRange(n, rangeInfoImpl);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'menuVolEntRange' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'menuVolEntRange' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'menuVolEntRange' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of menuVolEntRange!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSISoundListener!", 0);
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

    public void updateCreateExportFile(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateCreateExportFile(...)");
        }
        int n = dSIStream.getElementInt();
        boolean bl = dSIStream.getElementBoolean();
        DSISoundListener dSISoundListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSISoundListener = (DSISoundListener)this.listeners.get(i);
                if (null != dSISoundListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener.updateCreateExportFile(n, bl);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateCreateExportFile' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateCreateExportFile' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'updateCreateExportFile' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateCreateExportFile!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSISoundListener!", 0);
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

    public void updateImportFile(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateImportFile(...)");
        }
        int n = dSIStream.getElementInt();
        boolean bl = dSIStream.getElementBoolean();
        DSISoundListener dSISoundListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSISoundListener = (DSISoundListener)this.listeners.get(i);
                if (null != dSISoundListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSISoundListener.updateImportFile(n, bl);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateImportFile' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateImportFile' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'updateImportFile' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateImportFile!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSISoundListener!", 0);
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
                    this.updateLoweringEntertainment(dSIStream);
                    break;
                }
                case 2: {
                    this.updateVolume(dSIStream);
                    break;
                }
                case 3: {
                    this.updateTreble(dSIStream);
                    break;
                }
                case 4: {
                    this.updateBass(dSIStream);
                    break;
                }
                case 5: {
                    this.updateBalance(dSIStream);
                    break;
                }
                case 6: {
                    this.updateFader(dSIStream);
                    break;
                }
                case 7: {
                    this.updateSubwoofer(dSIStream);
                    break;
                }
                case 8: {
                    this.updateDynSoundControl(dSIStream);
                    break;
                }
                case 9: {
                    this.updateSurroundLevel(dSIStream);
                    break;
                }
                case 10: {
                    this.updateVolumeLeveling(dSIStream);
                    break;
                }
                case 11: {
                    this.updateSoundSet(dSIStream);
                    break;
                }
                case 12: {
                    this.updateInputGainOffset(dSIStream);
                    break;
                }
                case 13: {
                    this.updateVolumeRange(dSIStream);
                    break;
                }
                case 14: {
                    this.updateTrebleRange(dSIStream);
                    break;
                }
                case 15: {
                    this.updateBassRange(dSIStream);
                    break;
                }
                case 16: {
                    this.updateBalanceRange(dSIStream);
                    break;
                }
                case 17: {
                    this.updateFaderRange(dSIStream);
                    break;
                }
                case 18: {
                    this.updateSubwooferRange(dSIStream);
                    break;
                }
                case 19: {
                    this.updateSurrLevelRange(dSIStream);
                    break;
                }
                case 20: {
                    this.updateVolLevelRange(dSIStream);
                    break;
                }
                case 21: {
                    this.updateMutePinState(dSIStream);
                    break;
                }
                case 22: {
                    this.updateSoundSetList(dSIStream);
                    break;
                }
                case 23: {
                    this.updateActiveAmplifiers(dSIStream);
                    break;
                }
                case 24: {
                    this.updateCurrentConnection(dSIStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSISound listener error : unhandled notification type " + String.valueOf(dSIStream.getSubType()));
                }
            }
        }
    }

    public void processResponse(DSIStream dSIStream) {
        if (null != dSIStream) {
            try {
                switch (dSIStream.getSubType()) {
                    case 2000: {
                        this.menuVolumeRange(dSIStream);
                        break;
                    }
                    case 2001: {
                        this.inputGainOffsetRange(dSIStream);
                        break;
                    }
                    case 2002: {
                        this.surroundOnOff(dSIStream);
                        break;
                    }
                    case 2003: {
                        this.menuVolEntRange(dSIStream);
                        break;
                    }
                    case 2004: {
                        this.updateCreateExportFile(dSIStream);
                        break;
                    }
                    case 2005: {
                        this.updateImportFile(dSIStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSISound listener error : unhandled response type " + String.valueOf(dSIStream.getSubType()));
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


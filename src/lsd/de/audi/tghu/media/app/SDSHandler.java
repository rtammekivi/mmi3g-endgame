/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app;

import de.audi.atip.sds.GCFConst;
import de.audi.atip.sds.GCFContainer;
import de.audi.atip.sds.GCFList;
import de.audi.atip.sds.SDSApplication;
import de.audi.atip.sds.SDSCall;
import de.audi.atip.sds.SDSCallContainer;
import de.audi.atip.sds.SDSService;
import de.audi.tghu.media.app.ATIPServices;
import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.MediaContent;
import de.audi.tghu.media.app.MediaPlayer;
import de.audi.tghu.media.app.MediaSource;
import de.audi.tghu.media.app.VEManager;
import de.audi.tghu.media.app.content.AbstractMultiMediaContent;
import de.audi.tghu.media.app.data.DataContent;
import de.audi.tghu.media.app.tvbroadcast.TVContent;

class SDSHandler
implements SDSApplication {
    private static final int[] commands = new int[]{SDSCallContainer.SYSTEM_APPSET.id, SDSCallContainer.MEDIA_DEVICESET.id, SDSCallContainer.MEDIA_GROUPNEXT.id, SDSCallContainer.MEDIA_GROUPPREVIOUS.id, SDSCallContainer.MEDIA_GROUPUP.id, SDSCallContainer.MEDIA_MEDIUMNEXT.id, SDSCallContainer.MEDIA_MEDIUMPREVIOUS.id, SDSCallContainer.MEDIA_MEDIUMSELECT.id, SDSCallContainer.MEDIA_MEDIUMSTORE.id, SDSCallContainer.MEDIA_PLAYMODESET.id, SDSCallContainer.MEDIA_TRACKNEXT.id, SDSCallContainer.MEDIA_TRACKPREVIOUS.id, SDSCallContainer.MEDIA_TRACKSELECT.id, SDSCallContainer.MEDIA_VECREATE.id, SDSCallContainer.MEDIA_VESELECT.id, SDSCallContainer.SYSTEM_VEDATAGET.id, SDSCallContainer.SYSTEM_VEDELETE.id, SDSCallContainer.SYSTEM_VELISTGET.id, SDSCallContainer.SYSTEM_VIDEOSET.id, SDSCallContainer.TV_STATIONSEARCHNEXT.id, SDSCallContainer.TV_STATIONSEARCHPREVIOUS.id};
    private MediaPlayer media;
    private Logger logger;
    private VEManager veMgr;
    private SDSService sds;
    private int currentVEID = -2;

    public SDSHandler(MediaPlayer mediaPlayer) {
        this.media = mediaPlayer;
        this.logger = mediaPlayer.logger;
        this.veMgr = new VEManager(this.media);
    }

    public void cleanUp() {
        this.logger = null;
    }

    public int[] getCommands() {
        return commands;
    }

    public boolean isPTTBlocked() {
        return false;
    }

    public String getStatus(int n) {
        return null;
    }

    public void processCommand(int n, String string, String string2) {
        this.logger.sds.log(10000000, 131418, (Object)SDSCall.getName(n), (Object)string2, (long)n);
        if (n == SDSCallContainer.SYSTEM_APPSET.id) {
            this.processSourceSet(SDSCallContainer.SYSTEM_APPSET, string, string2);
        } else if (n == SDSCallContainer.MEDIA_DEVICESET.id) {
            this.processDeviceSet(SDSCallContainer.MEDIA_DEVICESET, string, string2);
        } else if (n == SDSCallContainer.MEDIA_MEDIUMNEXT.id) {
            this.processMediumNext(SDSCallContainer.MEDIA_MEDIUMNEXT, string, string2);
        } else if (n == SDSCallContainer.MEDIA_MEDIUMPREVIOUS.id) {
            this.processMediumPrev(SDSCallContainer.MEDIA_MEDIUMPREVIOUS, string, string2);
        } else if (n == SDSCallContainer.MEDIA_MEDIUMSELECT.id) {
            this.processMediumSelect(SDSCallContainer.MEDIA_MEDIUMSELECT, string, string2);
        } else if (n == SDSCallContainer.MEDIA_MEDIUMSTORE.id) {
            this.processMediumStore(SDSCallContainer.MEDIA_MEDIUMSTORE, string, string2);
        } else if (n == SDSCallContainer.MEDIA_PLAYMODESET.id) {
            this.processPlaymodeSet(SDSCallContainer.MEDIA_PLAYMODESET, string, string2);
        } else if (n == SDSCallContainer.MEDIA_GROUPNEXT.id) {
            this.processGroupNext(SDSCallContainer.MEDIA_GROUPNEXT, string, string2);
        } else if (n == SDSCallContainer.MEDIA_GROUPPREVIOUS.id) {
            this.processGroupPrev(SDSCallContainer.MEDIA_GROUPPREVIOUS, string, string2);
        } else if (n == SDSCallContainer.MEDIA_GROUPUP.id) {
            this.processGroupUp(SDSCallContainer.MEDIA_GROUPUP, string, string2);
        } else if (n == SDSCallContainer.MEDIA_TRACKNEXT.id) {
            this.processTrackNext(SDSCallContainer.MEDIA_TRACKNEXT, string, string2);
        } else if (n == SDSCallContainer.MEDIA_TRACKPREVIOUS.id) {
            this.processTrackPrevious(SDSCallContainer.MEDIA_TRACKPREVIOUS, string, string2);
        } else if (n == SDSCallContainer.MEDIA_TRACKSELECT.id) {
            this.processTrackSelect(SDSCallContainer.MEDIA_TRACKSELECT, string, string2);
        } else if (n == SDSCallContainer.MEDIA_VESELECT.id) {
            this.processVESelect(SDSCallContainer.MEDIA_VESELECT, string, string2);
        } else if (n == SDSCallContainer.MEDIA_VECREATE.id) {
            this.processVECreate(SDSCallContainer.MEDIA_VECREATE, string, string2);
        } else if (n == SDSCallContainer.SYSTEM_VEDATAGET.id) {
            this.processVEDataGet(SDSCallContainer.SYSTEM_VEDATAGET, string, string2);
        } else if (n == SDSCallContainer.SYSTEM_VEDELETE.id) {
            this.processVEDelete(SDSCallContainer.SYSTEM_VEDELETE, string, string2);
        } else if (n == SDSCallContainer.SYSTEM_VELISTGET.id) {
            this.processVEListGet(SDSCallContainer.SYSTEM_VELISTGET, string, string2);
        } else if (n == SDSCallContainer.SYSTEM_VIDEOSET.id) {
            this.processVideoSet(SDSCallContainer.SYSTEM_VIDEOSET, string, string2);
        } else if (n == SDSCallContainer.TV_STATIONSEARCHNEXT.id) {
            this.processTVStationSearch(SDSCallContainer.TV_STATIONSEARCHNEXT, string, 0);
        } else if (n == SDSCallContainer.TV_STATIONSEARCHPREVIOUS.id) {
            this.processTVStationSearch(SDSCallContainer.TV_STATIONSEARCHPREVIOUS, string, 1);
        } else {
            this.logger.sds.log(100000, 131419, (Object)SDSCall.getName(n), (long)n);
            this.sds.sendResult(n, string, GCFContainer.SDS_ERROR.id);
        }
    }

    private void processTVStationSearch(SDSCall sDSCall, String string, int n) {
        if (!this.media.config.isSourceInstalled(7) || !this.media.sourceCtrl.isSourceInitialised(7)) {
            this.logger.sds.log(10000, 131420);
            this.sds.sendResult(sDSCall.id, string, GCFContainer.SYSTEM_APP_SET_RESULT.appendObject(new StringBuffer(), GCFContainer.SYSTEM_RESULT_NO_DEVICE).toString());
        } else {
            try {
                TVContent tVContent = (TVContent)this.media.contentMgr.getActiveContent();
                tVContent.sdsSearchStation(n);
                this.sendOKResult(sDSCall, string);
            }
            catch (ClassCastException classCastException) {
                this.logger.sds.log(10000, 131421);
                this.sds.sendResult(sDSCall.id, string, GCFContainer.SYSTEM_APP_SET_RESULT.appendObject(new StringBuffer(), GCFContainer.SYSTEM_RESULT_DISABLED).toString());
            }
        }
    }

    private void processSourceSet(SDSCall sDSCall, String string, String string2) {
        GCFConst gCFConst = GCFContainer.SYSTEM_APPLICATION_SET.getValue(string2);
        int n = gCFConst.id;
        if (n == GCFContainer.SYSTEM_VIDEO_TV.id) {
            int n2 = 7;
            if (!this.media.config.isSourceInstalled(n2) || !this.media.sourceCtrl.isSourceInitialised(n2)) {
                this.logger.sds.log(10000, 131420);
                this.sds.sendResult(sDSCall.id, string, GCFContainer.SYSTEM_APP_SET_RESULT.appendObject(new StringBuffer(), GCFContainer.SYSTEM_RESULT_NO_DEVICE).toString());
            }
            if (!this.media.sourceCtrl.activateSource(n2)) {
                this.logger.sds.log(10000, 131422);
                this.sds.sendResult(sDSCall.id, string, GCFContainer.SDS_ERROR.id);
            } else {
                this.logger.sm.log(1000000, 131423);
                ATIPServices.getHMIService().fireSMEvent(0, 224);
                this.sendOKResult(sDSCall, string);
            }
        } else {
            this.logger.sds.log(100000, 131424, (Object)sDSCall.name, (Object)string2, (long)sDSCall.id);
            this.sds.sendResult(sDSCall.id, string, GCFContainer.SDS_ERROR.id);
        }
    }

    private void processDeviceSet(SDSCall sDSCall, String string, String string2) {
        int n = GCFContainer.MEDIA_DEVICE.getValue((String)string2).id;
        if (n == GCFContainer.MEDIA_DEVICE_CD.id) {
            int n2 = 0;
            int n3 = 3;
            if (!this.media.config.isSourceInstalled(n2)) {
                n2 = 2;
                n3 = 2;
                if (!this.media.config.isSourceInstalled(n2)) {
                    this.logger.sds.log(10000, 131425);
                    this.sendErrorResult(sDSCall, string);
                }
            }
            if (!this.media.sourceCtrl.mediaCtrl.isLoaded(n3)) {
                this.logger.sds.log(10000, 131426);
                this.sds.sendResult(sDSCall.id, string, GCFContainer.MEDIA_DEVICE_SET_RESULT.appendObject(new StringBuffer(), GCFContainer.MEDIA_RESULT_EMPTY).toString());
            } else if (!this.media.sourceCtrl.activateSource(n2)) {
                this.logger.sds.log(10000, 131427);
                this.sendErrorResult(sDSCall, string);
            } else {
                this.sendOKResult(sDSCall, string);
            }
        } else if (n == GCFContainer.MEDIA_DEVICE_DVD.id) {
            int n4 = 3;
            if (!this.media.config.isSourceInstalled(n4)) {
                this.logger.sds.log(10000, 131428);
                this.sendErrorResult(sDSCall, string);
            } else if (!this.media.sourceCtrl.mediaCtrl.isLoaded(2)) {
                this.logger.sds.log(10000, 131426);
                this.sds.sendResult(sDSCall.id, string, GCFContainer.MEDIA_DEVICE_SET_RESULT.appendObject(new StringBuffer(), GCFContainer.MEDIA_RESULT_EMPTY).toString());
            } else if (!this.media.sourceCtrl.activateSource(n4)) {
                this.logger.sds.log(10000, 131429);
                this.sendErrorResult(sDSCall, string);
            } else {
                this.sendOKResult(sDSCall, string);
            }
        } else if (n == GCFContainer.MEDIA_DEVICE_CDC.id) {
            int n5 = 1;
            if (!this.media.config.isSourceInstalled(n5)) {
                this.logger.sds.log(10000, 131430);
                this.sendErrorResult(sDSCall, string);
            } else if (!this.media.sourceCtrl.mediaCtrl.isLoaded(1)) {
                this.logger.sds.log(10000, 131426);
                this.sds.sendResult(sDSCall.id, string, GCFContainer.MEDIA_DEVICE_SET_RESULT.appendObject(new StringBuffer(), GCFContainer.MEDIA_RESULT_EMPTY).toString());
            } else if (!this.media.sourceCtrl.activateSource(n5)) {
                this.logger.sds.log(10000, 131431);
                this.sendErrorResult(sDSCall, string);
            } else {
                this.sendOKResult(sDSCall, string);
            }
        } else if (n == GCFContainer.MEDIA_DEVICE_JUKEBOX.id) {
            int n6 = 6;
            if (!this.media.config.isSourceInstalled(n6)) {
                this.logger.sds.log(10000, 131432);
                this.sendErrorResult(sDSCall, string);
            } else if (!this.media.sourceCtrl.activateSource(n6)) {
                this.logger.sds.log(10000, 131433);
                this.sendErrorResult(sDSCall, string);
            } else {
                this.sendOKResult(sDSCall, string);
            }
        } else if (n == GCFContainer.MEDIA_DEVICE_SD.id) {
            int n7 = 5;
            int n8 = 5;
            if (!this.media.config.isSourceInstalled(n7)) {
                this.logger.sds.log(10000, 131434);
                this.sendErrorResult(sDSCall, string);
            } else if (!this.media.sourceCtrl.mediaCtrl.isLoaded(n8)) {
                this.logger.sds.log(10000, 131435);
                this.sds.sendResult(sDSCall.id, string, GCFContainer.MEDIA_DEVICE_SET_RESULT.appendObject(new StringBuffer(), GCFContainer.MEDIA_RESULT_EMPTY).toString());
            } else if (!this.media.sourceCtrl.activateSource(n7)) {
                this.logger.sds.log(10000, 131436);
                this.sendErrorResult(sDSCall, string);
            } else {
                this.sendOKResult(sDSCall, string);
            }
        } else {
            this.logger.sds.log(10000, 131437, (Object)string2);
            this.sendErrorResult(sDSCall, string);
        }
    }

    private void processMediumNext(SDSCall sDSCall, String string, String string2) {
        GCFConst gCFConst = GCFContainer.MEDIA_DEVICE.getValue(string2);
        if (gCFConst.id == GCFContainer.MEDIA_DEVICE_ALL.id) {
            if (!this.media.sourceCtrl.nextMedia()) {
                this.logger.sds.log(10000, 131438, (Object)sDSCall.name, (long)sDSCall.id);
                this.sendAppCallErrorResult(sDSCall, string);
            } else {
                this.sendOKResult(sDSCall, string);
            }
        } else if (gCFConst.id == GCFContainer.MEDIA_DEVICE_CDC.id || gCFConst.id == GCFContainer.MEDIA_DEVICE_DVD.id || gCFConst.id == GCFContainer.MEDIA_DEVICE_SD.id || gCFConst.id == GCFContainer.MEDIA_DEVICE_EXT.id) {
            int n = 1;
            if (gCFConst.id == GCFContainer.MEDIA_DEVICE_DVD.id) {
                n = 0;
            } else if (gCFConst.id == GCFContainer.MEDIA_DEVICE_SD.id) {
                n = 5;
            } else if (gCFConst.id == GCFContainer.MEDIA_DEVICE_EXT.id) {
                n = 7;
            }
            if (!this.media.sourceCtrl.mediaCtrl.isLoaded(n)) {
                this.logger.sds.log(10000, 131439);
                this.sds.sendResult(sDSCall.id, string, GCFContainer.MEDIA_MEDIUM_PREVIOUS_RESULT.appendObject(new StringBuffer(), GCFContainer.MEDIA_RESULT_EMPTY).toString());
            } else if (!this.media.sourceCtrl.mediaCtrl.nextMedia(n)) {
                this.logger.sds.log(10000, 131438, (Object)sDSCall.name, (long)sDSCall.id);
                this.sendAppCallErrorResult(sDSCall, string);
            } else {
                this.sendOKResult(sDSCall, string);
            }
        } else {
            this.logger.sds.log(10000, 131437, (Object)string2);
            this.sendErrorResult(sDSCall, string);
        }
    }

    private void processMediumPrev(SDSCall sDSCall, String string, String string2) {
        GCFConst gCFConst = GCFContainer.MEDIA_DEVICE.getValue(string2);
        if (gCFConst.id == GCFContainer.MEDIA_DEVICE_ALL.id) {
            if (!this.media.sourceCtrl.prevMedia()) {
                this.logger.sds.log(10000, 131440, (Object)sDSCall.name, (long)sDSCall.id);
                this.sendAppCallErrorResult(sDSCall, string);
            } else {
                this.sendOKResult(sDSCall, string);
            }
        } else if (gCFConst.id == GCFContainer.MEDIA_DEVICE_CDC.id || gCFConst.id == GCFContainer.MEDIA_DEVICE_DVD.id || gCFConst.id == GCFContainer.MEDIA_DEVICE_SD.id || gCFConst.id == GCFContainer.MEDIA_DEVICE_EXT.id) {
            int n = 1;
            if (gCFConst.id == GCFContainer.MEDIA_DEVICE_DVD.id) {
                n = 0;
            } else if (gCFConst.id == GCFContainer.MEDIA_DEVICE_SD.id) {
                n = 5;
            } else if (gCFConst.id == GCFContainer.MEDIA_DEVICE_EXT.id) {
                n = 7;
            }
            if (!this.media.sourceCtrl.mediaCtrl.isLoaded(n)) {
                this.logger.sds.log(10000, 131439);
                this.sds.sendResult(sDSCall.id, string, GCFContainer.MEDIA_MEDIUM_PREVIOUS_RESULT.appendObject(new StringBuffer(), GCFContainer.MEDIA_RESULT_EMPTY).toString());
            } else if (!this.media.sourceCtrl.mediaCtrl.prevMedia(n)) {
                this.logger.sds.log(10000, 131440, (Object)sDSCall.name, (long)sDSCall.id);
                this.sendAppCallErrorResult(sDSCall, string);
            } else {
                this.sendOKResult(sDSCall, string);
            }
        } else {
            this.logger.sds.log(10000, 131437, (Object)string2);
            this.sendErrorResult(sDSCall, string);
        }
    }

    private void processMediumSelect(SDSCall sDSCall, String string, String string2) {
        GCFConst gCFConst = GCFContainer.MEDIA_DEVICE.getValue(string2);
        int n = GCFContainer.MEDIA_MEDIUM_NUMBER.getInteger(string2) - 1;
        this.logger.sds.log(10000000, 131441, (long)n);
        if (gCFConst.id == GCFContainer.MEDIA_DEVICE_CD.id || gCFConst.id == GCFContainer.MEDIA_DEVICE_CDC.id || gCFConst.id == GCFContainer.MEDIA_DEVICE_DVD.id || gCFConst.id == GCFContainer.MEDIA_DEVICE_SD.id) {
            int n2 = 3;
            if (gCFConst.id == GCFContainer.MEDIA_DEVICE_CDC.id) {
                n2 = 1;
            } else if (gCFConst.id == GCFContainer.MEDIA_DEVICE_DVD.id) {
                n2 = 0;
            } else if (gCFConst.id == GCFContainer.MEDIA_DEVICE_SD.id) {
                n2 = 5;
            }
            if (!this.media.sourceCtrl.mediaCtrl.isLoaded(n2, n)) {
                this.logger.sds.log(10000, 131442);
                this.sds.sendResult(sDSCall.id, string, GCFContainer.MEDIA_MEDIUM_SELECT_RESULT.appendObject(new StringBuffer(), GCFContainer.MEDIA_RESULT_RANGE_ERROR).toString());
            } else if (!this.media.sourceCtrl.mediaCtrl.isReadable(n2, n)) {
                this.logger.sds.log(10000, 131443);
                this.sds.sendResult(sDSCall.id, string, GCFContainer.MEDIA_MEDIUM_SELECT_RESULT.appendObject(new StringBuffer(), GCFContainer.MEDIA_RESULT_NOT_READABLE).toString());
            } else if (!this.media.sourceCtrl.mediaCtrl.setMedia(n2, n)) {
                this.sendAppCallErrorResult(sDSCall, string);
            } else {
                this.sendOKResult(sDSCall, string);
            }
        } else {
            this.logger.sds.log(10000, 131437, (Object)string2);
            this.sendErrorResult(sDSCall, string);
        }
    }

    private void processPlaymodeSet(SDSCall sDSCall, String string, String string2) {
        MediaContent mediaContent = this.media.contentMgr.getActiveContent();
        switch (mediaContent.getContentType()) {
            case 8: {
                this.logger.sds.log(100000, 131444, (Object)mediaContent.getContentName());
                this.sds.sendResult(sDSCall.id, string, GCFContainer.MEDIA_PLAYMODE_SET_RESULT.appendObject(new StringBuffer(), GCFContainer.MEDIA_RESULT_NOT_READABLE).toString());
                break;
            }
            case 0: 
            case 1: 
            case 3: {
                AbstractMultiMediaContent abstractMultiMediaContent = (AbstractMultiMediaContent)mediaContent;
                GCFConst gCFConst = GCFContainer.MEDIA_PLAYMODE.getValue(string2);
                if (gCFConst.id == GCFContainer.PLAYMODE_INTRO_ON.id) {
                    this.logger.sds.log(10000, 131445, (Object)mediaContent.getContentName());
                    this.sendErrorResult(sDSCall, string);
                }
                else {
                    if (gCFConst.id == GCFContainer.PLAYMODE_INTRO_OFF.id) {
                        if (!abstractMultiMediaContent.stopScan()) {
                            this.sendAppCallErrorResult(sDSCall, string, mediaContent);
                        }
                        else {
                            this.sendOKResult(sDSCall, string);
                        }
                    }
                    else {
                        if (gCFConst.id == GCFContainer.PLAYMODE_MIX_ON.id) {
                            if (!abstractMultiMediaContent.startMix()) {
                                this.sendAppCallErrorResult(sDSCall, string, mediaContent);
                            }
                            else {
                                this.sendOKResult(sDSCall, string);
                            }
                        }
                        else {
                            if (gCFConst.id == GCFContainer.PLAYMODE_MIX_OFF.id) {
                                if (!abstractMultiMediaContent.stopMix()) {
                                    this.sendAppCallErrorResult(sDSCall, string, mediaContent);
                                }
                                else {
                                    this.sendOKResult(sDSCall, string);
                                }
                            }
                            else {
                                if (!(gCFConst.id != GCFContainer.PLAYMODE_REPEAT_OFF.id && gCFConst.id != GCFContainer.PLAYMODE_REPEAT_DEVICE.id && gCFConst.id != GCFContainer.PLAYMODE_REPEAT_DIRECTORY.id && gCFConst.id != GCFContainer.PLAYMODE_REPEAT_TRACK.id)) {
                                    int n = 0;
                                    if (gCFConst.id == GCFContainer.PLAYMODE_REPEAT_TRACK.id) {
                                        n = 4;
                                    } else if (gCFConst.id == GCFContainer.PLAYMODE_REPEAT_DIRECTORY.id) {
                                        n = 3;
                                    } else if (gCFConst.id == GCFContainer.PLAYMODE_REPEAT_DEVICE.id) {
                                        n = 1;
                                    }
                                    if (!abstractMultiMediaContent.setRepeatMode(n)) {
                                        this.sendAppCallErrorResult(sDSCall, string, mediaContent);
                                    }
                                    else {
                                        this.sendOKResult(sDSCall, string);
                                    }
                                }
                            }
                        }
                    }
                }
                break;
            }
            case 2: 
            case 4: 
            case 5: 
            case 6: 
            case 7: {
                this.sendInvalidResult(sDSCall, string, mediaContent);
                break;
            }
            default: {
                this.logger.sds.log(100000, 131446, (Object)sDSCall.name, (long)sDSCall.id);
                this.sds.sendResult(sDSCall.id, string, GCFContainer.SDS_ERROR.id);
            }
        }
    }

    private void processGroupNext(SDSCall sDSCall, String string, String string2) {
        MediaContent mediaContent = this.media.contentMgr.getActiveContent();
        switch (mediaContent.getContentType()) {
            case 8: {
                this.logger.sds.log(100000, 131444, (Object)mediaContent.getContentName());
                this.sds.sendResult(sDSCall.id, string, GCFContainer.MEDIA_TRACK_SELECT_RESULT.appendObject(new StringBuffer(), GCFContainer.MEDIA_RESULT_NOT_READABLE).toString());
                break;
            }
            case 1: {
                AbstractMultiMediaContent abstractMultiMediaContent = (AbstractMultiMediaContent)mediaContent;
                if (!abstractMultiMediaContent.nextFolder()) {
                    this.sendAppCallErrorResult(sDSCall, string, mediaContent);
                    break;
                }
                this.sendOKResult(sDSCall, string);
                break;
            }
            case 0: 
            case 2: 
            case 3: 
            case 4: 
            case 5: 
            case 6: 
            case 7: {
                this.sendInvalidResult(sDSCall, string, mediaContent);
                break;
            }
            default: {
                this.logger.sds.log(100000, 131446, (Object)sDSCall.name, (long)sDSCall.id);
                this.sds.sendResult(sDSCall.id, string, GCFContainer.SDS_ERROR.id);
            }
        }
    }

    private void processGroupPrev(SDSCall sDSCall, String string, String string2) {
        MediaContent mediaContent = this.media.contentMgr.getActiveContent();
        switch (mediaContent.getContentType()) {
            case 8: {
                this.logger.sds.log(100000, 131444, (Object)mediaContent.getContentName());
                this.sds.sendResult(sDSCall.id, string, GCFContainer.MEDIA_TRACK_SELECT_RESULT.appendObject(new StringBuffer(), GCFContainer.MEDIA_RESULT_NOT_READABLE).toString());
                break;
            }
            case 1: {
                AbstractMultiMediaContent abstractMultiMediaContent = (AbstractMultiMediaContent)mediaContent;
                if (!abstractMultiMediaContent.prevFolder()) {
                    this.sendAppCallErrorResult(sDSCall, string, mediaContent);
                    break;
                }
                this.sendOKResult(sDSCall, string);
                break;
            }
            case 0: 
            case 2: 
            case 3: 
            case 4: 
            case 5: 
            case 6: 
            case 7: {
                this.sendInvalidResult(sDSCall, string, mediaContent);
                break;
            }
            default: {
                this.logger.sds.log(100000, 131446, (Object)sDSCall.name, (long)sDSCall.id);
                this.sds.sendResult(sDSCall.id, string, GCFContainer.SDS_ERROR.id);
            }
        }
    }

    private void processGroupUp(SDSCall sDSCall, String string, String string2) {
        MediaContent mediaContent = this.media.contentMgr.getActiveContent();
        switch (mediaContent.getContentType()) {
            case 8: {
                this.logger.sds.log(100000, 131444, (Object)mediaContent.getContentName());
                this.sds.sendResult(sDSCall.id, string, GCFContainer.MEDIA_GROUP_BACK_RESULT.appendObject(new StringBuffer(), GCFContainer.MEDIA_RESULT_NOT_READABLE).toString());
                break;
            }
            case 1: {
                DataContent dataContent = (DataContent)mediaContent;
                if (dataContent.isBrowsingRootFolder()) {
                    this.sds.sendResult(sDSCall.id, string, GCFContainer.MEDIA_GROUP_BACK_RESULT.appendObject(new StringBuffer(), GCFContainer.MEDIA_RESULT_DISABLED).toString());
                    break;
                }
                if (!dataContent.changeToParentFolder(0)) {
                    this.sendAppCallErrorResult(sDSCall, string, mediaContent);
                    break;
                }
                this.sendOKResult(sDSCall, string);
                break;
            }
            case 0: 
            case 2: 
            case 3: 
            case 4: 
            case 5: 
            case 6: 
            case 7: {
                this.sendInvalidResult(sDSCall, string, mediaContent);
                break;
            }
            default: {
                this.logger.sds.log(100000, 131446, (Object)sDSCall.name, (long)sDSCall.id);
                this.sds.sendResult(sDSCall.id, string, GCFContainer.SDS_ERROR.id);
            }
        }
    }

    private void processTrackNext(SDSCall sDSCall, String string, String string2) {
        MediaContent mediaContent = this.media.contentMgr.getActiveContent();
        switch (mediaContent.getContentType()) {
            case 8: {
                this.logger.sds.log(100000, 131444, (Object)mediaContent.getContentName());
                this.sds.sendResult(sDSCall.id, string, GCFContainer.MEDIA_TRACK_SELECT_RESULT.appendObject(new StringBuffer(), GCFContainer.MEDIA_RESULT_NOT_READABLE).toString());
                break;
            }
            case 0: 
            case 1: 
            case 2: 
            case 3: 
            case 4: {
                AbstractMultiMediaContent abstractMultiMediaContent = (AbstractMultiMediaContent)mediaContent;
                if (!abstractMultiMediaContent.nextTrack()) {
                    this.sendAppCallErrorResult(sDSCall, string, mediaContent);
                    break;
                }
                this.sendOKResult(sDSCall, string);
                break;
            }
            case 5: 
            case 6: 
            case 7: {
                this.sendInvalidResult(sDSCall, string, mediaContent);
                break;
            }
            default: {
                this.logger.sds.log(100000, 131446, (Object)sDSCall.name, (long)sDSCall.id);
                this.sds.sendResult(sDSCall.id, string, GCFContainer.SDS_ERROR.id);
            }
        }
    }

    private void processTrackPrevious(SDSCall sDSCall, String string, String string2) {
        MediaContent mediaContent = this.media.contentMgr.getActiveContent();
        switch (mediaContent.getContentType()) {
            case 8: {
                this.logger.sds.log(100000, 131444, (Object)mediaContent.getContentName());
                this.sds.sendResult(sDSCall.id, string, GCFContainer.MEDIA_TRACK_SELECT_RESULT.appendObject(new StringBuffer(), GCFContainer.MEDIA_RESULT_NOT_READABLE).toString());
                break;
            }
            case 0: 
            case 1: 
            case 2: 
            case 3: 
            case 4: {
                AbstractMultiMediaContent abstractMultiMediaContent = (AbstractMultiMediaContent)mediaContent;
                if (!abstractMultiMediaContent.prevTrack()) {
                    this.sendAppCallErrorResult(sDSCall, string, mediaContent);
                    break;
                }
                this.sendOKResult(sDSCall, string);
                break;
            }
            case 5: 
            case 6: 
            case 7: {
                this.sendInvalidResult(sDSCall, string, mediaContent);
                break;
            }
            default: {
                this.logger.sds.log(100000, 131446, (Object)sDSCall.name, (long)sDSCall.id);
                this.sds.sendResult(sDSCall.id, string, GCFContainer.SDS_ERROR.id);
            }
        }
    }

    private void processTrackSelect(SDSCall sDSCall, String string, String string2) {
        MediaContent mediaContent = this.media.contentMgr.getActiveContent();
        switch (mediaContent.getContentType()) {
            case 1: {
                this.logger.sds.log(100000, 131447, (Object)mediaContent.getContentName());
                this.sds.sendResult(sDSCall.id, string, GCFContainer.MEDIA_TRACK_SELECT_RESULT.appendObject(new StringBuffer(), GCFContainer.MEDIA_RESULT_DISABLED).toString());
                break;
            }
            case 8: {
                this.logger.sds.log(100000, 131444, (Object)mediaContent.getContentName());
                this.sds.sendResult(sDSCall.id, string, GCFContainer.MEDIA_TRACK_SELECT_RESULT.appendObject(new StringBuffer(), GCFContainer.MEDIA_RESULT_NOT_READABLE).toString());
                break;
            }
            case 0: 
            case 3: {
                int n = GCFContainer.MEDIA_TRACK_NUMBER.getInteger(string2) - 1;
                if (!((AbstractMultiMediaContent)mediaContent).hasTrack(n)) {
                    this.logger.sds.log(10000, 131448, (long)(n + 1));
                    this.sds.sendResult(sDSCall.id, string, GCFContainer.MEDIA_TRACK_SELECT_RESULT.appendObject(new StringBuffer(), GCFContainer.MEDIA_RESULT_RANGE_ERROR).toString());
                    break;
                }
                if (!((AbstractMultiMediaContent)mediaContent).setTrackNo(n)) {
                    this.sendAppCallErrorResult(sDSCall, string, mediaContent);
                    break;
                }
                this.sendOKResult(sDSCall, string);
                break;
            }
            case 2: 
            case 4: 
            case 5: 
            case 6: 
            case 7: {
                this.sendInvalidResult(sDSCall, string, mediaContent);
                break;
            }
            default: {
                this.logger.sds.log(100000, 131446, (Object)sDSCall.name, (long)sDSCall.id);
                this.sds.sendResult(sDSCall.id, string, GCFContainer.SDS_ERROR.id);
            }
        }
    }

    private void processVESelect(SDSCall sDSCall, String string, String string2) {
        int n = GCFContainer.VE_ID.getInteger(string2);
        if (!this.veMgr.isMediumAvailable(n)) {
            this.logger.sds.log(10000, 131442);
            this.sds.sendResult(sDSCall.id, string, GCFContainer.MEDIA_RESULT_RANGE_ERROR.id);
        } else if (!this.veMgr.selectMedium(n)) {
            this.sendAppCallErrorResult(sDSCall, string);
        } else {
            this.sendOKResult(sDSCall, string);
        }
    }

    private void processMediumStore(SDSCall sDSCall, String string, String string2) {
        if (!this.veMgr.hasMemory()) {
            this.logger.sds.log(10000, 131449);
            this.sds.sendResult(sDSCall.id, string, GCFContainer.MEDIA_MEDIUM_STORE_RESULT.appendObject(new StringBuffer(), GCFContainer.MEDIA_MEDIUMSTORE_RESULT_NO_MEMORY).toString());
        } else {
            this.veMgr.prepareVE();
            if (!this.veMgr.isMediumIDAvailable()) {
                this.logger.sds.log(10000, 131450);
                this.sds.sendResult(sDSCall.id, string, GCFContainer.MEDIA_MEDIUM_STORE_RESULT.appendObject(new StringBuffer(), GCFContainer.MEDIA_MEDIUMSTORE_RESULT_NO_ID).toString());
            } else {
                int n = this.veMgr.getVEID();
                if (n >= 0) {
                    this.logger.sds.log(10000, 131451);
                    StringBuffer stringBuffer = new StringBuffer();
                    GCFContainer.MEDIA_MEDIUM_STORE_RESULT.appendObject(stringBuffer, GCFContainer.MEDIA_MEDIUMSTORE_RESULT_STORED);
                    GCFContainer.VE_ID.appendString(stringBuffer, Integer.toString(n));
                    this.sds.sendResult(sDSCall.id, string, stringBuffer.toString());
                } else {
                    this.sendOKResult(sDSCall, string);
                }
            }
        }
    }

    private void processVECreate(SDSCall sDSCall, String string, String string2) {
        int n = GCFContainer.VE_ID.getInteger(string2);
        this.veMgr.createVE(n);
        this.sendOKResult(sDSCall, string);
    }

    private void processVEDataGet(SDSCall sDSCall, String string, String string2) {
        if (this.currentVEID > -2) {
            StringBuffer stringBuffer = new StringBuffer();
            GCFContainer.SYSTEM_VE_DATA_GET_RESULT.appendObject(stringBuffer, GCFContainer.SYSTEM_RESULT_OK);
            GCFContainer.VE_CATEGORY.appendObject(stringBuffer, GCFContainer.VE_CATEGORY_MEDIA);
            GCFContainer.VE_ID.appendString(stringBuffer, Integer.toString(this.currentVEID));
            this.sds.sendResult(sDSCall.id, string, stringBuffer.toString());
        } else {
            this.sendErrorResult(sDSCall, string);
        }
        this.currentVEID = -2;
    }

    private void processVEDelete(SDSCall sDSCall, String string, String string2) {
        int n = GCFContainer.VE_ID.getInteger(string2);
        this.veMgr.deleteVE(n);
        this.sendOKResult(sDSCall, string);
    }

    private void processVEListGet(SDSCall sDSCall, String string, String string2) {
        int[] nArray = null;
        int n = GCFContainer.VE_CATEGORY.getValue((String)string2).id;
        if (n == GCFContainer.VE_CATEGORY_MEDIA.id) {
            nArray = this.veMgr.getVEIDList();
        } else if (n == GCFContainer.VE_CATEGORY_MEDIA_CURRENT.id) {
            nArray = this.veMgr.getVEIDList();
        }
        StringBuffer stringBuffer = new StringBuffer();
        GCFContainer.SYSTEM_VE_LIST_GET_RESULT.appendObject(stringBuffer, GCFContainer.SYSTEM_RESULT_OK);
        GCFContainer.VE_ID_LIST.appendObject(stringBuffer, GCFList.intArrayToGCFList(nArray));
        this.sds.sendResult(sDSCall.id, string, stringBuffer.toString());
    }

    private void processVideoSet(SDSCall sDSCall, String string, String string2) {
        int n = GCFContainer.SYSTEM_VIDEO_APPLICATION.getValue((String)string2).id;
        if (n == GCFContainer.SYSTEM_VIDEO_MEDIA_JUKEBOX.id) {
            int n2 = 6;
            if (!this.media.config.isSourceInstalled(n2)) {
                this.logger.sds.log(10000, 131432);
                this.sendErrorResult(sDSCall, string);
            } else if (this.media.sourceCtrl.getActiveSourceType() == 6) {
                MediaContent mediaContent = this.media.contentMgr.getActiveContent();
                if (mediaContent.getContentType() != 1) {
                    this.logger.sds.log(100000, 131446, (Object)sDSCall.name, (long)sDSCall.id);
                    this.sendErrorResult(sDSCall, string);
                } else {
                    ((DataContent)mediaContent).changeToRootFolder(0);
                    this.sendOKResult(sDSCall, string);
                }
            } else if (!this.media.sourceCtrl.activateSource(n2)) {
                this.logger.sds.log(10000, 131433);
                this.sendErrorResult(sDSCall, string);
            } else {
                this.sendOKResult(sDSCall, string);
            }
        } else if (n == GCFContainer.SYSTEM_VIDEO_MEDIA_PLAYLISTS.id) {
            int n3 = 0;
            this.processCategorySet(sDSCall, string, string2, n3);
        } else if (n == GCFContainer.SYSTEM_VIDEO_MEDIA_ALBUMS.id) {
            int n4 = 4;
            this.processCategorySet(sDSCall, string, string2, n4);
        } else if (n == GCFContainer.SYSTEM_VIDEO_MEDIA_ARTISTS.id) {
            int n5 = 1;
            this.processCategorySet(sDSCall, string, string2, n5);
        } else if (n == GCFContainer.SYSTEM_VIDEO_MEDIA_AUDIOBOOKS.id) {
            int n6 = 18;
            this.processCategorySet(sDSCall, string, string2, n6);
        } else if (n == GCFContainer.SYSTEM_VIDEO_MEDIA_COMPOSERS.id) {
            int n7 = 11;
            this.processCategorySet(sDSCall, string, string2, n7);
        } else if (n == GCFContainer.SYSTEM_VIDEO_MEDIA_GENRES.id) {
            int n8 = 8;
            this.processCategorySet(sDSCall, string, string2, n8);
        } else if (n == GCFContainer.SYSTEM_VIDEO_MEDIA_MOVIES.id) {
            int n9 = 15;
            this.processCategorySet(sDSCall, string, string2, n9);
        } else if (n == GCFContainer.SYSTEM_VIDEO_MEDIA_PICTURES.id) {
            int n10 = 16;
            this.processCategorySet(sDSCall, string, string2, n10);
        } else if (n == GCFContainer.SYSTEM_VIDEO_MEDIA_SONGS.id) {
            int n11 = 7;
            this.processCategorySet(sDSCall, string, string2, n11);
        } else if (n == GCFContainer.SYSTEM_VIDEO_MEDIA_VOICE_MEMOS.id) {
            int n12 = 17;
            this.processCategorySet(sDSCall, string, string2, n12);
        } else if (n == GCFContainer.SYSTEM_VIDEO_MEDIA_INFO.id) {
            MediaContent mediaContent = this.media.contentMgr.getActiveContent();
            if (mediaContent.getContentType() != 1) {
                this.logger.sds.log(100000, 131446, (Object)sDSCall.name, (long)sDSCall.id);
                this.sendErrorResult(sDSCall, string);
            } else {
                this.logger.sm.log(1000000, 131452);
                ATIPServices.getHMIService().fireSMEvent(0, 20115);
                this.sendOKResult(sDSCall, string);
            }
        } else {
            this.logger.sds.log(10000, 131453, (Object)string2);
            this.sendErrorResult(sDSCall, string);
        }
    }

    private void processCategorySet(SDSCall sDSCall, String string, String string2, int n) {
        MediaContent mediaContent = this.media.contentMgr.getActiveContent();
        if (this.media.sourceCtrl.getActiveSourceType() != 6) {
            this.logger.sds.log(100000, 131454, (Object)sDSCall.name, (long)sDSCall.id);
            this.sds.sendResult(sDSCall.id, string, GCFContainer.SYSTEM_VIDEO_SET_RESULT.appendObject(new StringBuffer(), GCFContainer.SYSTEM_RESULT_DISABLED).toString());
        } else if (mediaContent.getContentType() != 1) {
            this.logger.sds.log(100000, 131446, (Object)sDSCall.name, (long)sDSCall.id);
            this.sendErrorResult(sDSCall, string);
        } else if (!((DataContent)mediaContent).hasCategoryFolder(n)) {
            this.logger.sds.log(100000, 131455);
            this.sds.sendResult(sDSCall.id, string, GCFContainer.SYSTEM_VIDEO_SET_RESULT.appendObject(new StringBuffer(), GCFContainer.SYSTEM_RESULT_DISABLED).toString());
        } else if (!((DataContent)mediaContent).changeToCategoryFolder(0, n)) {
            this.sendAppCallErrorResult(sDSCall, string, mediaContent);
        } else {
            this.sendOKResult(sDSCall, string);
        }
    }

    void sendInvalidResult(SDSCall sDSCall, String string, MediaSource mediaSource) {
        this.logger.sds.log(100000, 131456, (Object)mediaSource.getSourceName(), (Object)sDSCall.name, (long)sDSCall.id);
        this.sds.sendResult(sDSCall.id, string, GCFContainer.SDS_ERROR.id);
    }

    private void sendInvalidResult(SDSCall sDSCall, String string, MediaContent mediaContent) {
        this.logger.sds.log(100000, 131457, (Object)mediaContent.getContentName(), (Object)sDSCall.name, (long)sDSCall.id);
        this.sds.sendResult(sDSCall.id, string, GCFContainer.SDS_ERROR.id);
    }

    private void sendAppCallErrorResult(SDSCall sDSCall, String string, MediaContent mediaContent) {
        this.logger.sds.log(10000, 131458, (Object)mediaContent.getContentName(), (Object)sDSCall.name, (long)sDSCall.id);
        this.sds.sendResult(sDSCall.id, string, GCFContainer.SDS_ERROR.id);
    }

    private void sendAppCallErrorResult(SDSCall sDSCall, String string) {
        this.logger.sds.log(10000, 131459, (Object)sDSCall.name, (long)sDSCall.id);
        this.sds.sendResult(sDSCall.id, string, GCFContainer.SDS_ERROR.id);
    }

    private void sendErrorResult(SDSCall sDSCall, String string) {
        this.logger.sds.log(10000, 131460, (Object)sDSCall.name, (long)sDSCall.id);
        this.sds.sendResult(sDSCall.id, string, GCFContainer.SDS_ERROR.id);
    }

    private void sendOKResult(SDSCall sDSCall, String string) {
        this.logger.sds.log(10000000, 131461, (Object)sDSCall.name, (long)sDSCall.id);
        this.sds.sendResult(sDSCall.id, string, GCFContainer.SDS_OK.id);
    }

    void sendVEDeleteEvent(int n) {
        this.currentVEID = n;
        GCFConst gCFConst = GCFContainer.VE_DELETE;
        int n2 = gCFConst.id;
        this.logger.sds.log(10000000, 131462, (Object)gCFConst.name, (long)n2);
        this.sds.sendSDSEvent(n2, GCFContainer.VE_CATEGORY_MEDIA.id);
    }

    void sendVEPlayEvent(int n) {
        this.currentVEID = n;
        GCFConst gCFConst = GCFContainer.VE_READOUT;
        int n2 = gCFConst.id;
        this.logger.sds.log(10000000, 131462, (Object)gCFConst.name, (long)n2);
        this.sds.sendSDSEvent(n2, GCFContainer.VE_CATEGORY_MEDIA.id);
    }

    public void registerSDSService(SDSService sDSService) {
        this.sds = sDSService;
        this.logger.sds.log(10000000, 131463);
    }

    public void deregisterSDSService(SDSService sDSService) {
        if (this.sds == sDSService) {
            this.sds = null;
            this.logger.sds.log(10000000, 131464);
        }
    }

    public void sessionEnded() {
    }

    public void pttTyped() {
    }

    void fullInit() {
        this.veMgr.loadVEList();
    }
}


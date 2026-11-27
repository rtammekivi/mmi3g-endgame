/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.tvbroadcast;

import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.MediaPlayer;
import de.audi.tghu.media.app.source.TVTunerSource;
import de.audi.tghu.media.app.tvbroadcast.TVContent;
import java.util.StringTokenizer;
import org.dsi.ifc.tvtuner.DSITVTunerListener;
import org.dsi.ifc.tvtuner.EPGFullInfo;
import org.dsi.ifc.tvtuner.EPGFullProgramInfo;
import org.dsi.ifc.tvtuner.EPGShortInfo;
import org.dsi.ifc.tvtuner.EPGShortProgramInfo;
import org.dsi.ifc.tvtuner.EWSInfo;
import org.dsi.ifc.tvtuner.EWSTime;
import org.dsi.ifc.tvtuner.ProgramInfo;
import org.dsi.ifc.tvtuner.ServiceInfo;
import org.dsi.ifc.tvtuner.Time;

public class TVDiagnosis {
    public static final String CMD_UPDATE_SERVICE_LIST = "tv.update.service.list";
    public static final String CMD_EPG_LIST = "tv.epg.list";
    public static final String CMD_EPG_PROGRESS = "tv.epg.progress";
    public static final String CMD_EPG_DETAILS = "tv.epg.details";
    public static final String CMD_NORM_LIST = "tv.norm.list";
    public static final String CMD_TV_NORM_ACTIVE = "tv.norm.active";
    public static final String CMD_TUNER_STATE = "tv.tuner.state";
    public static final String CMD_AUDIOCHANNELS = "tv.audiochannels";
    public static final String CMD_MUTE_STATE = "tv.mute";
    public static final String CMD_SHOW_INFOBAR = "tv.show.infobar";
    public static final String CMD_TUNED_SERVICE = "tv.tuned.service";
    public static final String CMD_TV_TYPE = "tv.type";
    public static final String CMD_EWS_LIST = "tv.ews.list";
    public static final String CMD_CAS_INFO = "tv.cas";
    public static final String CMD_AUTOSTORE_RUNNING = "tv.autostore.running";
    private final MediaPlayer mp;
    private final Logger logger;

    public TVDiagnosis(MediaPlayer mediaPlayer) {
        this.mp = mediaPlayer;
        this.logger = mediaPlayer.getLogger();
    }

    public int processCommand(String string, Object object) {
        try {
            this.logger.main.log((int)1000, (String)"TVDiagnosis.processCommand(%1, %2)", (Object)string, (Object)object);
            if (string.equals((Object)CMD_AUDIOCHANNELS)) {
                this.cmdAudioChannels((Object)object);
            } else if (string.equals((Object)CMD_AUTOSTORE_RUNNING)) {
                this.cmdAutostoreRunning((Object)object);
            } else if (string.equals((Object)CMD_CAS_INFO)) {
                this.cmdCASInfo((Object)object);
            } else if (string.equals((Object)CMD_MUTE_STATE)) {
                this.cmdMuteState((Object)object);
            } else if (string.equals((Object)CMD_NORM_LIST)) {
                this.cmdUpdateTVNormList();
            } else if (string.equals((Object)CMD_SHOW_INFOBAR)) {
                this.cmdShowInfobar((Object)object);
            } else if (string.equals((Object)CMD_EPG_PROGRESS)) {
                this.cmdSimulateEPGProgress();
            } else if (string.equals((Object)CMD_EPG_LIST)) {
                this.cmdEPGList();
            } else if (string.equals((Object)CMD_TUNED_SERVICE)) {
                this.cmdTunedService((Object)object);
            } else if (string.equals((Object)CMD_TUNER_STATE)) {
                this.cmdTunerState((Object)object);
            } else if (string.equals((Object)CMD_TV_NORM_ACTIVE)) {
                this.cmdUpdateTVNorm((Object)object);
            } else if (string.equals((Object)CMD_UPDATE_SERVICE_LIST)) {
                this.cmdUpdateServiceList((Object)object);
            } else if (string.equals((Object)CMD_TV_TYPE)) {
                this.cmdTVType((Object)object);
            } else if (string.equals((Object)CMD_EWS_LIST)) {
                this.cmdEWSList();
            } else if (string.equals((Object)CMD_EPG_DETAILS)) {
                this.cmdEPGDetails();
            } else {
                return -10;
            }
            return 0;
        }
        catch (IllegalArgumentException illegalArgumentException) {
            this.logger.main.log((int)1000, (String)"TVDiagnosis.processCommand(%1, %2)", (Object)string, (Object)object, (Throwable)illegalArgumentException);
            return -3;
        }
        catch (Exception exception) {
            this.logger.main.log((int)1000, (String)"TVDiagnosis.processCommand(%1, %2)", (Object)string, (Object)object, (Throwable)exception);
            return -1;
        }
    }

    private void cmdEWSList() {
        EWSInfo[] eWSInfoArray = new EWSInfo[3];
        eWSInfoArray[0] = new EWSInfo();
        eWSInfoArray[0].warningType = 2;
        eWSInfoArray[0].warningTime = new EWSTime((short)14, (short)45, (short)0);
        eWSInfoArray[0].areaCodeList = new short[]{845};
        eWSInfoArray[1] = new EWSInfo();
        eWSInfoArray[1].warningType = 1;
        eWSInfoArray[2] = new EWSInfo();
        eWSInfoArray[2].warningType = 3;
        eWSInfoArray[2].warningTime = new EWSTime((short)99, (short)99, (short)99);
        eWSInfoArray[2].areaCodeList = new short[]{845, 1445};
        this.getDSITVTunerListener().updateEWSInfoList(eWSInfoArray, (int)1);
    }

    private void cmdShowInfobar(Object object) {
        String string = this.toString((Object)object);
        ProgramInfo programInfo = new ProgramInfo();
        if ("analog".equals((Object)string)) {
            programInfo.serviceInfo = new ServiceInfo((String)"Analog", (long)666L, (int)1, (int)0);
        } else if ("digital".equals((Object)string)) {
            programInfo.serviceInfo = new ServiceInfo((String)"Digital", (long)667L, (int)2, (int)0);
            programInfo.nowStartTime = new Time((short)16, (short)15);
            programInfo.nowEndTime = new Time((short)17, (short)0);
            programInfo.epgQuickInfo = "Digitaler Sender";
        } else if ("radio".equals((Object)string)) {
            programInfo.serviceInfo = new ServiceInfo((String)"Radio", (long)668L, (int)3, (int)0);
            programInfo.nowStartTime = new Time((short)20, (short)15);
            programInfo.nowEndTime = new Time((short)21, (short)45);
            programInfo.epgQuickInfo = "Radio Sender";
        } else {
            throw new IllegalArgumentException((String)"Unknown parameter!");
        }
        this.getDSITVTunerListener().updateSelectedService((ProgramInfo)programInfo, (int)1);
        TVContent tVContent = this.getTVContent();
        tVContent.modelBank.tvSwichScreenChoice.setValue((int)0);
        tVContent.modelBank.tvDynamicStationList.fireEvent((int)0);
        tVContent.modelBank.tvMemoryList.fireEvent((int)0);
    }

    private void cmdEPGList() {
        this.getDSITVTunerListener().updateEPGListData(TVDiagnosis.createEPGList(), (int)1);
    }

    private void cmdEPGDetails() {
        EPGFullInfo ePGFullInfo = new EPGFullInfo();
        ePGFullInfo.NowProgramInfo = new EPGFullProgramInfo();
        ePGFullInfo.NowProgramInfo.shortInfo = new EPGShortProgramInfo();
        ePGFullInfo.NowProgramInfo.shortInfo.programInfo = "Linux-Kernel 2.6.25 ver\u00f6ffentlicht";
        ePGFullInfo.NowProgramInfo.shortInfo.startTime = new Time((short)16, (short)30);
        ePGFullInfo.NowProgramInfo.shortInfo.endTime = new Time((short)17, (short)45);
        ePGFullInfo.NowProgramInfo.contentGroup = 9;
        ePGFullInfo.NowProgramInfo.epgPage1 = "Nach knapp zw\u00f6lf Wochen Entwicklungszeit hat Linus Torvalds heute die Linux-Version 2.6.25 freigegeben. Sie bringt wie jede neue Version der Hauptenticklungslinie einige Verbesserungen an Hardware-Unterst\u00fctzung und Infrastruktur, f\u00fcr die die Entwickler ";
        ePGFullInfo.NowProgramInfo.epgPage2 = "\u00fcber eine Millionen des knapp neun Millionen Zeilen umfassenden Linux-Quellcodes ver\u00e4nderten. So verbesserten die Kernel-Hacker die bereits mit 2.6.24 \u00fcberarbeitete WLAN-Unterst\u00fctzung weiter und integrierten erneut einige weitere Treiber f\u00fcr ";
        ePGFullInfo.NowProgramInfo.epgPage3 = "verschiedene WLAN-Hardware \u0096 darunter den f\u00fcr Atheros-WLAN-Chips geeigneten Madwifi-Nachfolger Ath5k. Auch f\u00fcr Realtime-Umgebungen gab es wieder einige Verbesserungen \u0096 unter anderem an dem noch jungen und mit Programmen und deren Threads jonglierenden ";
        ePGFullInfo.NowProgramInfo.epgPage4 = "Completely Fair Scheduler (CFS). Erheblich fortgeschritten ist auch die Entwicklung des seit einigen Monaten zu Test- und Entwicklungszwecken integrierten Ext4-Dateisystems. Erstmals dabei ist hingegen das Sicherheitsframework Smack, ...";
        ePGFullInfo.NextProgramInfo = new EPGFullProgramInfo();
        ePGFullInfo.NextProgramInfo.shortInfo = new EPGShortProgramInfo();
        ePGFullInfo.NextProgramInfo.shortInfo.programInfo = "Big Blue \u00fcbertrifft die Erwartungen";
        ePGFullInfo.NextProgramInfo.shortInfo.startTime = new Time((short)17, (short)45);
        ePGFullInfo.NextProgramInfo.shortInfo.endTime = new Time((short)19, (short)0);
        ePGFullInfo.NextProgramInfo.contentGroup = 15;
        ePGFullInfo.NextProgramInfo.epgPage1 = "Die Erwartungen waren hoch. Anders als bei j\u00fcngeren Unternehmen rechneten die Anleger bei dem zum Systemdienstleister gewandelten B\u00fcromaschinen-Veteranen IBM mit einem starken Ergebnis mit Umsatzwachstum und deutlich gestiegenem Gewinn. Von der Sorge, ";
        ePGFullInfo.NextProgramInfo.epgPage2 = "die US-Finanzkrise k\u00f6nne auf die IT-Branche durchschlagen, war bei IBM keine Spur. Die Wall Street erwartete Gro\u00dfes von Big Blue: Der Gewinn pro Aktie werde bei Ums\u00e4tzen um 23,7 Milliarden US-Dollar um mindestens 20 Prozent auf 1,45 bis 1,50 US-Dollar ";
        ePGFullInfo.NextProgramInfo.epgPage3 = "anziehen, darin waren sich die Analysten einig. IBM hat die Finanzauguren trotz der hohen Erwartungen \u00fcberraschen k\u00f6nnen. Im Vergleich zum Vorjahresabschnitt konnte IBM im ersten Quartal 2008 seinen Umsatz von 22,03 Milliarden US-Dollar um 11 Prozent auf ";
        ePGFullInfo.NextProgramInfo.epgPage4 = "24,5 Milliarden US-Dollar (15,4 Milliarden Euro) steigern, teilte das Unternehmen am heutigen Mittwochabend nach B\u00f6rsenschluss in Armonk (US-Bundesstaat New York) mit. Der Nettogewinn wuchs um 26 Prozent von 1,84 auf 2,32 Milliarden US-Dollar ...";
        this.getDSITVTunerListener().updateEPGDetailData((EPGFullInfo)ePGFullInfo, (int)1);
    }

    private void cmdUpdateServiceList(Object object) {
        int n = this.toInteger((Object)object);
        ServiceInfo[] serviceInfoArray = new ServiceInfo[n];
        for (int i = 0; i < n; ++i) {
            serviceInfoArray[i] = new ServiceInfo((String)("Service " + i), (long)((long)(-i)), (int)1, (int)0);
        }
        this.getDSITVTunerListener().updateServiceList(serviceInfoArray, (int)1);
    }

    private void cmdTVType(Object object) {
        ServiceInfo serviceInfo = this.getTVContent().storage.getTunedService();
        serviceInfo.tvtype = this.toInteger((Object)object);
        ProgramInfo programInfo = new ProgramInfo();
        programInfo.serviceInfo = serviceInfo;
        this.getDSITVTunerListener().updateSelectedService((ProgramInfo)programInfo, (int)1);
    }

    private void cmdTunedService(final Object o) {
        String string;
        long long1;
        int integer;
        try {
            final StringTokenizer stringTokenizer = new StringTokenizer(((String)o).trim(), ",");
            string = this.toString(stringTokenizer.nextToken());
            long1 = this.toLong(stringTokenizer.nextToken());
            integer = this.toInteger(stringTokenizer.nextToken());
        }
        catch (final Exception ex) {
            throw new IllegalArgumentException(ex.getMessage());
        }
        final ProgramInfo programInfo = new ProgramInfo();
        programInfo.serviceInfo = new ServiceInfo(string, long1, integer, 1);
        programInfo.channelName = string;
        this.getDSITVTunerListener().updateSelectedService(programInfo, 1);
    }

    private void cmdSimulateEPGProgress() {
        new Thread(){

            public void run() {
                try {
                    for (int i = 0; i <= 10; ++i) {
                        ((TVDiagnosis)TVDiagnosis.this).getDSITVTunerListener().updateEPGProgress((byte)((byte)(i * 10)), (int)1);
                        Thread.sleep((long)1000L);
                    }
                }
                catch (Exception exception) {
                    ((TVDiagnosis)TVDiagnosis.this).logger.main.log((int)1000, (String)"TVDiagnosis.cmdSimulateEPGProgress() failed!", (Throwable)exception);
                }
            }
        }.start();
    }

    private void cmdUpdateTVNormList() {
        int[] nArray = new int[]{1, 2, 3, 4, 5, 6, 7, 8, 9, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 32, 33, 34, 35, 36, 37};
        this.getDSITVTunerListener().updateTVNormList(nArray, (int)1);
    }

    private void cmdUpdateTVNorm(Object object) {
        int n;
        try {
            String string = ((String)object).trim();
            if (string.startsWith((String)"0x")) {
                string = string.substring((int)2);
            }
            n = Integer.valueOf((String)string, (int)16).intValue();
        }
        catch (Exception exception) {
            throw new IllegalArgumentException((String)exception.getMessage());
        }
        this.getDSITVTunerListener().updateTVNormArea((int)n, (int)1);
    }

    private void cmdTunerState(Object object) {
        int n = this.toInteger((Object)object);
        this.getDSITVTunerListener().updateTunerState((int)n, (int)1);
    }

    private void cmdAudioChannels(final Object o) {
        short short1;
        int int1;
        try {
            final StringTokenizer stringTokenizer = new StringTokenizer(((String)o).trim(), " ");
            String s = stringTokenizer.nextToken();
            if (s.startsWith("0x")) {
                s = s.substring(2);
            }
            String s2 = stringTokenizer.nextToken();
            if (s2.startsWith("0x")) {
                s2 = s2.substring(2);
            }
            short1 = Short.parseShort(s, 16);
            int1 = Integer.parseInt(s2, 16);
        }
        catch (final Exception ex) {
            throw new IllegalArgumentException(ex.getMessage());
        }
        final TVContent tvContent = this.getTVContent();
        final ProgramInfo programInfo = new ProgramInfo();
        programInfo.serviceInfo = tvContent.storage.getTunedService();
        programInfo.availableAudioFormat = short1;
        programInfo.selectedAudioFormat = int1;
        this.getDSITVTunerListener().updateSelectedService(programInfo, 1);
    }

    private void cmdMuteState(Object object) {
        int n = this.toInteger((Object)object);
        this.getDSITVTunerListener().updateMuteState((int)n, (int)1);
    }

    private void cmdCASInfo(Object object) {
        int n = this.toInteger((Object)object);
        TVContent tVContent = this.getTVContent();
        ProgramInfo programInfo = new ProgramInfo();
        programInfo.serviceInfo = tVContent.storage.getTunedService();
        programInfo.casInfo = n;
        this.getDSITVTunerListener().updateSelectedService((ProgramInfo)programInfo, (int)1);
    }

    private void cmdAutostoreRunning(Object object) {
        boolean bl = this.toBoolean((Object)object);
        this.getDSITVTunerListener().updateAutostoreRunning((boolean)bl, (int)1);
    }

    private TVContent getTVContent() {
        return (TVContent)this.mp.getContentManager().getContent((int)5);
    }

    private DSITVTunerListener getDSITVTunerListener() {
        return ((TVTunerSource)this.mp.sourceCtrl.getSource((int)7)).getDSITVTunerListener();
    }

    public static EPGShortInfo[] createEPGList() {
        int n = 0;
        int n2 = 1;
        return new EPGShortInfo[]{new EPGShortInfo((long)((long)n++), (int)n2, (String)"stationName", (EPGShortProgramInfo)TVDiagnosis.getInfo((String)"NowInfoNowInfoNowInfoNowInfoNowInfoNowInfoNowInfo", (int)20, (int)0, (int)20, (int)15), (EPGShortProgramInfo)TVDiagnosis.getInfo((String)"nextInfo nextInfo nextInfo nextInfo nextInfo", (int)20, (int)15, (int)21, (int)45)), new EPGShortInfo((long)((long)n++), (int)n2, null, (EPGShortProgramInfo)TVDiagnosis.getInfo((String)"nowInfo", (int)20, (int)0, (int)20, (int)15), (EPGShortProgramInfo)TVDiagnosis.getInfo((String)"nextInfo", (int)20, (int)15, (int)21, (int)45)), new EPGShortInfo((long)((long)n++), (int)n2, null, (EPGShortProgramInfo)TVDiagnosis.getInfo(null, (int)20, (int)0, (int)20, (int)15), (EPGShortProgramInfo)TVDiagnosis.getInfo((String)"nextInfo", (int)20, (int)15, (int)21, (int)45)), new EPGShortInfo((long)((long)n++), (int)n2, null, (EPGShortProgramInfo)TVDiagnosis.getInfo(null, (int)20, (int)0, (int)20, (int)15), (EPGShortProgramInfo)TVDiagnosis.getInfo(null, (int)20, (int)15, (int)21, (int)45)), new EPGShortInfo((long)((long)n++), (int)n2, null, (EPGShortProgramInfo)TVDiagnosis.getInfo(null, (int)99, (int)0, (int)20, (int)15), (EPGShortProgramInfo)TVDiagnosis.getInfo(null, (int)99, (int)15, (int)21, (int)45)), new EPGShortInfo((long)((long)n++), (int)n2, null, (EPGShortProgramInfo)TVDiagnosis.getInfo(null, (int)99, (int)99, (int)20, (int)15), (EPGShortProgramInfo)TVDiagnosis.getInfo(null, (int)99, (int)99, (int)21, (int)45)), new EPGShortInfo((long)((long)n++), (int)n2, null, (EPGShortProgramInfo)TVDiagnosis.getInfo(null, (int)99, (int)99, (int)99, (int)15), (EPGShortProgramInfo)TVDiagnosis.getInfo(null, (int)99, (int)99, (int)99, (int)45)), new EPGShortInfo((long)((long)n++), (int)n2, null, (EPGShortProgramInfo)TVDiagnosis.getInfo(null, (int)99, (int)99, (int)99, (int)99), (EPGShortProgramInfo)TVDiagnosis.getInfo(null, (int)99, (int)99, (int)99, (int)99)), new EPGShortInfo((long)((long)n++), (int)n2, null, (EPGShortProgramInfo)TVDiagnosis.getInfo(null, (int)-1, (int)0, (int)20, (int)15), (EPGShortProgramInfo)TVDiagnosis.getInfo(null, (int)-1, (int)15, (int)21, (int)45)), new EPGShortInfo((long)((long)n++), (int)n2, null, (EPGShortProgramInfo)TVDiagnosis.getInfo(null, (int)-1, (int)-1, (int)20, (int)15), (EPGShortProgramInfo)TVDiagnosis.getInfo(null, (int)-1, (int)-1, (int)21, (int)45)), new EPGShortInfo((long)((long)n++), (int)n2, null, (EPGShortProgramInfo)TVDiagnosis.getInfo(null, (int)-1, (int)-1, (int)-1, (int)15), (EPGShortProgramInfo)TVDiagnosis.getInfo(null, (int)-1, (int)-1, (int)-1, (int)45)), new EPGShortInfo((long)((long)n++), (int)n2, null, (EPGShortProgramInfo)TVDiagnosis.getInfo(null, (int)-1, (int)-1, (int)-1, (int)-1), (EPGShortProgramInfo)TVDiagnosis.getInfo(null, (int)-1, (int)-1, (int)-1, (int)-1))};
    }

    private static EPGShortProgramInfo getInfo(String string, int n, int n2, int n3, int n4) {
        return new EPGShortProgramInfo((String)string, (Time)TVDiagnosis.getTime((int)n, (int)n2), (Time)TVDiagnosis.getTime((int)n3, (int)n4));
    }

    private static Time getTime(int n, int n2) {
        return new Time((short)((short)n), (short)((short)n2));
    }

    private int toInteger(Object object) throws IllegalArgumentException {
        try {
            return Integer.valueOf((String)((String)object).trim()).intValue();
        }
        catch (Exception exception) {
            this.logger.main.log((int)1000, (String)"TVDiagnosis.toInt( %1 ) failed!", (Object)object, (Throwable)exception);
            throw new IllegalArgumentException((String)exception.toString());
        }
    }

    private long toLong(Object object) throws IllegalArgumentException {
        try {
            return Long.valueOf((String)((String)object).trim()).longValue();
        }
        catch (Exception exception) {
            this.logger.main.log((int)1000, (String)"TVDiagnosis.toLong( %1 ) failed!", (Object)object, (Throwable)exception);
            throw new IllegalArgumentException((String)exception.toString());
        }
    }

    private boolean toBoolean(Object object) throws IllegalArgumentException {
        try {
            return Boolean.valueOf((String)((String)object).trim()).booleanValue();
        }
        catch (Exception exception) {
            this.logger.main.log((int)1000, (String)"TVDiagnosis.toBoolean( %1 ) failed!", (Object)object, (Throwable)exception);
            throw new IllegalArgumentException((String)exception.toString());
        }
    }

    private String toString(Object object) throws IllegalArgumentException {
        try {
            return ((String)object).trim();
        }
        catch (Exception exception) {
            this.logger.main.log((int)1000, (String)"TVDiagnosis.toString( %1 ) failed!", (Object)object, (Throwable)exception);
            throw new IllegalArgumentException((String)exception.toString());
        }
    }
}


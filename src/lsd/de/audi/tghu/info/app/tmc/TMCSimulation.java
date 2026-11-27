// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.info.app.tmc;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.tmc.TmcMessageExt;
import java.util.TimerTask;
import java.util.Timer;
import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import org.dsi.ifc.tmc.DSITmcListener;
import java.util.ArrayList;
import org.dsi.ifc.tmc.DSITmc;

public class TMCSimulation implements DSITmc
{
    private static final int TIMER_VALUE = 10;
    private static final int TIMER_VALUE_ADDING_MSG = 3000;
    private static int INITIAL_NUMBER_OF_MSGS;
    private int indexOfNextTmcMsg;
    private static final String[] DIRECTION;
    private final ArrayList SHORT_MSGS;
    private DSITmcListener tmcListener;
    private ArrayList currentWindow;
    private int startMsgIdOfCurrentWindow;
    private LogChannel logCh;
    private long wndId;
    
    public TMCSimulation(final DSITmcListener tmcListener, final long wndId) {
        this.indexOfNextTmcMsg = 3;
        this.SHORT_MSGS = new ArrayList();
        this.startMsgIdOfCurrentWindow = -1;
        this.logCh = Framework.getLogChannelFactory().getLogChannel("App.Info.Sim" + wndId);
        this.init();
        this.wndId = wndId;
        this.tmcListener = tmcListener;
        this.currentWindow = new ArrayList(20);
        this.tmcListener.updateEventsTotal(this.SHORT_MSGS.size(), 1);
        this.logCh.log(10000000, 328318);
        final Timer timer = new Timer();
    }
    
    private boolean isReceivingTmcMessagesOneByOneActivated() {
        if (System.getProperty("TmcOneByOne") != null) {
            this.logCh.log(10000000, 328319);
            return true;
        }
        this.logCh.log(10000000, 328320);
        return false;
    }
    
    private void init() {
        if (this.isReceivingTmcMessagesOneByOneActivated()) {
            TMCSimulation.INITIAL_NUMBER_OF_MSGS = 3;
            this.indexOfNextTmcMsg = 3;
        }
        else {
            TMCSimulation.INITIAL_NUMBER_OF_MSGS = TMCSimulation.DIRECTION.length;
        }
        this.logCh.log(10000000, 328321, TMCSimulation.INITIAL_NUMBER_OF_MSGS);
        for (int i = 0; i < this.INITIAL_NUMBER_OF_MSGS; ++i) {
            this.logCh.log(10000000, 328322, i);
            this.addTmcMessage(i);
        }
        if (this.isReceivingTmcMessagesOneByOneActivated()) {
            this.logCh.log(10000000, 328323, 3000L);
            Timer timer;
            (timer = new Timer()).schedule(new AddTmcMessageTask(), 3000L, 3000L);
        }
    }
    
    synchronized void addTmcMessage(final int n) {
        boolean b = true;
        boolean b2 = false;
        String s = null;
        boolean b3 = true;
        long n2 = Long.MIN_VALUE;
        if (n > TMCSimulation.DIRECTION.length / 10) {
            b = false;
        }
        if (n > TMCSimulation.DIRECTION.length / 10) {
            n2 = 0L;
        }
        if (n % 2 == 0) {
            b2 = true;
            b3 = true;
            s = "Erlangen";
        }
        else {
            b3 = true;
            b2 = false;
            s = "Bamberg";
        }
        this.SHORT_MSGS.add(new TmcMessageExt(n, 0L, TMCSimulation.DIRECTION[n], s, "Ausfahrt M\u00f6hrendorf", "Erlangen-Nord", new String[] { "Stau", "4 km Stau", "stehender Verkehr" }, new int[0], b, 60L, 6000000L, b2, b3, 136304565L, 581759011L, 4000000L, 5000L, n + 1, 1L, 1L, 1L, "De", System.currentTimeMillis(), "A" + n, false, true, "A" + n, false, n2, 1L, "", (short)69, "", new int[0], "", 0L));
    }
    
    public void setTmcWindowOne(long l, int n, int[] nArray) throws DSINonFatalException, DSIFatalException {
        this.logCh.log(10000000, 328324);
        Timer timer = new Timer();
        timer.schedule((TimerTask)new UpdateTimerTask(l, n, nArray), 10L);
    }
    
    public void setTmcWindowTwo(long l, int n, int[] nArray) throws DSINonFatalException, DSIFatalException {
        this.logCh.log(10000000, 328325);
        Timer timer = new Timer();
        timer.schedule((TimerTask)new UpdateTimerTask(l, n, nArray), 10L);
    }
    
    public void setTmcWindowThree(long l, int n, int[] nArray) throws DSINonFatalException, DSIFatalException {
        this.logCh.log(10000000, 328326);
        Timer timer = new Timer();
        timer.schedule((TimerTask)new UpdateTimerTask(l, n, nArray), 10L);
    }
    
    private synchronized void fillCurrentWindow(final long n, final int n2, final int startMsgIdOfCurrentWindow) {
        this.logCh.log(10000000, 328327);
        this.currentWindow.clear();
        final int startMsgIdOfCurrentWindow2 = startMsgIdOfCurrentWindow + n2;
        if (startMsgIdOfCurrentWindow2 < 0) {
            this.startMsgIdOfCurrentWindow = 0;
        }
        else if (startMsgIdOfCurrentWindow2 > this.SHORT_MSGS.size() - 1) {
            this.startMsgIdOfCurrentWindow = startMsgIdOfCurrentWindow;
        }
        else {
            this.startMsgIdOfCurrentWindow = startMsgIdOfCurrentWindow2;
        }
        int size;
        if ((size = this.startMsgIdOfCurrentWindow + (int)n) >= this.SHORT_MSGS.size()) {
            size = this.SHORT_MSGS.size();
        }
        else {
            size = this.startMsgIdOfCurrentWindow + (int)n;
        }
        this.logCh.log(10000000, 328328, this.startMsgIdOfCurrentWindow, size);
        for (int i = this.startMsgIdOfCurrentWindow; i < size; ++i) {
            TmcMessageExt tmcMessageExt;
            (tmcMessageExt = (TmcMessageExt)this.SHORT_MSGS.get(i)).timeStamp = System.currentTimeMillis();
            this.currentWindow.add(tmcMessageExt);
        }
        this.logCh.log(10000000, 328329, this.currentWindow.size());
    }
    
    private synchronized int searchForMessage(int[] nArray) {
        for (int i = 0; i < nArray.length; ++i) {
            this.logCh.log(10000000, 328330, (long)nArray[i]);
            for (int j = 0; j < this.SHORT_MSGS.size(); ++j) {
                TmcMessageExt tmcMessageExt = (TmcMessageExt)this.SHORT_MSGS.get(j);
                if (tmcMessageExt.getMessageID() == (long)nArray[i]) {
                    this.logCh.log(10000000, 328331, (long)nArray[i]);
                    return nArray[i];
                }
            }
        }
        return 0;
    }
    
    synchronized void removeMsg(final int n) {
        this.logCh.log(10000000, 328332, n);
        this.SHORT_MSGS.remove(n - this.startMsgIdOfCurrentWindow);
        this.logCh.log(10000000, 328333, n - this.startMsgIdOfCurrentWindow);
        this.tmcListener.windowChange(this.wndId);
    }
    
    synchronized void removeMsg(final int n, final int n2) {
        this.logCh.log(10000000, 328334, n, n2);
        for (int i = 0; i <= n2 - n; ++i) {
            this.SHORT_MSGS.remove(n - this.startMsgIdOfCurrentWindow);
            this.logCh.log(10000000, 328333, n + i - this.startMsgIdOfCurrentWindow);
        }
        this.tmcListener.windowChange(this.wndId);
    }
    
    public String getServiceAdapterVersion() {
        return null;
    }
    
    public void setNotification(final short[] array, final DSIListener dsiListener) throws DSIFatalException, DSINonFatalException {
    }
    
    public void setNotification(final short n, final DSIListener dsiListener) throws DSIFatalException, DSINonFatalException {
    }
    
    public void setNotification(final DSIListener dsiListener) throws DSIFatalException, DSINonFatalException {
    }
    
    public void clearNotification(final short[] array, final DSIListener dsiListener) throws DSIFatalException, DSINonFatalException {
    }
    
    public void clearNotification(final short n, final DSIListener dsiListener) throws DSIFatalException, DSINonFatalException {
    }
    
    public void clearNotification(final DSIListener dsiListener) throws DSIFatalException, DSINonFatalException {
    }
    
    public void phonemesForTmcMsg(int n) throws DSINonFatalException, DSIFatalException {
        Timer timer = new Timer();
        timer.schedule((TimerTask)new PhonemeTask(n), 50L);
    }
    
    public String getName() {
        return "TMC-Simulation";
    }
    
    static {
        TMCSimulation.INITIAL_NUMBER_OF_MSGS = 3;
        DIRECTION = new String[] { "Ebermannstadt", "W\u00fcrzburg", "Pegnitz", "Aachen", "Hamburg", "Kaiserslautern", "Erlangen", "Buttenheim", "Dortmund", "Frankfurt", "Essen", "Mainz", "Stuttgart", "D\u00fcsseldorf", "Bremen", "Duisburg", "Leipzig", "N\u00fcrnberg", "Dresden", "Bochum", "Wuppertal", "Bielefeld", "Mannheim", "N\u00fcrnberg", "Bonn", "Gelsenkirchen", "Karlsruhe", "Wiesbaden", "M\u00fcnster", "M\u00f6nchengladbach", "Bamberg", "Augsburg", "Halle", "Braunschweig", "Aachen", "Krefeld", "Kiel", "Magdeburg", "Oberhausen", "L\u00fcbeck", "Freiburg", "Zwickau", "W\u00fcrzburg", "Wuppertal", "Wolfsburg", "Witten", "Wilhelmshaven", "Wiesbaden", "Ulm", "Trier", "Stuttgart", "Solingen", "Siegen", "Schwerin", "Salzgitter", "Saarbr\u00fccken", "Rostock", "Reutlingen", "Remscheid", "Regensburg", "Recklinghausen", "Potsdam", "Plauen", "Pforzheim", "Paderborn", "Osnabr\u00fcck", "Oldenburg", "Offenbach", "M\u00fclheim an der Ruhr", "L\u00fcbeck", "Leverkusen", "Koblenz", "Ingolstadt", "Jena", "Hildesheim", "Hamm" };
    }
    
    class UpdateTimerTask extends TimerTask
    {
        private long windowSize;
        private int offset;
        private int[] msgIds;
        
        public UpdateTimerTask(final long windowSize, final int offset, final int[] msgIds) {
            this.windowSize = windowSize;
            this.offset = offset;
            this.msgIds = msgIds;
        }
        
        public synchronized void run() {
            int access$200 = -1;
            if (this.msgIds == null || this.msgIds.length == 0 || (this.msgIds.length == 1 && this.msgIds[0] == -1)) {
                TMCSimulation.this.logCh.log(10000000, 328335);
                TMCSimulation.this.fillCurrentWindow(this.windowSize, 0, 0);
                access$200 = 0;
            }
            else {
                access$200 = TMCSimulation.this.searchForMessage(this.msgIds);
                TMCSimulation.this.fillCurrentWindow(this.windowSize, this.offset, access$200);
            }
            final TmcMessageExt[] array = (TmcMessageExt[])(Object)TMCSimulation.this.currentWindow.toArray(new TmcMessageExt[TMCSimulation.this.currentWindow.size()]);
            TMCSimulation.this.logCh.log(10000000, 328336);
            switch ((int)TMCSimulation.this.wndId) {
                case 1: {
                    TMCSimulation.this.tmcListener.tmcWindowOne(array, TMCSimulation.this.SHORT_MSGS.size(), access$200);
                    break;
                }
                case 2: {
                    TMCSimulation.this.tmcListener.tmcWindowTwo(array, TMCSimulation.this.SHORT_MSGS.size(), access$200);
                    break;
                }
                case 3: {
                    TMCSimulation.this.tmcListener.tmcWindowThree(array, TMCSimulation.this.SHORT_MSGS.size(), access$200);
                    break;
                }
                default:
            }
            TMCSimulation.this.tmcListener.updateEventsTotal(TMCSimulation.this.SHORT_MSGS.size(), 1);
        }
    }
    
    class AddTmcMessageTask extends TimerTask
    {
        public AddTmcMessageTask() {
        }
        
        public void run() {
            if (TMCSimulation.this.indexOfNextTmcMsg >= TMCSimulation.DIRECTION.length) {
                TMCSimulation.this.logCh.log(10000000, 328337);
            }
            else {
                TMCSimulation.this.logCh.log(10000000, 328338);
                TMCSimulation.this.addTmcMessage(TMCSimulation.this.indexOfNextTmcMsg);
                TMCSimulation.this.indexOfNextTmcMsg++;
                TMCSimulation.this.tmcListener.windowChange(TMCSimulation.this.wndId);
            }
        }
    }
    
    class PhonemeTask extends TimerTask
    {
        private int messageId;
        
        public PhonemeTask(final int messageId) {
            this.messageId = messageId;
        }
        
        public synchronized void run() {
            final TmcMessageExt tmcMessageExt = (TmcMessageExt)TMCSimulation.this.SHORT_MSGS.get(this.messageId);
            TMCSimulation.this.tmcListener.phonemesForTmcMsg(tmcMessageExt.getRoadName(), tmcMessageExt.getDirectionOfRoad1(), tmcMessageExt.getDirectionOfRoad2(), tmcMessageExt.getStartLocation(), tmcMessageExt.getEndLocation());
        }
    }
}

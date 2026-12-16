package de.audi.tghu.smi;

import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.HMIServiceSM;
import de.audi.atip.hmi.KbdService;
import de.audi.atip.log.LogChannelFactory;
import de.audi.atip.statemachine.ActionProxy;
import de.audi.tghu.combi.sm.CombiSMM;
import de.audi.tghu.statemachine.ATIPServices;
import java.lang.reflect.Field;
import java.util.Random;

public class CombiTest {
    static final int[] EVENTS = {1, 2, 150, 1032, 1033, 1035, 1038, 1039, 10086, 10049, 20022, 20023, 20024, 20025, 20042, 20043, 20108, 20113, 20124, 20125, 20126, 20127, 20149};
    static final int[] LISTS = {190006, 190007, 190017, 190096, 190098, 190102, 190012, 190013};
    static final int STREAM_LIST = 190097;

    static boolean in(int[] a, int n) {
        for (int i = 0; i < a.length; ++i) {
            if (a[i] == n) return true;
        }
        return false;
    }

    public static void main(String[] args) throws Exception {
        LogChannelFactory logs = (LogChannelFactory) SmTest.fake("logs", new Class[]{LogChannelFactory.class});
        Object hmi = SmTest.fake("hmi", new Class[]{HMIService.class, HMIServiceSM.class});
        ATIPServices.init(logs, (HMIService) hmi, null, null);
        Field f = ATIPServices.class.getDeclaredField("keyboardSvc");
        f.setAccessible(true);
        f.set(null, SmTest.fake("kbd", new Class[]{KbdService.class}));
        SMI smi = new SMI(logs, (HMIServiceSM) hmi);
        CombiSMM m = new CombiSMM();
        String[] aps = {"TunerActionProxy", "MediaActionProxy", "CombiActionProxy"};
        for (int i = 0; i < aps.length; ++i) {
            Class c = Class.forName("de.audi.atip.statemachine.ap." + aps[i]);
            CombiSMM.class.getMethod("addActionProxy", new Class[]{int.class, ActionProxy.class}).invoke(m, new Object[]{Integer.valueOf(0), SmTest.fake(aps[i], new Class[]{c})});
        }
        System.out.println("add CombiSMM " + smi.addSMM(1, "Combi", m));
        smi.startStateMachine(1);
        SmTest.set(295, 1);
        SmTest.set(12, 1);
        int failed = 0;
        int[][] steps = {{20167, 5, 20030, 1, 150, 190017}, {20167, 11, 20030, 1, 20043, STREAM_LIST}, {20167, 5, 20030, 1, 20043, 190017},
            {20167, 5, 20030, 7, 20043, 190096}, {20167, 12, 20030, 7, 20043, STREAM_LIST}, {20167, 12, 20030, 7, 150, 190010},
            {20167, 12, 20030, 7, 150, STREAM_LIST}, {20167, 6, 20030, 0, 20043, 190007}};
        for (int i = 0; i < steps.length; ++i) {
            SmTest.set(steps[i][0], steps[i][1]);
            SmTest.set(steps[i][2], steps[i][3]);
            smi.getSM(1).processSMEvent(steps[i][4]);
            boolean ok = SmTest.screen == steps[i][5];
            System.out.println((ok ? "ok   " : "FAIL ") + "source " + steps[i][1] + " content " + steps[i][3] + " event " + steps[i][4] + " -> state " + smi.getSM(1).getActiveScreenState() + " screen " + SmTest.screen);
            if (!ok) ++failed;
        }
        Random r = new Random(1);
        int stream = 0, stock = 0, wrong = 0;
        for (int i = 0; i < 200000; ++i) {
            if (r.nextInt(4) == 0) {
                SmTest.set(20167, new int[]{0, 5, 6, 9, 11, 12}[r.nextInt(6)]);
                SmTest.set(20030, r.nextInt(8));
                SmTest.set(12, r.nextInt(4) == 0 ? 0 : 1);
                smi.getSM(1).processSMEvent(20043);
            } else {
                smi.getSM(1).processSMEvent(EVENTS[r.nextInt(EVENTS.length)]);
            }
            int source = SmTest.get(20167);
            boolean player = source == 11 || source == 12;
            if (SmTest.screen == STREAM_LIST) {
                ++stream;
                if (!player) ++wrong;
            } else if (in(LISTS, SmTest.screen)) {
                ++stock;
                if (player) ++wrong;
            }
        }
        System.out.println("combi: stream list " + stream + " steps, stock lists " + stock + " steps, wrong " + wrong);
        boolean ok = failed == 0 && stream > 0 && stock > 0 && wrong == 0;
        System.out.println(ok ? "combi test ok" : "combi test FAILED");
        System.exit(ok ? 0 : 1);
    }
}

package de.audi.tghu.smi;

import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.HMIServiceSM;
import de.audi.atip.hmi.KbdService;
import de.audi.atip.hmi.model.ChoiceModel;
import de.audi.atip.log.LogChannel;
import de.audi.atip.log.LogChannelFactory;
import de.audi.atip.statemachine.ActionProxy;
import de.audi.atip.statemachine.SMModule;
import de.audi.tghu.statemachine.ATIPServices;
import java.lang.reflect.Field;
import java.lang.reflect.InvocationHandler;
import java.lang.reflect.Method;
import java.lang.reflect.Proxy;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.HashMap;
import java.util.LinkedList;
import java.util.List;
import java.util.Map;

public class SmTest {
    static final List calls = new ArrayList();
    static final Map models = new HashMap();
    static final LinkedList fired = new LinkedList();
    static int screen = -1;
    static boolean verbose;
    static int failed;

    static Object fake(final String name, Class[] ifaces) {
        return Proxy.newProxyInstance(SmTest.class.getClassLoader(), ifaces, new InvocationHandler() {
            public Object invoke(Object proxy, Method m, Object[] a) {
                String n = m.getName();
                if (n.equals("hashCode")) return Integer.valueOf(System.identityHashCode(proxy));
                if (n.equals("equals")) return Boolean.valueOf(proxy == a[0]);
                if (n.equals("toString")) return name;
                if (name.equals("log")) {
                    if (n.equals("log") && a != null && a.length > 1 && a[0] instanceof Integer && ((Integer) a[0]).intValue() <= 10000) {
                        System.out.println("  LOG " + Arrays.deepToString(a));
                    }
                } else if (name.equals("logs")) {
                    if (n.equals("getLogChannel")) return fake("log", new Class[]{LogChannel.class});
                } else if (name.equals("hmi")) {
                    if (n.equals("getModel")) return model(((Integer) a[0]).intValue());
                    if (n.equals("showScreen")) { screen = ((Integer) a[1]).intValue(); return null; }
                    if (n.equals("fireSMEvent")) { if (((Integer) a[0]).intValue() == 0) fired.add(a[1]); return null; }
                } else if (name.equals("kbd")) {
                    if (n.equals("getKbdServiceHandler")) return proxy;
                    calls.add("kbd." + n + (a == null ? "" : Arrays.toString(a)));
                } else {
                    calls.add(name + "." + n + (a == null ? "" : Arrays.toString(a)));
                    if (name.equals("MediaActionProxy") && (n.equals("hmiActivated") || n.equals("takeAudio"))) set(12, 1);
                    if (name.equals("TunerActionProxy") && (n.equals("hmiActivated") || n.equals("takeAudio"))) set(12, 0);
                    if (name.equals("FrameworkActionProxy") && n.equals("activeApplication")) set(294, ((Integer) a[0]).intValue());
                }
                Class r = m.getReturnType();
                if (r == boolean.class) return Boolean.FALSE;
                if (r == int.class) return Integer.valueOf(0);
                if (r == long.class) return Long.valueOf(0);
                return null;
            }
        });
    }

    static Object model(int n) {
        Object o = models.get(Integer.valueOf(n));
        if (o == null) {
            o = new ChoiceModel(n);
            models.put(Integer.valueOf(n), o);
        }
        return o;
    }

    static void set(int n, int v) {
        try {
            Field f = ChoiceModel.class.getDeclaredField("value");
            f.setAccessible(true);
            f.setInt(model(n), v);
        } catch (Exception e) {
            throw new RuntimeException(e);
        }
    }

    static int get(int n) {
        return ((ChoiceModel) model(n)).getValue();
    }

    static SMI smi;

    static void fire(int n) {
        calls.clear();
        fired.add(Integer.valueOf(n));
        while (!fired.isEmpty()) {
            int e = ((Integer) fired.removeFirst()).intValue();
            smi.getSM(0).processSMEvent(e);
        }
    }

    static int leaf() {
        return smi.getSM(0).getActiveScreenState();
    }

    static void expect(String what, boolean ok) {
        System.out.println((ok ? "ok   " : "FAIL ") + what + " -> state " + leaf() + " screen " + screen + (verbose || !ok ? " calls " + calls : ""));
        if (!ok) ++failed;
    }

    static boolean called(String s) {
        for (int i = 0; i < calls.size(); ++i) {
            if (((String) calls.get(i)).startsWith(s)) return true;
        }
        return false;
    }

    public static void main(String[] args) throws Exception {
        verbose = args.length > 0;
        LogChannelFactory logs = (LogChannelFactory) fake("logs", new Class[]{LogChannelFactory.class});
        Object hmi = fake("hmi", new Class[]{HMIService.class, HMIServiceSM.class});
        ATIPServices.init(logs, (HMIService) hmi, null, null);
        Field f = ATIPServices.class.getDeclaredField("keyboardSvc");
        f.setAccessible(true);
        f.set(null, fake("kbd", new Class[]{KbdService.class}));
        smi = new SMI(logs, (HMIServiceSM) hmi);
        String[] smms = {"system.sm.SystemSMM", "tuner.sm.TunerSMM", "media.sm.MediaSMM", "navi.sm.NaviSMM", "tone.sm.ToneSMM", "phone.sm.PhoneSMM", "car.sm.CarSMM", "info.sm.InfoSMM", "settings.sm.SettingsSMM", "addressbook.sm.AddressBookSMM"};
        String[] aps = {"FrameworkActionProxy", "MediaActionProxy", "TunerActionProxy", "ToneActionProxy", "SettingsActionProxy", "SDSManagerActionProxy", "NavActionProxy", "PhoneActionProxy", "CarActionProxy", "InfoActionProxy", "AddressBookActionProxy", "NavAsiaActionProxy"};
        List proxies = new ArrayList();
        for (int i = 0; i < aps.length; ++i) {
            try {
                Class c = Class.forName("de.audi.atip.statemachine.ap." + aps[i]);
                proxies.add(fake(aps[i], new Class[]{c}));
            } catch (ClassNotFoundException e) {
                System.out.println("no proxy interface " + aps[i]);
            }
        }
        for (int i = 0; i < smms.length; ++i) {
            Class c = Class.forName("de.audi.tghu." + smms[i]);
            SMModule m;
            try {
                m = (SMModule) c.getConstructor(new Class[]{int.class, String.class}).newInstance(new Object[]{Integer.valueOf(0), "main"});
            } catch (NoSuchMethodException e) {
                m = (SMModule) c.newInstance();
            }
            for (int j = 0; j < proxies.size(); ++j) {
                c.getMethod("addActionProxy", new Class[]{int.class, ActionProxy.class}).invoke(m, new Object[]{Integer.valueOf(0), proxies.get(j)});
            }
            System.out.println("add " + smms[i] + " " + smi.addSMM(0, "main", m));
        }
        AndroidAutoScenario.setup();
        smi.startStateMachine(0);
        expect("start", leaf() > 0);
        try {
            AndroidAutoScenario.run();
        } catch (Throwable t) {
            t.printStackTrace(System.out);
            ++failed;
        }
        System.out.println(failed == 0 ? "sm test ok" : "sm test FAILED: " + failed);
        System.exit(failed == 0 ? 0 : 1);
    }
}

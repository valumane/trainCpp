package application;

import java.lang.reflect.Method;
import java.util.ArrayList;
import java.util.List;

import up.coo.tp10.demo.COOUnitTestCaseDemo;

public class COOunit {

    private final Object objet;
    private final List<Method> tests;

    public COOunit(Object objet) {
        System.out.println("\n ---- Introspection ----\n");
        
        this.objet = objet;
        this.tests = searchTest(objet.getClass());

        boolean hasSetUp = trouverMethode("setUp") != null;
        boolean hasTearDown = trouverMethode("tearDown") != null;

        System.out.println("Les méthodes suivantes sont des méthodes de test:");
        for (Method e : tests) {
            String n = e.getName().substring(4);
            System.out.println(" -> " + e.getName() + searchTearDownFor(n));
        }
        System.out.println("-------------------------------");
        System.out.println("Global setUP : " + hasSetUp);
        System.out.println("Global tearDown : " + hasTearDown);

    }

    private List<Method> searchTest(Class<?> ct) {
        List<Method> tests = new ArrayList<>();

        Method[] methods = ct.getMethods();
        for (Method m : methods) {
            if (m.getName().matches("test[0-9]+")) {
                tests.add(m);
            }
        }

        tests.sort((a, b) -> {
            String nomA = a.getName();
            String nomB = b.getName();
            return nomA.compareTo(nomB);
        });

        return tests;
    }

    private String searchTearDownFor(String n) {
        String nom = "tearDown" + n;
        if (trouverMethode(nom) != null) {
            return " -> " + nom;
        }
        return "";
    }

    private Method trouverMethode(String nom) {
        for (Method m : objet.getClass().getMethods()) {
            if (m.getName().equals(nom) && m.getParameterCount() == 0) {
                return m;
            }
        }
        return null;
    }

    private void appelerSiPresente(String nom, String numero) throws ReflectiveOperationException {
        Method methode = trouverMethode(nom + numero);
        if (methode == null) {
            methode = trouverMethode(nom);
        }
        if (methode != null) {
            methode.invoke(objet);
        }
    }

    public void drive() throws ReflectiveOperationException {
        System.out.println("\n---- reflexité ----\n");
        for (Method test : tests) {
            String numero = test.getName().substring(4);
            appelerSiPresente("setUp", numero);
            try {
                test.invoke(objet);
            } finally {
                appelerSiPresente("tearDown", numero);
            }
        }
    }

    public class DemoCOOunit {
        public static void main(String[] args) throws ReflectiveOperationException {
            COOunit suite = new COOunit(new COOUnitTestCaseDemo());
            suite.drive();
        }
    }
}

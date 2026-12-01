package application;

import java.lang.reflect.Constructor;
import java.lang.reflect.Field;
import java.lang.reflect.InvocationTargetException;
import java.lang.reflect.Method;

// classe Toto pour expérimenter l’API Reflect dessus
// aucun interêt à faire une classe complète, on teste des attributs et méthodes
// avec différentes visibilité
class Toto {
    private int attribut1;
    public String attribut2;
    protected float attribut3;

    Toto() {
        attribut2 = "trop facile!";
    }

    public Toto(int p) {
        attribut1 = p;
        attribut2 = "Je suis un(e) expert(e)!";
    }

    int foo1() {
        return attribut1;
    }

    public int foo2() {
        return attribut1;
    }

    protected int foo3() {
        return attribut1;
    }

    private int foo4() {
        return attribut1;
    }
}

public class DemoReflectAPI {
    public static void main(String[] args) {
        // on liste tous les éléments de la classe Toto: Introspection
        Class<Toto> ct = Toto.class;
        Field[] allAttributes = ct.getFields();
        for (Field field : allAttributes)
            System.out.println(field);


        Method[] allMethods = ct.getMethods();
        for (Method method : allMethods)
            System.out.println(method);

        // On crée une instance:
        // utilisez votre IDE pour gérer le multi-catch
        // Sinon faite juste un catch(Exception e) { e.printStackTrace(); }
        try {
            Constructor<Toto> defaultConstructor = ct.getConstructor();
            Toto t = defaultConstructor.newInstance();
        } catch (NoSuchMethodException | SecurityException | InstantiationException
                | IllegalAccessException | IllegalArgumentException
                | InvocationTargetException e) {
            // mon exception n’est pas super lisible mais très compacte!
            e.printStackTrace();
        }
        try {
            Constructor<Toto> defaultConstructor = ct.getConstructor(int.class);
            Toto t = defaultConstructor.newInstance(3);
            System.out.println(t); // ca marche! sans faire appel a new!
        } catch (NoSuchMethodException | SecurityException | InstantiationException
                | IllegalAccessException | IllegalArgumentException
                | InvocationTargetException e) {
            // mon exception n’est pas super lisible mais très compacte!
            e.printStackTrace();
        }
    }
}


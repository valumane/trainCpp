package application;

import java.lang.annotation.ElementType;
import java.lang.annotation.Retention;
import java.lang.annotation.RetentionPolicy;
import java.lang.annotation.Target;

@Retention(RetentionPolicy.RUNTIME)
@Target(ElementType.METHOD)
@interface SETUP {
    boolean global() default true;

    int value() default -1;
}

@Retention(RetentionPolicy.RUNTIME)
@Target(ElementType.METHOD)
@interface TEARDOWN {
    boolean global() default true;

    int value() default -1;
}

public class Cat {
    @COOMethod(values = 3)
    public void test3() {
        System.out.println("Test 3");
    }

    @COOMethod(values = 4)
    public void test4() {
        System.out.println("Test 4");
    }

    @SETUP(global = true)
    public void setUp() {
        System.out.println("prep globale");
    }

    @SETUP(global = false, value = 3)
    public void setup3() {
        System.out.println("prep test 3");
    }

    @TEARDOWN(global = false, value = 4)
    public void tearDown4() {
        System.out.println("prep test 4");
    }

    public static void main(String[] args) {

        DemoAnnotations ct = DemoAnnotations();
        
    }
}

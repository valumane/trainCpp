package application;

import java.lang.annotation.*;
//retention a pour objectif de dire que c pas seulement a la phase de compilation et que j'en aurait besoin a la phase d'execution
// getannotations() getannotationbytype() getannotation()
// comment on le transpose
/**
 * class cat{
 * 
 * void test3()
 * @SETUP(global=true)
 * void setUP()
 * 
 * @SETUP(global=false,value=3)
 * void setup3()
 * 
 * void tearDown4()
 * }
 * 
 * COOMethod
 */
@Retention(RetentionPolicy.RUNTIME) // visible par Introspection
@Target({ ElementType.METHOD, ElementType.CONSTRUCTOR })
@interface COOMethod {
    String name() default "(pas␣de␣nom)";

    int[] values();

    String[] useless() default { "rien", "nada", "niet" };
}

public class DemoAnnotations {
    /* @COOMethod(values= {0, 163}) : ERREUR ICI car pas du bon type cf. @Target */
    int att1;

    @COOMethod(values = { 0, 163 })
    public DemoAnnotations() {
    }

    @COOMethod(values = 3, name = "Je␣suis␣FOO")
    public void foo() {
    }

    @COOMethod(useless = "enfin", name = "Je␣me␣bar", values = 4)
    public void foobar() {
    }

    public void sansannot() {
    }
}
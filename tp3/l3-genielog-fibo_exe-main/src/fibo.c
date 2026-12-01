#include <stdio.h>
#include <time.h>

#include <fibo.h> // attention chevron car includepath!!!

ull fibo(int n) {
    if (n <= 1) {
        return n;
    }
    ull a = 0, b = 1, c;
    for (int i = 2; i <= n; i++) {
        c = a + b;
        a = b;
        b = c;
    }
    return b;
}

#ifdef FIBOEXE_RECURSIVE
ull fibo_recursive(int n) {
    if (n <= 1) {
        return n;
    }
    return fibo_recursive(n - 1) + fibo_recursive(n - 2);
}
#endif

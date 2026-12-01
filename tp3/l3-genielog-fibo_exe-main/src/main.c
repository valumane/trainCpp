#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include <fibo.h> // attention chevron car includepath!!!


int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <n>\n", argv[0]);
        return 1;
    }
    int n = atoi(argv[1]);
    if (n < 0) {
        fprintf(stderr, "Error: n must be a non-negative integer.\n");
        return 1;
    }

    clock_t start, end;

#ifdef FIBOEXE_RECURSIVE
    start = clock();
    ull resultrec = fibo_recursive(n);
    end = clock();
    printf("Fibonacci(%d) = %llu (recursive)\n", n, resultrec);
#ifdef ENABLE_TIME
    double time_spent_rec = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Time spent (recursive): %f seconds\n", time_spent_rec);
#endif
#endif

    start = clock();
    ull result = fibo(n);
    end = clock();
    printf("Fibonacci(%d) = %llu (iterative)\n", n, result);
#ifdef ENABLE_TIME
    double time_spent = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Time spent (iterative): %f seconds\n", time_spent);
#endif
    return 0;
}
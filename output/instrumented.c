#define _POSIX_C_SOURCE 199309L
#include <stdint.h>
#include <time.h>
#include <stdio.h>
static inline double __now_seconds() {
        #if defined(CLOCK_MONOTONIC)
            struct timespec ts;
            clock_gettime(CLOCK_MONOTONIC, &ts);
            return ts.tv_sec + ts.tv_nsec / 1e9;
        #else
            return (double)clock() / (double)CLOCKS_PER_SEC;
        #endif
        }
char* __caller = "";
static char* __caller_stack[1024]; static int __caller_sp = 0;
#define ITERATIONS 10000000

int add(int a, int b) {
    __caller_stack[__caller_sp++] = __caller; printf("[INSTR]CALL:%s->add\n", __caller); __caller = "add";
    printf("[INSTR]START:add\n");
    double __start_add = __now_seconds();
    double __dur_add = 0.0;
    printf("[INSTR]END:add\n");
    __dur_add = __now_seconds() - __start_add;
    printf("[INSTR]DURATION:add:%f\n", __dur_add);
    __caller = __caller_stack[--__caller_sp];
    return a + b;
    return a + b;
    printf("[INSTR]END:add\n");
    __dur_add = __now_seconds() - __start_add;
    printf("[INSTR]DURATION:add:%f\n", __dur_add);
    __caller = __caller_stack[--__caller_sp];
}

void f1() {
    __caller_stack[__caller_sp++] = __caller; printf("[INSTR]CALL:%s->f1\n", __caller); __caller = "f1";
    printf("[INSTR]START:f1\n");
    double __start_f1 = __now_seconds();
    double __dur_f1 = 0.0;
    for (volatile long __busy_f1 = 0; __busy_f1 < ITERATIONS; ++__busy_f1) {}
    printf("Inside f1\n");
    printf("[INSTR]END:f1\n");
    __dur_f1 = __now_seconds() - __start_f1;
    printf("[INSTR]DURATION:f1:%f\n", __dur_f1);
    __caller = __caller_stack[--__caller_sp];
}

int f3(int x) {
    __caller_stack[__caller_sp++] = __caller; printf("[INSTR]CALL:%s->f3\n", __caller); __caller = "f3";
    printf("[INSTR]START:f3\n");
    double __start_f3 = __now_seconds();
    double __dur_f3 = 0.0;
    if (x < 0) {
    printf("[INSTR]END:f3\n");
    __dur_f3 = __now_seconds() - __start_f3;
    printf("[INSTR]DURATION:f3:%f\n", __dur_f3);
    __caller = __caller_stack[--__caller_sp];
        return -1;
        return -1;
    }
    for (volatile long __busy_f3 = 0; __busy_f3 < ITERATIONS/10; ++__busy_f3) {}
    printf("Inside f3\n");
    printf("[INSTR]END:f3\n");
    __dur_f3 = __now_seconds() - __start_f3;
    printf("[INSTR]DURATION:f3:%f\n", __dur_f3);
    __caller = __caller_stack[--__caller_sp];
    return x * 2;
    return x * 2;
    printf("[INSTR]END:f3\n");
    __dur_f3 = __now_seconds() - __start_f3;
    printf("[INSTR]DURATION:f3:%f\n", __dur_f3);
    __caller = __caller_stack[--__caller_sp];
}

void f4(const char* s, int n) {
    __caller_stack[__caller_sp++] = __caller; printf("[INSTR]CALL:%s->f4\n", __caller); __caller = "f4";
    printf("[INSTR]START:f4\n");
    double __start_f4 = __now_seconds();
    double __dur_f4 = 0.0;
    for (int i = 0; i < n; ++i) {
        printf("%s\n", s);
    if (i == 1) {
        printf("[INSTR]END:f4\n");
        __dur_f4 = __now_seconds() - __start_f4;
        printf("[INSTR]DURATION:f4:%f\n", __dur_f4);
        __caller = __caller_stack[--__caller_sp];
        return;
    }
        if (i == 1) return; 
    }
    printf("End f4\n");
    printf("[INSTR]END:f4\n");
    __dur_f4 = __now_seconds() - __start_f4;
    printf("[INSTR]DURATION:f4:%f\n", __dur_f4);
    __caller = __caller_stack[--__caller_sp];
}

double compute(double x) {
    __caller_stack[__caller_sp++] = __caller; printf("[INSTR]CALL:%s->compute\n", __caller); __caller = "compute";
    printf("[INSTR]START:compute\n");
    double __start_compute = __now_seconds();
    double __dur_compute = 0.0;
    double sum = 0.0;
    for (int i = 0; i < 1000; ++i) {
        sum += x * i * 0.0001;
    }
    printf("compute result: %f\n", sum);
    printf("[INSTR]END:compute\n");
    __dur_compute = __now_seconds() - __start_compute;
    printf("[INSTR]DURATION:compute:%f\n", __dur_compute);
    __caller = __caller_stack[--__caller_sp];
    return sum;
    return sum;
    printf("[INSTR]END:compute\n");
    __dur_compute = __now_seconds() - __start_compute;
    printf("[INSTR]DURATION:compute:%f\n", __dur_compute);
    __caller = __caller_stack[--__caller_sp];
}

void f2() {
    __caller_stack[__caller_sp++] = __caller; printf("[INSTR]CALL:%s->f2\n", __caller); __caller = "f2";
    printf("[INSTR]START:f2\n");
    double __start_f2 = __now_seconds();
    double __dur_f2 = 0.0;
    int r = f3(5);
    if (r > 0) {
        f1();
    } else {
        printf("f3 returned negative\n");
    }
    f4("hello", 3);
    compute(3.14);
    printf("[INSTR]END:f2\n");
    __dur_f2 = __now_seconds() - __start_f2;
    printf("[INSTR]DURATION:f2:%f\n", __dur_f2);
    __caller = __caller_stack[--__caller_sp];
}

int main() {
    __caller = "main";
    printf("[INSTR]START:main\n");
    double __start_main = __now_seconds();
    double __dur_main = 0.0;
    int s = add(10, 20);
    printf("add: %d\n", s);
    f2();
    if (add(0, 0) == 0) {
        f4("done", 1);
    }
    printf("[INSTR]END:main\n");
    __dur_main = __now_seconds() - __start_main;
    printf("[INSTR]DURATION:main:%f\n", __dur_main);
    __caller = __caller_stack[--__caller_sp];
    return 0;
    return 0;
    printf("[INSTR]END:main\n");
    __dur_main = __now_seconds() - __start_main;
    printf("[INSTR]DURATION:main:%f\n", __dur_main);
    __caller = __caller_stack[--__caller_sp];
}

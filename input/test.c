#include <stdio.h>
#define ITERATIONS 10000000

int add(int a, int b) {
    return a + b;
}

void f1() {
    for (volatile long __busy_f1 = 0; __busy_f1 < ITERATIONS; ++__busy_f1) {}
    printf("Inside f1\n");
}

int f3(int x) {
    if (x < 0) {
        return -1;
    }
    for (volatile long __busy_f3 = 0; __busy_f3 < ITERATIONS/10; ++__busy_f3) {}
    printf("Inside f3\n");
    return x * 2;
}

void f4(const char* s, int n) {
    for (int i = 0; i < n; ++i) {
        printf("%s\n", s);
        if (i == 1) return; 
    }
    printf("End f4\n");
}

double compute(double x) {
    double sum = 0.0;
    for (int i = 0; i < 1000; ++i) {
        sum += x * i * 0.0001;
    }
    printf("compute result: %f\n", sum);
    return sum;
}

void f2() {
    int r = f3(5);
    if (r > 0) {
        f1();
    } else {
        printf("f3 returned negative\n");
    }
    f4("hello", 3);
    compute(3.14);
}

int main() {
    int s = add(10, 20);
    printf("add: %d\n", s);
    f2();
    if (add(0, 0) == 0) {
        f4("done", 1);
    }
    return 0;
}

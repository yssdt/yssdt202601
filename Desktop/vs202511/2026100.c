#include <stdio.h>

void float_to_ieee(float f) {
    int s = f < 0; f = s ? -f : f;
    int e = 0; double m = f;
    
        if (m >= 2) {
        while (m >= 2) {
            m /= 2;
            e++;
        }
    } else {
        while (m < 1) {
            m *= 2;
            e--;
        }
    }
    
    double frac = m - 1;
    unsigned int man = 0;
    for (int i = 0; i < 23; i++) {
        man = man << 1 | (int)(frac *= 2);
        frac -= (int)frac;
    }
    printf("1.符号位(1 bit):\n二进制:%d\n", s);
    printf("2.指数(8 bits):\n实际值:%d\n存储值:%d+127=%d\n二进制:", e, e, e + 127);
    for (int i = 7; i >= 0; i--) printf("%d", (e + 127) >> i & 1);
    printf("\n3.尾数(23 bits):\n(小数部分:%.6f)\n二进制:", m - 1);
    for (int i = 22; i >= 0; i--) printf("%d", man >> i & 1);
    printf("\n");
}

int main() {
    float f; scanf("%f", &f); float_to_ieee(f);
    return 0;
}
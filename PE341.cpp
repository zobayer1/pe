#include <cstdio>
#include <algorithm>
using namespace std;

const int MAX = 10105249;
const int N = 1000000;

typedef long long i64;

int g[MAX];
i64 sg[MAX], ig[MAX], sum;

void init() {
    sg[1] = ig[1] = g[1] = 1;
    for(int i = 2; i < MAX; i++) {
        g[i] = g[i - g[g[i - 1]]] + 1;
        sg[i] = sg[i - 1] + g[i];
        ig[i] = ig[i - 1] + (i64)g[i] * i;
    }
}

inline i64 g3(i64 n) {
    i64 n3 = n * n * n;
    int i = lower_bound(ig + 1, ig + MAX, n3) - ig;
    return sg[i - 1] + (n3 - ig[i - 1] + (i - 1)) / i;
}

int main() {
    init();
    for(int i = 1; i < N; i++) sum += g3(i);
    printf("g[%d^3] = %llu\n", N - 1, g3(N - 1));
    printf("sg[%d^3] = %llu\n", N - 1, sum);
    return 0;
}

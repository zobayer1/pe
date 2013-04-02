#include <cstdio>
#include <algorithm>
using namespace std;

const int MAX = 10105249;
const int N = 1000000;

typedef long long i64;

int golomb_a[MAX];
i64 golomb_s[MAX];
i64 golomb_p[MAX];

void init_golomb(void) {
    golomb_s[1] = golomb_p[1] = golomb_a[1] = 1;
    for(int i = 2; i < MAX; i++) {
        golomb_a[i] = golomb_a[i - golomb_a[golomb_a[i - 1]]] + 1;
        golomb_a[i] = golomb_a[i];
        golomb_s[i] = golomb_s[i - 1] + golomb_a[i];
        golomb_p[i] = golomb_p[i - 1] + (i64)golomb_a[i] * i;
    }
}

inline i64 golomb_n3(i64 n) {
    i64 n3 = n * n * n;
    int i = lower_bound(golomb_p + 1, golomb_p + MAX, n3) - golomb_p;
    return golomb_s[i - 1] + (n3 - golomb_p[i - 1] + (i - 1)) / i;
}

int main() {
    i64 sum = 0;
    init_golomb();
    for(int i = 1; i < N; i++) sum += golomb_n3(i);
    printf("g[%d^3] = %llu\n", N-1, golomb_n3(N-1));
    printf("sum(g[1 to %d^3]) = %llu\n", N-1, sum);
    return 0;
}

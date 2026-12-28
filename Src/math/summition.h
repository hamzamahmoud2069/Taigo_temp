// summition (prefix: summition)
using i128 = __int128_t;

i128 sum1(i128 n) {
    return n * (n + 1) / 2;
}

i128 sum2(i128 n) {
    return n * (n + 1) * (2 * n + 1) / 6;
}

i128 sum3(i128 n) {
    i128 x = n * (n + 1) / 2;
    return x * x;
}

i128 sum4(i128 n) {
    return n * (n + 1) * (2 * n + 1)
         * (3 * n * n + 3 * n - 1) / 30;
}

i128 sum5(i128 n) {
    i128 x = n * (n + 1) / 2;
    return x * x * (2 * n * n + 2 * n - 1) / 3;
}

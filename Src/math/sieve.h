// sieve (prefix: sieve) - fragment: paste inside main()
vector<int> primes;
bitset<N + 1> comp;
comp[0] = comp[1] = 1;
for (int64_t i = 2; i <= N; i++) {
  if (comp[i]) continue;
  primes.push_back(i);
  for (int64_t j = i * i; j <= N; j += i) {
    comp[j] = 1;
  }
}

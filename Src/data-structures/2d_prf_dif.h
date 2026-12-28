// 2d_prf_dif (prefix: 2d_prf_dif) - fragment: paste inside main()
vector<vector<int>> diff(n + 1, vector<int>(n + 1));
int q;
cin >> q;
for (int qi = 0; qi < q; qi++) {
  int x1, y1, x2, y2, k;
  cin >> x1 >> y1 >> x2 >> y2 >> k;
diff[x1][y1] += k;
    diff[x1][y2 + 1] -= k;
    diff[x2 + 1][y1] -= k;
    diff[x2 + 1][y2 + 1] += k;
  }
  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= n; j++) {
      diff[i][j] += diff[i - 1][j] + diff[i][j - 1] - diff[i - 1][j - 1];
      if (mat[i][j] != INF && i != j) {
        mat[i][j] += diff[i][j];
      }
    }
  }

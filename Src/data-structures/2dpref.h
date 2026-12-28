// 2dpref (prefix: 2dpref) - fragment: paste inside main()
vector<vector<int>> g(n+1, vector<int>(m+1));
for(int i = 1; i <= n; i++)
 for(int j = 1; j <= m; j++)
 g[i][j] = g[i][j-1] + mat[i-1][j-1];
for(int j = 1; j <= m; j++)
 for(int i = 1; i <= n; i++)
 g[i][j] += g[i-1][j];

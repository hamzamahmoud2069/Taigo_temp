// spa_table (prefix: spa_table)
template <auto merge>
struct sparse
{
    int n, lg;
    vector<vector<int>> dp;
    sparse() {}
    sparse(vector<int> &v)
    {
        n = v.size();
        lg = __lg(n);
        dp.assign(lg + 1, vector<int>(n));
        copy(v.begin(), v.end(), dp[0].begin());
        for (int p = 1; p <= lg; p++)
        {
            for (int i = 0; (i + (1 << p)) <= n; i++)
            {
                dp[p][i] = merge(dp[p - 1][i], dp[p - 1][i + (1 << p - 1)]);
            }
        }
    }
    int query(int l, int r)
    {
        int p = __lg(r - l + 1);
        return merge(dp[p][l], dp[p][r - (1 << p) + 1]);
    }
};
int merge1(int a, int b)
{
    return a & b;
}

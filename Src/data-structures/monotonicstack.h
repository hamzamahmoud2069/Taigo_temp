template<typename T = int>
struct MonotonicStack {
  int n;
  vector<int> pl, nl, pg, ng;
  MonotonicStack(const vector<T> &v) : n(v.size()), pl(n, -1), nl(n, n), pg(n, -1), ng(n, n) {
    vector<int> st;
    for (int i = 0; i < n; i++) {
      while (!st.empty() && v[st.back()] >= v[i]) {
        nl[st.back()] = i;
        st.pop_back();
      }
      if (!st.empty()) pl[i] = st.back();
      st.push_back(i);
    }
    st.clear();
    for (int i = 0; i < n; i++) {
      while (!st.empty() && v[st.back()] <= v[i]) {
        ng[st.back()] = i;
        st.pop_back();
      }
      if (!st.empty()) pg[i] = st.back();
      st.push_back(i);
    }
  }
};


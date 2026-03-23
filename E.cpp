#include <bits/stdc++.h>
#define int long long
#define all(v) v.begin(), v.end()
using ll = long long;
using namespace std;
using pii = pair<int,int>;
const int INF = 4e18, Mod = 1e9 + 7, Maxn = 2e5 + 5;
int n, m, k, N, S;

int cal(int x){
    int res = 0;
    string t = to_string(x);
    for(auto &ch : t) {
        int cur = ch - '0';
        res = max(res, cur);
    }
    return res;
}

template <typename T>
class ST{
public:
    const int n;
    vector<vector<T>> st;
    ST(){}
    ST(int n = 0, vector<T> &a = {}) : n(n){
        st = vector(n + 1, vector<T>(22 + 1));
        build(n, a);
    }
 
    inline T get(const T &x, const T &y){
        return max(x, y);
    }
 
    void build(int n, vector<T> &a){
        for(int i = 1; i <= n; i++){
            st[i][0] = a[i];
        }
        for(int j = 1, t = 2; t <= n; j++, t <<= 1){
            for(int i = 1; i <= n; i++){
                if(i + t - 1 > n) break;
                st[i][j] = get(st[i][j - 1], st[i + (t >> 1)][j - 1]);
            }
        }
    }
 
    inline T find(int l, int r){
        int t = __lg(r - l + 1);
        return get(st[l][t], st[r - (1 << t) + 1][t]);
    }
};

vector<int> mp[10][10];
void sol(){
    for(int i = 0; i <= 9; ++i) for(int j = 0; j <= 9; ++j)mp[i][j].clear();

    cin >> n;
    vector<int> a(n + 1), b = a;
    for(int i = 1; i <= n; ++i) cin >> a[i], b[i] = cal(a[i]);

    ST<int> st(n,b);
    
    for(int x = 1; x <= 9; ++x) mp[x][0].push_back(0);
    
    int ans = 0;
    for(int i = 1, sum = 0, p; i <= n; ++i){
        sum += a[i];
        for(int x = 1; x <= 9; ++x){
            p = sum % x;
            auto &vec = mp[x][p];
            // if(vec.empty()) continue;

            int L, R;

            int lb = 1, rb = i, res = i + 1, mid;
            while(lb <= rb){
                mid = lb + rb >> 1;
                if(st.find(mid, i) <= x) res = mid, rb = mid-1;
                else lb = mid + 1;
            }
            L = res;

            lb = 1, rb = i, res = i + 1;
            while(lb <= rb){
                mid = lb + rb >> 1;
                if(st.find(mid, i) < x) res = mid, rb = mid-1;
                else lb = mid + 1;
            }
            R = res;

            if(L <= i && L < R){
                if(vec.size()) ans += lower_bound(all(vec), R-1) - lower_bound(all(vec), L-1);
            }

            mp[x][p].push_back(i);
        }
    }

    cout << ans << '\n';
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    cin >> t;
    while(t--) sol();
    return 0;
}
#include <iostream>
#include <unordered_map>
#include <climits>
#include <set>
#include <map>
#include <bitset>
#include <queue>
#include <list>
#include <algorithm>
#include <unordered_set>
#include <iomanip>
#include <cmath>
#include <stack>
#include <vector>
typedef long long ll;
const int MOD = 1e9 + 7;
const long double EPSILON = 1e-9; // or 10^-12
using namespace std;
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
typedef long long ll;
// and pairs are compared lexicographically:
#define ordered_set tree<ll, null_type, less<ll>, rb_tree_tag, tree_order_statistics_node_update>
class FreqStack
{
public:
    unordered_map<int, stack<int>> stack_map;
    unordered_map<int, int> freq_map;
    int freq;
    FreqStack()
    {
        this->freq = INT_MIN;
    }

    void push(int val)
    {
        // this will update the maximum frequency tracker
        this->freq = max(freq, freq_map[val]++);
        // pushing n times the values inside the stack map
        if (stack_map.count(freq_map[val]))
        {
            stack_map[freq_map[val]].push(val);
        }
        else
        {
            stack_map[freq_map[val]].push(val);
        }
    }

    int pop()
    {
        if (stack_map[freq].size() != 0 && stack_map.count(freq))
        {
            int top = stack_map[freq].top();
            stack_map[freq].pop();
            freq_map[top]--;
            return top;
        }
        else
        {
            freq--;
        }
        int top = stack_map[freq].top();
        stack_map[freq].pop();
        freq_map[top]--;
        return top;
    }
};
ll subarraySum(vector<ll> &nums, ll k)
{
    ll cnt = 0;
    unordered_map<ll, ll> m;
    ll cum_sum = 0;
    m[cum_sum] = 1;
    for (ll x = 0; x < nums.size(); x++)
    {
        cum_sum += nums[x];
        if (m.count((cum_sum - k)) == true)
            cnt += m[(cum_sum - k)];
        m[cum_sum] += 1;
    }
    return cnt;
}
vector<vector<ll>> prefix_2d(vector<vector<ll>> &arr)
{
    vector<vector<ll>> pf(arr.size(), vector<ll>(arr[0].size(), 0));
    for (ll x = 0; x < pf.size(); x++)
    {
        for (ll y = 0; y < pf[0].size(); y++)
        {
            pf[x][y] = arr[x][y];
            if (x > 0)
                pf[x][y] += pf[x - 1][y];
            if (y > 0)
                pf[x][y] += pf[x][y - 1];
            if (x > 0 && y > 0)
                pf[x][y] -= pf[x - 1][y - 1];
        }
    }
    return pf;
}
void solve_rect_sum_queries()
{
    ll n, q;
    cin >> n >> q;
    vector<vector<ll>> arr(n + 1, vector<ll>(n + 1, 0));
    for (int x = 1; x <= n; x++)
    {
        for (int y = 1; y <= n; y++)
        {
            char num;
            cin >> num;
            if (num == '*')
            {
                arr[x][y] = 1;
            }
            else
            {
                arr[x][y] = 0;
            }
        }
    }
    vector<vector<ll>> pf_arr = prefix_2d(arr);

    while (q--)
    {
        ll x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        ll ans = pf_arr[x2][y2];
        if ((y1 - 1) > 0)
            ans = (((ans) - (pf_arr[x2][y1 - 1])));
        if ((x1 - 1) > 0)
            ans = (((ans) - (pf_arr[x1 - 1][y2])));
        if ((x1 - 1) > 0 && (y1 - 1) > 0)
            ans = ((ans) + (pf_arr[x1 - 1][y1 - 1]));
        cout << ans << "\n";
    }
}
vector<vector<ll>> partial_sum_2d(vector<vector<ll>> &queries, ll n, ll m)
{
    vector<vector<ll>> partial_sum_arr(n, vector<ll>(m, 0));
    for (ll i = 0; i < queries.size(); i++)
    {
        ll u = queries[i][0];
        ll l = queries[i][1];
        ll d = queries[i][2];
        ll r = queries[i][3];
        ll x = 1;

        partial_sum_arr[u][l] += x;
        if (r + 1 < m)
            partial_sum_arr[u][r + 1] -= x;
        if (d + 1 < n)
            partial_sum_arr[d + 1][l] -= x;
        if ((d + 1) < m && (r + 1) < n)
            partial_sum_arr[d + 1][r + 1] += x;
    }
    return prefix_2d(partial_sum_arr);
}
vector<ll> next_smaller_element(vector<ll> v)
{
    ll n = v.size();
    vector<ll> nse(v.size());
    for (ll x = v.size() - 1; x >= 0; x--)
    {
        nse[x] = x + 1;
        while (nse[x] != n && v[x] <= v[nse[x]])
        {
            nse[x] = nse[nse[x]];
        }
    }
    return nse;
}
vector<ll> previous_smaller_element(vector<ll> v)
{
    ll n = v.size();
    vector<ll> pse(v.size());
    for (ll x = 0; x < n; x++)
    {
        pse[x] = x - 1;
        while (pse[x] != -1 && v[x] <= v[pse[x]])
        {
            pse[x] = pse[pse[x]];
        }
    }
    return pse;
}
vector<ll> next_greater_equal_element(vector<ll> v)
{
    ll n = v.size();
    vector<ll> nge(v.size());
    for (ll x = v.size() - 1; x >= 0; x--)
    {
        nge[x] = x + 1;
        while (nge[x] != n && v[x] >= v[nge[x]])
        {
            nge[x] = nge[nge[x]];
        }
    }
    return nge;
}
vector<ll> previous_greater_element(vector<ll> v)
{
    ll n = v.size();
    vector<ll> pge(v.size());
    for (ll x = 0; x < n; x++)
    {
        pge[x] = x - 1;
        while (pge[x] != -1 && v[x] > v[pge[x]])
        {
            pge[x] = pge[pge[x]];
        }
    }
    return pge;
}
vector<ll> previous_greater_equal_element(vector<ll> v)
{
    ll n = v.size();
    vector<ll> pge(v.size());
    for (ll x = 0; x < n; x++)
    {
        pge[x] = x - 1;
        while (pge[x] != -1 && v[x] >= v[pge[x]])
        {
            pge[x] = pge[pge[x]];
        }
    }
    return pge;
}
vector<ll> next_greater_element(vector<ll> v)
{
    ll n = v.size();
    vector<ll> nge(v.size());
    for (ll x = v.size() - 1; x >= 0; x--)
    {
        nge[x] = x + 1;
        while (nge[x] != n && v[x] > v[nge[x]])
        {
            nge[x] = nge[nge[x]];
        }
    }
    for (ll x = 0; x < n; x++)
    {
        if (nge[x] == n)
        {
            cout << "No element which is next greater than " << v[x] << " exists \n";
        }
        else
        {
            cout << "Element greater than " << v[x] << " is " << v[nge[x]] << "\n";
        }
    }
    cout << "\n";
    return nge;
}
// VVIQ having the answer as the point of search space during binary search
void minimizing_difference()
{
}
int findMaxValueOfEquation(vector<vector<int>> &points, int k)
{
    return 1;
}
void pair_of_topics()
{
    ll n;
    cin >> n;
    vector<ll> a(n), b(n);
    vector<pair<ll, ll>> a_diff(n), b_diff(n);
    for (ll x = 0; x < n; x++)
        cin >> a[x];
    for (ll x = 0; x < n; x++)
        cin >> b[x];
}
void impartial_gift()
{
    ll n, m, d;
    cin >> n >> m >> d;
    vector<ll> a(n), b(m);
    for (ll x = 0; x < n; x++)
        cin >> a[x];
    for (ll x = 0; x < m; x++)
        cin >> b[x];
    sort(a.begin(), a.end());
    ll ans = -1;

    cout << ans << "\n";
}
void cses_sliding_window_sum()
{
    ll n, k;
    cin >> n >> k;
    vector<ll> v(n);
    for (ll x = 0; x < n; x++)
        cin >> v[x];
    ll head = -1;
    ll tail = 0;
    ll ans = -1;
    unordered_map<ll, ll> freq_map;
    ll distinct_cnt = 0;
    while (tail < n)
    {
        while ((head + 1) < n && ((head - tail + 1)) < k)
        {
            head++;
            if (!freq_map.count(v[head]))
                distinct_cnt++;
            freq_map[v[head]]++;
        }
        if ((head - tail + 1) == k)
        {
            cout << distinct_cnt << " ";
        }
        if (tail <= head)
        {
            freq_map[v[tail]]--;
            if (freq_map[v[tail]] <= 0)
                distinct_cnt--;
            tail++;
        }
        else
        {
            tail++;
            head = tail - 1;
        }
    }
}
// VVIMP a variation of monotonic deque in case of negitive numbers over prefix array .
int shortestSubarray(vector<int> &nums, int k)
{
    /*
        prefix[r]-prefix[l-1] >= k
        prefix[l-1] <= prefix[r]-k we can directly find total number of such
        subarrays .

        Find floor(root(x)) .

        Binary search on an infinite array .

        dijkstra,0-1 bfs,bellman-ford,flloyd-warshall .
    */
    return 1;
}
void bfs(vector<bool> &visited, unordered_map<int, vector<int>> &adj_list)
{
    queue<int> q;
    visited[0] = true;
    q.push(0);
    while (!q.empty())
    {
        int curr_node = q.front();
        q.pop();
        if (visited[curr_node])
            continue;
        cout << curr_node << " ";
        for (auto neighbor : adj_list[curr_node])
        {
            if (visited[neighbor])
            {
                q.push(neighbor);
                visited[neighbor] = true;
            }
        }
    }
    cout << "\n";
}
void dfs(int curr_node, int color, unordered_map<int, vector<int>> &adj_list, vector<bool> &visited, vector<int> &node_color)
{
    if (visited[curr_node])
    {
        return;
    }
    visited[curr_node] = true;
    node_color[curr_node] = color;
    for (auto neighbor : adj_list[curr_node])
    {
        if (!visited[neighbor])
        {
            dfs(neighbor, color, adj_list, visited, node_color);
        }
    }
}

// vector<int> dx = {1, 1, -1, -1, 2, 2, -2, -2};
// vector<int> dy = {2, -2, 2, -2, 1, -1, 1, -1};
bool perimeter_check(int r, int c, vector<string> &grid)
{
    if (r < 0 || c < 0 || r >= grid.size() || c >= grid[0].size())
    {
        return false;
    }
    return true;
}
class Solution
{
public:
    vector<int> rearrangeArray(vector<int> &nums)
    {
        vector<int> ans;
        map<int, int> m;
        for (auto i : nums)
            m[i]++;
        while (!m.empty())
        {
            bool flag = true;
            for (auto &it : m)
            {
                if (it.second > 0)
                {
                    ans.push_back(it.first);
                    it.second--;
                }
                else
                {
                    m.erase(it.first);
                }
            }
        }
        return ans;
    }
};
/*
    1) Form .
    2) State.
    3) Transition.
    4) TL check  = number of states*(1+number of transitions).
    5) Moving to implementation after TL check .
*/
int rec_3(int level, int sum_till_now, int target, vector<ll> &arr, vector<vector<ll>> &dp)
{
    // pruning
    if (sum_till_now > target)
    {
        return 1e9;
    }
    // base case
    if (level >= arr.size())
    {
        // Invalid sum since we only want exactly equal to target.
        if (sum_till_now != target)
        {
            // No valid selection of integers .
            return 1e9;
        }
        // One valid way .
        return 0;
    }
    // cache check
    if (dp[level][sum_till_now] != -1)
        return dp[level][sum_till_now];
    // compute
    int ans = 0;
    // take
    ans = min(1 + rec_3(level + 1, sum_till_now + arr[level], target, arr, dp), rec_3(level + 1, sum_till_now, target, arr, dp));
    // save_return
    return dp[level][sum_till_now] = ans;
}
int rec_2(int level, int sum_till_now, int target, vector<int> &arr, vector<vector<ll>> &dp)
{
    // pruning
    if (sum_till_now > target)
    {
        return 0;
    }
    // base case
    if (level >= arr.size())
    {
        // Invalid sum since we only want exactly equal to target.
        if (sum_till_now != target)
        {
            // No valid selection of integers .
            return 0;
        }
        // One valid way .
        return 1;
    }
    // cache check
    if (dp[level][sum_till_now] != -1)
        return dp[level][sum_till_now];
    // compute
    int ans = 0;
    // take
    ans += rec_2(level + 1, sum_till_now + arr[level], target, arr, dp);
    // no take
    ans += rec_2(level + 1, sum_till_now, target, arr, dp);
    // save_return
    return dp[level][sum_till_now] = ans;
}
ll rec(ll level, ll sum_till_now, ll capacity, vector<pair<ll, ll>> values, vector<vector<ll>> &dp)
{
    // pruning
    if (sum_till_now > capacity)
    {
        return -1e9;
    }
    // base case
    if (level >= values.size())
    {
        return 0;
    }
    // caching values
    if (dp[level][sum_till_now] != -1)
        return dp[level][sum_till_now];
    // compute
    ll ans = 0;
    // Transitions will only be 2 so taken and not taken.
    ans = max(values[level].second + rec(level + 1, sum_till_now + values[level].first, capacity, values, dp), rec(level + 1, sum_till_now, capacity, values, dp));
    // save and return
    return dp[level][sum_till_now] = ans;
}

int resilientSubarray(vector<int> &nums, int k)
{
}
// Same as alien dictionary by forming graph aroun the given
// rank and finding if any cyclic dependency exists or not .
void pappu_and_words()
{
}

ll climbing_stairs(ll current_step, ll n, ll m, vector<ll> &dp)
{
    // pruning
    if (current_step > n)
    {
        return 0;
    }
    // base case
    if (current_step == n)
    {
        return 1;
    }

    // cache and check
    if (dp[current_step] != -1)
    {
        return dp[current_step];
    }
    // compute
    ll ans = 1e9;
    for (ll x = 1; x <= m; x++)
    {
        if (((current_step + x) <= n))
        {
            ans = 1 + min(ans, climbing_stairs(current_step + x, n, m, dp));
        }
    }
    // save and return
    return dp[current_step] = ans;
}
/*
    Form 1 and state formulation will be -:
    dp(index,prev_activity from A,B and C) = the state from [0 ... index-1] represents
    the pre computed state of maximum possible happiness present by taking n number of
    activities from [0...index-1] .

    transitions will be take or no_take for each activity .

*/
int vacation(int idx, int n, char previous_activity, vector<vector<int>> &activities, vector<vector<int>> &dp)
{
    // no pruning required .

    // base case
    if (idx >= n)
    {
        return 0;
    }
    // cache
    // leaving the first initialized element 'X' that will fall outside
    // the memory bounds of dp .
    if (idx != 0 && dp[idx][(int)previous_activity - 'A'] != -1)
    {
        return dp[idx][(int)previous_activity - 'A'];
    }
    // compute
    int ans = 0;
    for (int x = 0; x < activities[idx].size(); x++)
    {
        // taking only if previous is not same
        char ch = 'X';
        if (x == 0)
            ch = 'A';
        else if (x == 1)
            ch = 'B';
        else
        {
            ch = 'C';
        }
        if (previous_activity != ch)
        {
            // taking or not taking this score and moving forward .
            ans = max(ans, activities[idx][x] + vacation(idx + 1, n, ch, activities, dp));
        }
    }
    // save and return
    if (previous_activity != 'X')
    {
        dp[idx][(int)previous_activity - 'A'] = ans;
    }
    return ans;
}
int rec(int idx, vector<int> &arr, int curr_sum, int target, vector<vector<int>> &dp)
{
    // pruning not possible anymore .
    if (curr_sum > target)
        return 0;
    if (idx >= arr.size())
    {
        if (curr_sum == target)
        {
            // if possible
            return 1;
        }
        // not possible
        return 0;
    }
    int ans = 0;
    if ((curr_sum + arr[idx] <= target))
    {
        ans |= rec(idx + 1, arr, curr_sum + arr[idx], target, dp);
    }
    ans |= rec(idx + 1, arr, curr_sum, target, dp);
    return ans;
}
vector<int> valid_subset;
void generate_subset(int idx, int curr_sum, vector<int> &arr, int target, vector<vector<int>> &dp)
{
    if (idx >= arr.size())
    {
        // subset is completed .
        return;
    }
    else
    {
        int nt = rec(idx + 1, arr, curr_sum, target, dp);
        int take = rec(idx + 1, arr, curr_sum + arr[idx], target, dp);
        if (nt)
        {
            generate_subset(idx + 1, curr_sum, arr, target, dp);
        }
        else
        {
            valid_subset.push_back(arr[idx]);
            generate_subset(idx + 1, curr_sum + arr[idx], arr, target, dp);
        }
    }
}
vector<vector<int>> subset_queries(vector<int> &arr, vector<int> &queries)
{
    // Write code here.
    vector<vector<int>> ans;
    vector<vector<int>> dp(arr.size() + 1, vector<int>(1e5, -1));
    for (int x = 0; x < queries.size(); x++)
    {
        bool val = rec(0, arr, 0, queries[x], dp);
        if (!val)
            ans.push_back({-1});
        else
        {
            generate_subset(0, 0, arr, queries[x], dp);
            ans.push_back(valid_subset);
            for (auto i : valid_subset)
            {
                cout << i << " ";
            }
            // cout << "Solution for " << " " << queries[x] << "\n";
        }
        valid_subset.clear();
    }
    return ans;
}
// Finding lcs for a pair of string .
int lcs(string &text1, string &text2, int idx1, int idx2, vector<vector<int>> &dp)
{
    // base case//
    if (idx1 >= text1.size() || idx2 >= text2.size())
    {
        return 0;
    }
    if (dp[idx1][idx2] != -1)
        return dp[idx1][idx2];
    int a = INT_MIN;
    int b = INT_MIN;
    // if the characters are equal//
    if (text1[idx1] == text2[idx2])
    {
        a = 1 + lcs(text1, text2, idx1 + 1, idx2 + 1, dp);
    }
    // if characters are not equal we will have 2 choices
    // either to move idx1 or to move idx2
    b = max(lcs(text1, text2, idx1 + 1, idx2, dp),
            lcs(text1, text2, idx1, idx2 + 1, dp));
    return dp[idx1][idx2] = max(a, b);
}
int lcs_3_strings(string &text1, string &text2, string &text3, int idx1, int idx2, int idx3, vector<vector<vector<int>>> &dp)
{
    // No pruning required .
    // base case
    if (idx1 >= text1.size() || idx2 >= text2.size() || idx3 >= text3.size())
    {
        return 0;
    }
    // Cache check
    if (dp[idx1][idx2][idx3] != -1)
        return dp[idx1][idx2][idx3];
    // Compute
    int a = INT_MIN;
    int b = INT_MIN;
    // if the characters are equal//
    if (text1[idx1] == text2[idx2] && text2[idx2] == text3[idx3])
    {
        a = 1 + lcs_3_strings(text1, text2, text3, idx1 + 1, idx2 + 1, idx3 + 1, dp);
    }
    // if characters are not equal we will have 2 choices
    // either to move idx1 or to move idx2 adding additional state (i,j,k) for the dp state
    // holding the lcs ranging from [0..i][0..j] and [0..k] .
    b = max(max(lcs_3_strings(text1, text2, text3, idx1 + 1, idx2, idx3, dp),
                lcs_3_strings(text1, text2, text3, idx1, idx2 + 1, idx3, dp)),
            lcs_3_strings(text1, text2, text3, idx1, idx2, idx3 + 1, dp));
    // Save and return
    return dp[idx1][idx2][idx3] = max(a, b);
}
int lis(int idx, vector<int> &arr, vector<int> &dp, vector<int> &dp_cnt)
{
    // base case
    if (idx < 0)
    {
        return 0;
    }
    // cache check
    if (dp[idx] != -1)
        return dp[idx];
    // compute
    int ans = 1;
    int cnt = 1;
    for (int x = 0; x < idx; x++)
    {
        if (arr[x] < arr[idx])
        {
            int len = 1 + lis(x, arr, dp, dp_cnt);
            if (len > ans)
            {
                ans = len;
                cnt = dp_cnt[x] % MOD;
            }
            else if (len == ans)
            {
                cnt = (cnt + dp_cnt[x]) % MOD;
            }
        }
    }
    // save and return
    dp_cnt[idx] = cnt;
    return dp[idx] = ans;
}
bool check_paths(int r, int c, int n, int m)
{
    if (r < 0 || r >= n || c < 0 || c >= m)
        return false;
    return true;
}
int number_of_paths(int i, int j, vector<vector<int>> &grid, int k, int n, int m, vector<vector<vector<int>>> &dp)
{
    // pruning
    if ((i >= n || j >= m) || k < 0)
    {
        return 0;
    }
    // base case
    if (i == n - 1 && j == m - 1)
    {
        return 1;
    }
    // cache check
    if (dp[i][j][k] != -1)
        return dp[i][j][k];
    // compute
    // the state will be representing the state dp(i,j,k) where
    // the number of paths to reach (i,j)th block with atleast k remaining obstacles .
    // transitions will be to either on the basis of obstacle or not .
    // then dp(i,j,k) = dp(i+1,j,k-1) if 1 or dp(i+1,j,k) or dp(i,j+1,k-1) or dp(i,j+1,k) respectively .
    int cnt = 0;
    if (check_paths(i + 1, j, n, m) && grid[i + 1][j] == 0)
    {
        cnt = (cnt + number_of_paths(i + 1, j, grid, k, n, m, dp)) % MOD;
    }
    if (check_paths(i + 1, j, n, m) && grid[i + 1][j] == 1)
    {
        cnt = (number_of_paths(i + 1, j, grid, k - 1, n, m, dp) + cnt) % MOD;
    }
    if (check_paths(i, j + 1, n, m) && grid[i][j + 1] == 0)
    {
        cnt = (number_of_paths(i, j + 1, grid, k, n, m, dp) + cnt) % MOD;
    }
    if (check_paths(i, j + 1, n, m) && grid[i][j + 1] == 1)
    {
        cnt = (number_of_paths(i, j + 1, grid, k - 1, n, m, dp) + cnt) % MOD;
    }
    // save and return
    return dp[i][j][k] = cnt % MOD;
}
int witcher(int i, int j, vector<vector<int>> &grid, int k, int n, int m, vector<vector<vector<int>>> &dp)
{
    // pruning
    if ((i >= n || j >= m) || k < 0)
    {
        return 1e9;
    }
    // base case
    if (i == n - 1 && j == m - 1)
    {
        return 0;
    }
    // cache check
    if (dp[i][j][k] != -1)
        return dp[i][j][k];
    // compute
    // the state will be representing the state dp(i,j,k) where
    // the number of paths to reach (i,j)th block with atleast k remaining obstacles .
    // transitions will be to either on the basis of obstacle or not .
    // then dp(i,j,k) = dp(i+1,j,k-1) if 1 or dp(i+1,j,k) or dp(i,j+1,k-1) or dp(i,j+1,k) respectively .
    int cnt = 0;
    if (check_paths(i + 1, j, n, m) && grid[i + 1][j] == 0)
    {
        cnt = (cnt + number_of_paths(i + 1, j, grid, k, n, m, dp));
    }
    if (check_paths(i + 1, j, n, m) && grid[i + 1][j] == 1)
    {
        cnt = (number_of_paths(i + 1, j, grid, k - 1, n, m, dp) + cnt);
    }
    if (check_paths(i, j + 1, n, m) && grid[i][j + 1] == 0)
    {
        cnt = (number_of_paths(i, j + 1, grid, k, n, m, dp) + cnt);
    }
    if (check_paths(i, j + 1, n, m) && grid[i][j + 1] == 1)
    {
        cnt = (number_of_paths(i, j + 1, grid, k - 1, n, m, dp) + cnt);
    }
    // save and return
    return dp[i][j][k] = cnt;
}
int longest_common_substring(int idx_1, int idx_2, string s1, string s2, vector<vector<int>> &dp)
{
    if (idx_1 >= s1.length() || idx_2 >= s2.length())
    {
        return 0;
    }
    if (s1[idx_1] != s2[idx_2])
        return 0;
    if (dp[idx_1][idx_2] != -1)
        return dp[idx_1][idx_2];
    int ans = 0;
    if (s1[idx_1] == s2[idx_2])
    {
        ans = max(ans, 1 + longest_common_substring(idx_1 + 1, idx_2 + 1, s1, s2, dp));
    }
    return dp[idx_1][idx_2] = ans;
}
int rec_edit_distance(string word1, string word2, int idx1, int idx2,
                      vector<vector<int>> &dp)
{
    if (idx2 == word2.size())
    {
        return word1.size() - idx1;
    }

    if (idx1 == word1.size())
    {
        return word2.size() - idx2;
    }
    if (word1[idx1] == word2[idx2])
        return rec_edit_distance(word1, word2, idx1 + 1, idx2 + 1, dp);
    if (dp[idx1][idx2] != -1)
    {
        return dp[idx1][idx2];
    }
    int ans = 1e9;
    if (word1[idx1] != word2[idx2])
    {
        ans =
            1 + min(min(rec_edit_distance(word1, word2, idx1 + 1, idx2, dp),
                        rec_edit_distance(word1, word2, idx1 + 1, idx2 + 1,
                                          dp)),
                    rec_edit_distance(word1, word2, idx1, idx2 + 1, dp));
    }
    return dp[idx1][idx2] = ans;
}
bool subtraction_game(int k, vector<int> &arr)
{
    // base case no move possible
    // so we have reached a winning state .
    if (k <= 0)
        return false;
    // cache check
    // compute always set to winning .
    bool ans = false;
    for (int x = 0; x < arr.size(); x++)
    {
        if ((k - arr[x]) >= 0)
        {
            bool state = subtraction_game(k - arr[x], arr);
            // if anytime we reach to a winning state then we will always loose on that state.
            if (state == false)
                return false;
        }
    }
    // save and return
    return ans;
}
void merge_elements()
{
}
int longestMirrorSubsequence(vector<int> &nums)
{
    /*
        What is life without a wife ?
    */
}
/*
You are given an integer array nums of length n and an integer k.

Initially, updated is a copy of nums.

In each step, updated is modified using nums. For each index i, independently apply the following rules:

    If i > 0 and nums[i] > nums[i - 1], increment updated[i] by 1.
    If i < n - 1 and nums[i] <= nums[i + 1], decrement updated[i] by 1.

All updates are performed simultaneously, using only the values from the current array nums to determine the changes.

After computing the updated array for the current step, set nums = updated for the next step.

Return nums after exactly k steps.

*/
vector<int> simulateArray(vector<int> &nums, int k)
{
    vector<int> ans = nums;
    while (k--)
    {
        vector<int> temp = ans;
        for (int x = 0; x < ans.size(); x++)
        {
            if (x > 0 && temp[x] > temp[x - 1])
                ans[x]++;
            if (x < temp.size() - 1 && temp[x] <= temp[x + 1])
                ans[x]--;
        }
    }
    return ans;
}
int get_sum_digits(int num)
{
    int sum = 0;
    while (num >= 1)
    {
        int rem = num % 10;
        num /= 10;
        sum += rem;
    }
    return sum;
}
ll countPairs(vector<int> &nums, int d)
{
    ll cnt = 0;
    unordered_map<int, vector<int>> m;
    int initial_sum = get_sum_digits(nums[0]);
    m[initial_sum].push_back(0);
    for (int i = 1; i < nums.size(); i++)
    {
        int curr_sum = get_sum_digits(nums[i]);
        int offset = i - d;
        if (offset >= 0)
        {
            auto it = (upper_bound(m[curr_sum].begin(), m[curr_sum].end(), offset)) - m[curr_sum].begin();
            cnt += it;
        }
        m[curr_sum].push_back(i);
    }
    return cnt;
}
bool primes_arr[10000001];
// O(log log(N)) sigma N/p == 1/3+1/5+1/7 ...... *N
//  n<=10e7
void compute_primes()
{
    for (ll x = 2; x <= 10000000; x++)
    {
        primes_arr[x] = true;
    }
    primes_arr[1] = false;
    for (ll x = 2; x <= 10000000; x++)
    {
        if (primes_arr[x] == true)
        {
            for (ll y = x * x; y <= 10000000; y += x)
            {
                primes_arr[y] = false;
            }
        }
    }
}
int rec_longest_good_subsequence(int idx, vector<int> &nums, int diff)
{
    // pruning
    // base case
    // cache check
    // compute
    int ans = 1;
    for (int x = 0; x < idx; x++)
    {
        if (abs(nums[x] - nums[idx]) >= diff)
        {
            ans = max(ans, rec_longest_good_subsequence(x, nums, diff) + 1);
        }
    }
    // save and return
    return ans;
}
int longest_diff_sub(vector<int> &nums, int diff)
{
    int ans = INT_MIN;
    for (int x = 0; x < nums.size(); x++)
    {
        ans = max(ans, rec_longest_good_subsequence(x, nums, diff));
    }
    return ans;
}
int longestGoodSubsequence(vector<int> &nums)
{
}
bool word_break_rec(string s, set<string> &st, int idx, vector<bool> &dp)
{
    // pruning
    // base case
    if (idx < 0)
    {
        return true;
    }
    bool ans = false;
    // cache check
    if (dp[idx] == true)
        return dp[idx];
    // compute
    for (int x = 0; x <= idx; x++)
    {
        string sub = "";
        for (int y = x; y <= idx; y++)
            sub.push_back(s[y]);
        if (st.count(sub))
        {
            ans = ans | word_break_rec(s, st, x - 1, dp);
        }
    }
    // save and return
    return dp[idx] = ans;
}
bool wordBreak(string s, vector<string> &wordDict)
{
    set<string> st;
    vector<bool> dp(s.size() + 1, false);
    for (auto str : wordDict)
        st.insert(str);
    return word_break_rec(s, st, s.size() - 1, dp);
}
int maximalRectangle(vector<vector<int>> &matrix)
{
    int n = matrix.size();
    int m = matrix[0].size();
    vector<vector<int>> dp(n, vector<int>(m));

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            dp[i][j] = matrix[i][j];
        }
    }

    int ans = 0;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if (dp[i][j] != 0 && i - 1 >= 0 && j - 1 >= 0)
            {
                dp[i][j] =
                    1 + min({dp[i][j - 1], dp[i - 1][j], dp[i - 1][j - 1]});
            }
            ans = max(ans, dp[i][j]);
        }
    }

    return ans * ans;
}
int minInsertions(string s)
{
}
int uncommon_subsequence(string s, string t, int idx1, int idx2)
{
    // pruning
    // base case
    if (idx1 >= s.length() || idx2 >= t.length())
    {
        return 0;
    }
    // cache check
    // compute
    int ans = 1e9;
    if (s[idx1] != t[idx2])
    {
        ans = 1 + uncommon_subsequence(s, t, idx1 + 1, idx2 + 1);
    }
    if (s[idx1] == t[idx2])
    {
        ans = min(ans, uncommon_subsequence(s, t, idx1 + 1, idx2));
    }
    // save and return
    return ans;
}
int maxProduct(vector<int> &nums)
{
    int maxi = INT_MIN;
    int prod = 1;

    for (int i = 0; i < nums.size(); i++)
    {
        prod *= nums[i];
        maxi = max(prod, maxi);
        if (prod == 0)
            prod = 1;
    }
    prod = 1;
    for (int i = nums.size() - 1; i >= 0; i--)
    {
        prod *= nums[i];

        maxi = max(prod, maxi);
        if (prod == 0)
            prod = 1;
    }
    return maxi;
}
int rec_boxes(int l, int r, int p, vector<int> &boxes,
              vector<vector<vector<int>>> &dp)
{
    // base case
    if (l > r)
    {
        return 0;
    }
    // cache check
    if (dp[l][r][p] != -1)
    {
        return dp[l][r][p];
    }
    // compute
    int ans = (p + 1) * (p + 1) + rec_boxes(l + 1, r, 0, boxes, dp);

    for (int mid = l + 1; mid <= r; mid++)
    {

        if (boxes[mid] == boxes[l])
        {

            ans = max(ans, rec_boxes(l + 1, mid - 1, 0, boxes, dp) +
                               rec_boxes(mid, r, p + 1, boxes, dp));
        }
    }
    // save and return
    return dp[l][r][p] = ans;
}

int removeBoxes(vector<int> &boxes)
{
    int n = boxes.size();
    vector<vector<vector<int>>> dp(
        n, vector<vector<int>>(n, vector<int>(n + 1, -1)));
    return rec_boxes(0, n - 1, 0, boxes, dp);
}
int merge_elements(vector<int> &arr, int l, int r, vector<vector<int>> &dp)
{
    // pruning
    // base case
    if (l >= r)
    {
        return 0;
    }
    // cache check
    if (dp[l][r] != -1)
        return dp[l][r];
    // compute
    int ans = 0;
    int total_window_sum = 0;
    for (int x = l; x <= r; x++)
        total_window_sum += arr[x];
    int curr_sum = 0;
    for (int mid = l; mid <= r; mid++)
    {
        curr_sum += arr[mid];
        ans = max(ans, max(merge_elements(arr, l, mid - 1, dp), merge_elements(arr, mid, r, dp)) + ((curr_sum % 100) + (total_window_sum - curr_sum + 100) % 100) % 100);
    }
    // save and return
    return dp[l][r] = ans;
}
int merge_elements_2(vector<int> &arr, int l, int r, vector<vector<int>> &dp)
{
    // pruning
    // base case
    if (l >= r)
    {
        return 0;
    }
    // cache check
    if (dp[l][r] != -1)
        return dp[l][r];
    // compute
    int ans = 0;
    int total_window_sum = 0;
    for (int i = l; i <= r; i++)
        total_window_sum += arr[i];
    int curr_sum = 0;
    for (int mid = l; mid <= r; mid++)
    {
        curr_sum += arr[mid];
        ans = max(ans, max(merge_elements(arr, l, mid - 1, dp), merge_elements(arr, mid, r, dp)) + ((curr_sum % 100) + (total_window_sum - curr_sum + 100) % 100) % 100);
    }
    // save and return
    return dp[l][r] = ans;
}
int digit_dp(int idx, int cnt, int tlow, int thigh, string l, string r)
{
    if (cnt > 3)
        return 0;
    if (idx >= l.size())
    {
        return 1;
    }
    int ans = 0;
    int lo = 0;
    int hi = 9;
    if (tlow)
    {
        lo = l[idx] - '0';
    }
    if (thigh)
    {
        hi = r[idx] - '0';
    }
    for (int digit = lo; digit <= hi; digit++)
    {
        int new_tlo = 0;
        int new_thigh = 0;
        int new_cnt = cnt;
        if (tlow && digit == l[idx] - '0')
            new_tlo = 1;
        if (thigh && digit == r[idx] - '0')
            new_thigh = 1;
        if (digit != 0)
            new_cnt++;
        ans += digit_dp(idx + 1, new_cnt, new_tlo, new_thigh, l, r);
    }
    return ans;
}
long long rec_max_score(vector<vector<int>> &events,
                        vector<vector<int>> &transitionCost, vector<int> &decay,
                        int idx, int prev_state, int cnt,
                        vector<vector<vector<long long>>> &dp)
{
    // pruning
    // base case
    if (idx >= events.size())
    {
        return 0;
    }
    // cache check
    if (dp[idx][prev_state][cnt] != -1)
        return dp[idx][prev_state][cnt];
    // compute
    long long ans = LLONG_MIN;
    for (int x = 0; x < 3; x++)
    {
        if (prev_state == x)
        {
            long long pen = decay[x] * (cnt + 1);
            ans = max(ans, events[idx][x] +
                               rec_max_score(events, transitionCost, decay, idx + 1,
                                             x, cnt + 1, dp) -
                               pen);
        }
        else
        {
            long long pen = transitionCost[prev_state][x];
            ans = max(ans, events[idx][x] +
                               rec_max_score(events, transitionCost, decay, idx + 1,
                                             x, 0, dp) -
                               pen);
        }
    }
    // save and return
    return dp[idx][prev_state][cnt] = ans;
}

long long maxScore(vector<vector<int>> &events,
                   vector<vector<int>> &transitionCost,
                   vector<int> &decay)
{
    long long ans = LLONG_MIN;
    vector<vector<vector<long long>>> dp(
        events.size() + 1, vector<vector<long long>>(3, vector<long long>(events.size() + 1, -1)));
    for (int x = 0; x <= 2; x++)
    {
        ans = max(ans, events[0][x] +
                           rec_max_score(events, transitionCost, decay, 1, x, 0, dp));
    }
    return ans;
}
int countSubarrays()
{
    int n;
    cin >> n;
    vector<int> nums(n);
    for (int x = 0; x < n; x++)
        cin >> nums[x];
    unordered_map<int, int> m;
    for (auto i : nums)
        m[i]++;
    int cnt = 0;
    for (auto it : m)
        cnt += (it.second - 1);
    return cnt;
}

class SegtreeNode
{
public:
    ll sum;
    ll value;
    ll lazy_value;
    ll lazy_value_sum;
    ll lsum, rsum, max_sum;
    ll element_cnt;
    ordered_set st;
    SegtreeNode()
    {
        sum = 0;
        element_cnt = 0;
        lazy_value = 0;
        lazy_value_sum = 0;
        value = 0;
    }
};
SegtreeNode merge(SegtreeNode a, SegtreeNode b)
{
    SegtreeNode newNode = SegtreeNode();
    newNode.sum = (a.sum + b.sum);
    newNode.lsum = max(a.sum + b.lsum, a.lsum);
    newNode.rsum = max(b.rsum, b.sum + a.rsum);
    newNode.max_sum = max(max(a.max_sum, b.max_sum), a.rsum + b.lsum);
    newNode.element_cnt = a.element_cnt + b.element_cnt;
    return newNode;
}
const int NELE = 1000001;
SegtreeNode segtree[4 * NELE];
void push_down(int idx, int left, int right)
{
    if (segtree[idx].lazy_value != 0)
    {
        // Any previous lazy sum update is not needed
        segtree[idx * 2].lazy_value = segtree[idx].lazy_value;
        segtree[idx * 2].lazy_value_sum = 0;
        segtree[idx * 2 + 1].lazy_value = segtree[idx].lazy_value;
        segtree[idx * 2 + 1].lazy_value_sum = 0;
    }
    else
    {
        // if the child needed an update of setting before lazy
        // sum then addition is required .
        if (segtree[idx * 2].lazy_value != 0)
        {
            segtree[idx * 2].lazy_value += segtree[idx].lazy_value_sum;
        }
        else
        {
            segtree[idx * 2].lazy_value_sum += segtree[idx].lazy_value_sum;
        }
        if (segtree[idx * 2 + 1].lazy_value != 0)
        {
            segtree[idx * 2 + 1].lazy_value += segtree[idx].lazy_value_sum;
        }
        else
        {
            segtree[idx * 2 + 1].lazy_value_sum += segtree[idx].lazy_value_sum;
        }
    }
}
void combined_push(int idx, int left, int right)
{
    if (left != right)
    {
        push_down(idx, left, right);
    }
    if (segtree[idx].lazy_value_sum)
    {
        // Updating sum during the pushing of lazy value .
        segtree[idx].sum += segtree[idx].lazy_value_sum * (right - left + 1);
        // The value has been updated the older lazy so we can reset the lazy value .
        segtree[idx].lazy_value_sum = 0;
    }
    if (segtree[idx].lazy_value)
    {
        // Overwriting the new lazy value (apply)
        segtree[idx].value = segtree[idx].lazy_value;
        segtree[idx].sum = segtree[idx].lazy_value * (right - left + 1);
        // Clearing the previous already applied lazy value .
        segtree[idx].lazy_value = 0;
    }
}
/*
    lazy,merge and apply inside the push operation .
*/
void build_seg_tree(ll node, ll left_range, ll right_range, vector<ll> &v)
{
    for (int x = left_range; x <= right_range; x++)
    {
        segtree[node].st.insert(v[x]);
    }
    if (left_range == right_range)
    {
        segtree[node].sum = 0;
        segtree[node].lsum = 0;
        segtree[node].rsum = 0;
        segtree[node].max_sum = 0;
        segtree[node].value = 0;
        return;
    }
    ll mid = (left_range + right_range) / 2;
    build_seg_tree(2 * node, left_range, mid, v);
    build_seg_tree(2 * node + 1, mid + 1, right_range, v);
}
// Range updates of values .
void update_seg_tree_range(ll node, ll left_range, ll right_range, ll new_val, ll left_update_range, ll right_update_range, int q_type)
{
    combined_push(node, left_range, right_range);
    // Compeletely outside interval .
    if (left_update_range > right_range || right_update_range < left_range)
    {
        return;
    }
    if (left_update_range <= left_range && right_range <= right_update_range)
    {
        if (q_type == 1)
        {
            segtree[node].lazy_value_sum += new_val;
        }
        else
        {
            segtree[node].lazy_value = new_val;
        }
        combined_push(node, left_range, right_range);
        return;
    }
    ll mid = (left_range + right_range) / 2;
    update_seg_tree_range(2 * node, left_range, mid, new_val, left_update_range, right_update_range, q_type);
    update_seg_tree_range(2 * node + 1, mid + 1, right_range, new_val, left_update_range, right_update_range, q_type);
    segtree[node] = merge(segtree[2 * node], segtree[2 * node + 1]);
}
void update_seg_tree(int node, int start, int end, int pos, ll val, vector<ll> &arr)
{
    // If the position is completely outside the range of the interval [start,end] .
    if (pos > end || pos < start)
        return;
    // We have reached the leaf node and therefore update the value and then propagate it further .
    if (start == end)
    {
        arr[pos] = val;
        segtree[node].sum = val;
        segtree[node].value = val;
        segtree[node].max_sum = val;
        segtree[node].lsum = val;
        segtree[node].rsum = val;

        return;
    }
    ll mid = (start + end) / 2;
    update_seg_tree(2 * node, start, mid, pos, val, arr);
    update_seg_tree(2 * node + 1, mid + 1, end, pos, val, arr);
    segtree[node] = merge(segtree[2 * node], segtree[2 * node + 1]);
}
void insert_element(int node, int start, int end, ll val)
{
    // We have reached the leaf node and therefore update the value and then propagate it further .
    if (start == end)
    {
        segtree[node].sum = val;
        segtree[node].value = val;
        segtree[node].max_sum = val;
        segtree[node].lsum = val;
        segtree[node].rsum = val;
        segtree[node].element_cnt = 1;
        return;
    }

    ll mid = (start + end) / 2;
    // Moving towards left child .
    if (val <= mid)
    {
        insert_element(2 * node, start, mid, val);
    }
    // Moving towards right child .
    else
    {
        insert_element(2 * node + 1, mid + 1, end, val);
    }
    segtree[node] = merge(segtree[2 * node], segtree[2 * node + 1]);
}
void remove_element(int node, int start, int end, ll val)
{
    // We have reached the leaf node and therefore update the value and then propagate it further .
    if (start == end)
    {
        segtree[node].sum = val;
        segtree[node].value = 0;
        segtree[node].max_sum = val;
        segtree[node].lsum = val;
        segtree[node].rsum = val;
        if (segtree[node].element_cnt != 0)
            segtree[node].element_cnt = 0;
        return;
    }

    ll mid = (start + end) / 2;
    // Moving towards left child .
    if (val <= mid)
    {
        insert_element(2 * node, start, mid, val);
    }
    // Moving towards right child .
    else
    {
        insert_element(2 * node + 1, mid + 1, end, val);
    }
    segtree[node] = merge(segtree[2 * node], segtree[2 * node + 1]);
}
SegtreeNode query_seg_tree(ll node, ll left_range, ll right_range, ll left_query_range, ll right_query_range)
{
    // combined_push(node, left_range, right_range);
    if (right_query_range < left_range || left_query_range > right_range)
    {
        return SegtreeNode();
    }
    if (left_range >= left_query_range && right_query_range >= right_range)
    {
        return segtree[node];
    }
    ll mid = (left_range + right_range) / 2;
    query_seg_tree(2 * node, left_range, mid, left_query_range, right_query_range);
    query_seg_tree(2 * node + 1, mid + 1, right_range, left_query_range, right_query_range);
    return segtree[node];
}
ll get_kth_largest_element(int node, int left_range, int right_range, ll k)
{
    // Elements existing are not enough so invalid .
    if (segtree[node].element_cnt < k)
        return -1;
    if (left_range == right_range)
    {
        if (segtree[left_range].element_cnt < 1)
            return -1;
        return segtree[left_range].value;
    }
    ll mid = (left_range + right_range) / 2;
    if (segtree[node].element_cnt >= k)
    {
        return get_kth_largest_element(node * 2, left_range, right_range, k);
    }
    else
    {
        return get_kth_largest_element(node * 2 + 1, left_range, right_range, k - segtree[node * 2].element_cnt);
    }
}
void reconstructQueue()
{

    int n;
    cin >> n;
    ordered_set os;

    for (int i = 0; i < n; i++)
    {
        int x;
        cin >> x;
        os.insert(x);
    }

    vector<int> tallers(n);

    for (int &x : tallers)
        cin >> x;

    vector<int> ans(n);

    for (int i = n - 1; i >= 0; i--)
    {

        int grade = tallers[i];
        int smallest = os.size() - grade;

        auto it = os.find_by_order(smallest - 1);

        cout << *it << " ";

        os.erase(it);
    }
}
void debug_seg_tree(int n)
{
    for (int x = 1; x <= 2 * n + 1; x++)
    {
        for (auto it : segtree[x].st)
        {
            cout << it << " ";
        }
        cout << "\n";
    }
}
void kmp()
{
    string s;
    cin >> s;
    int i = 0;
    int j = -1;
    vector<int> kmp_arr(s.length());
    while (i < s.length())
    {
        while (j != -1 && s[i] != s[j])
            j = kmp_arr[j];
        i++;
        j++;
        kmp_arr[i] = j;
    }
    for (auto arr : kmp_arr)
    {
        cout << arr << " ";
    }
    cout << "\n";
    /*
        Period and extensible period using kmp
        i.e. the smallest possible monomer that can possibly divide the
        entire string in equal partitions .
    */
}
class Manacher
{
public:
    string preprocess(string s)
    {
        if (s.empty())
            return "^$";
        string ret = "^";
        for (int i = 0; i < s.length(); i++)
            ret += "#" + s.substr(i, 1);
        ret += "#$";
        return ret;
    }

    string longestPalindrome(string s)
    {
        string T = preprocess(s);
        int n = T.length();
        vector<int> P(n);
        int C = 0, R = 0;
        for (int i = 1; i < n - 1; i++)
        {
            int i_mirror = 2 * C - i;
            if (R > i)
            {
                P[i] = min(R - i, P[i_mirror]);
            }
            else
            {
                P[i] = 0;
            }
            while (T[i + 1 + P[i]] == T[i - 1 - P[i]])
                P[i]++;

            if (i + P[i] > R)
            {
                C = i;
                R = i + P[i];
            }
        }

        int maxLen = 1;
        int centerIndex = 0;
        string ans = "";
        for (int i = 1; i < n - 1; i++)
        {
            if (P[i] < maxLen)
            {
                maxLen = P[i];
                centerIndex = i;
                ans = s.substr((centerIndex - 1 - maxLen) / 2, maxLen);
            }
        }

        return ans;
    }
};
class Hasher
{
public:
    ll str_len;
    string str;
    ll prime;
    ll mod;
    vector<ll> hash_prefix;
    vector<ll> p_power;
    Hasher(string s, ll p, ll MOD)
    {
        this->str_len = (ll)s.size();
        this->str = s;
        this->prime = p;
        this->mod = MOD;
        hash_prefix.resize(str_len);
        p_power.resize(str_len);
    }
    void precompute()
    {
        // Assigning the hash_prefix with the order of p^0*s[0]+p^1*s[1]+p^2*s[2] .....p^n-1*s[n-1] .
        hash_prefix[0] = (str[0] - 'a' + 1);
        p_power[0] = 1;
        for (int x = 1; x < str.length(); x++)
        {
            hash_prefix[x] = (hash_prefix[x - 1] * prime + (str[x] - 'a' + 1)) % mod;
            p_power[x] = (p_power[x - 1] * prime) % mod;
        }
    }
    ll string_hash(int l, int r)
    {
        if (l == 0)
            return hash_prefix[r];
        ll hash_value = ((hash_prefix[r] - (p_power[r - l + 1] * hash_prefix[l - 1]) % mod) + mod) % mod;
        return hash_value;
    }
};
void string_hashing()
{
    string s1, s2;
    cin >> s1 >> s2;
    Hasher obj_1(s1, 31, 1e9 + 7);
    Hasher obj_2(s2, 31, 1e9 + 7);
    obj_1.precompute();
    obj_2.precompute();
    ll hash_2 = obj_2.string_hash(0, s2.size() - 1);
    if (s2.length() > s1.length())
    {
        cout << -1 << "\n";
        return;
    }
    // finding instance of s1 in s2 .
    int start = 0;
    for (int x = s2.size() - 1; x < s1.size(); x++)
    {
        cout << x << " " << start << "\n";
        ll v1 = obj_1.string_hash(start, x);
        if (v1 == hash_2)
            cout << "Exists \n";
        start++;
    }
}
bool check_string_hashing_2(Hasher &obj1, Hasher &obj2, ll mid)
{
    // finding instance of s1 in s2 .
    int start = 0;
    map<ll, string> m1;
    for (int x = mid - 1; x < obj1.str.size() && x >= 0; x++)
    {
        ll v1 = obj1.string_hash(start, x);
        m1.insert({v1, obj1.str.substr(start, mid)});
        start++;
    }
    start = 0;
    for (int x = mid - 1; x < obj2.str.size() && x >= 0; x++)
    {
        ll v1 = obj2.string_hash(start, x);
        if (m1.count(v1))
        {
            return true;
        }
        start++;
    }
    return false;
}
void string_hashing_2()
{
    string s1, s2;
    cin >> s1 >> s2;
    Hasher obj_1(s1, 31, 1e9 + 7);
    Hasher obj_2(s2, 31, 1e9 + 7);
    obj_1.precompute();
    obj_2.precompute();
    ll start = 1;
    ll end = min((ll)s1.size(), (ll)s2.size());
    int ans = 0;
    while (start <= end)
    {
        ll mid = (start + end) / 2;
        if (check_string_hashing_2(obj_1, obj_2, mid))
        {
            ans = mid;
            start = mid + 1;
        }
        else
        {
            end = mid - 1;
        }
    }
    cout << ans << "\n";
}
void solve()
{
    // string_hashing();
    // string_hashing_2();

    // int n, q;
    // cin >> n >> q;
    // vector<ll> v(n);
    // for (int x = 0; x < n; x++)
    //     cin >> v[x];
    // build_seg_tree(1, 0, n - 1, v);
    // // debug_seg_tree(n);
    // while (q--)
    // {
    //     ll l, r, k;
    //     cin >> l >> r >> k;
    //     l--;
    //     r--;
    //     k--;
    //     for (auto it : query_seg_tree(1, 0, n - 1, l, r).st)
    //     {
    //         cout << it << " ";
    //     }
    //     cout << "\n ------------------------- END ------------------- \n";
    //     cout << *query_seg_tree(1, 0, n - 1, l, r).st.find_by_order(k) << "\n";
    // }

    // int n, q;
    // cin >> n >> q;
    // vector<ll> v(n);
    // for (int x = 0; x < n; x++)
    //     cin >> v[x];
    // ll ele = *max_element(v.begin(), v.end());
    // build_seg_tree(1, 0, ele, v);
    // for (int x = 0; x < n; x++)
    // {
    //     insert_element(1, 0, ele, v[x]);
    // }
    // while (q--)
    // {
    //     ll l, r, k;
    //     cin >> l >> r >> k;
    //     l--;
    //     r--;
    // }

    // int n, q;
    // cin >> n >> q;
    // vector<ll> arr(n);
    // for (int x = 0; x < n; x++)
    //     cin >> arr[x];
    // build_seg_tree(1, 0, n - 1, arr);
    // while (q--)
    // {
    //     ll k, x;
    //     cin >> k >> x;
    //     k--;
    //     update_seg_tree(1, 0, n - 1, k, x, arr);
    //     cout << max(segtree[1].max_sum, 0LL) << "\n";
    // }

    // int n, q;
    // cin >> n >> q;
    // vector<ll> arr(n);
    // for (int x = 0; x < n; x++)
    //     cin >> arr[x];
    // build_seg_tree(1, 0, n - 1, arr);
    // while (q--)
    // {
    //     int q_type;
    //     cin >> q_type;
    //     if (q_type == 1)
    //     {
    //         ll idx, va;
    //         cin >> idx >> va;
    //         idx--;
    //         update_seg_tree(1, 0, n - 1, idx, va, arr);
    //     }
    //     else
    //     {
    //         ll l, r;
    //         cin >> l >> r;
    //         l--;
    //         r--;
    //         cout << query_seg_tree(1, 0, n - 1, l, r).sum << "\n";
    //     }
    // }

    // int n, q;
    // cin >> n >> q;
    // vector<ll> arr(n);
    // for (int x = 0; x < n; x++)
    //     cin >> arr[x];
    // build_seg_tree(1, 0, n - 1, arr);
    // while (q--)
    // {
    //     int q_type;
    //     cin >> q_type;
    //     if (q_type == 1)
    //     {
    //         ll a, b, x;
    //         cin >> a >> b >> x;
    //         a--;
    //         b--;
    //         update_seg_tree_range(1, 0, n - 1, x, a, b, 1);
    //     }
    //     else if (q_type == 2)
    //     {
    //         ll a, b, x;
    //         cin >> a >> b >> x;
    //         a--;
    //         b--;
    //         update_seg_tree_range(1, 0, n - 1, x, a, b, 2);
    //     }
    //     else
    //     {
    //         ll a, b;
    //         cin >> a >> b;
    //         a--;
    //         b--;
    //         cout << query_seg_tree(1, 0, n - 1, a, b).sum << "\n";
    //     }
    // }

    // int n, q;
    // cin >> n >> q;
    // vector<ll> arr(n);
    // for (int x = 0; x < n; x++)
    //     cin >> arr[x];
    // build_seg_tree(1, 0, n - 1, arr);
    // while (q--)
    // {
    //     ll x;
    //     cin >> x;
    //     if (query_seg_tree_2(1, 0, n - 1, x) == -1)
    //     {
    //         cout << 0 << " ";
    //     }
    //     else
    //     {
    //         ll i = query_seg_tree_2(1, 0, n - 1, x);
    //         cout << i + 1 << ' ';
    //         update_seg_tree(1, 0, n - 1, x, i, arr);
    //     }
    // }
}
int main()
{
    // ios_base::sync_with_stdio(false);
    // cin.tie(0);
    // cout.tie(0);
    ll t;
    // cin >> t;
    t = 1;
    while (t--)
    {
        solve();
    }
}
/*
    1) Non cyclic connected componenets .
    2) A unique simple path exists between any 2 nodes.
    3) Both dfs and bfs are valid itself .
    4) Finding diameter in a tree.
    5) Finding spsp between all pair of nodes.
    6) Center of a tree .
    7) Ancestral states based question + data structures.
    8) Rerooting .
    9) DSU .

    Dynamic programming -:
    1) Presence of pure functions .
    2) Form 1 - subset or lccm --- states and transitions and TL check.
        for TL check  - #state(1 + average # of T) + code.
        pruning,base-case,compute,cache-check and save and return .

*/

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
class SegtreeNode
{
public:
    ll sum;
    SegtreeNode()
    {
        this->sum = 0;
    }
};
SegtreeNode merge(SegtreeNode a, SegtreeNode b)
{
    SegtreeNode newNode = SegtreeNode();
    newNode.sum = (a.sum + b.sum);
    return newNode;
}
SegtreeNode segtree[4 * 1000001];
void build_seg_tree(ll node, ll left_range, ll right_range, vector<ll> &v)
{
    if (left_range == right_range)
    {
        segtree[node].sum = v[left_range];
        return;
    }
    ll mid = (left_range + right_range) / 2;
    build_seg_tree(2 * node, left_range, mid, v);
    build_seg_tree(2 * node + 1, mid + 1, right_range, v);
    segtree[node] = merge(segtree[2 * node], segtree[2 * node + 1]);
}
void update_seg_tree(ll node, ll left_range, ll right_range, ll new_val, ll pos)
{
    if (pos < left_range || pos > right_range)
    {
        return;
    }
    if (left_range == right_range)
    {
        segtree[node].sum = new_val;
        return;
    }
    ll mid = (left_range + right_range) / 2;
    update_seg_tree(2 * node, left_range, mid, new_val, pos);
    update_seg_tree(2 * node + 1, mid + 1, right_range, new_val, pos);
    segtree[node] = merge(segtree[2 * node], segtree[2 * node + 1]);
}
SegtreeNode query_seg_tree(ll node, ll left_range, ll right_range, ll left_query_range, ll right_query_range)
{
    if (right_query_range < left_range || left_query_range > right_range)
    {
        return SegtreeNode();
    }
    if (left_range >= left_query_range && right_query_range >= right_range)
    {
        return segtree[node];
    }
    ll mid = (left_range + right_range) / 2;
    return merge(query_seg_tree(2 * node, left_range, mid, left_query_range, right_query_range), query_seg_tree(2 * node + 1, mid + 1, right_range, left_query_range, right_query_range));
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
void solve()
{
    int n, q;
    cin >> n >> q;
    vector<ll> v(n);
    for (int x = 0; x < n; x++)
        cin >> v[x];
    build_seg_tree(1, 0, n - 1, v);
    while (q--)
    {
        int q_type, i, num;
        i--;
        num--;
        cin >> q_type >> i >> num;
        if (q_type == 1)
        {

            update_seg_tree(1, 0, n - 1, num, i);
        }
        else if (q_type == 2)
        {
            int ans = query_seg_tree(1, 0, n - 1, i, num).sum;
            cout << ans << "\n";
        }
    }
    // string s1, s2;
    // cin >> s1 >> s2;
    // vector<vector<int>> dp(s1.size(), vector<int>(s2.size(), -1));
    // cout<<rec_edit_distance(s1,s2,0,0,dp)<<"\n";

    // int ans = 0;
    // vector<vector<int>> dp(s1.size() + 1, vector<int>(s2.size() + 1, -1));
    // for (int x = 0; x < s1.size(); x++)
    // {
    //     for (int y = 0; y < s2.size(); y++)
    //     {
    //         ans = max(ans, longest_common_substring(x, y, s1, s2, dp));
    //     }
    // }
    // cout << ans << "\n";

    // int n, m, k;
    // cin >> n >> m >> k;
    // vector<vector<vector<int>>> dp(n + 1, vector<vector<int>>(m + 1, vector<int>(k + 1, -1)));
    // vector<vector<int>> grid(n, vector<int>(m, 0));
    // for (int x = 0; x < n; x++)
    // {
    //     for (int y = 0; y < m; y++)
    //     {
    //         cin >> grid[x][y];
    //     }
    // }
    // int startK = k - grid[0][0];
    // cout << (startK < 0 ? 0 : number_of_paths(0, 0, grid, startK, n, m, dp)) << "\n";

    // int max_len = 0;
    // int n;
    // cin >> n;
    // vector<int> arr(n);
    // vector<int> dp(n + 1, -1);
    // vector<int> dp_cnt(n + 1, 0);
    // for (int x = 0; x < n; x++)
    //     cin >> arr[x];
    // for (int x = 0; x < arr.size(); x++)
    // {
    //     max_len = max(max_len, lis(x, arr, dp, dp_cnt));
    // }
    // int ans = 0;
    // for (int x = 0; x < dp_cnt.size(); x++)
    // {
    //     if (dp[x] == max_len)
    //     {
    //         ans = (ans + dp_cnt[x])%MOD;
    //     }
    // }
    // cout << ans << "\n";

    // int n;
    // cin >> n;
    // vector<vector<int>> dp(n + 1, vector<int>(3, -1));
    // vector<vector<int>> activities_score;
    // for (int x = 0; x < n; x++)
    // {
    //     int score_a, score_b, score_c;
    //     cin >> score_a >> score_b >> score_c;
    //     activities_score.push_back({score_a, score_b, score_c});
    // }
    // cout << vacation(0, n, 'X', activities_score, dp) << "\n";

    // vector<ll>dp(n+1,-1);
    // cout << climbing_stairs(1, n, m,dp) << "\n";

    // ll n, w;
    // cin >> n >> w;
    // vector<ll> arr(n);
    // for (ll x = 0; x < n; x++)
    // {
    //     cin >> arr[x];
    // }
    // vector<vector<ll>> dp(1001, vector<ll>(1e5 + 1, -1));
    // cout << rec_3(0, 0, w, arr, dp) << "\n";

    // ll n, w;
    // cin >> n >> w;
    // vector<pair<ll, ll>> arr(n);
    // for (ll x = 0; x < n; x++)
    // {
    //     ll u, v;
    //     cin >> u >> v;
    //     arr[x] = {u, v};
    // }
    // vector<vector<ll>> dp(1001, vector<ll>(1e5 + 1, -1));
    // cout << rec(0, 0, w, arr, dp) << "\n";

    // 1 = . and 0 = #
    // vivek_and_clicks();
    // min_edge_wt();
    // kruskal();
    // remove_edges();
    // area_perimeter_components(grid_2);
    // infected_people();
    // save_yourself();
    // snake_ladders();
    // jump_game();
    // budget_travelling();
    // apsp();
    // flloyd_warshall();
    // ll n, m;
    // cin >> n >> m;
    // vector<vector<ll>> edges(m);
    // for (int x = 0; x < m; x++)
    // {
    //     ll u, v, c;
    //     cin >> u >> v >> c;
    //     edges[x] = {u, v, -c};
    // }
    // dist.assign(n + 1, LLONG_MAX);
    // bellman_ford(edges, n, 1);
    // vector<ll> temp_dist = dist;
    // bellman_ford(edges, n, 1);
    // vector<ll> cycle_nodes;
    // for (int x = 1; x <= n; x++)
    // {
    //     // Positive cycle exists .
    //     if (temp_dist[x] < dist[x])
    //     {
    //         cout << "CYCLE EXISTS \n";
    //         cycle_nodes.push_back(x);
    //     }
    // }

    // cout << -temp_dist[n] << "\n";

    // burn_all();
    // shortest_path_1();
    // kahn();
    // one_piece();
    // edge_reverse();
    // dijkstra();

    // ll n, k;
    // cin >> n >> k;
    // vector<vector<ll>> grid(n, vector<ll>(10, 0));

    // for (ll x = 0; x < n; x++)
    // {
    //     string s;
    //     cin >> s;
    //     for (int y = 0; y < s.length(); y++)
    //     {
    //         string sub = "";
    //         sub.push_back(s[y]);
    //         grid[x][y] = stoi(sub);
    //     }
    // }
    // while (1)
    // {
    //     bool flag = false;
    //     vector<vector<ll>> visited(n, vector<ll>(10, -1));
    //     for (int x = 0; x < n; x++)
    //     {
    //         for (int y = 0; y < 10; y++)
    //         {
    //             if (visited[x][y] == -1 && grid[x][y] != 0)
    //             {
    //                 component_size = 0;
    //                 vector<pair<int, int>> cells = vertical_grid(x, y, grid, visited);
    //                 if (component_size >= k)
    //                 {

    //                     flag = true;
    //                     for (auto i : cells)
    //                     {
    //                         grid[i.first][i.second] = 0;
    //                     }
    //                 }
    //             }
    //         }
    //     }
    //     if (flag == false)
    //         break;
    //     for (int y = 0; y < grid[0].size(); y++)
    //     {
    //         int move = 0;
    //         for (int row = grid.size() - 1; row >= 0; row--)
    //         {
    //             if (grid[row][y] == 0)
    //             {
    //                 move++;
    //             }
    //             else if (grid[row][y] != 0 && move > 0)
    //             {
    //                 grid[row + move][y] = grid[row][y];
    //                 grid[row][y] = 0;
    //             }
    //         }
    //     }
    // }
    // for (int x = 0; x < grid.size(); x++)
    // {
    //     for (int y = 0; y < grid[0].size(); y++)
    //     {
    //         cout << grid[x][y];
    //     }
    //     cout << "\n";
    // }
    // cout << "\n";

    // kahn();
    // finding_cycles();
    // check_cycle();

    // ll n, m;
    // cin >> n >> m;
    // vector<bool> visited(n + 1, false);
    // unordered_map<int, vector<int>> adj_list;
    // for (int x = 0; x < m; x++)
    // {
    //     int u, v;
    //     cin >> u >> v;
    //     adj_list[u].push_back(v);
    //     adj_list[v].push_back(u);
    // }
    // bfs(visited, adj_list);

    // ll n, m;
    // cin >> n >> m;
    // vector<ll> v(n);
    /*
        m*bm - sigma bi for all i from [1,m-1] .
        bm will be last term of subsequence taken
        so all other terms from [1,m-1] will be lesser in index range .
    */
    // generate_permutations_2();
    // solve_segmented_sieve_print();
    // s_queens();
    // range_xor_queries();
    // dynamic_range_minimum_queries();
    // cses_sliding_window_sum();
    // impartial_gift();
    // [1,3,6] ---> [0,1,0,0] -----> [1,2,3]
    // [1,2,3] ---> [1,0,1] -----> []
    // P[r]-P[l-1] = k
    // P[r] = k+P[l-1] selecting r and checking
    // P[l-1] = P[r]-k
    // [1,1,1,2,2] = [1,0,0,1,0] and k = 0
    // P[l-1] = P[r] for a,b and c all .
}
int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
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

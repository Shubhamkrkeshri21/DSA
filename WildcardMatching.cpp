
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:

    // 1. Recursion
    bool recursion(int i, int j, string &s, string &p) {

        if (i < 0 && j < 0) return true;
        if (j < 0) return false;

        if (i < 0) {
            for (int k = 0; k <= j; k++) {
                if (p[k] != '*') return false;
            }
            return true;
        }

        if (s[i] == p[j] || p[j] == '?')
            return recursion(i - 1, j - 1, s, p);

        if (p[j] == '*') {
            return recursion(i, j - 1, s, p) ||
                   recursion(i - 1, j, s, p);
        }

        return false;
    }

    // 2. Memoization
    bool memo(int i, int j, string &s, string &p,
              vector<vector<int>> &dp) {

        if (i < 0 && j < 0) return true;
        if (j < 0) return false;

        if (i < 0) {
            for (int k = 0; k <= j; k++) {
                if (p[k] != '*') return false;
            }
            return true;
        }

        if (dp[i][j] != -1)
            return dp[i][j];

        if (s[i] == p[j] || p[j] == '?')
            return dp[i][j] =
                memo(i - 1, j - 1, s, p, dp);

        if (p[j] == '*') {
            return dp[i][j] =
                memo(i, j - 1, s, p, dp) ||
                memo(i - 1, j, s, p, dp);
        }

        return dp[i][j] = false;
    }

    // 3. Tabulation
    bool tabulation(string s, string p) {

        int n = s.size(), m = p.size();

        vector<vector<bool>> dp(
            n + 1, vector<bool>(m + 1, false)
        );

        dp[0][0] = true;

        for (int j = 1; j <= m; j++) {
            if (p[j - 1] == '*')
                dp[0][j] = dp[0][j - 1];
        }

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {

                if (s[i - 1] == p[j - 1] ||
                    p[j - 1] == '?') {

                    dp[i][j] = dp[i - 1][j - 1];

                }
                else if (p[j - 1] == '*') {

                    dp[i][j] =
                        dp[i][j - 1] || dp[i - 1][j];
                }
            }
        }

        return dp[n][m];
    }

    // 4. Space Optimization
    bool spaceOptimized(string s, string p) {

        int n = s.size(), m = p.size();

        vector<bool> prev(m + 1, false);
        vector<bool> curr(m + 1, false);

        prev[0] = true;

        for (int j = 1; j <= m; j++) {
            if (p[j - 1] == '*')
                prev[j] = prev[j - 1];
        }

        for (int i = 1; i <= n; i++) {

            curr[0] = false;

            for (int j = 1; j <= m; j++) {

                if (s[i - 1] == p[j - 1] ||
                    p[j - 1] == '?') {

                    curr[j] = prev[j - 1];

                }
                else if (p[j - 1] == '*') {

                    curr[j] =
                        curr[j - 1] || prev[j];

                }
                else {
                    curr[j] = false;
                }
            }

            prev = curr;
        }

        return prev[m];
    }

    bool isMatch(string s, string p, int choice) {

        int n = s.size(), m = p.size();

        if (choice == 1)
            return recursion(n - 1, m - 1, s, p);

        if (choice == 2) {
            vector<vector<int>> dp(
                n, vector<int>(m, -1)
            );

            return memo(n - 1, m - 1, s, p, dp);
        }

        if (choice == 3)
            return tabulation(s, p);

        if (choice == 4)
            return spaceOptimized(s, p);

        return false;
    }
};

int main() {

    string s, p;

    cout << "Enter string: ";
    cin >> s;

    cout << "Enter pattern: ";
    cin >> p;

    cout << "\nChoose Approach:\n";
    cout << "1. Recursion\n";
    cout << "2. Memoization\n";
    cout << "3. Tabulation\n";
    cout << "4. Space Optimization\n";

    int choice;
    cout << "Enter choice: ";
    cin >> choice;

    Solution obj;

    bool ans = obj.isMatch(s, p, choice);

    if (ans)
        cout << "Output: True\n";
    else
        cout << "Output: False\n";

    return 0;
}

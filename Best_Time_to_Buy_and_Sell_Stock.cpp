
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:

    // 1. Recursion
    int recursion(int index, int buy, vector<int>& prices) {

        if (index == prices.size())
            return 0;

        int profit = 0;

        if (buy == 1) {

            int take = -prices[index] +
                       recursion(index + 1, 0, prices);

            int skip = recursion(index + 1, 1, prices);

            profit = max(take, skip);

        } else {

            int sell = prices[index] +
                       recursion(index + 1, 1, prices);

            int skip = recursion(index + 1, 0, prices);

            profit = max(sell, skip);
        }

        return profit;
    }


    // 2. Memoization
    int memoization(int index, int buy,
                    vector<int>& prices,
                    vector<vector<int>>& dp) {

        if (index == prices.size())
            return 0;

        if (dp[index][buy] != -1)
            return dp[index][buy];

        int profit = 0;

        if (buy == 1) {

            int take = -prices[index] +
                       memoization(index + 1, 0, prices, dp);

            int skip = memoization(index + 1, 1, prices, dp);

            profit = max(take, skip);

        } else {

            int sell = prices[index] +
                       memoization(index + 1, 1, prices, dp);

            int skip = memoization(index + 1, 0, prices, dp);

            profit = max(sell, skip);
        }

        return dp[index][buy] = profit;
    }


    // 3. Tabulation
    int tabulation(vector<int>& prices) {

        int n = prices.size();

        vector<vector<int>> dp(n + 1, vector<int>(2, 0));

        for (int index = n - 1; index >= 0; index--) {

            for (int buy = 0; buy <= 1; buy++) {

                if (buy == 1) {

                    int take = -prices[index] + dp[index + 1][0];

                    int skip = dp[index + 1][1];

                    dp[index][buy] = max(take, skip);

                } else {

                    int sell = prices[index] + dp[index + 1][1];

                    int skip = dp[index + 1][0];

                    dp[index][buy] = max(sell, skip);
                }
            }
        }

        return dp[0][1];
    }


    // 4. Space Optimization
    int spaceOptimization(vector<int>& prices) {

        int n = prices.size();

        int aheadBuy = 0;
        int aheadNotBuy = 0;

        for (int index = n - 1; index >= 0; index--) {

            int currBuy = max(
                -prices[index] + aheadNotBuy,
                aheadBuy
            );

            int currNotBuy = max(
                prices[index] + aheadBuy,
                aheadNotBuy
            );

            aheadBuy = currBuy;
            aheadNotBuy = currNotBuy;
        }

        return aheadBuy;
    }


    // Select approach
    int maxProfit(vector<int>& prices, int choice) {

        int n = prices.size();

        if (n == 0)
            return 0;

        if (choice == 1) {
            return recursion(0, 1, prices);
        }

        if (choice == 2) {

            vector<vector<int>> dp(n, vector<int>(2, -1));

            return memoization(0, 1, prices, dp);
        }

        if (choice == 3) {
            return tabulation(prices);
        }

        if (choice == 4) {
            return spaceOptimization(prices);
        }

        return -1;
    }
};


int main() {

    int n;

    cout << "Enter size of array: ";
    cin >> n;

    if (n < 0) {
        cout << "Invalid array size\n";
        return 0;
    }

    vector<int> prices(n);

    cout << "Enter stock prices: ";

    for (int i = 0; i < n; i++) {
        cin >> prices[i];
    }

    cout << "\nChoose Approach:\n";
    cout << "1. Recursion\n";
    cout << "2. Memoization\n";
    cout << "3. Tabulation\n";
    cout << "4. Space Optimization\n";

    int choice;

    cout << "\nEnter your choice: ";
    cin >> choice;

    if (choice < 1 || choice > 4) {
        cout << "Invalid choice\n";
        return 0;
    }

    Solution obj;

    int ans = obj.maxProfit(prices, choice);

    cout << "\nMaximum Profit: " << ans << endl;

    return 0;
}

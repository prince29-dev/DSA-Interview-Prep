class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {

        int n = items.size();
        int mx = 0;
        int minPrice = INT_MAX;

        // Find maximum factor and minimum price
        for (auto &x : items) {
            mx = max(mx, x[0]);
            minPrice = min(minPrice, x[1]);
        }

        // Count frequency of each factor
        vector<int> freq(mx + 1, 0);

        for (auto &x : items) {
            freq[x[0]]++;
        }

        // Count how many factors are divisible by each factor
        for (int i = 1; i <= mx; i++) {
            for (int j = 2 * i; j <= mx; j += i) {
                freq[i] += freq[j];
            }
        }

        // Sort items by price
        sort(items.begin(), items.end(),
             [](vector<int>& a, vector<int>& b) {
                 return a[1] < b[1];
             });

        long long ans = 0;
        long long rem = budget;

        // Buy items that provide bonus copies
        for (auto &x : items) {

            int factor = x[0];
            int price = x[1];

            int gain = freq[factor] - 1;

            if (price >= 2LL * minPrice)
                break;

            if (gain <= 0)
                continue;

            long long take = min((long long)gain, rem / price);

            ans += take * 2;
            rem -= take * price;
        }

        // Buy remaining cheapest items
        ans += rem / minPrice;

        return (int)ans;
    }
};
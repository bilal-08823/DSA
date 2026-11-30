
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        vector<int> freq(n + 1, 0);

        int minPrice = INT_MAX;

        
        for (auto &item : items) {
            freq[item[0]]++;
            minPrice = min(minPrice, item[1]);
        }

        
        for (int i = 1; i <= n; i++) {
            for (int j = i * 2; j <= n; j += i) {
                freq[i] += freq[j];
            }
        }

        
        vector<pair<int, int>> v;

        for (auto &item : items) {
            int factor = item[0];
            int price = item[1];

            int gain = freq[factor] - 1;

            if (gain > 0 && price < 2 * minPrice) {
                v.push_back({price, gain});
            }
        }

        
        sort(v.begin(), v.end());

        long long ans = 0;
        long long rem = budget;

        for (auto &[price, gain] : v) {
            long long take = min((long long)gain, rem / price);

            ans += take * 2;
            rem -= take * price;
        }


        ans += rem / minPrice;

        return (int)ans;
    }
};

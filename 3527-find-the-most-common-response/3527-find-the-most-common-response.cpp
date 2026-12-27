class Solution {
public:
    string findCommonResponse(vector<vector<string>>& responses) {
        unordered_map<string, int> freq;

        for (auto &day : responses) {
            unordered_set<string> st(day.begin(), day.end());

            for (auto &s : st) {
                freq[s]++;
            }
        }

        string ans = "";
        int maxi = 0;

        for (auto &it : freq) {
            if (it.second > maxi || 
               (it.second == maxi && it.first < ans)) {
                maxi = it.second;
                ans = it.first;
            }
        }

        return ans;
    }
};
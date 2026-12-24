class Solution {
  public:
    int longestEqualSubarray(vector<int>& arr, int k) {
        int n = arr.size();
        int maxLen = 1;

        for (int i = 0; i < n; ++i) {
            long long sum = 0;
            long long maxVal = 0;
            for (int j = i; j < n; ++j) {
                sum += arr[j];
                maxVal = max(maxVal, (long long)arr[j]);
                long long len = j - i + 1;

                if (maxVal * len - sum <= k) {
                    maxLen = max(maxLen, (int)len); // valid subarray
                } else {
                    break; // cost only increases further right
                }
            }
        }
        return maxLen;
    }
};

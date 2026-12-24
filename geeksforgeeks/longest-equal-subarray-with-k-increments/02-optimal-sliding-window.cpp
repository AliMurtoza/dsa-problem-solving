class Solution {
  public:
    int longestEqualSubarray(vector<int>& arr, int k) {
        int n = arr.size();
        deque<int> dq; // stores indices in decreasing order of values
        long long windowSum = 0;
        int left = 0, maxLen = 1;

        for (int right = 0; right < n; ++right) {
            windowSum += arr[right];

            // maintain decreasing order in deque
            while (!dq.empty() && arr[dq.back()] <= arr[right]) {
                dq.pop_back();
            }
            dq.push_back(right);

            // shrink window until total increments needed <= k
            while (!dq.empty() && (long long)arr[dq.front()] * (right - left + 1) - windowSum > k) {
                windowSum -= arr[left];
                if (dq.front() == left) {
                    dq.pop_front(); // remove out-of-window max index
                }
                left++;
            }

            maxLen = max(maxLen, right - left + 1);
        }
        return maxLen;
    }
};

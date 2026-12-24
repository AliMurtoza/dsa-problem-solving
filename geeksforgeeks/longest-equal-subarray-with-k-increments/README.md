# Longest Equal Subarray with K Increments

- **Platform:** Geeksforgeeks
- **Difficulty:** Medium
- **Problem Link:** <https://www.geeksforgeeks.org/problems/longest-equal-subarray-with-at-most-k-increments/1>
- **Solved On:** 2026-12-24

---

## Problem Statement
Given an array arr[] of positive integers and an integer k, find the maximum length of a contiguous subarray whose elements can be made equal using at most k increments.

In one operation, you can increment any element of the array by 1.
An element can be incremented multiple times, but the total number of operations must not exceed k.

Note: You can only increase the elements, not decrease them.

### Examples
**Example 1:**
```text
Input: arr[] = [2, 4, 8, 5, 9, 6], k = 6
Output: 3
Explanation: The subarray [8, 5, 9] can be converted into [9, 9, 9] using 5 increments. Hence, the maximum possible length is 3.
```

**Example 2:**
```text
Input: arr[] = [2, 2, 4], k = 10
Output: 3
Explanation: The entire array can be converted into [4, 4, 4] using 4 increments.
```

**Example 3:**
```text
Input: arr[] = [1, 2, 3, 4], k = 2
Output: 2
Explanation: The subarray [1, 2] can be converted into [2, 2] using 1 increment. No subarray of length 3 can be made equal within 2 increments.
```

### Constraints
- $1 \le arr.size() \le 10^5$
- $1 \le arr[i] \le 10^9$
- $0 \le k \le 10^9$

### Expected Complexities
- Time complexity: O(n)
- Auxilary spcae: O(n)

---

## Approaches

### Approach 1: Brute Force (`01-brute-force.cpp`)
- **Intuition:** Check every possible contiguous subarray `arr[i...j]`, track the running maximum and running sum, and calculate the cost `maxVal * len - sum` to see if it fits within `k` increments.
- **Steps:**
  1. Fix a starting index `i` from `0` to `n - 1`.
  2. Expand the ending index `j` from `i` to `n - 1`, updating `maxVal` and `sum`.
  3. If `maxVal * (j - i + 1) - sum <= k`, update `maxLen`; otherwise break early since adding more elements cannot reduce the cost.
- **Time Complexity:** $O(n^2)$ — checks all subarrays, which causes TLE for $n \le 10^5$. (Passed 1135/1137 test cases)
- **Space Complexity:** $O(1)$ — uses only scalar variables.

```cpp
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
```

---

### Approach 2: Optimal Sliding Window + Monotonic Deque (`02-optimal-sliding-window.cpp`)
- **Intuition:** Since the cost `maxVal * len - windowSum` grows monotonically as the window expands, we can use a sliding window and maintain the current window's maximum in $O(1)$ amortized time using a decreasing deque of indices.
- **Why Monotonic Deque & Why It Works (Mindset):**
  - **Evicting Useless Elements (`pop_back`):** When a new element `arr[right]` arrives, any older element in the window with value `<= arr[right]` can **never** become the window maximum in the future (it is both smaller/equal and expires earlier as `left` moves right), so we safely discard it from the back.
  - **Monotonicity Guarantee (Why Window Never Breaks):** Expanding `right` never decreases the cost `maxVal * len - windowSum`, and shrinking `left` never increases the cost. Because the cost function is monotonic, `left` only needs to move forward once—giving a strict $O(n)$ runtime since each index enters and leaves the deque at most once.
- **Steps:**
  1. Expand `right` from `0` to `n - 1`, adding `arr[right]` to `windowSum` and pushing `right` into a monotonic decreasing deque `dq`.
  2. While `arr[dq.front()] * (right - left + 1) - windowSum > k`, shrink the window from `left`, subtracting `arr[left]` and popping `dq.front()` if it equals `left`.
  3. Update `maxLen = max(maxLen, right - left + 1)` at each step.
- **Time Complexity:** $O(n)$ — each index is pushed and popped from the deque at most once.
- **Space Complexity:** $O(n)$ — deque stores at most $n$ indices in the worst case.

```cpp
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
            while (!dq.empty() && 
                   (long long)arr[dq.front()] * (right - left + 1) - windowSum > k) {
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
```

---

## Notes
- **Constraint Hint:** $n \le 10^5$ requires an $O(n)$ or $O(n \log n)$ approach, and since the subarray must remain **contiguous** (cannot sort), a sliding window with a monotonic deque fits the $O(n)$ target.
- **Overflow Prevention:** With $n \le 10^5$ and $\text{arr}[i] \le 10^9$, `maxVal * len` can reach $10^{14}$, so `long long` is mandatory for both `windowSum` and the multiplication.

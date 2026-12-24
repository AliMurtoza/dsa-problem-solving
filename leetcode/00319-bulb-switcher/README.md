# 00319. Bulb Switcher

- **Platform:** LeetCode
- **Difficulty:** Medium
- **Problem Link:** <https://leetcode.com/problems/bulb-switcher/>
- **Solution Link:** <https://leetcode.com/problems/bulb-switcher/solutions/8659774/c-2-approaches-simulation-on-log-n-optim-8yv4/>
- **Solved On:** 2026-12-24

---

## Problem Statement
There are n bulbs that are initially off. You first turn on all the bulbs, then you turn off every second bulb.

On the third round, you toggle every third bulb (turning on if it's off or turning off if it's on). For the ith round, you toggle every i bulb. For the nth round, you only toggle the last bulb.

Return the number of bulbs that are on after n rounds.

### Examples
**Example 1:**
```text
Input: n = 3
Output: 1
Explanation: At first, the three bulbs are [off, off, off].
After the first round, the three bulbs are [on, on, on].
After the second round, the three bulbs are [on, off, on].
After the third round, the three bulbs are [on, off, off]. 
So you should return 1 because there is only one bulb is on.
```

**Example 2:**
```text
Input: n = 0
Output: 0
```

**Example 3:**
```text
Input: n = 1
Output: 1
```

### Constraints
- $0 \le n \le 10^9$

---

## Approaches

### Approach 1: Brute Force Simulation (`01-brute-force.cpp`)
- **Intuition:** Simulate the exact toggling process across all `n` rounds using a boolean array and count how many bulbs end up `true` (ON).
- **Steps:**
  1. Initialize a boolean array `bulbs` of size `n + 1` with `false`.
  2. For each `round` from `1` to `n`, iterate through multiples of `round` and flip their state.
  3. Count and return the total number of `true` entries from index `1` to `n`.
- **Time Complexity:** $O(n \log n)$ — harmonic series ($n/1 + n/2 + \dots + n/n$).
- **Space Complexity:** $O(n)$ — boolean array to store bulb states.

```cpp
class Solution {
public:
    int bulbSwitch(int n) {
        vector<bool> bulbs(n + 1, false); // all bulbs initially OFF
        
        for (int round = 1; round <= n; ++round) {
            for (int i = round; i <= n; i += round) {
                bulbs[i] = !bulbs[i]; // toggle every round-th bulb
            }
        }
        
        int onCount = 0;
        for (int i = 1; i <= n; ++i) {
            if (bulbs[i]) onCount++; // count bulbs left ON
        }
        return onCount;
    }
};
```

---

### Approach 2: Optimal Math (`02-optimal-math.cpp`)
- **Intuition:** A bulb ends up ON iff it is toggled an odd number of times, meaning its index has an odd number of divisors. Since divisors normally come in pairs, only perfect squares have an odd divisor count—so we simply count perfect squares $\le n$.
- **Steps:**
  1. Compute the integer square root of `n` using `sqrt(n)`.
  2. Cast and return the result as an integer.
- **Time Complexity:** $O(1)$ — constant-time math operation.
- **Space Complexity:** $O(1)$ — no extra memory used.

```cpp
#include <cmath>

class Solution {
public:
    int bulbSwitch(int n) {
        // only perfect squares have odd divisors -> remain ON
        return static_cast<int>(sqrt(n));
    }
};
```

---

## Notes
- **Constraint Hint:** $n \le 10^9$ immediately rules out $O(n \log n)$ simulation (causes TLE) and signals an $O(1)$ or $O(\log n)$ mathematical solution.
- **Precision Safety:** For $n \le 10^9$, `double`-based `sqrt(n)` in C++ has 53-bit mantissa precision (exact up to $2^{53}$), so floating-point inaccuracy will not occur here.

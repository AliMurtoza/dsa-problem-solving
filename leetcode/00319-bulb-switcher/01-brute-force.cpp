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

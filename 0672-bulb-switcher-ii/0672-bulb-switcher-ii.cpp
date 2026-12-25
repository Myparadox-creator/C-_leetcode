class Solution {
public:
    int flipLights(int n, int presses) {

        int size = min(n, 6);

        unordered_set<string> curr;
        curr.insert(string(size, '1'));

        for (int p = 0; p < presses; p++) {

            unordered_set<string> next;

            for (string s : curr) {

                // Button 1: Toggle all bulbs
                string a = s;

                for (int i = 0; i < size; i++) {
                    a[i] = (a[i] == '1') ? '0' : '1';
                }

                next.insert(a);

                // Button 2: Toggle even-numbered bulbs
                a = s;

                for (int i = 1; i < size; i += 2) {
                    a[i] = (a[i] == '1') ? '0' : '1';
                }

                next.insert(a);

                // Button 3: Toggle odd-numbered bulbs
                a = s;

                for (int i = 0; i < size; i += 2) {
                    a[i] = (a[i] == '1') ? '0' : '1';
                }

                next.insert(a);

                // Button 4: Toggle every third bulb
                a = s;

                for (int i = 0; i < size; i += 3) {
                    a[i] = (a[i] == '1') ? '0' : '1';
                }

                next.insert(a);
            }

            curr = next;
        }

        return curr.size();
    }
};
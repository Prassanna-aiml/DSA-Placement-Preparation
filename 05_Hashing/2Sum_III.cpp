#include <iostream>
#include <vector>
using namespace std;

class TwoSum {
public:
    unordered_map<int,int> mp;

    TwoSum() {
    }

    void add(int number) {
        mp[number]++;
    }

    bool find(int value) {

        for(auto i : mp) {

            int k = value - i.first;

            if(mp.find(k) != mp.end()) {

                if(mp[k] >= 2) {
                    return true;
                }

                if(k != i.first) {
                    return true;
                }
            }
        }

        return false;
    }
};

int main() {

    TwoSum obj;

    obj.add(1);
    obj.add(3);
    obj.add(5);

    cout << boolalpha;

    cout << "Find 4: " << obj.find(4) << endl; 
    cout << "Find 7: " << obj.find(7) << endl;
    cout << "Find 10: " << obj.find(10) << endl;

    obj.add(3);

    cout << "Find 6: " << obj.find(6) << endl;

    return 0;
}
//Find 4: true Find 7: false Find 10: false Find 6: true
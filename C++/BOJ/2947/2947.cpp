#include <vector>
#include <iostream>

using namespace std;

bool check(vector<int>& nums) {
    for(int i = 0 ; i < 5 ; ++i) {
        if(nums[i] != i+1) return false;
    }
    return true;
}

int main() {
    vector<int> woods(5);
    for(int i = 0 ; i < 5 ; ++i) cin >> woods[i];
    while(!check(woods)) {
        for(int i = 0 ; i < 4 ; ++i) {
            if(woods[i] > woods[i+1]) {
                int tmp = woods[i];
                woods[i] = woods[i+1];
                woods[i+1] = tmp;
                for(int i = 0 ; i < 5 ; ++i) cout << woods[i] << " ";
                cout << endl;
            }
        }
    }
    return 0;
}
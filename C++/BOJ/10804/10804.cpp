#include <iostream>
#include <vector>

using namespace std;

void change(vector<int>& cards, int a, int b) {
    a--;
    b--;
    int tmp;
    while(a < b) {
        tmp = cards[a];
        cards[a] = cards[b];
        cards[b] = tmp;
        a++;
        b--;
    }
}

int main() {
    vector<int> cards(20);
    for(int i = 0 ; i < 20 ; ++i) cards[i] = i+1;
    int start, end;
    for(int i = 0 ; i < 10 ; ++i) {
        cin >> start >> end;
        change(cards, start, end);
    }
    for(int card : cards) cout << card << " ";
    return 0;
}

#include<vector>
#include<iostream>
#include<stack>
using namespace std;

//Vector days to keept track of prices, loop until i find a greater element
class stockSpanner {
public:
    vector<int> days;
    
    stockSpanner() {}
    //O(n), O(n)
    int next(int price) {
        int cnt = 1;
        int i = days.size() - 1;
        while(i>=0 && days[i] <= price){
            cnt ++;
            i--;
        }
        days.push_back(price);
        return cnt;
    }
};

//Saving the lastgreater of each index, add span of that element, move to the lastgreater
//span of an element at i is (i - lastgreater[i])

class Stock_Spanner {
public:
    vector<int> days; //int lastspan;
    vector<int> lastgreater;        //lastgreater stores the index of the first element greater than the current going right to left
    Stock_Spanner() {
    }
    
    //O(1), O(N)
    int next(int price) {
        int cnt = 1;
        // if(!days.empty() && days.back() <= price){
        //     cnt += lastspan;
        // }
        int i = days.size()-1;
        while(i>=0 && days[i] <= price){
            cnt += (i-lastgreater[i]);
            i = lastgreater[i];
        }

        lastgreater.push_back(i);
        days.push_back(price);
        return cnt;
    }
};


//Monotonic stack storing price and span of each new addition
class StockSpanner {
public:
    stack<pair<int, int>> st; // price, span
    StockSpanner() {}

    //O(1), O(N)
    int next(int price) {
        int span = 1;
        while (st.size() && st.top().first <= price) {
            span += st.top().second;
            st.pop();
        }
        st.push({price, span});
        return span;
    }
};

int main(){
    StockSpanner s;

}
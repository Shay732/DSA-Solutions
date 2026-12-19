#include<algorithm>
#include<vector>
#include<iostream>
using namespace std;

//Ninja's training
//O(n), O(1)
int ninjaTraining(vector<vector<int>>& matrix) {
    vector<int> mx(3);      //mx[a] gives the max mertis if we do the ath activity
    mx[0] = matrix[0][0];
    mx[1] = matrix[0][1];
    mx[2] = matrix[0][2];
    //Now mx stores the max merits for each activity on the 1st(0th row) day

    for(int i = 1; i < matrix.size(); ++i){
        int run = matrix[i][0] + max(mx[1], mx[2]);
        int stealth = matrix[i][1] + max(mx[0], mx[2]);
        int fight = matrix[i][2] + max(mx[0], mx[1]);
        mx = {run, stealth, fight};
    }
    return *max_element(mx.begin(), mx.end());
}

//Memoization
//O(n), O(n)
vector<int> f(vector<vector<int>>& matrix, int day, vector<vector<int>>& mx){ //returns the max merits of a given day; vector<int> a = f(n) => a[i] is the max merit from ith activity on that day
    if(day == 0) return mx[0];

    if(mx[day][0] != -1){
        return mx[day];
    }

    vector<int> prevDay = f(matrix, day-1, mx);
    mx[day][0] = matrix[day][0] + max(prevDay[1], prevDay[2]);
    mx[day][1] = matrix[day][1] + max(prevDay[0], prevDay[2]);
    mx[day][2] = matrix[day][2] + max(prevDay[1], prevDay[0]);
    return mx[day];

}
int NinjaTraining(vector<vector<int>>& matrix){
    vector<vector<int>> mx(matrix.size(), vector<int>(3, -1));
    mx[0] = {matrix[0][0], matrix[0][1], matrix[0][2]};
    vector<int> v(3); v = f(matrix, matrix.size()-1, mx);
    return *max_element(v.begin(), v.end());
}


int F(vector<vector<int>>& matrix, int day, int lastActivity, vector<vector<int>>& mx){     //returns max merit on day given that the activity on last day was lastActivity
    if(day == 0){
        int maxMerit = -1;
        for(int i = 0; i < 3; ++i){
            if(i != lastActivity){
                maxMerit = max(maxMerit, matrix[0][i]);
            }
        }
        return maxMerit;
    }

    if(lastActivity < 3 && mx[day][lastActivity] != -1){
        return mx[day][lastActivity];
    }

    int maxMerit = -1;
    for(int i = 0; i < 3; ++i){
        if(i != lastActivity){
            int pointToday = matrix[day][i] + F(matrix, day - 1, i, mx);
            maxMerit = max(pointToday, maxMerit);
        }
    }

    mx[day][lastActivity] = maxMerit;
    return maxMerit;
}
int ninja_training(vector<vector<int>>& matrix){
    int n = matrix.size();
    vector<vector<int>> mx(n, vector<int>(3, -1));
    return F(matrix, n-1, 3, mx);   //3 means no restrictions
}

int main(){
    vector<vector<int>> v = {
    {10, 40, 70},
    {20, 50, 80},
    {30, 60, 90}
    };
    cout<<ninjaTraining(v);
    return 0;
}
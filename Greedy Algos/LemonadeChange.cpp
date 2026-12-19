#include<vector>
#include<iostream>
using namespace std;

//Leetcode 860. Lemonade Change

bool lemonadeChange(vector<int>& bills){
    int five = 0;
    int ten = 0;
    for(int bill: bills){
        if(bill == 5){
            five++;
        }
        else if(bill == 10){
            if(five > 0){
                five--;
                ten++;
            }
            else{
                return false;
            }
        }
        else if(bill == 20){
            if(ten > 0){
                ten--;
                if(five > 0){
                    five--;
                }
                else{
                    return false;
                }
            }
            else{
                if(five >= 3){
                    five -= 3;
                }
                else{
                    return false;
                }
            }
        }
    }
    return true;
}

int main(){
    vector<int> bills = {5,5,5,10,20};
    cout<<lemonadeChange(bills);
    return 0;
}
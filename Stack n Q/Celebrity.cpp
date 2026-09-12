#include<iostream>
#include<vector>
#include<unordered_set>
using namespace std;


//i is a celeb if ith row is all 0s and ith column is all 1s(except on the ith row)
//O(N), O(N) avg; O(N^2), O(N) worst case
int celeb(vector<vector<int>>& matrix){
    int n = matrix.size();
    int m = matrix[0].size();
    vector<int> potentialcelebs;
    for(int i = 0; i<n; ++i){
        for(int j = 0; j < m; ++j){
            if(matrix[i][j]) break;
            else if(j == m-1){
                potentialcelebs.push_back(i);
            }
        }
    }

    for(int i = 0; i < potentialcelebs.size(); ++i){
        int pc = potentialcelebs[i];
        for(int row = 0; row < n; ++row){
            if(row!=pc && matrix[row][pc] == 0){
                break;
            }
            else if(row == n-1){
                return pc;
            }
        }
    }
    return -1;
}

//If matrix[i][j] == 1, i cannot be a celeb
//if matrix[i][j] == 0, j can't be a celeb
//Two pointers, O(N), O(N)
//Think of the two pointers as people, forget about the matrix
//we are checking if p1 knows p2
int Celeb(vector<vector<int>>& matrix){
    int n = matrix.size();
    int p1 = 0;
    int p2 = n-1;
    while(p1<p2){
        if(matrix[p1][p2] == 0){       //p1 does not know p2
            p2 --;
        }
        else{      //p1 knows p2 ie p1 can't be a celeb, p2 might be
            p1++;
        }
    }
    //now p1 == p2, everyone else is definitely not a celeb
    for(int i = 0; i < n; ++i){
        if(i!=p1){
            if(matrix[p1][i] == 1 || matrix[i][p1] == 0){
                return -1;
            }
        }
    }
    return p1;
}

//Stack could be used to store all persons(indices) and top two chosen and 
//check which of them is a potential celeb, eliminate the other, choose from
//the top of the stack again, keep going until, only one remains, do the 
//row, column check to see if it is a celeb

//The order doesn't really matter, the celeb will not be eliminated no matter
//against whom it is checked, so we can just do row by row instead
//of starting with first row and last row or ANY other order
//We are essentialy just getting the last person who was not eliminated




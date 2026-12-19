#include<iostream>
#include<string>
using namespace std;

class Solution1 {
public:
    //each hamster will take one food bucket
    //unless two hamsters have exactly one empty place between them
    //try to fill the place to the right of a hamster before left(going from left to right) since it might be common place between two hamsters
    int minimumBuckets(string& hamsters) {   //O(n), O(1) modifies original string OR O(n) space without modifying the original string
        // if(hamsters.find("HHH") != string::npos) return -1;
        int n = hamsters.size();
        if(n == 1 && hamsters[0] == 'H') return -1;
        if(n >= 2){
            if((hamsters[0] == 'H' && hamsters[1] == 'H') || (hamsters[n-1] == 'H' && hamsters[n-2] == 'H')){
                return -1;
            }
        }
        
        int count = 0;
        for(int i = 0; i < n; ++i){
            if(hamsters[i] == 'H'){
                if(i > 0 && i < n-1 && hamsters[i-1] == 'H' && hamsters[i + 1] == 'H') return -1;
                if(i > 0 && hamsters[i - 1] == 'F'){
                    continue;
                }
                else{
                    if(i < n-1 && hamsters[i + 1] == '.'){
                        hamsters[i + 1] = 'F';
                        count++;
                    }
                    else if(i > 0){
                        hamsters[i - 1] = 'F';
                        count++;
                    }
                }
            }
        }
        return count;
    }
};

class Solution{
public:
    int minimumBuckets(string& hamsters) {   //O(n), O(1)
        int n = hamsters.size();
        if(n == 1 && hamsters[0] == 'H') return -1;
        if(n >= 2){
            if((hamsters[0] == 'H' && hamsters[1] == 'H') || (hamsters[n-1] == 'H' && hamsters[n-2] == 'H')){
                return -1;
            }
        }
        
        int count = 0;
        int lastBucket = -2;
        for(int i = 0; i < n; ++i){
            if(hamsters[i] == 'H'){
                if(i > 0 && i < n-1 && hamsters[i-1] == 'H' && hamsters[i + 1] == 'H') return -1;
                if(i > 0 && i - 1 == lastBucket){
                    continue;
                }
                else{
                    if(i < n-1 && hamsters[i + 1] == '.'){
                        lastBucket = i + 1;
                        count++;
                    }
                    else if(i > 0){
                        lastBucket = i - 1;
                        count++;
                    }
                }
            }
        }
        return count;
    }
};

int main(){
    Solution sol;

    string hamsters = ".H.H.";
    cout<<sol.minimumBuckets(hamsters);
}
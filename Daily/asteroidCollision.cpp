#include <vector>
using namespace std;

//O(N), O(N)
vector<int> asteroidCollision(vector<int>& asteroids) {
    int n = asteroids.size();
    vector<int> s;
    for(int asteroid: asteroids){
        if(!s.size() || asteroid>0 || s.back()<0){
            s.push_back(asteroid);
        }
        else{
            while(s.size() && s.back()>0 && -asteroid > s.back()){
                s.pop_back();
            }
            if(s.size() && -asteroid == s.back()){
                s.pop_back();
            }
            else if(s.empty() || s.back()<0) s.push_back(asteroid);
        }
    }
    return s;
}

//More "elegant":
vector<int> asteroid_collisions(vector<int>& asteroids){
    int n = asteroids.size();
    vector<int> s;
    for(int a: asteroids){
        bool alive = true;
        while(alive && a<0 && s.size() && s.back()>0){
            if(-a > s.back()){
                s.pop_back();
            }
            else if(-a == s.back()){
                s.pop_back();
                alive = false;
            }
            else{
                alive = false;
            }
        }
        if(alive) s.push_back(a);
    }
    return s;
}



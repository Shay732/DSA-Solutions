#include<vector>
using namespace std;

//Leetcode 207. Course Schedule

class Solution1 {
private:
    //return true if cycle present starting from course
    bool cyclesPresent(vector<vector<int>>& v, int course, vector<int>& cyc, vector<bool>& visited){
        if(course >= v.size() || course < 0) return false;

        if(cyc[course] != -1) return cyc[course];
        
        visited[course] = true;

        for(int nextCourses: v[course]){
            if(visited[nextCourses] || cyclesPresent(v, nextCourses, cyc, visited)) return cyc[nextCourses] = true; //visited[nextCourses] || cyclesPresent(v, nextCourses, cyc)) return true;
        }

        visited[course] = false;
        return cyc[course] = false;
    }

public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> v(numCourses);      //v[course] contains all the courses course is a prerequisite to
        for(auto& p: prerequisites){
            v[p[1]].push_back(p[0]);        //p[1] is a prerequisite for p[0]
        }

        vector<int> cyc(numCourses, -1);

        for(int course = 0; course < numCourses; ++course){
            vector<bool> visited(numCourses, 0);
            if(cyclesPresent(v, course, cyc, visited)) return false;
        }
        return true;
    }
};

class Solution {
private:
    //returns true if there is a cycle starting from "course"
    bool cycle(int course, vector<vector<int>>& p, vector<int>& state){
        if(course >= p.size() || course < 0) return false;
        if(state[course] == 2) return false;
        if(state[course] == 1) return true;

        state[course] = 1;

        for(int nextCourse: p[course]){
            if(cycle(nextCourse, p, state) == true){
                return true;
            }
        }
        
        state[course] = 2;
        return false;
    }
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> p(numCourses);
        for(auto& it: prerequisites){
            p[it[1]].push_back(it[0]);
        }
        vector<int> state(numCourses, 0);   //0 means unvisited

        for(int course = 0; course < numCourses; ++course){
            if(cycle(course, p, state)) return false;
        }
        return true;
    }
};
#include<algorithm>
#include <unordered_map>
#include <vector>
#include <set>
#include <queue>
using namespace std;

// Leetcode 210. Course Schedule II

//rank each course
//Rank == 0 for courses not dependent on any other courses(no prerequisites)
//bfs from each rank 0, rank of each course is the max distance from any of the 0-ranked courses
class Solution1  //O(v * e), O(v + e)
{
private:
    bool cycle(int course, vector<int> &state, vector<vector<int>> &adj)
    {       //O(v+e), O(v)?
        if (course >= adj.size() || state[course] == 2)
            return false;
        if (state[course] == 1)
            return true;

        state[course] = 1;

        for (int nextCourse : adj[course])
        {
            if (cycle(nextCourse, state, adj))
                return true;
        }

        state[course] = 2;
        return false;
    }

public:
    vector<int> findOrder(int numCourses, vector<vector<int>> &prerequisites)
    {
        vector<vector<int>> adj(numCourses);    //O(v + e) space
        vector<vector<int>> requirements(numCourses);
        for (int i = 0; i < (int)prerequisites.size(); ++i)     //O(e) time
        {
            adj[prerequisites[i][1]].push_back(prerequisites[i][0]);
            requirements[prerequisites[i][0]].push_back(prerequisites[i][1]);
        }

        vector<int> state(numCourses, 0);   //O(v) space
        for (int course = 0; course < numCourses; ++course) //O(v + e), O(v)?
        {
            if (cycle(course, state, adj))
            {
                return {};
            }
        }

        // Start BFS from each rank 0

        vector<int> rank(numCourses, 0); // course: rank    O(v) space
        vector<int> rank0;     //O(v) worst case           
        for (int course = 0; course < numCourses; ++course) //O(n) time
        {
            if (requirements[course].empty())
            {
                rank[course] = 0;
                rank0.push_back(course);
            }
        }

        int maxRank = 0;
        for (int firstCourse : rank0)   //O(v * e) time
        {
            queue<int> q;
            q.push(firstCourse);
            int level = 1;
            while (!q.empty())
            {
                maxRank = max(level, maxRank);
                int levelSize = q.size();
                for (int i = 0; i < levelSize; ++i)
                {
                    int currCourse = q.front();
                    q.pop();
                    for (int j = 0; j < adj[currCourse].size(); ++j)
                    {
                        int nextCourse = adj[currCourse][j];
                        if (level > rank[nextCourse])
                        {
                            q.push(nextCourse);
                            rank[nextCourse] = level;
                        }
                    }
                }
                level++;
            }
        }

        // push into ordered courses
        vector<int> orderedCourses;
        vector<vector<int>> r(maxRank);
        for (int i = 0; i < rank.size(); ++i)
        {
            r[rank[i]].push_back(i);
        }
        for (vector<int> v : r)
        {
            for (int i : v)
            {
                orderedCourses.push_back(i);
            }
        }

        return orderedCourses;
    }
};


//Push into ordered directly from DFS, reverse at end
// a course will only be pushed after we have processed it(checked cycle from it). A course will be processed before all of its prerequisites
// pushed before its prerequisites since each of them call cycle for that course
class Solution{ //O(v + e), O(v + e)
private:
    bool cycle(int course, vector<int>& state, vector<int>& orderedCourses, vector<vector<int>>& adj){
        if(course >= adj.size() || state[course] == 2) return false;
        if(state[course] == 1) return true;

        state[course] = 1;

        for(int nextCourse: adj[course]){
            if(cycle(nextCourse, state, orderedCourses, adj)){
                return true;    
            }
        }

        state[course] = 2;
        orderedCourses.push_back(course);
        return false;
    }
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites){
        vector<vector<int>> adj(numCourses);
        for(int i = 0; i < prerequisites.size(); ++i){
            adj[prerequisites[i][1]].push_back(prerequisites[i][0]);
        }

        vector<int> state(numCourses, 0);
        vector<int> orderedCourses;

        for(int course = 0; course < numCourses; ++course){
            if(state[course] == 0){
                if(cycle(course, state, orderedCourses, adj)) return {};
            }
        }

        reverse(orderedCourses.begin(), orderedCourses.end());

        return orderedCourses;

    }
};

class SolutionKahn {        //O(v+e), O(v+e)
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        vector<int> degrees(numCourses, 0);
        vector<vector<int>> adj(numCourses);
        for (int i = 0; i < (int)prerequisites.size(); ++i) {
            adj[prerequisites[i][1]].push_back(prerequisites[i][0]);
            degrees[prerequisites[i][0]]++;
        }

        queue<int> q;
        for (int i = 0; i < degrees.size(); ++i) {
            if (degrees[i] == 0) {
                q.push(i);
            }
        }

        vector<int> orderedCourses;

        while (!q.empty()) {
            int currCourse = q.front();
            orderedCourses.push_back(currCourse);
            q.pop();

            for (int nextCourse : adj[currCourse]) {
                if (--degrees[nextCourse] == 0) {
                    q.push(nextCourse);
                }
            }
        }

        if (orderedCourses.size() < numCourses)
            return {};
        return orderedCourses;
    }
};
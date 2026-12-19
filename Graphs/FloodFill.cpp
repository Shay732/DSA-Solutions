#include<vector>
using namespace std;

//Leetcode 733. Flood Fill

class Solution{
private:
    void ff(vector<vector<int>>& img, int r, int c, const int color, const int origColor){
        int m = img.size();
        int n = img[0].size();

        if(r >= m || r < 0 || c < 0 || c >= n || img[r][c] == color || img[r][c] != origColor){
            return;
        }

        img[r][c] = color;
        ff(img, r - 1, c, color, origColor);
        ff(img , r + 1, c, color, origColor);
        ff(img, r,  c - 1, color, origColor);
        ff(img, r, c + 1, color, origColor);
    }   
public:
    vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc, int color) {
        ff(image, sr, sc, color, image[sr][sc]);
        return image;
    }
};
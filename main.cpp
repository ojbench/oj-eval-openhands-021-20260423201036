#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Point {
    long long x, y;
    int idx;
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n;
    cin >> n;
    
    vector<Point> points(n);
    for (int i = 0; i < n; i++) {
        cin >> points[i].x >> points[i].y;
        points[i].idx = i;
    }
    
    long long count = 0;
    
    // For each pair of points, check if they can form a valid rectangle
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            long long x1 = points[i].x;
            long long y1 = points[i].y;
            long long x2 = points[j].x;
            long long y2 = points[j].y;
            
            // Check if one point is bottom-left and other is top-right
            // We need x1 < x2 and y1 < y2, or x2 < x1 and y2 < y1
            bool valid_config = false;
            if (x1 < x2 && y1 < y2) {
                // points[i] is bottom-left, points[j] is top-right
                valid_config = true;
            } else if (x2 < x1 && y2 < y1) {
                // points[j] is bottom-left, points[i] is top-right
                swap(x1, x2);
                swap(y1, y2);
                valid_config = true;
            }
            
            if (!valid_config) {
                continue;
            }
            
            // Check if any other point lies in or on the rectangle (excluding corners)
            bool valid = true;
            for (int k = 0; k < n; k++) {
                if (k == i || k == j) continue;
                
                long long x = points[k].x;
                long long y = points[k].y;
                
                // Check if point is in the rectangle region (including boundary)
                if (x >= x1 && x <= x2 && y >= y1 && y <= y2) {
                    valid = false;
                    break;
                }
            }
            
            if (valid) {
                count++;
            }
        }
    }
    
    cout << count << endl;
    
    return 0;
}

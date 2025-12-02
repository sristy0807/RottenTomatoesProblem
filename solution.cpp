#define MAX 1000
#include<iostream>

using namespace std;

int grid[MAX][MAX];
bool visited[MAX][MAX];

int qX[MAX]; 
int qY[MAX];
int qTime[MAX];

int freshCount = 0;
int m, n;

int dirX[4] = { -1,0,0,1 };
int dirY[4] = { 0,-1,1,0 };

int bfs() {
	int head = 0;
	int tail = 0;
	int time = 0;
	for (int i = 0; i < m; i++) {
		for (int j = 0; j < n; j++) {
			if (grid[i][j] == 1) {
				freshCount++;
			}

			if (grid[i][j] == 2) {
				
				qX[head] = i;
				qY[head] = j;
				qTime[head] = 0;
				visited[i][j] = true;
				head++;
			}
		}
	}

	if (freshCount == 0) return 0;

	int maxT = 0;
	while (tail < head) {
		int x = qX[tail];
		int y = qY[tail];
		int t = qTime[tail];
		visited[x][y] = true;
		tail++;
		maxT = t;
		for (int i = 0; i < 4; i++) {
			int newX = x + dirX[i];
			int newY = y + dirY[i];

			if (newX < 0 || newY < 0 || newX >= m || newY >= n) continue;

			if (visited[newX][newY]) continue;

			if (grid[newX][newY] != 1) continue;

			visited[newX][newY] = true;
			qX[head] = newX;
			qY[head] = newY;
			qTime[head] = t + 1;
			head++;
			freshCount--;
			
		}
	}



	return (freshCount == 0) ? maxT : -1;
}

int main() {
	cin >> m;
	cin >> n;

	for (int i = 0; i < m; i++) {
		for (int j = 0; j < n; j++) {
			cin >> grid[i][j];
		}
	}

	int res = bfs();
	cout << res << endl;
}

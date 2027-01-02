#include<bits/stdc++.h>
using namespace std;

int sporeSpread(vector<vector<int>>&grid)
{
	int rows = grid.size();
	int cols = grid[0].size();
	int healthy = 0;
	int minutes = 0;
	queue<pair<int,int>> q;
	
	for(int i = 0 ; i<rows ; i++)
	{
		for(int j = 0 ; j<cols ; j++)
		{
			if(grid[i][j]==2)
				q.push({i,j});
			else if(grid[i][j]==1)
				healthy++;
		}
	}
	
	if(healthy==0)
		return 0;
	
	while(healthy && q.size())
	{
		int size = q.size();
		bool spread = false;
		
		for(int i = 0 ; i<size ; i++)
		{
			int dr[] = {-1,1,0,0};
			int dc[] = {0,0,-1,1};
			int row = q.front().first;
		    int col = q.front().second;
		    q.pop();

			
			for(int j = 0 ; j<4 ;j++)
			{
				int newRow = row+ dr[j];
				int newCol =col+ dc[j];
				if(
					newRow>=0 && newRow<rows &&
					newCol>=0 && newCol<cols
				  )
				  {
				  	if(grid[newRow][newCol]==1)
				  	{
				  		healthy--;
				  		grid[newRow][newCol]=2;
				  		q.push({newRow,newCol});
				  		spread = true;
					}
					
				  }
			}
		}
		
		if(spread)
			minutes++;

	}
	
	if(healthy!=0)
		return -1;
	else return minutes;
}


int main(){
	int m,n,temp;
	cin>>m>>n;
	vector<vector<int>> grid(m,vector<int> (n,0));
	for(int i = 0 ; i<m ; i++)
	{
		for(int j=0 ; j<n ; j++)
		{
			cin>>temp;
			grid[i][j] = temp;
		}
	}
	cout<<sporeSpread(grid);
}
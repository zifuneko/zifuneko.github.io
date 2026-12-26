#include<bits/stdc++.h>
using namespace std;

int main() 
{
	int s,v;
	cin >> s >> v;
	
	int time = (8 * 60) - (ceil(s*1.0/v) + 10);
	if(time < 0) time += 24 * 60;
	printf("%02d:%02d", time / 60, time % 60);

	return 0;
}
#include<iostream>
#include<algorithm>
#include<vector>
#include<queue>

using namespace std;

bool can_attend_all(vector<pair<int,int>>&events){
sort(events.begin(),events.end());
for(int i=0;i<events.size();i++){
    if(events[i].first < events[i-1].second){
        return false;
    }
}
return true;
}

int minimum_rooms_required(vector<pair<int,int>>&events){
if(events.empty()) return 0;

sort(events.begin(),events.end());
priority_queue<int,vector<int>,greater<int>>pq;

pq.push(events[0].second);
for(int i=1;i<events.size();i++){
    int start=events[i].first;
    int end = events[i].second;

    if(pq.top()<=start){
        pq.pop();
    }
    pq.push(end);
}
return pq.size();
}

int main(){
vector<pair<int,int>> events1={{9,10},{10,11},{11,12}};
cout << "Can attend all? "<< (can_attend_all(events1) ? "Yes" : "No") << endl;
cout << "Minimum rooms required: "<< minimum_rooms_required(events1) << endl;


return 0;
}

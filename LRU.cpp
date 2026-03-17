#include<iostream>
#include<unordered_map>
#include<list>

using namespace std;

class LRUCache{
private :
    int capacity;
    list<pair<int,int>> dll;
    unordered_map<int,list<pair<int,int>>::iterator> cache;

public:
    LRUCache(int cap){
    capacity = cap;
    }
    int get(int key){
    if(cache.find(key)==cache.end()){
        return -1;
    }
    auto it = cache[key];
    int value = it->second;

    dll.erase(it);
    dll.push_front({key,value});
    cache[key]=dll.begin();

    return value;
    }
    void put(int key,int value){
    if(cache.find(key)!= cache.end()){
        dll.erase(cache[key]);
    }
    dll.push_front({key,value});
    cache[key]=dll.begin();

    if(dll.size()>capacity){
        auto last = dll.back();
        cache.erase(last.first);
        dll.pop_back();
    }
    }
};

int main(){
LRUCache cache(2);

cache.put(1,10);
cache.put(2,20);

cout<< cache.get(1)<<endl;

cache.put(3,30);
cout<<cache.get(2)<<endl;
cache.put(4,40);

cout<<cache.get(1)<<endl;
cout<<cache.get(3)<<endl;
cout<<cache.get(4)<<endl;
}

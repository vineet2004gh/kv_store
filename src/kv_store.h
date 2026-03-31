#pragma once
#include <unordered_map>
#include <string>
#include <vector>
#include<mutex>
using namespace std;

class KVStore{
    public:
    KVStore();
    string execute(const vector<string>& cmd);

    private:
    static const int NUM_SHARDS = 16;
    vector<unordered_map<string,string>> shards;
    vector<mutex> shard_mutexes;
    int get_shard(const string &key);
};
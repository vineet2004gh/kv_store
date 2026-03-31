#include "kv_store.h"
#include <vector>
using namespace std;

KVStore::KVStore() : shards(NUM_SHARDS), shard_mutexes(NUM_SHARDS) {} ;

int KVStore::get_shard(const string& key){
    return hash<string>{}(key)%NUM_SHARDS;
}

string KVStore::execute(const vector<string>& cmd){
    if(cmd.empty())return "ERR\n";

    if(cmd[0]=="SET" and cmd.size()==3){
        int shard_id = get_shard(cmd[1]);
        lock_guard<mutex> lock(shard_mutexes[shard_id]);
        shards[shard_id][cmd[1]] = cmd[2];
        return "OK\n";
    }

    if(cmd[0] == "GET" and cmd.size()==2){
        int shard_id = get_shard(cmd[1]);
        lock_guard<mutex> lock(shard_mutexes[shard_id]);
        if(shards[shard_id].count(cmd[1]))return shards[shard_id][cmd[1]]+'\n';
        return "NULL\n";
    }
    return "ERR\n";
}
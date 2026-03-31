#include "threadpool.h"
#include<mutex>
#include<vector>
#include<condition_variable>
#include<queue>
#include<thread>
using namespace std;

ThreadPool::ThreadPool(size_t num_threads):stop(false){
    for(size_t i=0; i<num_threads; i++){
        workers.emplace_back([this](){
            while(true){
                function<void()> task;
                {
                    unique_lock<mutex> lock(this->queue_mutex);
                    this->condition.wait(lock,[this](){
                        return this->stop or !this->tasks.empty();
                    });
                    if(this->stop and this->tasks.empty())return;
                    task = move(this->tasks.front());
                    this->tasks.pop();
                }
                task();
            }
        });
    }
}

void ThreadPool::enqueue(function<void()> task){
    {
        unique_lock<mutex> lock(queue_mutex);
        tasks.push(task);
    }
    condition.notify_one();
}

ThreadPool::~ThreadPool(){
    {
        unique_lock<mutex> lock(queue_mutex);
        stop=true;
    }
    condition.notify_all();
    for(thread &worker:workers)worker.join();
}
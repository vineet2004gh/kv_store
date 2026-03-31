#pragma once
#include <vector>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include<functional>
using namespace std;

class ThreadPool{
    public:
    ThreadPool(size_t num_threads);
    ~ThreadPool();
    void enqueue(function<void()> task);

    private:
    vector<thread> workers;
    queue<function<void()>> tasks;
    mutex queue_mutex;
    condition_variable condition;
    bool stop;
};
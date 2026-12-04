#include <bits/stdc++.h>
using namespace std;

class bounded_queue{
    private:
    queue<int>q;
    mutex mtx;
    condition_variable not_full;
    condition_variable not_empty;
    int size;
    
    public:

    bounded_queue(int size){
        this->size=size;
    }

    bool push(int val){
        unique_lock<mutex> lock(mtx);
        
        not_full.wait(lock,[&] { return q.size()<size; } ); // while condt is false wait and wait() puts thread to sleep
        q.push(val);
        not_empty.notify_one();
        return true;
    }

    bool pop(){
        unique_lock<mutex> lock(mtx);

        not_empty.wait(lock, [&]{ return !q.empty(); });
        if(q.empty()) return false;
        q.pop();
        not_full.notify_one();
        return true;

    }
};

#include <bits/stdc++.h>
using namespace std;

class bounded_queue{
    private:
    mutex mtx;
    condition_variable not_full;
    condition_variable not_empty;
    int size;
    queue<int>q;


    public:
    bounded_queue(int size){
        this->size=size;
    }

    bool push(int val){
        unique_lock<mutex> lock(mtx);
        not_full.wait(lock,[&] { return q.size()<size; });
        q.push(val);
        not_empty.notify_one();
        return true;
    }
    bool pop(){
        unique_lock<mutex> lock(mtx);
        not_empty.wait(lock, [&] { return !q.empty(); });
        q.pop();
        not_full.notify_one();
        return true;
    }
};




























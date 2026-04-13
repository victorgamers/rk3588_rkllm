#include <iostream>
#include <thread>
#include <chrono>
#include <functional>
#include <atomic>
#include <mutex>
#include <condition_variable>

class IntervalTime
{
public:
    IntervalTime() : active(false) {}
    ~IntervalTime() { stop(); }

    static IntervalTime &getInstance()
    {
        static IntervalTime instance; // C++11 保证了这里的线程安全
        return instance;
    }

    // 设置定时任务（执行一次）
    void setTimeout(std::chrono::milliseconds delay, std::function<void()> task)
    {
        stop();
        active = true;
        timerThread = std::thread([this, delay, task]()
                                  {
            std::unique_lock<std::mutex> lock(mtx);
            if (cv.wait_for(lock, delay, [this] { return !active; })) return;
            if (active) task(); });
    }

    // 设置循环任务
    void setInterval(std::chrono::milliseconds interval, std::function<void()> task)
    {
        stop();
        active = true;
        timerThread = std::thread([this, interval, task]()
                                  {
            while (active) {
                std::unique_lock<std::mutex> lock(mtx);
                if (cv.wait_for(lock, interval, [this] { return !active; })) break;
                if (active) task();
            } });
    }

    // 停止定时器
    void stop()
    {
        active = false;
        cv.notify_all();
        if (timerThread.joinable())
        {
            timerThread.join();
        }
    }

private:
    std::atomic<bool> active;
    std::thread timerThread;
    std::mutex mtx;
    std::condition_variable cv;
};
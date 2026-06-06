#include <thread>
#include <queue>
#include <functional>
#include <mutex>
#include <condition_variable>

class ActiveObject {
public:
    ActiveObject() : done(false), worker(&ActiveObject::run, this) {}
    ~ActiveObject() {
        {
            std::unique_lock<std::mutex> lock(mtx);
            done = true;
        }
        cv.notify_all();
        worker.join();
    }

    void submit(std::function<void()> task) {
        {
            std::unique_lock<std::mutex> lock(mtx);
            tasks.push(std::move(task));
        }
        cv.notify_one();
    }

private:
    std::queue<std::function<void()>> tasks;
    std::mutex mtx;
    std::condition_variable cv;
    bool done;
    std::thread worker;

    void run() {
        while (true) {
            std::function<void()> task;
            {
                std::unique_lock<std::mutex> lock(mtx);
                cv.wait(lock, [&]{ return done || !tasks.empty(); });
                if (done && tasks.empty()) break;
                task = std::move(tasks.front());
                tasks.pop();
            }
            task();
        }
    }
};


#pragma once
#include <coroutine>
#include <exception>
#include <memory>

class Dialogue 
{
public:
    struct promise_type;
    using handle = std::coroutine_handle<promise_type>;

    int ask(int question) 
    {
        *coro.promise().question = question;
        coro.resume();
        return coro.promise().answer;
    }

    struct promise_type 
    {
        std::shared_ptr<int> question;
        int answer = 0;

        promise_type(std::shared_ptr<int> q) : question(q) {}
        void unhandled_exception() { std::terminate(); }
        auto initial_suspend() { return std::suspend_always{}; }
        auto final_suspend() noexcept { return std::suspend_always{}; }

        auto yield_value(int value) 
        {
            answer = value;
            return std::suspend_always{};
        }

        Dialogue get_return_object() 
        {
            return Dialogue(handle::from_promise(*this));
        }

        void return_void() {}
    };

    Dialogue(Dialogue const&) = delete;
    Dialogue(Dialogue&& other) : coro(other.coro) { other.coro = nullptr; }
    ~Dialogue() 
    { 
        if (coro) 
            coro.destroy(); 
    }

private:
    Dialogue(handle h) : coro(h) {}
    handle coro;
};

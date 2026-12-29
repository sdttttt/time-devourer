#pragma once

#include <chrono>
#include <cstdlib>
#include <windows.h>

// 计步器: 并非时间倒计时，由手动调用step步进来计数
// 需要设置起点和目标点，更具distance来计算和目标点的距离
// 抵达目标点后不会停止，可以继续调用step来继续步进
class StepCountDown {
public:
    explicit StepCountDown(const long long down, const long long count = 0) : count(count), down(down) {
    }

    explicit StepCountDown(const std::chrono::seconds down,
                           const std::chrono::seconds count = std::chrono::seconds(0)) : count(count.count()),
        down(down.count()) {
    }

    StepCountDown() : StepCountDown(0, 0) {
    };

    void step(UINT i = 1) {
        this->count += i;
    }

    long long distance() const {
        return std::abs(this->down - this->count);
    }


    void reset(const long long end, const long long start = 0) {
        this->count = start;
        this->down = end;
    }

    void reset(const std::chrono::seconds end, const long long start = 0) {
        this->count = start;
        this->down = end.count();
    }

private:
    long long count;
    long long down;
};

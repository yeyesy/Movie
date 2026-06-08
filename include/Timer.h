#pragma once

#include <chrono>
#include <iostream>
#include <string>

// ============================================================
// Week13 Performance: Timer
//
// 作用:
//   使用 <chrono> 测量某一段代码的执行时间。
//
// C++ 语法点:
//   1. chrono::high_resolution_clock
//      用高精度时钟记录开始/结束时间。
//   2. RAII
//      构造函数开始计时，析构函数自动结束计时并输出结果。
//   3. const std::string&
//      label 只读取不修改，用 const 引用避免复制字符串。
//
// 为什么这样设计?
//   - 如果手动写 start/end，每个函数都要重复很多代码。
//   - 用 Timer t("recommend"); 一行就能测量当前作用域。
//   - 即使函数中途 return，局部对象析构函数也会自动执行，
//     所以 early return 的路径也能被测量到。
// ============================================================
class Timer {
private:
    std::chrono::high_resolution_clock::time_point start;
    std::string label;

public:
    explicit Timer(const std::string& label)
        : start(std::chrono::high_resolution_clock::now()), label(label) {}

    ~Timer() {
        auto end = std::chrono::high_resolution_clock::now();
        auto elapsedUs =
            std::chrono::duration_cast<std::chrono::microseconds>(end - start);

        std::cout << "[Timer] " << label << ": "
                  << elapsedUs.count() << " us" << std::endl;
    }
};

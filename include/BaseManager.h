#pragma once

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

// M3 答辩重点: BaseManager 为什么需要?
//
// BaseManager 是 MovieManager、UserManager、RatingManager 的共同父类。
// 它的目的不是直接保存电影/用户/评分数据，而是定义“Manager 类应该具备什么能力”。
//
// 在本项目中，只要是 Manager，就应该至少能做到:
// 1. loadFromFile(): 从 CSV 文件读取数据。
// 2. saveToFile(): 把当前数据保存回 CSV 文件。
// 3. size(): 回报当前管理的数据数量。
//
// 如果每个 Manager 都自己随便写这些函数，接口会不统一，代码也容易重复。
// BaseManager 用纯虚函数把这些接口固定下来，相当于用代码规定:
// “所有 Manager 子类都必须实现文件读取、文件保存和 size 功能。”
//
// M3 中 BaseManager 不一定是最低要求，但加入它可以展示继承、抽象类、
// 纯虚函数和统一接口设计，说明项目结构比单纯堆函数更清楚。
class BaseManager {
protected:
    // 第7周: 让子类可以复用共通的文件打开逻辑。
    // 这样 MovieManager/UserManager/RatingManager 不需要重复写 file.open()
    // 和 is_open() 检查，减少重复代码。
    bool openInputFile(std::ifstream& file, const std::string& filename) const {
        file.open(filename);
        if (!file.is_open()) {
            // W12 异常处理:
            // 文件打不开属于“无法继续加载数据”的严重错误。
            // 与其返回 false 后让每一层调用者手动检查，不如直接 throw，
            // 让上层 Manager::loadAllData() 用 try/catch 统一处理。
            throw std::runtime_error("Failed to open file: " + filename);
        }
        return true;
    }

    bool openOutputFile(std::ofstream& file, const std::string& filename) const {
        file.open(filename);
        if (!file.is_open()) {
            // W12 异常处理:
            // 保存文件失败会导致数据无法持久化，也属于需要明确报告的错误。
            throw std::runtime_error("Failed to write file: " + filename);
        }
        return true;
    }

public:
    // virtual destructor:
    // 当父类中有 virtual function 时，析构函数也建议写成 virtual。
    // 这样未来如果通过 BaseManager* 删除子类对象，可以安全调用子类析构逻辑。
    virtual ~BaseManager() = default;

    // 纯虚函数 (= 0):
    // BaseManager 只规定接口，不知道具体 CSV 格式。
    // 例如 MovieManager 读取 movies.csv，UserManager 读取 users.csv，
    // 所以真正的读取/保存细节交给各个子类 override 实现。
    // 第7周/第11周: 通过虚函数统一“加载/保存”接口，让子类各自实现细节。
    virtual bool loadFromFile(const std::string& filename) = 0;
    virtual bool saveToFile(const std::string& filename) const = 0;

    // 第11周: 让所有 Manager 提供统一的 size() 接口。
    virtual std::size_t size() const = 0;
};

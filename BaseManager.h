#pragma once

#include <fstream>
#include <iostream>
#include <string>

class BaseManager {
protected:
    // 第7周: 让子类可以复用共通的文件打开逻辑。
    bool openInputFile(std::ifstream& file, const std::string& filename) const {
        file.open(filename);
        if (!file.is_open()) {
            std::cerr << "Failed to open file: " << filename << std::endl;
            return false;
        }
        return true;
    }

    bool openOutputFile(std::ofstream& file, const std::string& filename) const {
        file.open(filename);
        if (!file.is_open()) {
            std::cerr << "Failed to write file: " << filename << std::endl;
            return false;
        }
        return true;
    }

public:
    // 第7周: 通过虚函数统一“加载/保存”接口，让子类各自实现细节。
    virtual ~BaseManager() = default;
    virtual bool loadFromFile(const std::string& filename) = 0;
    virtual bool saveToFile(const std::string& filename) const = 0;
    // 第11周: 让所有 Manager 提供统一的 size() 接口。
    virtual std::size_t size() const = 0;
};

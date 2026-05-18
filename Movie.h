#pragma once
#include <iosfwd>
#include <string>

class Movie {
private:
    int         id;
    std::string title;
    std::string genre;
    int         releaseYear;
    double      totalRating;
    int         ratingCount;

public:
    // 第3周: 默认构造函数和 매개변수 构造函数是类初始化的基础。
    Movie();
    Movie(int id, const std::string& title, const std::string& genre, int year);

    // 第3周: getter 配合 private 成员实现封装。
    int         getId()              const;
    std::string getTitle()           const;
    std::string getGenre()           const;
    int         getReleaseYear()     const;
    // 第5周: const 成员函数表示“读取数据，不修改对象状态”。
    double      getAverageRating()   const;  
    int         getRatingCount()     const;

    // 用于判断两个 Movie 是否表示同一部电影。
    bool operator==(const Movie& other) const;
    // 让 std::sort() 可以直接按评分排序电影对象。
    bool operator<(const Movie& other) const;
    friend std::ostream& operator<<(std::ostream& os, const Movie& movie);

    // 更新电影的累计评分和评分人数。
    void addRating(double r);
    // 重新加载评分文件前，把旧的统计结果清空。
    void resetRatings();
    void display() const;
};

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
    Movie();
    Movie(int id, const std::string& title, const std::string& genre, int year);

    int         getId()              const;
    std::string getTitle()           const;
    std::string getGenre()           const;
    int         getReleaseYear()     const;
    double      getAverageRating()   const;  
    int         getRatingCount()     const;

    // 用于判断两个 Movie 是否表示同一部电影。
    bool operator==(const Movie& other) const;
    // 让 std::sort() 可以直接按评分排序电影对象。
    bool operator<(const Movie& other) const;
    friend std::ostream& operator<<(std::ostream& os, const Movie& movie);

    // 更新电影的累计评分和评分人数。
    void addRating(double r);
    void display() const;
};

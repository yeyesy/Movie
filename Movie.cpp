#include "Movie.h"
#include <iostream>

// 第3周: 初始化列表是构造对象时设置成员变量的标准写法。
Movie::Movie() : id(0), releaseYear(0), totalRating(0.0), ratingCount(0) {}

Movie::Movie(int id, const std::string& title, const std::string& genre, int year)
    : id(id), title(title), genre(genre), releaseYear(year), totalRating(0.0), ratingCount(0) {}

int         Movie::getId()          const { return id; }
std::string Movie::getTitle()       const { return title; }
std::string Movie::getGenre()       const { return genre; }
int         Movie::getReleaseYear() const { return releaseYear; }
int         Movie::getRatingCount() const { return ratingCount; }

double Movie::getAverageRating() const {
    // 第5周: 防御式编程，避免 0으로 나누기.
    if (ratingCount == 0) return 0.0;  
    return totalRating / ratingCount;
}

bool Movie::operator==(const Movie& other) const {
    // 同一部电影以 id 作为唯一标识。
    return id == other.id;
}

bool Movie::operator<(const Movie& other) const {
    // 第6周: 给 sort() 一个明确的比较规则。
    // 先按平均分比较，分数相同再按标题排序，保证排序结果稳定。
    if (getAverageRating() != other.getAverageRating()) {
        return getAverageRating() < other.getAverageRating();
    }
    return title < other.title;
}

std::ostream& operator<<(std::ostream& os, const Movie& movie) {
    os << movie.id << ". " << movie.title
       << " (" << movie.releaseYear << ") ["
       << movie.genre << "] Rating: "
       << movie.getAverageRating()
       << " (" << movie.ratingCount << " reviews)";
    return os;
}

void Movie::addRating(double r) {
    // M2 只接受 1.0 ~ 5.0 的评分。
    if (r < 1.0 || r > 5.0) return;
    totalRating += r;
    ratingCount++;
}

void Movie::resetRatings() {
    // 评分数据来自 ratings.csv，重新导入时要从 0 开始重新累计。
    totalRating = 0.0;
    ratingCount = 0;
}

void Movie::display() const {
    std::cout << *this << std::endl;
}


#include "Rating.h"
#include <iostream>

Rating::Rating() : m_id(0), u_id(0), score(0.0) {}

Rating::Rating(int movie_id, int user_id, double s) : m_id(movie_id), u_id(user_id) {
    // 第5周: 输入값 검증을 통해 잘못된评分进入系统。
    if (s < 1.0 || s > 5.0) {
        std::cout << "Invalid score: " << s << ". Setting to 0.0" << std::endl;
        score = 0.0;
    } else {
        score = s;
    }
}

int    Rating::getMId()   const { return m_id; }
int    Rating::getUId()   const { return u_id; }
double Rating::getScore() const { return score; }

void Rating::display() const {
    // 第2周: cout 输出语法比 printf 更适合对象信息拼接。
    std::cout << "Rating -> User: " << u_id << " Movie: " << m_id << " Score: " << score << std::endl;
}

#pragma once

class Rating {
private:
    int    m_id;      
    int    u_id;       
    double score;   

public:
    // 第3周: Rating 也是一个独立类，负责表示“谁给哪部电影打了多少分”。
    Rating();
    Rating(int movie_id, int user_id, double s);

    // 第5周: 这些函数只读取数据，因此设计成 const。
    int    getMId()   const;
    int    getUId()   const;
    double getScore() const;

    void display() const;
};

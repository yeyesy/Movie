#pragma once

class Rating {
private:
    int    m_id;      
    int    u_id;       
    double score;   

public:
    Rating();
    Rating(int movie_id, int user_id, double s);

    int    getMId()   const;
    int    getUId()   const;
    double getScore() const;

    void display() const;
};

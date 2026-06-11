#pragma once

#include <string>
#include <vector>

#include "BaseManager.h"
#include "Movie.h"

// M2 -> M3 新增语法点: 继承 inheritance
//
// class MovieManager : public BaseManager
// 含义:
// - MovieManager 是 BaseManager 的子类。
// - public 继承表示 BaseManager 的 public 接口在 MovieManager 中仍然是 public。
//
// 为什么这样设计?
// - M2 阶段 Manager 类更多是各自独立工作。
// - M3 加入 CSV 文件读写后，MovieManager/UserManager/RatingManager 都需要
//   loadFromFile(), saveToFile(), size() 这类共同能力。
// - 继承 BaseManager 可以把“Manager 必须支持文件 I/O”这个规则统一起来。
class MovieManager : public BaseManager {
private:
    // M2 -> M3 新增/强化语法点: std::vector
    //
    // vector<Movie> 表示“可以动态变长的 Movie 列表”。
    // 为什么不用固定数组?
    // - CSV 中电影数量可能变化，固定数组不方便。
    // - vector 会自动管理内存，比手动 new/delete 更安全。
    //
    // 设计理由:
    // - 电影数据只由 MovieManager 自己负责管理，外部不能直接随便改。
    // - 外部如果要查找/添加电影，应通过 addMovie(), findMovieById() 等函数。
    std::vector<Movie> movies;

public:
    // M2 -> M3 新增语法点: override
    //
    // override 表示这些函数正在实现 BaseManager 中声明的纯虚函数。
    // 好处:
    // - 如果函数名、参数、const 写错，编译器会马上报错。
    // - 可以防止“以为自己重写了父类函数，其实没有”的隐藏 bug。
    //
    // 设计理由:
    // - M3 中每个 Manager 都必须能读取/保存自己的 CSV。
    // - MovieManager 负责 movies.csv，所以在这里实现具体版本。
    bool loadFromFile(const std::string& filename) override;
    bool saveToFile(const std::string& filename) const override;
    std::size_t size() const override;

    bool addMovie(const Movie& movie);
    Movie* findMovieById(int movieId);
    Movie* findMovieByTitle(const std::string& title);
    const Movie* findMovieById(int movieId) const;

    // Week14 扩展功能: 按类型筛选电影
    //
    // 参数为什么用 const std::string& ?
    // - genre 是字符串，如果值传递会复制一份。
    // - const& 表示只读取、不修改，并且避免复制成本。
    //
    // 返回 vector<Movie> 的理由:
    // - 筛选结果可能有 0 部、1 部或多部电影。
    // - 返回一个新的 vector 可以保护 MovieManager 内部 movies 原始数据。
    // - 外部拿到结果后只负责显示，不会影响原本 CSV 保存顺序。
    std::vector<Movie> filterByGenre(const std::string& genre) const;

    void showAllMovies() const;
    void showMoviesSortedByRating() const;
    void showMoviesByGenre(const std::string& genre) const;
    void resetRatings();
    std::vector<Movie>& getMovies();
    const std::vector<Movie>& getMovies() const;
};

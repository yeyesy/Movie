# ============================================================
# Makefile — M3 目录结构版本
# 目录结构:
#   include/ : 头文件，例如 Movie.h、MovieManager.h
#   src/     : 源文件，例如 Movie.cpp、main.cpp
#   obj/     : 编译产生的 .o 文件，已在 .gitignore 中忽略
#   data/    : CSV 数据文件
#
# 作用:
#   1. 符合 Week12 课件要求的 M3 提交目录结构。
#   2. 用 make 自动完成 “编译 src/*.cpp -> obj/*.o -> 链接 ./main”。
#   3. 让 GitHub 只保存源码和数据，不保存 .o / main 等编译产物。
# ============================================================

# 使用 g++ 编译 C++ 程序。
CXX = g++

# -std=c++17 : 使用 C++17 标准。
# -Wall      : 开启常见 warning，M3/M4 提交前应尽量保持无警告。
# -g         : 保留调试信息，方便 gdb / valgrind 检查。
# -O2        : Week13 性能优化。让编译器自动做常见优化，适合展示/发布版本。
# -Iinclude  : 告诉编译器去 include/ 文件夹中寻找 .h 头文件。
CXXFLAGS = -std=c++17 -Wall -g -O2 -Iinclude

# Week12 课件要求 make 后可以直接 ./main 运行。
TARGET = main

# 项目中的主要目录。
SRCDIR = src
OBJDIR = obj

# 所有源文件。
SRCS = $(SRCDIR)/main.cpp \
       $(SRCDIR)/Movie.cpp \
       $(SRCDIR)/User.cpp \
       $(SRCDIR)/Rating.cpp \
       $(SRCDIR)/Manager.cpp \
       $(SRCDIR)/MovieManager.cpp \
       $(SRCDIR)/UserManager.cpp \
       $(SRCDIR)/RatingManager.cpp \
       $(SRCDIR)/SimilarityCalculator.cpp \
       $(SRCDIR)/Recommender.cpp \
       $(SRCDIR)/DatabaseExporter.cpp

# 把 src/xxx.cpp 转换为 obj/xxx.o。
# 例: src/Movie.cpp -> obj/Movie.o
OBJS = $(SRCS:$(SRCDIR)/%.cpp=$(OBJDIR)/%.o)

# 旧版本中可能出现过的执行文件，clean 时一起清理，避免误提交到 GitHub。
LEGACY_BINARIES = movie_app movie_recommender User app

all: $(TARGET)

# 链接阶段:
# 把所有 obj/*.o 合并为最终执行文件 ./main。
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# 如果 obj/ 不存在，先创建 obj/。
$(OBJDIR):
	mkdir -p $(OBJDIR)

# 编译阶段:
# $< 表示输入文件，例如 src/Movie.cpp。
# $@ 表示输出文件，例如 obj/Movie.o。
$(OBJDIR)/%.o: $(SRCDIR)/%.cpp | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# 清理编译产物:
# 只删除 make 可以重新生成的文件，不删除源码、头文件、CSV 数据。
clean:
	rm -rf $(OBJDIR) $(TARGET) $(LEGACY_BINARIES) *.o

# 运行程序:
# 等同于先 make，再执行 ./main。
run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run

CXX = g++
# 第1周: 用 Makefile 统一编译流程，避免手动一条条输入 g++ 命令。
CXXFLAGS = -std=c++17 -Wall -g
TARGET = movie_recommender
OBJS = main.o Movie.o User.o Rating.o Manager.o MovieManager.o UserManager.o RatingManager.o SimilarityCalculator.o Recommender.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	./$(TARGET)

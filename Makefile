CXX = g++
CXXFLAGS = -std=c++17 -Wall -g
TARGET = movie_app
OBJS = main.o Movie.o User.o Rating.o

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	./$(TARGET)

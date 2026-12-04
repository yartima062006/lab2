CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
SRC = main.cpp Sign.cpp SignList.cpp TextProcessor.cpp Exceptions.cpp Utils.cpp
lab2: $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o lab2
clean:
	rm -f lab2

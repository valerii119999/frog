
CXX = g++
CXXFLAGS = -std=c++11
all: lab
lab: main.o perfume.o
	$(CXX) -o lab main.o perfume.o
main.o: main.cpp perfume.hpp
	$(CXX) $(CXXFLAGS) -c main.cpp
perfume.o: perfume.cpp perfume.hpp
	$(CXX) $(CXXFLAGS) -c perfume.cpp
clean:
	rm -f *.o lab
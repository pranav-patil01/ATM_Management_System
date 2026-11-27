CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -Iinclude

atm: src/main.cpp include/*.h
	$(CXX) $(CXXFLAGS) src/main.cpp -o atm

run: atm
	./atm

clean:
	rm -f atm atm.exe

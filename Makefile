CXX = c++
CXXFLAGS = -std=c++11 -O2 -Wall -Wextra
CPPFLAGS = -DNUM_TRIALS=1
SOURCES = main.cpp util.cpp opt.cpp ibarra_kim_1.cpp ibarra_kim_2.cpp popelka.cpp
.PHONY: all check clean
all: makespan
makespan: $(SOURCES) main.h util.h
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $@ $(SOURCES)
check: makespan
	python3 tests/check.py
clean:
	rm -f makespan
	rm -rf build

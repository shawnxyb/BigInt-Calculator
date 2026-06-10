CXX = g++
CXXFLAGS = -std=c++11 -O2 -Wall

TARGET = calculator
SRC = main.cpp BigInt.cpp FFT.cpp ExpressionUtils.cpp DoubleStackEvaluator.cpp RPNEvaluator.cpp

all:
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET)

#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <string>
#include <cmath>
#include <sstream>

class Calculator {
private:
    double result;
    std::string currentInput;
    char lastOperator;
    double previousValue;
    bool newNumber;

public:
    Calculator();
    
    // Input methods
    void inputNumber(const char* digit);
    void inputOperator(const char* op);
    void inputDecimal();
    void inputPercent();
    void calculateResult();
    void clear();
    void backspace();
    
    // Getter
    std::string getDisplay() const;
    
    // Advanced operations
    double squareRoot();
    double square();
    double reciprocal();
    double negate();
};

#endif // CALCULATOR_H

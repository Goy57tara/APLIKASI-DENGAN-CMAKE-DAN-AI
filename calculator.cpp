#include "calculator.h"
#include <algorithm>

Calculator::Calculator() 
    : result(0), currentInput("0"), lastOperator('\0'), previousValue(0), newNumber(true) {}

void Calculator::inputNumber(const char* digit) {
    if (newNumber) {
        currentInput = digit;
        newNumber = false;
    } else {
        if (currentInput == "0" && digit[0] != '0') {
            currentInput = digit;
        } else if (currentInput != "0") {
            currentInput += digit;
        } else if (digit[0] == '0') {
            // Do nothing - avoid multiple leading zeros
        } else {
            currentInput = digit;
        }
    }
}

void Calculator::inputOperator(const char* op) {
    if (lastOperator != '\0') {
        calculateResult();
    }
    
    try {
        previousValue = std::stod(currentInput);
    } catch (...) {
        previousValue = 0;
    }
    
    lastOperator = op[0];
    newNumber = true;
}

void Calculator::inputDecimal() {
    if (newNumber) {
        currentInput = "0.";
        newNumber = false;
    } else if (currentInput.find('.') == std::string::npos) {
        currentInput += ".";
    }
}

void Calculator::inputPercent() {
    try {
        double value = std::stod(currentInput);
        result = value / 100.0;
        currentInput = std::to_string(result);
        
        // Remove trailing zeros
        currentInput.erase(currentInput.find_last_not_of('0') + 1, std::string::npos);
        if (currentInput.back() == '.') {
            currentInput.pop_back();
        }
    } catch (...) {
        currentInput = "0";
    }
}

void Calculator::calculateResult() {
    if (lastOperator == '\0') return;
    
    try {
        double currentValue = std::stod(currentInput);
        
        switch (lastOperator) {
            case '+':
                result = previousValue + currentValue;
                break;
            case '-':
                result = previousValue - currentValue;
                break;
            case '*':
                result = previousValue * currentValue;
                break;
            case '/':
                if (currentValue != 0) {
                    result = previousValue / currentValue;
                } else {
                    result = 0;
                    currentInput = "Error: Division by zero";
                    lastOperator = '\0';
                    return;
                }
                break;
            default:
                result = currentValue;
        }
        
        // Convert result to string
        std::ostringstream oss;
        oss.precision(10);
        oss << result;
        currentInput = oss.str();
        
        // Remove trailing zeros
        if (currentInput.find('.') != std::string::npos) {
            currentInput.erase(currentInput.find_last_not_of('0') + 1, std::string::npos);
            if (currentInput.back() == '.') {
                currentInput.pop_back();
            }
        }
        
        lastOperator = '\0';
        newNumber = true;
    } catch (...) {
        currentInput = "Error";
    }
}

void Calculator::clear() {
    result = 0;
    currentInput = "0";
    lastOperator = '\0';
    previousValue = 0;
    newNumber = true;
}

void Calculator::backspace() {
    if (newNumber) return;
    
    if (currentInput.length() > 1) {
        currentInput.pop_back();
    } else {
        currentInput = "0";
        newNumber = true;
    }
}

std::string Calculator::getDisplay() const {
    return currentInput;
}

double Calculator::squareRoot() {
    try {
        double value = std::stod(currentInput);
        if (value < 0) {
            currentInput = "Error: Negative sqrt";
            return 0;
        }
        result = std::sqrt(value);
        std::ostringstream oss;
        oss.precision(10);
        oss << result;
        currentInput = oss.str();
        
        if (currentInput.find('.') != std::string::npos) {
            currentInput.erase(currentInput.find_last_not_of('0') + 1, std::string::npos);
            if (currentInput.back() == '.') {
                currentInput.pop_back();
            }
        }
        newNumber = true;
        return result;
    } catch (...) {
        currentInput = "Error";
        return 0;
    }
}

double Calculator::square() {
    try {
        double value = std::stod(currentInput);
        result = value * value;
        std::ostringstream oss;
        oss.precision(10);
        oss << result;
        currentInput = oss.str();
        
        if (currentInput.find('.') != std::string::npos) {
            currentInput.erase(currentInput.find_last_not_of('0') + 1, std::string::npos);
            if (currentInput.back() == '.') {
                currentInput.pop_back();
            }
        }
        newNumber = true;
        return result;
    } catch (...) {
        currentInput = "Error";
        return 0;
    }
}

double Calculator::reciprocal() {
    try {
        double value = std::stod(currentInput);
        if (value == 0) {
            currentInput = "Error: Division by zero";
            return 0;
        }
        result = 1.0 / value;
        std::ostringstream oss;
        oss.precision(10);
        oss << result;
        currentInput = oss.str();
        
        if (currentInput.find('.') != std::string::npos) {
            currentInput.erase(currentInput.find_last_not_of('0') + 1, std::string::npos);
            if (currentInput.back() == '.') {
                currentInput.pop_back();
            }
        }
        newNumber = true;
        return result;
    } catch (...) {
        currentInput = "Error";
        return 0;
    }
}

double Calculator::negate() {
    try {
        double value = std::stod(currentInput);
        result = -value;
        std::ostringstream oss;
        oss.precision(10);
        oss << result;
        currentInput = oss.str();
        
        if (currentInput.find('.') != std::string::npos) {
            currentInput.erase(currentInput.find_last_not_of('0') + 1, std::string::npos);
            if (currentInput.back() == '.') {
                currentInput.pop_back();
            }
        }
        newNumber = true;
        return result;
    } catch (...) {
        currentInput = "Error";
        return 0;
    }
}

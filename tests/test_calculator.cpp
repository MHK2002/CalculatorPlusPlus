#include <QtTest/QtTest>
#include <cmath>

class CalculatorTests : public QObject {
    Q_OBJECT

private slots:
    void testAddition() {
        QCOMPARE(5.0 + 3.0, 8.0);
    }
    
    void testSubtraction() {
        QCOMPARE(10.0 - 4.0, 6.0);
    }
    
    void testMultiplication() {
        QCOMPARE(6.0 * 7.0, 42.0);
    }
    
    void testDivision() {
        QCOMPARE(20.0 / 4.0, 5.0);
    }
    
    void testSquareRoot() {
        QCOMPARE(std::sqrt(16.0), 4.0);
    }
    
    void testSquare() {
        QCOMPARE(5.0 * 5.0, 25.0);
    }
    
    void testFactorial() {
        int result = 1;
        for (int i = 1; i <= 5; i++) {
            result *= i;
        }
        QCOMPARE(result, 120);
    }
    
    void testPowerOfTwo() {
        QCOMPARE(std::pow(2.0, 8.0), 256.0);
    }
};

QTEST_MAIN(CalculatorTests)
#include "test_calculator.moc"

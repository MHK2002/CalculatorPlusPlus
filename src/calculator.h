#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QListWidget>
#include <QLabel>
#include <QStack>

class Calculator : public QWidget {
    Q_OBJECT

public:
    Calculator(QWidget *parent = nullptr);
    
private slots:
    // Basic operations
    void onDigitClicked();
    void onOperatorClicked();
    void onEqualsClicked();
    void onClearClicked();
    void onDeleteClicked();
    
    // Scientific operations
    void onScientificClicked();
    void onSquareRoot();
    void onSquare();
    void onPower();
    void onFactorial();
    void onSine();
    void onCosine();
    void onTangent();
    void onLogarithm();
    void onNatualLog();
    void onPi();
    
    // Memory operations
    void onMemoryAdd();
    void onMemorySubtract();
    void onMemoryRecall();
    void onMemoryClear();
    
    // History & Clipboard
    void onHistoryClicked();
    void onCopyClicked();
    void onClearHistory();
    
    // Keyboard input
    void keyPressEvent(QKeyEvent *event) override;
    void onShortcutHelp();

private:
    void setupUI();
    void setupScientificUI();
    void setupMemoryUI();
    void setupHistoryUI();
    void createButtons();
    void createScientificButtons();
    void addToHistory(const QString &calculation, const QString &result);
    void toggleScientificMode();
    double performCalculation(double a, const QString &op, double b);
    double factorial(int n);
    void updateMemoryLabel();
    
    // Display and main widgets
    QLineEdit *display;
    QLabel *memoryLabel;
    QListWidget *historyList;
    
    // Number buttons
    QPushButton *buttons[10];
    
    // Basic operator buttons
    QPushButton *btnAdd, *btnSubtract, *btnMultiply, *btnDivide;
    QPushButton *btnEquals, *btnClear, *btnDelete, *btnDecimal;
    
    // Scientific buttons
    QPushButton *btnSqrt, *btnSquare, *btnPower, *btnFactorial;
    QPushButton *btnSin, *btnCos, *btnTan;
    QPushButton *btnLog, *btnLn, *btnPi;
    QPushButton *btnScientific;
    
    // Memory buttons
    QPushButton *btnMemAdd, *btnMemSub, *btnMemRec, *btnMemClear;
    
    // History and utility
    QPushButton *btnHistory, *btnCopy, *btnHelp;
    
    // Layout containers for scientific/memory modes
    QWidget *scientificWidget;
    QWidget *memoryWidget;
    QWidget *historyWidget;
    QVBoxLayout *mainLayout;
    
    // Calculator state
    double firstOperand = 0;
    QString currentOperator = "";
    bool shouldClearDisplay = true;
    bool scientificMode = false;
    double memory = 0;
    
    // History storage
    QStringList calculationHistory;
};

#endif // CALCULATOR_H

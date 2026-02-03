#include "calculator.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFont>
#include <QString>
#include <QKeyEvent>
#include <QApplication>
#include <QClipboard>
#include <QMessageBox>
#include <QSplitter>
#include <cmath>

Calculator::Calculator(QWidget *parent) : QWidget(parent) {
    setWindowTitle("Calculator++ - Advanced Calculator");
    setGeometry(100, 100, 900, 600);
    setupUI();
    
    // Apply modern dark theme
    setStyleSheet(
        "QWidget { background-color: #1a1a1a; }"
        "QLineEdit { background-color: #2d2d2d; color: #00ff88; font-size: 22px; font-weight: bold;"
        "            border: 3px solid #00ff88; border-radius: 8px; padding: 10px; selection-background-color: #00ff88; }"
        "QPushButton { background-color: #303030; color: #ffffff; font-size: 14px; font-weight: bold;"
        "              border: 2px solid #00ff88; border-radius: 6px; padding: 12px; }"
        "QPushButton:hover { background-color: #404040; border: 2px solid #00ffcc; }"
        "QPushButton:pressed { background-color: #00ff88; color: #1a1a1a; }"
        "QLabel { color: #00ff88; font-weight: bold; }"
        "QListWidget { background-color: #2d2d2d; color: #00ff88; border: 2px solid #00ff88; border-radius: 6px; }"
        "QListWidget::item:selected { background-color: #00ff88; color: #1a1a1a; }"
    );
    
    setFocus();
}

void Calculator::setupUI() {
    mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(10);
    mainLayout->setContentsMargins(15, 15, 15, 15);
    
    // Title bar
    QLabel *title = new QLabel("Calculator++");
    QFont titleFont = title->font();
    titleFont.setPointSize(20);
    titleFont.setBold(true);
    title->setFont(titleFont);
    title->setStyleSheet("color: #00ff88;");
    mainLayout->addWidget(title);
    
    // Main content with splitter
    QSplitter *splitter = new QSplitter(Qt::Horizontal);
    
    // Left side: Calculator
    QWidget *calcWidget = new QWidget();
    QVBoxLayout *calcLayout = new QVBoxLayout(calcWidget);
    calcLayout->setSpacing(10);
    
    // Display
    display = new QLineEdit();
    display->setText("0");
    display->setReadOnly(false);
    display->setAlignment(Qt::AlignRight);
    QFont displayFont = display->font();
    displayFont.setPointSize(20);
    display->setFont(displayFont);
    calcLayout->addWidget(display);
    
    // Memory label
    memoryLabel = new QLabel("M: 0.0");
    memoryLabel->setStyleSheet("color: #ffaa00; font-size: 12px;");
    calcLayout->addWidget(memoryLabel);
    
    // Buttons grid
    QGridLayout *gridLayout = new QGridLayout();
    gridLayout->setSpacing(8);
    
    createButtons();
    
    // Row 1: Clear, Delete, /, Scientific
    gridLayout->addWidget(btnClear, 0, 0);
    gridLayout->addWidget(btnDelete, 0, 1);
    gridLayout->addWidget(btnDivide, 0, 2);
    gridLayout->addWidget(btnScientific, 0, 3);
    
    // Row 2-4: Numbers
    gridLayout->addWidget(buttons[7], 1, 0);
    gridLayout->addWidget(buttons[8], 1, 1);
    gridLayout->addWidget(buttons[9], 1, 2);
    gridLayout->addWidget(btnMultiply, 1, 3);
    
    gridLayout->addWidget(buttons[4], 2, 0);
    gridLayout->addWidget(buttons[5], 2, 1);
    gridLayout->addWidget(buttons[6], 2, 2);
    gridLayout->addWidget(btnSubtract, 2, 3);
    
    gridLayout->addWidget(buttons[1], 3, 0);
    gridLayout->addWidget(buttons[2], 3, 1);
    gridLayout->addWidget(buttons[3], 3, 2);
    gridLayout->addWidget(btnAdd, 3, 3);
    
    gridLayout->addWidget(buttons[0], 4, 0, 1, 2);
    gridLayout->addWidget(btnDecimal, 4, 2);
    gridLayout->addWidget(btnEquals, 4, 3);
    
    calcLayout->addLayout(gridLayout);
    
    // Memory controls
    QGridLayout *memLayout = new QGridLayout();
    memLayout->setSpacing(6);
    memLayout->addWidget(btnMemAdd, 0, 0);
    memLayout->addWidget(btnMemSub, 0, 1);
    memLayout->addWidget(btnMemRec, 0, 2);
    memLayout->addWidget(btnMemClear, 0, 3);
    calcLayout->addLayout(memLayout);
    
    // Scientific buttons (hidden by default)
    scientificWidget = new QWidget();
    QGridLayout *sciLayout = new QGridLayout(scientificWidget);
    sciLayout->setSpacing(6);
    
    createScientificButtons();
    
    sciLayout->addWidget(btnSqrt, 0, 0);
    sciLayout->addWidget(btnSquare, 0, 1);
    sciLayout->addWidget(btnPower, 0, 2);
    sciLayout->addWidget(btnFactorial, 0, 3);
    
    sciLayout->addWidget(btnSin, 1, 0);
    sciLayout->addWidget(btnCos, 1, 1);
    sciLayout->addWidget(btnTan, 1, 2);
    sciLayout->addWidget(btnPi, 1, 3);
    
    sciLayout->addWidget(btnLog, 2, 0);
    sciLayout->addWidget(btnLn, 2, 1);
    
    scientificWidget->hide();
    calcLayout->addWidget(scientificWidget);
    
    // History & utility buttons
    QHBoxLayout *utilLayout = new QHBoxLayout();
    utilLayout->setSpacing(8);
    utilLayout->addWidget(btnHistory);
    utilLayout->addWidget(btnCopy);
    utilLayout->addWidget(btnHelp);
    utilLayout->addStretch();
    calcLayout->addLayout(utilLayout);
    
    calcLayout->addStretch();
    
    splitter->addWidget(calcWidget);
    
    // Right side: History (hidden by default)
    historyWidget = new QWidget();
    QVBoxLayout *histLayout = new QVBoxLayout(historyWidget);
    
    QLabel *histTitle = new QLabel("Calculation History");
    QFont histFont = histTitle->font();
    histFont.setPointSize(12);
    histFont.setBold(true);
    histTitle->setFont(histFont);
    histLayout->addWidget(histTitle);
    
    historyList = new QListWidget();
    histLayout->addWidget(historyList);
    
    QPushButton *btnClearHist = new QPushButton("Clear History");
    connect(btnClearHist, SIGNAL(clicked()), this, SLOT(onClearHistory()));
    histLayout->addWidget(btnClearHist);
    
    historyWidget->hide();
    splitter->addWidget(historyWidget);
    
    splitter->setStretchFactor(0, 3);
    splitter->setStretchFactor(1, 2);
    
    mainLayout->addWidget(splitter);
}

void Calculator::createButtons() {
    // Number buttons 0-9
    for (int i = 0; i < 10; i++) {
        buttons[i] = new QPushButton(QString::number(i));
        connect(buttons[i], SIGNAL(clicked()), this, SLOT(onDigitClicked()));
    }
    
    // Operators
    btnAdd = new QPushButton("+");
    btnSubtract = new QPushButton("-");
    btnMultiply = new QPushButton("×");
    btnDivide = new QPushButton("÷");
    
    connect(btnAdd, SIGNAL(clicked()), this, SLOT(onOperatorClicked()));
    connect(btnSubtract, SIGNAL(clicked()), this, SLOT(onOperatorClicked()));
    connect(btnMultiply, SIGNAL(clicked()), this, SLOT(onOperatorClicked()));
    connect(btnDivide, SIGNAL(clicked()), this, SLOT(onOperatorClicked()));
    
    // Special buttons
    btnEquals = new QPushButton("=");
    btnClear = new QPushButton("C");
    btnDelete = new QPushButton("←");
    btnDecimal = new QPushButton(".");
    btnScientific = new QPushButton("Sci");
    
    connect(btnEquals, SIGNAL(clicked()), this, SLOT(onEqualsClicked()));
    connect(btnClear, SIGNAL(clicked()), this, SLOT(onClearClicked()));
    connect(btnDelete, SIGNAL(clicked()), this, SLOT(onDeleteClicked()));
    connect(btnDecimal, SIGNAL(clicked()), this, SLOT(onDigitClicked()));
    connect(btnScientific, SIGNAL(clicked()), this, SLOT(onScientificClicked()));
    
    // Memory buttons
    btnMemAdd = new QPushButton("M+");
    btnMemSub = new QPushButton("M-");
    btnMemRec = new QPushButton("MR");
    btnMemClear = new QPushButton("MC");
    
    connect(btnMemAdd, SIGNAL(clicked()), this, SLOT(onMemoryAdd()));
    connect(btnMemSub, SIGNAL(clicked()), this, SLOT(onMemorySubtract()));
    connect(btnMemRec, SIGNAL(clicked()), this, SLOT(onMemoryRecall()));
    connect(btnMemClear, SIGNAL(clicked()), this, SLOT(onMemoryClear()));
    
    // History & utility
    btnHistory = new QPushButton("History");
    btnCopy = new QPushButton("Copy");
    btnHelp = new QPushButton("Help");
    
    connect(btnHistory, SIGNAL(clicked()), this, SLOT(onHistoryClicked()));
    connect(btnCopy, SIGNAL(clicked()), this, SLOT(onCopyClicked()));
    connect(btnHelp, SIGNAL(clicked()), this, SLOT(onShortcutHelp()));
}

void Calculator::createScientificButtons() {
    btnSqrt = new QPushButton("√x");
    btnSquare = new QPushButton("x²");
    btnPower = new QPushButton("x^y");
    btnFactorial = new QPushButton("x!");
    btnSin = new QPushButton("sin");
    btnCos = new QPushButton("cos");
    btnTan = new QPushButton("tan");
    btnLog = new QPushButton("log");
    btnLn = new QPushButton("ln");
    btnPi = new QPushButton("π");
    
    connect(btnSqrt, SIGNAL(clicked()), this, SLOT(onSquareRoot()));
    connect(btnSquare, SIGNAL(clicked()), this, SLOT(onSquare()));
    connect(btnPower, SIGNAL(clicked()), this, SLOT(onPower()));
    connect(btnFactorial, SIGNAL(clicked()), this, SLOT(onFactorial()));
    connect(btnSin, SIGNAL(clicked()), this, SLOT(onSine()));
    connect(btnCos, SIGNAL(clicked()), this, SLOT(onCosine()));
    connect(btnTan, SIGNAL(clicked()), this, SLOT(onTangent()));
    connect(btnLog, SIGNAL(clicked()), this, SLOT(onLogarithm()));
    connect(btnLn, SIGNAL(clicked()), this, SLOT(onNatualLog()));
    connect(btnPi, SIGNAL(clicked()), this, SLOT(onPi()));
}

void Calculator::onDigitClicked() {
    QPushButton *button = qobject_cast<QPushButton *>(sender());
    QString text = button->text();
    
    if (text == "." && display->text().contains(".")) {
        return;
    }
    
    if (shouldClearDisplay) {
        display->setText(text);
        shouldClearDisplay = false;
    } else {
        display->setText(display->text() + text);
    }
}

void Calculator::onOperatorClicked() {
    QPushButton *button = qobject_cast<QPushButton *>(sender());
    
    if (currentOperator != "" && !shouldClearDisplay) {
        onEqualsClicked();
    }
    
    firstOperand = display->text().toDouble();
    currentOperator = button->text();
    shouldClearDisplay = true;
}

void Calculator::onEqualsClicked() {
    if (currentOperator.isEmpty()) return;
    
    double secondOperand = display->text().toDouble();
    double result = performCalculation(firstOperand, currentOperator, secondOperand);
    
    QString calculation = QString::number(firstOperand, 'g', 10) + " " + 
                         currentOperator + " " + 
                         QString::number(secondOperand, 'g', 10);
    
    if (currentOperator == "÷" && secondOperand == 0) {
        display->setText("Error: Div by 0");
    } else {
        display->setText(QString::number(result, 'g', 10));
        addToHistory(calculation, QString::number(result, 'g', 10));
    }
    
    currentOperator = "";
    shouldClearDisplay = true;
}

double Calculator::performCalculation(double a, const QString &op, double b) {
    if (op == "+") return a + b;
    if (op == "-") return a - b;
    if (op == "×") return a * b;
    if (op == "÷") {
        if (b != 0) return a / b;
        else return 0;
    }
    if (op == "^") return std::pow(a, b);
    return 0;
}

void Calculator::onClearClicked() {
    display->setText("0");
    firstOperand = 0;
    currentOperator = "";
    shouldClearDisplay = true;
}

void Calculator::onDeleteClicked() {
    QString text = display->text();
    if (text.length() > 1) {
        display->setText(text.left(text.length() - 1));
    } else {
        display->setText("0");
    }
}

void Calculator::onScientificClicked() {
    toggleScientificMode();
}

void Calculator::toggleScientificMode() {
    scientificMode = !scientificMode;
    scientificWidget->setVisible(scientificMode);
    btnScientific->setStyleSheet(scientificMode ? 
        "QPushButton { background-color: #00ff88; color: #1a1a1a; border: 2px solid #00ff88; }" :
        "");
}

void Calculator::onSquareRoot() {
    double value = display->text().toDouble();
    if (value < 0) {
        display->setText("Error: Negative root");
        return;
    }
    double result = std::sqrt(value);
    addToHistory("√" + QString::number(value, 'g', 10), QString::number(result, 'g', 10));
    display->setText(QString::number(result, 'g', 10));
    shouldClearDisplay = true;
}

void Calculator::onSquare() {
    double value = display->text().toDouble();
    double result = value * value;
    addToHistory(QString::number(value, 'g', 10) + "²", QString::number(result, 'g', 10));
    display->setText(QString::number(result, 'g', 10));
    shouldClearDisplay = true;
}

void Calculator::onPower() {
    firstOperand = display->text().toDouble();
    currentOperator = "^";
    shouldClearDisplay = true;
}

void Calculator::onFactorial() {
    int value = (int)display->text().toDouble();
    if (value < 0) {
        display->setText("Error: Negative factorial");
        return;
    }
    double result = factorial(value);
    addToHistory(QString::number(value) + "!", QString::number(result, 'g', 10));
    display->setText(QString::number(result, 'g', 10));
    shouldClearDisplay = true;
}

double Calculator::factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}

void Calculator::onSine() {
    double value = display->text().toDouble();
    double result = std::sin(value * M_PI / 180.0);
    addToHistory("sin(" + QString::number(value, 'g', 10) + ")", QString::number(result, 'g', 10));
    display->setText(QString::number(result, 'g', 10));
    shouldClearDisplay = true;
}

void Calculator::onCosine() {
    double value = display->text().toDouble();
    double result = std::cos(value * M_PI / 180.0);
    addToHistory("cos(" + QString::number(value, 'g', 10) + ")", QString::number(result, 'g', 10));
    display->setText(QString::number(result, 'g', 10));
    shouldClearDisplay = true;
}

void Calculator::onTangent() {
    double value = display->text().toDouble();
    double result = std::tan(value * M_PI / 180.0);
    addToHistory("tan(" + QString::number(value, 'g', 10) + ")", QString::number(result, 'g', 10));
    display->setText(QString::number(result, 'g', 10));
    shouldClearDisplay = true;
}

void Calculator::onLogarithm() {
    double value = display->text().toDouble();
    if (value <= 0) {
        display->setText("Error: Invalid input");
        return;
    }
    double result = std::log10(value);
    addToHistory("log(" + QString::number(value, 'g', 10) + ")", QString::number(result, 'g', 10));
    display->setText(QString::number(result, 'g', 10));
    shouldClearDisplay = true;
}

void Calculator::onNatualLog() {
    double value = display->text().toDouble();
    if (value <= 0) {
        display->setText("Error: Invalid input");
        return;
    }
    double result = std::log(value);
    addToHistory("ln(" + QString::number(value, 'g', 10) + ")", QString::number(result, 'g', 10));
    display->setText(QString::number(result, 'g', 10));
    shouldClearDisplay = true;
}

void Calculator::onPi() {
    if (shouldClearDisplay) {
        display->setText(QString::number(M_PI, 'g', 10));
        shouldClearDisplay = false;
    } else {
        display->setText(display->text() + QString::number(M_PI, 'g', 10));
    }
}

void Calculator::onMemoryAdd() {
    memory += display->text().toDouble();
    updateMemoryLabel();
    shouldClearDisplay = true;
}

void Calculator::onMemorySubtract() {
    memory -= display->text().toDouble();
    updateMemoryLabel();
    shouldClearDisplay = true;
}

void Calculator::onMemoryRecall() {
    display->setText(QString::number(memory, 'g', 10));
    shouldClearDisplay = true;
}

void Calculator::onMemoryClear() {
    memory = 0;
    updateMemoryLabel();
}

void Calculator::updateMemoryLabel() {
    memoryLabel->setText("M: " + QString::number(memory, 'g', 10));
}

void Calculator::onHistoryClicked() {
    bool visible = historyWidget->isVisible();
    historyWidget->setVisible(!visible);
}

void Calculator::onCopyClicked() {
    QApplication::clipboard()->setText(display->text());
    
    QMessageBox msg;
    msg.setWindowTitle("Calculator++");
    msg.setText("Copied to clipboard!");
    msg.setIcon(QMessageBox::Information);
    msg.setStyleSheet("QMessageBox { background-color: #1a1a1a; } QMessageBox QLabel { color: #00ff88; }");
    msg.exec();
}

void Calculator::addToHistory(const QString &calculation, const QString &result) {
    QString entry = calculation + " = " + result;
    calculationHistory.prepend(entry);
    historyList->insertItem(0, entry);
    
    if (calculationHistory.size() > 50) {
        calculationHistory.removeLast();
        historyList->takeItem(historyList->count() - 1);
    }
}

void Calculator::onClearHistory() {
    calculationHistory.clear();
    historyList->clear();
}

void Calculator::onShortcutHelp() {
    QString helpText = 
        "KEYBOARD SHORTCUTS:\n\n"
        "Numbers: 0-9\n"
        "Operations: + - * /\n"
        "Enter/Return: Calculate (=)\n"
        "Backspace: Delete last digit\n"
        "C: Clear display\n"
        "M: Toggle Scientific mode\n"
        "H: Toggle History panel\n"
        "Ctrl+C: Copy result\n"
        "Ctrl+L: Clear history\n\n"
        "SCIENTIFIC MODE:\n"
        "√: Square root\n"
        "²: Square\n"
        "^: Power\n"
        "!: Factorial\n"
        "Trigonometric functions (degrees)\n"
        "π: Pi constant";
    
    QMessageBox msgBox;
    msgBox.setWindowTitle("Calculator++ - Help");
    msgBox.setText(helpText);
    msgBox.setIcon(QMessageBox::Information);
    msgBox.setStyleSheet("QMessageBox { background-color: #1a1a1a; } QMessageBox QLabel { color: #00ff88; }");
    msgBox.exec();
}

void Calculator::keyPressEvent(QKeyEvent *event) {
    if (event->key() >= Qt::Key_0 && event->key() <= Qt::Key_9) {
        buttons[event->key() - Qt::Key_0]->click();
    } else if (event->key() == Qt::Key_Plus) {
        btnAdd->click();
    } else if (event->key() == Qt::Key_Minus) {
        btnSubtract->click();
    } else if (event->key() == Qt::Key_Asterisk) {
        btnMultiply->click();
    } else if (event->key() == Qt::Key_Slash) {
        btnDivide->click();
    } else if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Equal) {
        btnEquals->click();
    } else if (event->key() == Qt::Key_Backspace) {
        btnDelete->click();
    } else if (event->key() == Qt::Key_Period || event->key() == Qt::Key_Comma) {
        btnDecimal->click();
    } else if (event->text() == "c" || event->text() == "C") {
        btnClear->click();
    } else if (event->text() == "m" || event->text() == "M") {
        toggleScientificMode();
    } else if (event->text() == "h" || event->text() == "H") {
        onHistoryClicked();
    } else if (event->key() == Qt::Key_Escape) {
        btnClear->click();
    } else if (event->matches(QKeySequence::Copy)) {
        onCopyClicked();
    }
    
    QWidget::keyPressEvent(event);
}

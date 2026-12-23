#ifndef PROJECT_H
#define PROJECT_H
// Team: Emaan Imtiaz (260201064), Muhammad Hassaan (260201040), Mariam Zahid (260201030).
#include <QtWidgets>
#include <string>

// Muhammad Hassaan (260201040): creates the message form and handles cipher operations.
void setupMessagePanel(QWidget *window, QVBoxLayout *layout,
    QLineEdit *&sender, QLineEdit *&receiver, QSpinBox *&key,
    QPlainTextEdit *&input, QPlainTextEdit *&output,
    QPushButton *&saveButton);

// Mariam Zahid (260201030): creates the history panel and handles record operations.
void setupHistoryPanel(QWidget *window, QVBoxLayout *layout,
    QLineEdit *sender, QLineEdit *receiver, QSpinBox *key,
    QPlainTextEdit *output, QPushButton *saveButton,
    QLineEdit *&search, QPushButton *&logoutButton);

#endif

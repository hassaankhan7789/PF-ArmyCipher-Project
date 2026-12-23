// Emaan Imtiaz (260201064) - Application interface, login, logout and integration.
#include "project.h"

// 3. GUI setup
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QWidget window;
    window.setWindowTitle("ArmyCipher");
    window.resize(780, 650);
    window.setStyleSheet(
        "QWidget {background:#263328; color:#f1f4e9; font-size:14px;}"
        "QLineEdit,QPlainTextEdit,QSpinBox,QTableWidget {background:#172219; border:1px solid #718467; padding:5px;}"
        "QPushButton {background:#4b6841; padding:8px; border:1px solid #829875; border-radius:4px;}"
        "QPushButton:disabled {color:#a0a89b; background:#374439;}"
        "QHeaderView::section {background:#40563b; color:white; padding:4px;}"
        "QTableWidget::item:selected {background:#59784b;}"
    );
    QVBoxLayout *root = new QVBoxLayout(&window);
    QLabel *title = new QLabel("ARMYCIPHER | Caesar Cipher");
    title->setStyleSheet("font-size:24px; font-weight:bold;");
    root->addWidget(title);
    QStackedWidget *pages = new QStackedWidget;
    root->addWidget(pages);

    // Login screen (page 0)
    QWidget *loginPage = new QWidget;
    QFormLayout *login = new QFormLayout(loginPage);
    QLineEdit *username = new QLineEdit;
    QLineEdit *password = new QLineEdit;
    password->setEchoMode(QLineEdit::Password);
    QPushButton *loginButton = new QPushButton("Login");
    login->addRow(new QLabel("Officer Login"));
    login->addRow("Username:", username);
    login->addRow("Password:", password);
    login->addRow(loginButton);
    pages->addWidget(loginPage);

    // Main screen (page 1)
    QWidget *mainPage = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(mainPage);

    // Muhammad Hassaan (260201040) provides the message panel and its widgets.
    QLineEdit *sender, *receiver;
    QSpinBox *key;
    QPlainTextEdit *input, *output;
    QPushButton *saveButton;
    setupMessagePanel(&window, layout, sender, receiver, key,
                      input, output, saveButton);

    // Mariam Zahid (260201030) provides the history panel and its widgets.
    QLineEdit *search;
    QPushButton *logoutButton;
    setupHistoryPanel(&window, layout, sender, receiver, key,
                      output, saveButton, search, logoutButton);

    layout->addWidget(new QLabel("Educational only. History is lost when the program closes."));
    pages->addWidget(mainPage);

    // 4. Button events. Code inside [&]() runs when a signal occurs.
    QObject::connect(loginButton, &QPushButton::clicked, [&]() {
        if (username->text() == "admin" && password->text() == "army123")
        {
            password->clear();
            pages->setCurrentIndex(1);
        }
        else
            QMessageBox::warning(&window, "Login", "Incorrect login details.");
    });

    QObject::connect(logoutButton, &QPushButton::clicked, [&]() {
        username->clear(); password->clear(); sender->clear(); receiver->clear();
        input->clear(); output->clear(); key->setValue(3); search->clear();
        saveButton->setEnabled(false);
        pages->setCurrentIndex(0);
    });

    window.show();
    return app.exec();
}

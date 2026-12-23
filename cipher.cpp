// Muhammad Hassaan-260201040 - Caesar cipher, message form and message operations.
#include "project.h"
using namespace std;

// 1. Basic C++ functions
string encrypt(string message, int key)
{
    for (int i = 0; i < (int)message.length(); i++)
    {
        if (message[i] >= 'A' && message[i] <= 'Z')
            message[i] = (message[i] - 'A' + key) % 26 + 'A';
        else if (message[i] >= 'a' && message[i] <= 'z')
            message[i] = (message[i] - 'a' + key) % 26 + 'a';
    }
    return message;
}

string decrypt(string message, int key)
{
    return encrypt(message, 26 - key);
}

void setupMessagePanel(QWidget *window, QVBoxLayout *layout,
    QLineEdit *&sender, QLineEdit *&receiver, QSpinBox *&key,
    QPlainTextEdit *&input, QPlainTextEdit *&output,
    QPushButton *&saveButton)
{
    QFormLayout *form = new QFormLayout;
    sender = new QLineEdit;
    receiver = new QLineEdit;
    key = new QSpinBox;
    key->setRange(1, 25);
    key->setValue(3);
    input = new QPlainTextEdit;
    output = new QPlainTextEdit;
    output->setReadOnly(true);
    input->setMaximumHeight(75);
    output->setMaximumHeight(75);
    form->addRow("Sender:", sender);
    form->addRow("Receiver:", receiver);
    form->addRow("Key:", key);
    form->addRow("Message:", input);
    form->addRow("Result:", output);
    layout->addLayout(form);

    QHBoxLayout *buttons = new QHBoxLayout;
    QPushButton *encryptButton = new QPushButton("Encrypt");
    QPushButton *decryptButton = new QPushButton("Decrypt");
    QPushButton *clearButton = new QPushButton("Clear");
    saveButton = new QPushButton("Add to History");
    saveButton->setEnabled(false);
    buttons->addWidget(encryptButton);
    buttons->addWidget(decryptButton);
    buttons->addWidget(clearButton);
    buttons->addWidget(saveButton);
    layout->addLayout(buttons);

    QObject::connect(encryptButton, &QPushButton::clicked, [=]() {
        if (input->toPlainText().trimmed().isEmpty())
        {
            QMessageBox::warning(window, "Message", "Enter a message first.");
            return;
        }
        string message = input->toPlainText().toStdString();
        int shift = key->value();
        string result = encrypt(message, shift);
        output->setPlainText(QString::fromStdString(result));
        saveButton->setEnabled(true);
    });

    QObject::connect(decryptButton, &QPushButton::clicked, [=]() {
        if (input->toPlainText().trimmed().isEmpty())
        {
            QMessageBox::warning(window, "Message", "Enter a message first.");
            return;
        }
        string message = input->toPlainText().toStdString();
        int shift = key->value();
        string result = decrypt(message, shift);
        output->setPlainText(QString::fromStdString(result));
        saveButton->setEnabled(false);
    });

    // Changing the input or key makes the previous result invalid.
    QObject::connect(input, &QPlainTextEdit::textChanged, [=]() {
        output->clear();
        saveButton->setEnabled(false);
    });
    QObject::connect(key, &QSpinBox::valueChanged, [=](int) {
        output->clear();
        saveButton->setEnabled(false);
    });

    QObject::connect(clearButton, &QPushButton::clicked, [=]() {
        sender->clear(); receiver->clear(); input->clear(); output->clear();
        key->setValue(3);
        saveButton->setEnabled(false);
    });
}

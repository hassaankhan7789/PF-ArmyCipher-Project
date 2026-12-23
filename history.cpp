// Mariam 260201030: Parallel arrays, record display, save, search and delete.
#include "project.h"

// 2. Parallel arrays: one index represents one message.
QString senders[100], receivers[100], messages[100];
int keys[100], ids[100];
int total = 0, nextId = 1;

// Display all messages, or only matching search results.
void showHistory(QTableWidget *table, QString search)
{
    table->setRowCount(0);
    for (int i = 0; i < total; i++)
    {
        if (search == "" || senders[i].contains(search, Qt::CaseInsensitive)
            || receivers[i].contains(search, Qt::CaseInsensitive)
            || QString::number(ids[i]) == search)
        {
            int row = table->rowCount();
            table->insertRow(row);
            table->setItem(row, 0, new QTableWidgetItem(QString::number(ids[i])));
            table->setItem(row, 1, new QTableWidgetItem(senders[i]));
            table->setItem(row, 2, new QTableWidgetItem(receivers[i]));
            table->setItem(row, 3, new QTableWidgetItem(messages[i]));
            table->setItem(row, 4, new QTableWidgetItem(QString::number(keys[i])));
        }
    }
}

void setupHistoryPanel(QWidget *window, QVBoxLayout *layout,
    QLineEdit *sender, QLineEdit *receiver, QSpinBox *key,
    QPlainTextEdit *output, QPushButton *saveButton,
    QLineEdit *&search, QPushButton *&logoutButton)
{
    QLabel *counter = new QLabel("Messages: 0 / 100 (temporary)");
    layout->addWidget(counter);
    search = new QLineEdit;
    search->setPlaceholderText("Search by ID, sender or receiver");
    layout->addWidget(search);
    QTableWidget *table = new QTableWidget(0, 5);
    table->setHorizontalHeaderLabels({"ID", "Sender", "Receiver", "Encrypted message", "Key"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    layout->addWidget(table);
    QHBoxLayout *bottom = new QHBoxLayout;
    QPushButton *deleteButton = new QPushButton("Delete selected");
    logoutButton = new QPushButton("Logout");
    bottom->addWidget(deleteButton);
    bottom->addWidget(logoutButton);
    layout->addLayout(bottom);

    // 5. Save to arrays (not to a file).
    QObject::connect(saveButton, &QPushButton::clicked, [=]() {
        if (sender->text().trimmed().isEmpty() || receiver->text().trimmed().isEmpty())
        {
            QMessageBox::warning(window, "History", "Enter both names.");
            return;
        }
        if (total == 100)
        {
            QMessageBox::warning(window, "History", "History is full.");
            return;
        }
        senders[total] = sender->text();
        receivers[total] = receiver->text();
        messages[total] = output->toPlainText();
        keys[total] = key->value();
        ids[total] = nextId;
        nextId++;
        total++;
        search->clear();
        showHistory(table, "");
        counter->setText(QString("Messages: %1 / 100 (temporary)").arg(total));
        saveButton->setEnabled(false);
    });

    QObject::connect(search, &QLineEdit::textChanged, [=](const QString &text) {
        showHistory(table, text.trimmed());
    });

    // 6. Delete one record by shifting array elements to the left.
    QObject::connect(deleteButton, &QPushButton::clicked, [=]() {
        int row = table->currentRow();
        if (row < 0)
        {
            QMessageBox::warning(window, "History", "Select a row first.");
            return;
        }
        int id = table->item(row, 0)->text().toInt();
        for (int i = 0; i < total; i++)
        {
            if (ids[i] == id)
            {
                for (int j = i; j < total - 1; j++)
                {
                    senders[j] = senders[j + 1];
                    receivers[j] = receivers[j + 1];
                    messages[j] = messages[j + 1];
                    keys[j] = keys[j + 1];
                    ids[j] = ids[j + 1];
                }
                total--;
                break;
            }
        }
        showHistory(table, search->text().trimmed());
        counter->setText(QString("Messages: %1 / 100 (temporary)").arg(total));
    });
}

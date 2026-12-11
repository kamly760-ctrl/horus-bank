// Horus Bank - Made by Yusif Kamel
#include <QtWidgets>
#include "bank.h"

class MainWindow : public QWidget {
    Bank bank;
    std::filesystem::path file;
    QTableWidget *table = new QTableWidget(0, 3);
    QLabel *totals = new QLabel;

    static QString money(double v) { return QLocale(QLocale::English).toString(v, 'f', 2); }

    void refresh() {
        double sum = 0;
        table->setRowCount(bank.count);
        for (int i = 0; i < bank.count; i++) {
            const Account &a = bank.accounts[i];
            table->setItem(i, 0, new QTableWidgetItem(QString::number(a.id)));
            table->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(a.name)));
            table->setItem(i, 2, new QTableWidgetItem(money(a.balance)));
            sum += a.balance;
        }
        totals->setText(QString("Total Accounts: %1      Total Balance: %2 EGP").arg(bank.count).arg(money(sum)));
    }
    void commit() {
        if (!bank.save(file)) QMessageBox::critical(this, "Error", "Could not save the data.");
        refresh();
    }
    // asks for an account ID; returns -1 if cancelled or not found
    int askId() {
        int row = table->currentRow();
        int start = row >= 0 ? bank.accounts[row].id : 1001;
        bool ok;
        int id = QInputDialog::getInt(this, "Account", "Account ID:", start, 1, 999999, 1, &ok);
        if (!ok) return -1;
        if (bank.findById(id) == -1) {
            QMessageBox::warning(this, "Not found", "No account with this ID.");
            return -1;
        }
        return id;
    }
    double askAmount(const QString &title, double min, bool &ok) {
        return QInputDialog::getDouble(this, title, "Amount (EGP):", min, min, 1000000000, 2, &ok);
    }
    void newAccount() {
        bool ok;
        QString name = QInputDialog::getText(this, "New Account", "Customer name:", QLineEdit::Normal, "", &ok).simplified();
        if (!ok) return;
        if (name.isEmpty()) { QMessageBox::warning(this, "Error", "Name is required."); return; }
        double amount = askAmount("First deposit", 0, ok);
        if (!ok) return;
        if (bank.create(name.toStdString(), amount) == -1) QMessageBox::warning(this, "Full", "The bank is full.");
        else commit();
    }
    void money_op(bool isDeposit) {
        int id = askId();
        if (id == -1) return;
        bool ok;
        double amount = askAmount(isDeposit ? "Deposit" : "Withdraw", 0.01, ok);
        if (!ok) return;
        bool done = isDeposit ? bank.deposit(id, amount) : bank.withdraw(id, amount);
        if (done) commit();
        else QMessageBox::warning(this, "Failed", "Not enough balance or invalid amount.");
    }
    void checkBalance() {
        int id = askId();
        if (id == -1) return;
        const Account &a = bank.accounts[bank.findById(id)];
        QMessageBox::information(this, "Balance", QString::fromStdString(a.name) + "\n" + money(a.balance) + " EGP");
    }

public:
    MainWindow() {
        QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
        QDir().mkpath(dir);
        file = std::filesystem::path((dir + "/accounts.txt").toStdWString());
        bank.load(file);

        setWindowTitle("Horus Bank");
        setObjectName("page");
        resize(1000, 640);
        auto *root = new QHBoxLayout(this);
        root->setContentsMargins(0, 0, 0, 0);

        auto *side = new QFrame;
        side->setObjectName("side");
        side->setFixedWidth(230);
        auto *menu = new QVBoxLayout(side);
        auto *brand = new QLabel("HORUS BANK");
        brand->setObjectName("brand");
        menu->addWidget(brand);
        auto add = [&](const QString &text, auto action) {
            auto *b = new QPushButton(text);
            menu->addWidget(b);
            connect(b, &QPushButton::clicked, this, action);
        };
        add("New Account", [this] { newAccount(); });
        add("Deposit", [this] { money_op(true); });
        add("Withdraw", [this] { money_op(false); });
        add("Check Balance", [this] { checkBalance(); });
        menu->addStretch();
        add("Exit", [this] { close(); });
        root->addWidget(side);

        auto *body = new QVBoxLayout;
        body->setContentsMargins(24, 24, 24, 16);
        auto *logo = new QLabel;
        logo->setPixmap(QPixmap(":/assets/logo.png").scaledToHeight(90, Qt::SmoothTransformation));
        body->addWidget(logo);
        body->addWidget(totals);
        table->setHorizontalHeaderLabels({"ID", "Name", "Balance (EGP)"});
        table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        table->verticalHeader()->hide();
        table->setEditTriggers(QAbstractItemView::NoEditTriggers);
        table->setSelectionBehavior(QAbstractItemView::SelectRows);
        body->addWidget(table);
        body->addWidget(new QLabel("Made by Yusif Kamel"), 0, Qt::AlignRight);
        root->addLayout(body);
        refresh();
    }
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("HorusBank");
    app.setStyle("Fusion");
    app.setWindowIcon(QIcon(":/assets/icon.png"));
    app.setStyleSheet(
        "QWidget{color:#0B1F3A;font-size:15px}"
        "#page,#splash,QDialog{background:#FFFFFF}"
        "QLineEdit,QAbstractSpinBox,QTableWidget{background:white}"
        "QPushButton{background:#0B1F3A;color:white;border:0;border-radius:8px;padding:10px 18px}"
        "QPushButton:hover{background:#E0A80D;color:#0B1F3A}"
        "#side{background:#0B1F3A}#side QPushButton{text-align:left;background:#16325A}"
        "#side QPushButton:hover{background:#E0A80D}"
        "#brand{color:#E0A80D;font-size:24px;font-weight:bold;padding:14px 4px}"
        "QProgressBar::chunk{background:#E0A80D}");

    MainWindow window;

    // Loading screen
    QWidget splash(nullptr, Qt::SplashScreen);
    splash.setObjectName("splash");
    auto *layout = new QVBoxLayout(&splash);
    layout->setContentsMargins(40, 30, 40, 20);
    auto *logo = new QLabel;
    logo->setPixmap(QPixmap(":/assets/logo.png").scaledToWidth(460, Qt::SmoothTransformation));
    auto *bar = new QProgressBar;
    layout->addWidget(logo);
    layout->addWidget(new QLabel("Loading Horus Bank..."), 0, Qt::AlignCenter);
    layout->addWidget(bar);
    layout->addWidget(new QLabel("Made by Yusif Kamel"), 0, Qt::AlignCenter);
    splash.show();

    QTimer timer;
    QObject::connect(&timer, &QTimer::timeout, [&] {
        bar->setValue(bar->value() < 0 ? 1 : bar->value() + 1);
        if (bar->value() >= 100) { timer.stop(); window.show(); splash.close(); }
    });
    timer.start(25);
    return app.exec();
}

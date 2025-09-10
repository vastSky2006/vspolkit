#include "Dialog.h"
#include <QHeaderView>
#include <QVBoxLayout>
#include <polkit-qt6-1/polkitqt1-details.h>

void Dialog::addExtraItem(const QString& key, const QString& value) {
    int row = extraTable->rowCount();
    extraTable->insertRow(row);
    auto* keyItem = new QTableWidgetItem(key);
    QFont font    = keyItem->font();
    font.setBold(true);
    keyItem->setFont(font);
    extraTable->setItem(row, 0, keyItem);
    extraTable->setItem(row, 1, new QTableWidgetItem(value));
    extraTable->resizeColumnsToContents();
    extraTable->resizeRowsToContents();
    extraTable->setFixedSize(extraTable->horizontalHeader()->length() + 2, extraTable->verticalHeader()->length() + 2);
}

Dialog::Dialog(QWidget* parent)
        : QWidget(parent)
        , mainLayout(new QVBoxLayout(this))
        , coreWidget(new QWidget)
        , coreLayout(new QHBoxLayout)
        , messageLabel(new QLabel)
        , userLabel(new QLabel)
        , passwdEdit(new QLineEdit)
        , infoLabel(new QLabel)
        , errorLabel(new QLabel)
        , showDetailsButton(new QPushButton)
        , extraTable(new QTableWidget) {
    setWindowTitle("VSPolkit");
    setWindowFlags(Qt::Dialog);

    //: 1)mainLayout
    {
        //: 1)coreWidget
        mainLayout->addWidget(coreWidget);
        coreWidget->setFixedWidth(600);
        coreWidget->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Minimum);
        coreWidget->setLayout(coreLayout);
        {
            //: 1)authLabel
            auto* authLabel = new QLabel;
            authLabel->setPixmap(QIcon(":/icon/auth.svg").pixmap(QSize(128, 128)));
            coreLayout->addWidget(authLabel);

            //:------
            coreLayout->addStretch();

            //: 2)infoLayout
            auto* infoLayout = new QVBoxLayout;
            coreLayout->addLayout(infoLayout);
            {
                //:------
                infoLayout->addStretch();

                //: 1)messageLabel
                messageLabel->setObjectName("messageLabel");
                messageLabel->setWordWrap(true);
                messageLabel->setAlignment(Qt::AlignLeft | Qt::AlignTop);
                messageLabel->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Minimum);
                messageLabel->setMinimumWidth(430);
                infoLayout->addWidget(messageLabel);

                //: 2)userLabel
                userLabel->setObjectName("userLabel");
                infoLayout->addWidget(userLabel);

                //: 3)passwdEdit
                passwdEdit->setReadOnly(true);
                passwdEdit->setMinimumWidth(430);
                passwdEdit->setClearButtonEnabled(true);
                infoLayout->addWidget(passwdEdit);

                //: 4)infoLabel
                infoLabel->setObjectName("infoLabel");
                infoLayout->addWidget(infoLabel);

                //: 5)errorLabel
                errorLabel->setObjectName("errorLabel");
                infoLayout->addWidget(errorLabel);

                //: 6)showDetailsButton
                auto* showDetailsLayout = new QHBoxLayout;
                infoLayout->addLayout(showDetailsLayout);
                showDetailsButton->setFlat(true);
                showDetailsButton->setStyleSheet("border:none;");
                showDetailsButton->setFocusPolicy(Qt::NoFocus);
                connect(showDetailsButton, &QPushButton::clicked, [this]() {
                    if (showDetailsButton->text() == "> 显示更多") {
                        extraTable->show();
                        showDetailsButton->setText("< 隐藏");
                    } else {
                        extraTable->hide();
                        showDetailsButton->setText("> 显示更多");
                        mainLayout->activate();
                        setFixedSize(mainLayout->totalMinimumSize());
                        qApp->processEvents();
                        setMinimumSize(QSize(0, 0));
                        setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
                    }
                });
                showDetailsLayout->addStretch();
                showDetailsLayout->addWidget(showDetailsButton);

                //:------
                infoLayout->addStretch();
            }
        }

        //: 2)extraTable
        auto* extraLayout = new QHBoxLayout;
        extraLayout->addStretch();
        extraTable->setColumnCount(2);
        extraTable->setRowCount(0);
        extraTable->horizontalHeader()->hide();
        extraTable->verticalHeader()->hide();
        extraTable->setFrameShape(QFrame::NoFrame);
        extraTable->setShowGrid(false);
        extraTable->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        extraTable->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        extraTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
        extraTable->setSelectionMode(QAbstractItemView::NoSelection);
        extraTable->setFocusPolicy(Qt::NoFocus);
        extraTable->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);
        extraTable->horizontalHeader()->setStretchLastSection(false);
        extraTable->resizeColumnsToContents();
        extraTable->viewport()->setAutoFillBackground(false);
        extraLayout->addWidget(extraTable);
        extraLayout->addStretch();
        mainLayout->addLayout(extraLayout);
    }
}

void Dialog::keyPressEvent(QKeyEvent* event) {
    if (event->key() == Qt::Key_Escape) {
        emit inputCanceled();
    } else if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) {
        emit inputFinished(passwdEdit->text());
        errorLabel->clear();
        errorLabel->hide();
        passwdEdit->setStyleSheet("border:1px solid grey;border-radius:5px;padding:3px;");
        mainLayout->activate();
        setFixedSize(mainLayout->totalMinimumSize());
        qApp->processEvents();
        setMinimumSize(QSize(0, 0));
        setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
    } else {
        QWidget::keyPressEvent(event);
    }
}

void Dialog::closeEvent(QCloseEvent* event) {
    emit inputCanceled();
    event->accept();
}

void Dialog::onStartAuth(const QString& actionId, const PolkitQt1::Identity& user, const QString& message, const QString& iconName,
                         const PolkitQt1::Details& details) {
    userLabel->setText("正在作为 " + user.toString().mid(user.toString().indexOf(':') + 1) + " 进行身份验证");
    messageLabel->setText(message);
    extraTable->clearContents();
    extraTable->setRowCount(0);
    addExtraItem("actionId:", actionId);
    if (iconName != "") {
        addExtraItem("iconName:", iconName);
    }
    for (const auto& i : details.keys()) {
        addExtraItem(i + ':', details.lookup(i));
    }
    showDetailsButton->setText("> 显示更多");
    show();
    if (infoLabel->text() == "") {
        infoLabel->hide();
    }
    if (errorLabel->text() == "") {
        errorLabel->hide();
    }
    extraTable->hide();
    mainLayout->activate();
    setFixedSize(mainLayout->totalMinimumSize());
    qApp->processEvents();
    setMinimumSize(QSize(0, 0));
    setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
}

void Dialog::onCompleteAuth() {
    hide();
    infoLabel->clear();
    errorLabel->clear();
    messageLabel->setText("");
    passwdEdit->setText("");
    passwdEdit->setReadOnly(true);
    passwdEdit->setStyleSheet("border:1px solid grey;border-radius:5px;padding:3px;");
}

void Dialog::onRequest(const QString& request, bool echo) {
    if (echo) {
        passwdEdit->setEchoMode(QLineEdit::Normal);
    } else {
        passwdEdit->setEchoMode(QLineEdit::Password);
    }
    passwdEdit->clear();
    passwdEdit->setPlaceholderText(request);
    passwdEdit->setReadOnly(false);
}

void Dialog::onShowError(const QString& text) {
    passwdEdit->setText("");
    passwdEdit->setStyleSheet("border:1px solid red;border-radius:5px;padding:3px;");
    errorLabel->setText(text);
    errorLabel->show();
}

void Dialog::onShowInfo(const QString& text) {
    infoLabel->setText(text);
    infoLabel->show();
}

void Dialog::onReattempt() {
    passwdEdit->setStyleSheet("border:1px solid red;border-radius:5px;padding:3px;");
    if (errorLabel->text() == "") {
        errorLabel->setText("请重新输入");
    }
    errorLabel->show();
}

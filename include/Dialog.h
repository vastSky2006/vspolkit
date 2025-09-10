#pragma once

#include <QComboBox>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <polkit-qt6-1/polkitqt1-agent-listener.h>

class Dialog : public QWidget {
    Q_OBJECT

private:
    QVBoxLayout*  mainLayout;

    QWidget*      coreWidget;
    QHBoxLayout*  coreLayout;
    QLabel*       messageLabel;
    QLabel*       userLabel;
    QLineEdit*    passwdEdit;
    QLabel*       infoLabel;
    QLabel*       errorLabel;
    QPushButton*  showDetailsButton;

    QTableWidget* extraTable;

    void          addExtraItem(const QString& key, const QString& value);

protected:
    void keyPressEvent(QKeyEvent* event) override;
    void closeEvent(QCloseEvent* event) override;

public:
    explicit Dialog(QWidget* parent = nullptr);

signals:
    void inputFinished(const QString& passwd);
    void inputCanceled();

public slots:
    void onStartAuth(const QString& actionId, const PolkitQt1::Identity& user, const QString& message, const QString& iconName,
                     const PolkitQt1::Details& details);
    void onCompleteAuth();
    void onRequest(const QString& request, bool echo);
    void onShowError(const QString& text);
    void onShowInfo(const QString& text);
    void onReattempt();
};
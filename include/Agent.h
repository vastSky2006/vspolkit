#pragma once

#include "Dialog.h"
#include "Listener.h"
#include <QObject>
#include <memory>

class Agent : public QObject {
    Q_OBJECT

private:
    std::unique_ptr<Dialog>        dialog;
    std::unique_ptr<Listener>      listener;
    bool                           isAuthing;
    PolkitQt1::Agent::Session*     session;

    PolkitQt1::Identity::List      identities;
    QString                        cookie;
    PolkitQt1::Agent::AsyncResult* result;

public:
    Agent();

signals:
    // To dialog
    void startAuth(const QString& actionId, const PolkitQt1::Identity& user, const QString& message, const QString& iconName,
                   const PolkitQt1::Details& details);
    void completeAuth();
    void request(const QString& request, bool echo);
    void showError(const QString& text);
    void showInfo(const QString& text);
    void reattempt();

public slots:
    // From dialog
    void onInputFinished(const QString& passwd);
    void onInputCanceled();

    // From listener
    void onStartAuth(const QString& actionId, const QString& message, const QString& iconName, const PolkitQt1::Details& details, const QString& cookie,
                     const PolkitQt1::Identity::List& identities, PolkitQt1::Agent::AsyncResult* result);
    void onFinishAuth();
    void onCancelAuth();

    // From session
    void onCompleted(bool gainedAuthorization);
    void onRequest(const QString& request, bool echo);
    void onShowError(const QString& text);
    void onShowInfo(const QString& text);
};

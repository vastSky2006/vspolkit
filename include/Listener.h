#pragma once

#include <polkit-qt6-1/polkitqt1-agent-listener.h>
#include <polkit-qt6-1/polkitqt1-agent-session.h>
#include <polkit-qt6-1/polkitqt1-details.h>
#include <polkit-qt6-1/polkitqt1-identity.h>

class Listener : public PolkitQt1::Agent::Listener {
    Q_OBJECT;

public:
    explicit Listener(QObject* parent = nullptr);

    void initiateAuthentication(const QString& actionId, const QString& message, const QString& iconName, const PolkitQt1::Details& details,
                                const QString& cookie, const PolkitQt1::Identity::List& identities, PolkitQt1::Agent::AsyncResult* result) override;
    bool initiateAuthenticationFinish() override;
    void cancelAuthentication() override;

signals:
    void startAuth(const QString& actionId, const QString& message, const QString& iconName, const PolkitQt1::Details& details, const QString& cookie,
                   const PolkitQt1::Identity::List& identities, PolkitQt1::Agent::AsyncResult* result);
    void finishAuth();
    void cancelAuth();
};
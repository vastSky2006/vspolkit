#include "Listener.h"
#include <QDebug>
#include <polkit-qt6-1/polkitqt1-subject.h>

Listener::Listener(QObject* parent)
        : PolkitQt1::Agent::Listener(parent) {
    PolkitQt1::UnixSessionSubject sessionSubject(qgetenv("XDG_SESSION_ID"));
    registerListener(sessionSubject, "/me/vastSky/VSPolkit");
}

void Listener::initiateAuthentication(const QString& actionId, const QString& message, const QString& iconName, const PolkitQt1::Details& details,
                                      const QString& cookie, const PolkitQt1::Identity::List& identities, PolkitQt1::Agent::AsyncResult* result) {
    emit startAuth(actionId, message, iconName, details, cookie, identities, result);
}

bool Listener::initiateAuthenticationFinish() {
    emit finishAuth();
    return true;
}

void Listener::cancelAuthentication() {
    emit cancelAuth();
}

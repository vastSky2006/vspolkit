#include "Agent.h"

Agent::Agent()
        : dialog(std::make_unique<Dialog>())
        , listener(std::make_unique<Listener>())
        , isAuthing(false)
        , session(nullptr)
        , result(nullptr) {
    connect(listener.get(), &Listener::startAuth, this, &Agent::onStartAuth);
    connect(listener.get(), &Listener::finishAuth, this, &Agent::onFinishAuth);
    connect(listener.get(), &Listener::cancelAuth, this, &Agent::onCancelAuth);
    connect(dialog.get(), &Dialog::inputFinished, this, &Agent::onInputFinished);
    connect(dialog.get(), &Dialog::inputCanceled, this, &Agent::onInputCanceled);
    connect(this, &Agent::startAuth, dialog.get(), &Dialog::onStartAuth);
    connect(this, &Agent::request, dialog.get(), &Dialog::onRequest);
    connect(this, &Agent::completeAuth, dialog.get(), &Dialog::onCompleteAuth);
    connect(this, &Agent::showInfo, dialog.get(), &Dialog::onShowInfo);
    connect(this, &Agent::showError, dialog.get(), &Dialog::onShowError);
    connect(this, &Agent::reattempt, dialog.get(), &Dialog::onReattempt);
}

void Agent::onInputFinished(const QString& passwd) {
    session->setResponse(passwd);
}

void Agent::onInputCanceled() {
    isAuthing = false;
    emit completeAuth();
    session->result()->setError("操作被取消");
    session->result()->setCompleted();
    session->deleteLater();
}

void Agent::onStartAuth(const QString& actionId, const QString& message, const QString& iconName, const PolkitQt1::Details& details, const QString& cookie,
                        const PolkitQt1::Identity::List& identities, PolkitQt1::Agent::AsyncResult* result) {
    if (isAuthing) {
        result->setError("已有正在运行的实例");
        result->setCompleted();
        return;
    }
    isAuthing        = true;
    this->identities = identities;
    this->cookie     = cookie;
    this->result     = result;
    session          = new PolkitQt1::Agent::Session(identities.first(), cookie, result);
    connect(session, &PolkitQt1::Agent::Session::completed, this, &Agent::onCompleted);
    connect(session, &PolkitQt1::Agent::Session::request, this, &Agent::onRequest);
    connect(session, &PolkitQt1::Agent::Session::showError, this, &Agent::onShowError);
    connect(session, &PolkitQt1::Agent::Session::showInfo, this, &Agent::onShowInfo);
    emit startAuth(actionId, identities.first(), message, iconName, details);
    session->initiate();
}

void Agent::onFinishAuth() {
    // TODO 它的真实设计时序到底是什么
    // isAuthing = false;
    // emit completeAuth();
    // session->deleteLater();
}

void Agent::onCancelAuth() {
    isAuthing = false;
    emit completeAuth();
    session->result()->setError("操作被取消");
    session->result()->setCompleted();
    session->deleteLater();
}

void Agent::onCompleted(bool gainedAuthorization) {
    if (gainedAuthorization) {
        isAuthing = false;
        identities.clear();
        cookie.clear();
        result = nullptr;
        emit completeAuth();
        session->result()->setCompleted();
        session->deleteLater();
    } else {
        emit reattempt();
        session->deleteLater();
        session = new PolkitQt1::Agent::Session(identities.first(), cookie, result);
        connect(session, &PolkitQt1::Agent::Session::completed, this, &Agent::onCompleted);
        connect(session, &PolkitQt1::Agent::Session::request, this, &Agent::onRequest);
        connect(session, &PolkitQt1::Agent::Session::showError, this, &Agent::onShowError);
        connect(session, &PolkitQt1::Agent::Session::showInfo, this, &Agent::onShowInfo);
        session->initiate();
    }
}

void Agent::onRequest(const QString& request, bool echo) {
    emit this->request(request, echo);
}

void Agent::onShowError(const QString& text) {
    emit showError(text);
}

void Agent::onShowInfo(const QString& text) {
    emit showInfo(text);
}

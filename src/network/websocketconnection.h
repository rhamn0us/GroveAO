#pragma once

#include "netconnection.h"

#include <QWebSocket>

class AOApplication;

class WebSocketConnection : public NetConnection
{
  Q_OBJECT

public:
  explicit WebSocketConnection(AOApplication *ao_app, QObject *parent = nullptr);
  ~WebSocketConnection() override;

  bool isConnected() override;

  void connectToServer(const ServerInfo &server) override;
  void disconnectFromServer() override;

  void sendPacket(AOPacket packet) override;

private:
  AOApplication *ao_app;

  QWebSocket *m_socket;
  QAbstractSocket::SocketState m_last_state;

private Q_SLOTS:
  void onError();
  void onStateChanged(QAbstractSocket::SocketState state);
  void onTextMessageReceived(QString message);
};

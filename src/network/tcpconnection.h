#pragma once

#include "netconnection.h"

#include <QByteArray>
#include <QTcpSocket>

/**
 * @brief Legacy plain-TCP transport for servers without WebSocket support.
 *
 * Packets on the wire look like `HEADER#arg1#arg2#%`.
 * Note that this connection is not encrypted.
 */
class TcpConnection : public NetConnection
{
  Q_OBJECT

public:
  explicit TcpConnection(QObject *parent = nullptr);
  ~TcpConnection() override;

  bool isConnected() override;

  void connectToServer(const ServerInfo &server) override;
  void disconnectFromServer() override;

  void sendPacket(AOPacket packet) override;

private:
  QTcpSocket *m_socket;
  QAbstractSocket::SocketState m_last_state;
  QByteArray m_cached_data;

private Q_SLOTS:
  void onError();
  void onStateChanged(QAbstractSocket::SocketState state);
  void onReadyRead();
};

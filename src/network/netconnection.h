#pragma once

#include "aopacket.h"
#include "serverinfo.h"

#include <QObject>

/**
 * @brief Abstract transport used by NetworkManager.
 *
 * Implemented by WebSocketConnection (ws/wss) and TcpConnection (legacy tcp).
 */
class NetConnection : public QObject
{
  Q_OBJECT

public:
  explicit NetConnection(QObject *parent = nullptr)
      : QObject(parent)
  {}
  ~NetConnection() override = default;

  virtual bool isConnected() = 0;

  virtual void connectToServer(const ServerInfo &server) = 0;
  virtual void disconnectFromServer() = 0;

  virtual void sendPacket(AOPacket packet) = 0;

Q_SIGNALS:
  void connectedToServer();
  void disconnectedFromServer();
  void errorOccurred(QString error);

  void receivedPacket(AOPacket packet);
};

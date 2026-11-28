#include "tcpconnection.h"

#include <QDebug>

TcpConnection::TcpConnection(QObject *parent)
    : NetConnection(parent)
    , m_socket(new QTcpSocket(this))
    , m_last_state(QAbstractSocket::UnconnectedState)
{
  connect(m_socket, &QTcpSocket::errorOccurred, this, &TcpConnection::onError);
  connect(m_socket, &QTcpSocket::stateChanged, this, &TcpConnection::onStateChanged);
  connect(m_socket, &QTcpSocket::readyRead, this, &TcpConnection::onReadyRead);
}

TcpConnection::~TcpConnection()
{
  m_socket->disconnect(this);
  m_socket->abort();
}

bool TcpConnection::isConnected()
{
  return m_last_state == QAbstractSocket::ConnectedState;
}

void TcpConnection::connectToServer(const ServerInfo &server)
{
  m_socket->abort();
  m_cached_data.clear();
  m_socket->connectToHost(server.address, server.port);
}

void TcpConnection::disconnectFromServer()
{
  m_socket->abort();
}

void TcpConnection::sendPacket(AOPacket packet)
{
  if (!isConnected())
  {
    qWarning().noquote() << QObject::tr("Cannot send packet, not connected to server");
    return;
  }
  m_socket->write(packet.toString(true).toUtf8());
}

void TcpConnection::onError()
{
  Q_EMIT errorOccurred(m_socket->errorString());
}

void TcpConnection::onStateChanged(QAbstractSocket::SocketState state)
{
  m_last_state = state;
  switch (state)
  {
  default:
    break;

  case QAbstractSocket::ConnectedState:
    m_cached_data.clear();
    Q_EMIT connectedToServer();
    break;

  case QAbstractSocket::UnconnectedState:
    Q_EMIT disconnectedFromServer();
    break;
  }
}

void TcpConnection::onReadyRead()
{
  m_cached_data += m_socket->readAll();

  // Packets are terminated by '%'. Anything after the last '%' is a partial
  // packet and stays buffered until the rest arrives.
  int end;
  while ((end = m_cached_data.indexOf('%')) != -1)
  {
    QString raw_packet = QString::fromUtf8(m_cached_data.left(end));
    m_cached_data.remove(0, end + 1);

    if (raw_packet.isEmpty())
    {
      continue;
    }

    if (!raw_packet.endsWith('#'))
    {
      Q_EMIT errorOccurred(QObject::tr("Malformed packet received %1").arg(raw_packet));
      continue;
    }
    raw_packet.chop(1);

    QStringList raw_content = raw_packet.split('#');
    const QString header = raw_content.takeFirst();
    for (QString &data : raw_content)
    {
      data = AOPacket::decode(data);
    }

    Q_EMIT receivedPacket(AOPacket(header, raw_content));
  }
}

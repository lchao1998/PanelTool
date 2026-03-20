#include "ScannerSerialReader.h"

#include <QDebug>

ScannerSerialReader::ScannerSerialReader(QSerialPort* serialPort, QObject *parent): QObject(parent), m_serialPort(serialPort)
{
    connect(m_serialPort, &QSerialPort::readyRead, this, &ScannerSerialReader::handleReadyRead);
    connect(m_serialPort, &QSerialPort::errorOccurred, this, [this](QSerialPort::SerialPortError error){
        if (error == QSerialPort::ResourceError)
            emit errorOccurred(error);
    });
}

void ScannerSerialReader::handleReadyRead()
{
    if (m_serialPort->bytesAvailable() > 0) {
        QByteArray data = m_serialPort->readAll();
        emit newDataAvailable(data);
    }
}


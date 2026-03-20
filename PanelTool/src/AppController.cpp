#include "AppController.h"
#include <QQmlContext>
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>
#include <QJsonArray>
#include <QDateTime>
#include <xlsxdocument.h>
#include <xlsxcellrange.h>
#include <xlsxchart.h>
#include <xlsxformat.h>
#include <QDir>
#include <QUrl>
#include <QByteArray>

#include "Log.h"
#include "crcLib.h"
#include "SettingsWrapper.h"
//struct AutoTestTask {
//    uint8_t     m_taskId;
//    uint8_t     m_serviceId;
//    uint8_t     m_cmdId;
//    std::function<bool(void)> m_func;
//};

bool compareFloats(float a, float b, float epsilon = 1e-5) {
    return std::abs(a - b) > epsilon;
}

const QString GLOBAL_CONSTANT_BUSY = QString("任务执行中...");
const QString GLOBAL_CONSTANT_BUSY_AUTOTEST = QString("自动化测试中...");
using namespace std;
QXLSX_USE_NAMESPACE

class MessageProcessor : public QRunnable {
public:
    MessageProcessor(QSharedPointer<Message> message, AppController* app) : m_message(message), m_app(app) {
        setAutoDelete(true);
    }
    void run() override {
        /// Process the message.
        /// Optional: Notyfy UI or other components ...
        if(m_message->head != MESSAGE_HEAD) return;
        uint32_t crc = crc32(m_message->payload, MESSAGE_PAYLOAD_MAX_SIZE);
        if(crc != m_message->crc){
            QString message = QString("crc failed message id [%1] service id[%2] cmd id[%3] ").arg( m_message->serialNum, m_message->serviceID).arg(m_message->cmdID);
            QMetaObject::invokeMethod(m_app, "handleMessage", Qt::QueuedConnection, Q_ARG(int, RequestResult::FAILED),  Q_ARG(QString, message));
            return;
            /// TODO requeset again.
        }
        QString msgCmdId = QString(" cmd id [%1]").arg(m_message->cmdID);
        QString msgInfo = QString("Get message id [%1] service id[%2]").arg(m_message->serialNum, m_message->serviceID) + msgCmdId;
        QMetaObject::invokeMethod(m_app, "handleMessage", Qt::QueuedConnection, Q_ARG(int, RequestResult::SUCCESS),  Q_ARG(QString, msgInfo ));

        QJsonObject jsonObj;
        try {
            if(m_message->payloadLength != 0) {
                QByteArray dataArray = QByteArray::fromRawData((char*)m_message->payload, m_message->payloadLength);
                QString jsonStr = QString::fromUtf8(dataArray);
                QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonStr.toUtf8());
                if(jsonDoc.isNull()){
                    QMetaObject::invokeMethod(m_app, "handleMessage", Qt::QueuedConnection, Q_ARG(int, RequestResult::FAILED),  Q_ARG(QString, "Json: create document failed ...in SERVICE_ID_COMMUNICATION_MANAGER"));
                    return;
                }
                jsonObj = jsonDoc.object();
            }
        } catch (const std::exception& e) {
            QString errorMsg = QString("Handle message [serverID:%1][cmdID:%2] error [%1]").arg(m_message->serviceID, m_message->cmdID).arg(e.what());
            QMetaObject::invokeMethod(m_app, "handleMessage", Qt::QueuedConnection, Q_ARG(int, RequestResult::FAILED),  Q_ARG(QString, errorMsg));
        }


        switch (static_cast<SingleBoardServiceID>(m_message->serviceID)) {
        case SingleBoardServiceID::SingleBoardTesting:
        {
            if (static_cast<SingleBoardTesting>(m_message->cmdID) == SingleBoardTesting::ElectricityTesting
                    && m_message->messageType == RESPONSE_TYPE) {
                QString result;
                if(jsonObj.contains("result"))
                    result = jsonObj["result"].toString();
                if(result.isEmpty()){
                    QMetaObject::invokeMethod(m_app, "handleMessage", Qt::QueuedConnection, Q_ARG(int, RequestResult::FAILED),  Q_ARG(QString, "[CMD_ID_BAKUP_BATTERY_CHARGE_TEST]Message result field is NULL"));
                    return;
                }
                if(result.contains("success")){
                    QString currentValue;
                    if(jsonObj.contains("state") && jsonObj["state"].toObject().contains("current_value"))
                        currentValue = jsonObj["state"].toObject().value("current_value").toString();
                    QMetaObject::invokeMethod(m_app, "handleElectricityTestingResult",
                                              Qt::QueuedConnection,
                                              Q_ARG(bool, true),
                                              Q_ARG(const QString &, currentValue));
                }else {
                    QMetaObject::invokeMethod(m_app, "handleElectricityTestingResult",
                                              Qt::QueuedConnection,
                                              Q_ARG(bool, false),
                                              Q_ARG(const QString &, ""));
                }
            } else if (static_cast<SingleBoardTesting>(m_message->cmdID) == SingleBoardTesting::VoltageTesting
                       && m_message->messageType == RESPONSE_TYPE) {
                QString result;
                if(jsonObj.contains("result"))
                    result = jsonObj["result"].toString();
                if(result.isEmpty()){
                    QMetaObject::invokeMethod(m_app, "handleMessage", Qt::QueuedConnection, Q_ARG(int, RequestResult::FAILED),  Q_ARG(QString, "[CMD_ID_BAKUP_BATTERY_CHARGE_TEST]Message result field is NULL"));
                    return;
                }
                if(result.contains("success")){
                    QString voltageValue;
                    QString voltageValue1;
                    if(jsonObj.contains("state") && jsonObj["state"].toObject().contains("voltage_value1"))
                        voltageValue = jsonObj["state"].toObject().value("voltage_value1").toString();
                    if(jsonObj.contains("state") && jsonObj["state"].toObject().contains("voltage_value2"))
                        voltageValue1 = jsonObj["state"].toObject().value("voltage_value2").toString();
                    QMetaObject::invokeMethod(m_app, "handleVoltageTestingResult",
                                              Qt::QueuedConnection,
                                              Q_ARG(bool, true),
                                              Q_ARG(const QString &, voltageValue),
                                              Q_ARG(const QString &, voltageValue1));
                }else {
                    QMetaObject::invokeMethod(m_app, "handleVoltageTestingResult",
                                              Qt::QueuedConnection,
                                              Q_ARG(bool, false),
                                              Q_ARG(const QString &, ""),
                                              Q_ARG(const QString &, ""));
                }
            } else if (static_cast<SingleBoardTesting>(m_message->cmdID) == SingleBoardTesting::IdleElectricityTesting
                       && m_message->messageType == RESPONSE_TYPE) {
                QString result;
                if(jsonObj.contains("result"))
                    result = jsonObj["result"].toString();
                if(result.isEmpty()){
                    QMetaObject::invokeMethod(m_app, "handleMessage", Qt::QueuedConnection, Q_ARG(int, RequestResult::FAILED),  Q_ARG(QString, "[CMD_ID_BAKUP_BATTERY_CHARGE_TEST]Message result field is NULL"));
                    return;
                }
                if(result.contains("success")){
                    QString currentValue;
                    if(jsonObj.contains("state") && jsonObj["state"].toObject().contains("current_value"))
                        currentValue = jsonObj["state"].toObject().value("current_value").toString();
                    QMetaObject::invokeMethod(m_app, "handleIdleElectricityTestingResult",
                                              Qt::QueuedConnection,
                                              Q_ARG(bool, true),
                                              Q_ARG(const QString &, currentValue));
                }else {
                    QMetaObject::invokeMethod(m_app, "handleIdleElectricityTestingResult",
                                              Qt::QueuedConnection,
                                              Q_ARG(bool, false),
                                              Q_ARG(const QString &, ""));
                }
            }
        }
        case SingleBoardServiceID::HardwareTesting:
        {
            if (static_cast<HardwareTesting>(m_message->cmdID) == HardwareTesting::EncoderSpinning
                    && m_message->messageType == NOTIFY_TYPE) {
                QString result;
                if(jsonObj.contains("result"))
                    result = jsonObj["result"].toString();
                if(result.isEmpty()){
                    QMetaObject::invokeMethod(m_app, "handleMessage", Qt::QueuedConnection, Q_ARG(int, RequestResult::FAILED),  Q_ARG(QString, "[CMD_ID_BAKUP_BATTERY_CHARGE_TEST]Message result field is NULL"));
                    return;
                }
                if(result.contains("success")){
                    QString type;
                    QString action;
                    QString errorMsg;
                    if(jsonObj.contains("state") && jsonObj["state"].toObject().contains("type"))
                        type = jsonObj["state"].toObject().value("type").toString();
                    if(jsonObj.contains("state") && jsonObj["state"].toObject().contains("action"))
                        action = jsonObj["state"].toObject().value("action").toString();
                    if(jsonObj.contains("msg") && jsonObj["msg"].toObject().contains("error_msg"))
                        errorMsg = jsonObj["msg"].toObject().value("error_msg").toString();
                    QMetaObject::invokeMethod(m_app, "handleEncoderSpinningResult",
                                              Qt::QueuedConnection,
                                              Q_ARG(bool, true),
                                              Q_ARG(const QString &, type),
                                              Q_ARG(const QString &, action),
                                              Q_ARG(const QString &, errorMsg));
                }else {
                    QString errorMsg;
                    if(jsonObj.contains("msg") && jsonObj["msg"].toObject().contains("error_msg"))
                        errorMsg = jsonObj["msg"].toObject().value("error_msg").toString();
                    QMetaObject::invokeMethod(m_app, "handleEncoderSpinningResult",
                                              Qt::QueuedConnection,
                                              Q_ARG(bool, false),
                                              Q_ARG(const QString &, ""),
                                              Q_ARG(const QString &, ""),
                                              Q_ARG(const QString &, errorMsg));
                }
            } else if (static_cast<HardwareTesting>(m_message->cmdID) == HardwareTesting::KeyboardTesting
                       && m_message->messageType == NOTIFY_TYPE) {
                QString result;
                if(jsonObj.contains("result"))
                    result = jsonObj["result"].toString();
                if(result.isEmpty()){
                    QMetaObject::invokeMethod(m_app, "handleMessage", Qt::QueuedConnection, Q_ARG(int, RequestResult::FAILED),  Q_ARG(QString, "[CMD_ID_BAKUP_BATTERY_CHARGE_TEST]Message result field is NULL"));
                    return;
                }
                if(result.contains("success")){
                    QString type;
                    QString action;
                    QString errorMsg;
                    qDebug() << "json obj: " << jsonObj;
                    if(jsonObj.contains("state") && jsonObj["state"].toObject().contains("type"))
                        type = jsonObj["state"].toObject().value("type").toString();
                    if(jsonObj.contains("state") && jsonObj["state"].toObject().contains("action"))
                        action = jsonObj["state"].toObject().value("action").toString();
                    if(jsonObj.contains("msg") && jsonObj["msg"].toObject().contains("error_msg"))
                        errorMsg = jsonObj["msg"].toObject().value("error_msg").toString();
                    QMetaObject::invokeMethod(m_app, "handleKeyboardTestingResult",
                                              Qt::QueuedConnection,
                                              Q_ARG(bool, true),
                                              Q_ARG(const QString &, type),
                                              Q_ARG(const QString &, action),
                                              Q_ARG(const QString &, errorMsg));
                }else {
                    QString errorMsg;
                    if(jsonObj.contains("msg") && jsonObj["msg"].toObject().contains("error_msg"))
                        errorMsg = jsonObj["msg"].toObject().value("error_msg").toString();
                    QMetaObject::invokeMethod(m_app, "handleKeyboardTestingResult",
                                              Qt::QueuedConnection,
                                              Q_ARG(bool, false),
                                              Q_ARG(const QString &, ""),
                                              Q_ARG(const QString &, ""),
                                              Q_ARG(const QString &, errorMsg));
                }
            }
            break;
        }
        default:
            break;
        }

        switch (static_cast<MultiScreenTestingServiceID>(m_message->serviceID)) {
        case MultiScreenTestingServiceID::MultiScreenTesting:
        {
            if (static_cast<MultiScreenTesting>(m_message->cmdID) == MultiScreenTesting::VoltageControl
                    && m_message->messageType == RESPONSE_TYPE) {
                QString result;
                if(jsonObj.contains("result"))
                    result = jsonObj["result"].toString();
                if(result.isEmpty()){
                    QMetaObject::invokeMethod(m_app, "handleMessage", Qt::QueuedConnection, Q_ARG(int, RequestResult::FAILED),  Q_ARG(QString, "[CMD_ID_BAKUP_BATTERY_CHARGE_TEST]Message result field is NULL"));
                    return;
                }
                if(result.contains("success")){
                    QString currentValue;
                    QString currentValue1;
                    QString currentValue2;
                    QString currentValue3;
                    if(jsonObj.contains("state") && jsonObj["state"].toObject().contains("voltage_value1"))
                        currentValue = jsonObj["state"].toObject().value("voltage_value1").toString();
                    if(jsonObj.contains("state") && jsonObj["state"].toObject().contains("voltage_value2"))
                        currentValue1 = jsonObj["state"].toObject().value("voltage_value2").toString();
                    if(jsonObj.contains("state") && jsonObj["state"].toObject().contains("voltage_value3"))
                        currentValue2 = jsonObj["state"].toObject().value("voltage_value3").toString();
                    if(jsonObj.contains("state") && jsonObj["state"].toObject().contains("voltage_value4"))
                        currentValue3 = jsonObj["state"].toObject().value("voltage_value4").toString();
                    QMetaObject::invokeMethod(m_app, "handleVoltageTestingResultForMultiScreen",
                                              Qt::QueuedConnection,
                                              Q_ARG(bool, true),
                                              Q_ARG(const QString &, currentValue),
                                              Q_ARG(const QString &, currentValue1),
                                              Q_ARG(const QString &, currentValue2),
                                              Q_ARG(const QString &, currentValue3));
                }else {
                    QMetaObject::invokeMethod(m_app, "handleVoltageTestingResultForMultiScreen",
                                              Qt::QueuedConnection,
                                              Q_ARG(bool, false),
                                              Q_ARG(const QString &, ""),
                                              Q_ARG(const QString &, ""),
                                              Q_ARG(const QString &, ""),
                                              Q_ARG(const QString &, ""));
                }
            }
        }
        default:
            break;
        }

        qDebug() << "m_message->serviceID: " << m_message->serviceID;
        qDebug() << "m_message->cmdID: " << m_message->cmdID;
        qDebug() << "m_message->messageType: " << m_message->messageType;
        switch (m_message->serviceID) {
        case SERVICE_ID_COMMUNICATION_MANAGER:
            try {
                if (m_message->cmdID == CMD_ID_HAND_SHAKE && m_message->messageType == RESPONSE_TYPE){
                    QString deviceID, sw , bootsv;
                    if(jsonObj.contains("deviceId"))
                        deviceID = jsonObj["deviceId"].toString();
                    if(jsonObj.contains("app_software_version"))
                        sw = jsonObj["app_software_version"].toString();
                    if(jsonObj.contains("boot_software_version"))
                        bootsv = jsonObj["boot_software_version"].toString();
                    QMetaObject::invokeMethod(m_app, "handleConnected", Qt::QueuedConnection, Q_ARG(int, RequestResult::SUCCESS), Q_ARG(QString, deviceID), Q_ARG(QString, sw), Q_ARG(QString, bootsv));
                } else if(m_message->cmdID == CMD_ID_HEART_BEAT && m_message->messageType == RESPONSE_TYPE) {

                    QMetaObject::invokeMethod(m_app, "handleHeartBeatCounter", Qt::QueuedConnection);
                }
            } catch (const std::exception& e) {
                QString errorMsg = QString("Handle message [serverID:%1][cmdID:%2] error [%1]").arg(m_message->serviceID, m_message->cmdID).arg(e.what());
                QMetaObject::invokeMethod(m_app, "handleMessage", Qt::QueuedConnection, Q_ARG(int, RequestResult::FAILED),  Q_ARG(QString, errorMsg));
            }

            break;
        case SERVICE_ID_OFFLINE_SETTING:
            if(m_message->cmdID == CMD_ID_SET_HW_TEST && m_message->messageType == RESPONSE_TYPE) {
                try {
                    QString result;
                    if(jsonObj.contains("result"))
                        result = jsonObj["result"].toString();
                    if(result.isEmpty()){
                        QMetaObject::invokeMethod(m_app, "handleMessage", Qt::QueuedConnection, Q_ARG(int, RequestResult::FAILED),  Q_ARG(QString, "[CMD_ID_SET_HW_TEST]Message result field is NULL"));
                        return;
                    }
                    if(result.contains("success")){
                        QString hw;
                        QString deviceId;
                        QString produceDate;
                        if(jsonObj.contains("state") && jsonObj["state"].toObject().contains("hardware_version"))
                            hw = jsonObj["state"].toObject().value("hardware_version").toString();
                        if(jsonObj.contains("state") && jsonObj["state"].toObject().contains("deviceId"))
                            deviceId = jsonObj["state"].toObject().value("deviceId").toString();
                        if(jsonObj.contains("state") && jsonObj["state"].toObject().contains("produce_date"))
                            produceDate = jsonObj["state"].toObject().value("produce_date").toString();
                        QMetaObject::invokeMethod(m_app, "handleHwSetting", Qt::QueuedConnection, Q_ARG(int, RequestResult::SUCCESS), Q_ARG(QString, hw
                            ), Q_ARG(QString, deviceId), Q_ARG(QString, produceDate));
                    }else {
                        QString error = UNKNOWN_MESSAGE;
                        if(jsonObj.contains("msg") && jsonObj["msg"].toObject().contains("error_msg"))
                            error = jsonObj["msg"].toObject().value("error_msg").toString();
                        QMetaObject::invokeMethod(m_app, "handleHwSetting", Qt::QueuedConnection, Q_ARG(int, RequestResult::FAILED), Q_ARG(QString, ""),
                         Q_ARG(QString, ""),  Q_ARG(QString, ""), Q_ARG(QString, error));
                    }
                } catch (const std::exception& e) {
                    QString errorMsg = QString("Handle message [serverID:%1][cmdID:%2] error [%1]").arg(m_message->serviceID, m_message->cmdID).arg(e.what());
                    QMetaObject::invokeMethod(m_app, "handleMessage", Qt::QueuedConnection, Q_ARG(int, RequestResult::FAILED),  Q_ARG(QString, errorMsg));
                }
            }
            break;
        case SERVICE_ID_CONTROL_MANAGE:
            if(m_message->cmdID == CMD_ID_EC20_GPIO3_LEVEL && m_message->messageType == RESPONSE_TYPE) {
                try {
                    QString result;
                    if(jsonObj.contains("result"))
                        result = jsonObj["result"].toString();
                    if(result.isEmpty()){
                        QMetaObject::invokeMethod(m_app, "handleMessage", Qt::QueuedConnection, Q_ARG(int, RequestResult::FAILED),  Q_ARG(QString, "[CMD_ID_SET_HW_TEST]Message result field is NULL"));
                        return;
                    }
                    if(result.contains("success")){
                        QMetaObject::invokeMethod(m_app, "handleEc20GPIO3DeviceResult", Qt::QueuedConnection, Q_ARG(int, RequestResult::SUCCESS));
                    }else {
                        QString error = UNKNOWN_MESSAGE;
                        if(jsonObj.contains("msg") && jsonObj["msg"].toObject().contains("error_msg"))
                            error = jsonObj["msg"].toObject().value("error_msg").toString();
                        QMetaObject::invokeMethod(m_app, "handleEc20GPIO3DeviceResult", Qt::QueuedConnection, Q_ARG(int, RequestResult::FAILED), Q_ARG(QString, error));
                    }
                } catch (const std::exception& e) {
                    QString errorMsg = QString("Handle message [serverID:%1][cmdID:%2] error [%1]").arg(m_message->serviceID, m_message->cmdID).arg(e.what());
                    QMetaObject::invokeMethod(m_app, "handleMessage", Qt::QueuedConnection, Q_ARG(int, RequestResult::FAILED),  Q_ARG(QString, errorMsg));
                }
            }
            break;
        case SERVICE_ID_FIXTURE_COMMUNICAT_MANAGER:
            try {
                    QString deviceID, sw , bootsv, hw, date;
                    if(jsonObj.contains("deviceId"))
                        deviceID = jsonObj["deviceId"].toString();
                    if(jsonObj.contains("app_software_version"))
                        sw = jsonObj["app_software_version"].toString();
                    if(jsonObj.contains("boot_software_version"))
                        bootsv = jsonObj["boot_software_version"].toString();
                    if(jsonObj.contains("hardware_version"))
                        hw = jsonObj["hardware_version"].toString();
                    if(jsonObj.contains("produce_date"))
                        date = jsonObj["produce_date"].toString();
                if (m_message->cmdID == CMD_ID_FIXTURE_HAND_SHAKE && m_message->messageType == RESPONSE_TYPE){
                    QMetaObject::invokeMethod(m_app, "handleFixtureConnected", Qt::QueuedConnection, Q_ARG(int, RequestResult::SUCCESS),
                    Q_ARG(QString,deviceID), Q_ARG(QString,sw), Q_ARG(QString, bootsv), Q_ARG(QString, hw), Q_ARG(QString, date));
                } else if(m_message->cmdID == CMD_ID_FIXTURE_HEART_BEAT && m_message->messageType == RESPONSE_TYPE) {

                    QMetaObject::invokeMethod(m_app, "handleFixtureHeartBeatCounter", Qt::QueuedConnection);
                }
            } catch (const std::exception& e) {
                QString errorMsg = QString("Handle message [serverID:%1][cmdID:%2] error [%1]").arg(m_message->serviceID, m_message->cmdID).arg(e.what());
                QMetaObject::invokeMethod(m_app, "handleMessage", Qt::QueuedConnection, Q_ARG(int, RequestResult::FAILED),  Q_ARG(QString, errorMsg));
            }

            break;
        default:
            break;
        }
    }
private:
    QSharedPointer<Message> m_message;
    AppController* m_app;
};

class MessageWorker : public QThread {
public:
    MessageWorker(AppController* app): m_appController(app){

    }
    void run() override {
        while (m_running) {
            if(m_appController && m_appController->checkThreadPoolIdle()) {
                QSharedPointer<Message> msg = m_appController->getMessage();
                if(msg)
                {
                    //QSharedPointer<MessageProcessor> process = QSharedPointer<MessageProcessor>::create(msg, m_appController);
                    MessageProcessor *process = new MessageProcessor(msg, m_appController);
                    if(process){
                        m_appController->starProcess(process);
                    }
                }
            }
            QThread::msleep(100);
        }
    }
    void stop(){
        m_running = false;
    }
private:
    bool m_running = true;
    AppController* m_appController;
};

AppController &AppController::getInstance()
{
    static AppController instance;
    return instance;
}

void AppController::initQMLEngineContext(QQmlEngine *engine)
{
    if (!engine) return;
    QQmlContext *rootContext = engine->rootContext();
    if (!rootContext) return;
    rootContext->setContextProperty("logModel", logModel());
    rootContext->setContextProperty("app", this);
    //SettingsWrapper *settings = new SettingsWrapper(this);
    m_appSettings = QSharedPointer<SettingsWrapper>::create(this);
    rootContext->setContextProperty("appSettings", m_appSettings.get());
    connect(this, &AppController::usedSeriesPortChanged, this, &AppController::handleUsedSeriesPortChanged);
    setTestMode(m_appSettings->getValue("testMode").toInt());
    qDebug() << "m_appSettings->getValue(autoTestKey).toBool(): " << m_appSettings->getValue("Settings/AutoTest").toBool();
    m_usedSeriesPort = m_appSettings->getValue("serialPort").toString();
    if (!m_usedSeriesPort.isEmpty())
        handleUsedSeriesPortChanged(m_usedSeriesPort);
    m_autoTestKey = m_appSettings->getValue("Settings/AutoTest").toBool();
}

bool AppController::connectServer(const QString &ip, const QString & port)
{
//    if(m_connectState == RequestResult::SUCCESS){
//        connectStateChanged(RequestResult::SUCCESS, m_scannerDeviceId, m_sw, m_scannerHw);
//        return true;
//    }
//    /// TODO:Check the IP and port.
//    if (ip.isEmpty()) {
//        appLog(QString("输入IP地址错误 ..."));
//        return false;
//    }
//    if(port.isEmpty()){
//        appLog(QString("输入端口号错误 ..."));
//        return false;
//    }
//    m_serverAddr = QHostAddress(ip);
//    m_serverIP = ip;
//    m_serverPort = port.toUInt();

//    if(m_connectState == RequestResult::TESTING) {
//        appLog(QString("任务执行中,请稍后再试 ..."));
//        return false;
//    }
//    appLog(QString("[提示]等待连接待测设备 ..."), LogColor::COLOR_TIPS);
//    m_connectState = RequestResult::TESTING;
//    requestConnect();
//    m_connectTimeOutCheck->start();
//    appLog("开启连接超时监测 ...");
//    appLog(QString("Start connection timeout listening ..."),LogColor::COLOR_INFO, false);

    return true;
}

bool AppController::connectFixtureServer(const QString &ip, const QString &port)
{
    if( m_fixtureConnectState == RequestResult::SUCCESS) {
        fixtureConnectStateChanged(RequestResult::SUCCESS);
        return true;
    }
    /// TODO:Check the IP and port.
    if (ip.isEmpty()) {
        appLog(QString("输入IP地址错误 ..."));
        return false;
    }
    if(port.isEmpty()){
        appLog(QString("输入端口号错误 ..."));
        return false;
    }
    m_fixtureServerIP = ip;
    m_fixtureServerPort = port.toUInt();
    m_fixtureServerAddr = QHostAddress(ip);
    if(m_fixtureConnectState == RequestResult::TESTING) {
        appLog(QString("任务执行中,请稍后再试 ..."));
        return false;
    }
    appLog(QString("[提示]等待连接夹具设备 ..."), LogColor::COLOR_TIPS);
    m_fixtureConnectState = RequestResult::TESTING;
    requestFixtureConnect();
    return true;
}

bool AppController::disConnectServer()
{
    if(m_connectState == RequestResult::SUCCESS) {
        if(checkExistTaskRunning()){
            appLog(QString("任务进行中,禁止断开!!!请稍后再试! ..."), LogColor::COLOR_WARNING);
            return false;
        }
        appLog(QString("连接已断开..."), LogColor::COLOR_WARNING);
        setConnectState(RequestResult::FAILED);
    }
    return true;
}

bool AppController::accAwakenTest()
{
    //std::lock_guard<std::mutex> lk(m_autoTestMutex);
    if(!checkSingleTest())return false;
    if(!checkConnect()){
        emit accAwakenTestStateChanged(RequestResult::DISCONNECT);
        return false;
    }
    if(checkExistTaskRunning()){
        if(m_autoTestState == RequestResult::TESTING) {
            appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
        }else {
            appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
        }
        return false;
    }
    m_bAccAwakenTesting = true;
    requestAccAwaken(TEST_STEP_01);
    setAccAwakenTestState(RequestResult::TESTING);
    return true;
}

bool AppController::msgAwakenTest()
{
    //std::lock_guard<std::mutex> lk(m_autoTestMutex);
    if(!checkSingleTest())return false;
    if(!checkConnect()){
        emit msgAwakenTestStateChanged(RequestResult::DISCONNECT);
        return false;
    }
    if(checkExistTaskRunning()){
        if(m_autoTestState == RequestResult::TESTING) {
            appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
        }else {
            appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
        }
        return false;
    }
    m_bMsgAwakenTesting = true;
    requestMsgAwaken(TEST_STEP_01);
    setMsgAwakenTestState(RequestResult::TESTING);
    return true;
}

bool AppController::connect4GG9XTest()
{
    //std::lock_guard<std::mutex> lk(m_autoTestMutex);
    return true;
}

bool AppController::usbNetworkTest()
{
    //std::lock_guard<std::mutex> lk(m_autoTestMutex);
    if(!checkSingleTest())return false;
    if(!checkConnect()){
        emit usbNetWorkTestStateChanged(RequestResult::DISCONNECT);
        return false;
    }
    if(checkExistTaskRunning()){
        if(m_autoTestState == RequestResult::TESTING) {
            appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
        }else {
            appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
        }
        return false;
    }
    requestUsbNetwork();
    setUsbNetWorkTestState(RequestResult::TESTING);
    return true;
}

bool AppController::sdCardTest()
{
    //std::lock_guard<std::mutex> lk(m_autoTestMutex);
    return true;
}

bool AppController::hsmEncryptionTest()
{
    //std::lock_guard<std::mutex> lk(m_autoTestMutex);
    if(!checkSingleTest())return false;
    if(!checkConnect()){
        emit hsmEncryptionTestStateChanged(RequestResult::DISCONNECT);
        return false;
    }
    if(checkExistTaskRunning()){
        if(m_autoTestState == RequestResult::TESTING) {
            appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
        }else {
            appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
        }
        return false;
    }
    requestHsmEncryption();
    setHsmEncryptionTestState(RequestResult::TESTING);

    return true;
}

bool AppController::hwSettingTest(const QString &hw, const QString &deviceID, const QString &date)
{
    //std::lock_guard<std::mutex> lk(m_autoTestMutex);
    if(!checkSingleTest())return false;
//    if(!checkConnect()){
//        emit hwSettingTestStateChanged(RequestResult::DISCONNECT, hw, deviceID, date);
//        return false;
//    }
    if(checkExistTaskRunning()){
        if(m_autoTestState == RequestResult::TESTING) {
            appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
        }else {
            appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
        }
        return false;
    }

    setHwSettingTestState(RequestResult::TESTING);
    requestSetHw(hw, deviceID, date);
    return true;
}

bool AppController::editDateSettingTest(const QString &date)
{
    if(!checkConnect()){
        //setEditDateSettingTestState(RequestResult::DISCONNECT);
        return false;
    }
    if(checkExistTaskRunning()){
        if(m_autoTestState == RequestResult::TESTING) {
            appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
        }else {
            appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
        }
        return false;
    }

    m_editDateJudge = true;
    setEditDateSettingTestState(RequestResult::TESTING);
    requestSetHw("","", date);
    return true;
}

bool AppController::deviceIdSettingTest(const QString& deviceId)
{
    //std::lock_guard<std::mutex> lk(m_autoTestMutex);
//    if(!checkSingleTest())return false;
//    if(!checkConnect()){
//        emit deviceIdSettingTestStateChanged(RequestResult::DISCONNECT, deviceId);
//        return false;
//    }
//    if(checkExistTaskRunning()){
//        if(m_autoTestState == RequestResult::TESTING) {
//            appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
//        }else {
//            appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
//        }
//        return false;
//    }
//    setDeviceIdSettingTestState(RequestResult::TESTING);
//    requestSetDeviceId(deviceId);
//    return true;
    return true;
}

bool AppController::exportReport(const QString &savePath)
{

    if(m_exportWorker->isRunning()){
        appLog(QString("The export task is running..."), LogColor::COLOR_WARNING);
        return false;
    }

    if(savePath.isEmpty()) return false;
    QDateTime dateTime = QDateTime::currentDateTime();
    QDir folderDir = savePath;

    // 检查文件夹是否存在
    if (!folderDir.exists()) {
        // 文件夹不存在，尝试创建
        if (folderDir.mkpath(".")) {
            appLog(QString("文件夹已创建：%1").arg(folderDir.path()), LogColor::COLOR_INFO, false);
        } else {
            appLog(QString("无法已创建：%1").arg(folderDir.path()), LogColor::COLOR_INFO, false);
        }
    } else {
        appLog(QString("文件夹已创建：%1").arg(folderDir.path()), LogColor::COLOR_INFO, false);
    }
    m_reportDir = folderDir.path();
    if (testMode() == 0) {
        m_reportPath = folderDir.filePath( dateTime.toString("面板单板测试报告_yyyyMMdd_hhmmss") + QString("_%1").arg(m_scannerDeviceId));
    } else if (testMode() == 1) {
        m_reportPath = folderDir.filePath( dateTime.toString("面板装配测试报告_yyyyMMdd_hhmmss") + QString("_%1").arg(m_scannerDeviceId));
    } else if (testMode() == 2) {
        m_reportPath = folderDir.filePath( dateTime.toString("双联屏'IVI'测试报告_yyyyMMdd_hhmmss") + QString("_%1").arg(m_scannerDeviceId));
    } else if (testMode() == 3) {
        m_reportPath = folderDir.filePath( dateTime.toString("双联屏'ICM'测试报告_yyyyMMdd_hhmmss") + QString("_%1").arg(m_scannerDeviceId));
    }

    m_reportPath.replace("\\", "/");

    m_exportWorker->start();
    appLog(QString("开始导出报告 ..."), LogColor::COLOR_INFO);
    appLog(QString("开始导出日志 ..."), LogColor::COLOR_INFO);
    return true;
}

// bool AppController::canNetworkTest()
// {
//     if(!checkSingleTest())return false;
//     if(!checkConnect()){
//         emit canTestStateChanged(RequestResult::DISCONNECT);
//         return false;
//     }
//     if(checkExistTaskRunning()){
//         if(m_autoTestState == RequestResult::TESTING) {
//             appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
//         }else {
//             appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
//         }
//         return false;
//     }
//     setCanTestState(RequestResult::TESTING);
//     requestCanFixture("true");


//     return true;
// }

bool AppController::searchSatelliteTest()
{
    if(!checkSingleTest())return false;
    if(!checkConnect()){
        emit searchSatelliteTestStateChanged(RequestResult::DISCONNECT);
        return false;
    }
    if(checkExistTaskRunning()){
        if(m_autoTestState == RequestResult::TESTING) {
            appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
        }else {
            appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
        }
        return false;
    }
    requestSearchSatellite();
    return true;
}

bool AppController::highLevelTest()
{
    if(!checkSingleTest())return false;
    if(!checkConnect()){
        emit highLevelStateChanged(RequestResult::DISCONNECT);
        return false;
    }
    if(checkExistTaskRunning()){
        if(m_autoTestState == RequestResult::TESTING) {
            appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
        }else {
            appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
        }
        return false;
    }
    requestHighLevel();
    setHighLevelState(RequestResult::TESTING);
    return true;
}

bool AppController::lowLevelTest()
{
    if(!checkSingleTest())return false;
    if(!checkConnect()){
        emit lowLevelStateChanged(RequestResult::DISCONNECT);
        return false;
    }
    if(checkExistTaskRunning()){
        if(m_autoTestState == RequestResult::TESTING) {
            appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
        }else {
            appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
        }
        return false;
    }
    requestLowLevel();
    setLowLevelState(RequestResult::TESTING);
    return true;
}

bool AppController::antennaOpenTest()
{
    if(!checkSingleTest())return false;
    if(!checkConnect()){
        emit antennaConnectStateChanged(RequestResult::DISCONNECT);
        return false;
    }
    if(checkExistTaskRunning()){
        if(m_autoTestState == RequestResult::TESTING) {
            appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
        }else {
            appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
        }
        return false;
    }
    requestAntennaOpen();
    setAntennaOpenState(RequestResult::TESTING);
    return true;
}

bool AppController::batteryChargeTest()
{
    if(!checkSingleTest())return false;
    if(!checkConnect()){
        emit batteryChargeTestStateChanged(RequestResult::DISCONNECT);
        return false;
    }
    if(checkExistTaskRunning()){
        if(m_autoTestState == RequestResult::TESTING) {
            appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
        }else {
            appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
        }
        return false;
    }
    requestBatteryCharge();
    setBatteryChargeTestState(RequestResult::TESTING);
    return true;
}

bool AppController::singleTestCheck(const QString& pwd)
{
    if(pwd == SINGLE_TEST_PASS_WORD){
        setSingleTest(true);
        return true;
    }else {
        setSingleTest(false);
        return false;
    }
}

bool AppController::autoTest()
{
//    if(m_autoTestService->isRunning())
//        return true;
   if(!checkConnect()) {
       emit autoTestStateChanged(RequestResult::FAILED);
       return false;
   }
    if(checkExistTaskRunning()){
        if(m_autoTestState == RequestResult::TESTING) {
            appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
        }else {
            appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
        }
        return false;
    }
    resetAllTestState();
    setAutoTestState(RequestResult::TESTING);
    if(testMode() != 1)
    {
        if (m_scannerHw == "未知" || m_scannerDeviceId == "未知" || m_manufactureDate == "未知") {
            setAutoTestState(RequestResult::UNKNOWN);
            return true;
        }
    }

//    hwSettingTest(m_scannerHw);
    if (testMode() == 0) {
        buildSingleBoardTestingExecutionChain();
        hwSettingTest(m_scannerHw, m_scannerDeviceId, "");
    } else if (testMode() == 1) {
        buildPanelAssemblingTestExecutionChain();
        keyboardTesting();
    } else if (testMode() == 2) {
        buildIviBoardTestExecutionChain();
        voltageTesting();
    } else if (testMode() == 3) {
        buildIcmBoardTestExecutionChain();
        voltageTesting();
    }

    return true;
}

bool AppController::electricityTesting()
{
    if(!checkSingleTest())return false;
    if(!checkConnect()) {
        return false;
    }
    if(checkExistTaskRunning()){
        if(m_autoTestState == RequestResult::TESTING) {
            appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
        }else {
            appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
        }
        return false;
    }
//    requestElectricityTesting();
    setElectricityTestingState(RequestResult::TESTING);
    return true;
}

bool AppController::voltageTesting()
{
    if(!checkSingleTest())return false;
    if(!checkConnect()) {
        return false;
    }
    if(checkExistTaskRunning()){
        if(m_autoTestState == RequestResult::TESTING) {
            appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
        }else {
            appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
        }
        return false;
    }
    requestVoltageTesting();
    setVoltageTestingState(RequestResult::TESTING);
    return true;
}

bool AppController::idleElectricityTesting()
{
    if(!checkSingleTest())return false;
    if(!checkConnect()) {
        return false;
    }
    if(checkExistTaskRunning()){
        if(m_autoTestState == RequestResult::TESTING) {
            appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
        }else {
            appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
        }
        return false;
    }
//    requestIdleElectricityTesting();
    setIdleElectricityTestingState(RequestResult::TESTING);
    return true;
}

bool AppController::keyboardTesting()
{
    if(!checkSingleTest())return false;
    if(!checkConnect()) {
        return false;
    }
    if(checkExistTaskRunning()){
        if(m_autoTestState == RequestResult::TESTING) {
            appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
        }else {
            appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
        }
        return false;
    }
    requestKeyboardTesting();
    requestEncoderSpinning();
    setKeyboardTestingState(RequestResult::TESTING);
    setEncoderSpinningState(RequestResult::TESTING);
    return true;
}

bool AppController::keyboardLightnessTesting(const QString &buttonBacklight, const QString &action)
{
    if(!checkSingleTest())return false;
    if(!checkConnect()) {
        return false;
    }
    if(checkExistTaskRunning()){
        if(m_autoTestState == RequestResult::TESTING) {
            appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
        }else {
            appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
        }
        return false;
    }
    requestKeyboardLightnessTesting(buttonBacklight, action);
    if (action == "on") {
        setKeyboardLightnessTestingState(RequestResult::TESTING);
    }

    return true;
}

bool AppController::workingIndicatorTesting(const QString &buttonBacklight, const QString &action)
{
    if(!checkSingleTest())return false;
    if(!checkConnect()) {
        return false;
    }
    if(checkExistTaskRunning()){
        if(m_autoTestState == RequestResult::TESTING) {
            appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
        }else {
            appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
        }
        return false;
    }
    requestWorkingIndicatorTesting(buttonBacklight, action);
    if (action == "on") {
        setWorkingIndicatorTestingState(RequestResult::TESTING);
    }

    return true;
}

bool AppController::hazardLightTesting(const QString &action)
{
    if(!checkSingleTest())return false;
    if(!checkConnect()) {
        return false;
    }
    if(checkExistTaskRunning()){
        if(m_autoTestState == RequestResult::TESTING) {
            appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
        }else {
            appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
        }
        return false;
    }
    requestHazardLightTesting(action);
    if (action == "on") {
        setHazardLightTestingState(RequestResult::TESTING);
    }

    return true;
}

bool AppController::usbCommunicationTesting()
{
    if(!checkSingleTest())return false;
    if(!checkConnect()) {
        return false;
    }
    if(checkExistTaskRunning()){
        if(m_autoTestState == RequestResult::TESTING) {
            appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
        }else {
            appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
        }
        return false;
    }
    setUsbCommunicationTestingState(RequestResult::TESTING);
    return true;
}

bool AppController::typeAChargeTesting()
{
    if(!checkSingleTest())return false;
    if(!checkConnect()) {
        return false;
    }
    if(checkExistTaskRunning()){
        if(m_autoTestState == RequestResult::TESTING) {
            appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
        }else {
            appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
        }
        return false;
    }
    setTypeAChargeTestingState(RequestResult::TESTING);
    return true;
}

bool AppController::typeCChargeTesting()
{
    if(!checkSingleTest())return false;
    if(!checkConnect()) {
        return false;
    }
    if(checkExistTaskRunning()){
        if(m_autoTestState == RequestResult::TESTING) {
            appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
        }else {
            appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
        }
        return false;
    }
    setTypeCChargeTestingState(RequestResult::TESTING);
    return true;
}

bool AppController::tfCardCommunicationTesting()
{
    if(!checkSingleTest())return false;
    if(!checkConnect()) {
        return false;
    }
    if(checkExistTaskRunning()){
        if(m_autoTestState == RequestResult::TESTING) {
            appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
        }else {
            appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
        }
        return false;
    }
    setTfCardCommunicationTestingState(RequestResult::TESTING);
    return true;
}

bool AppController::apprearanceTest()
{
    if(!checkSingleTest())return false;
    if(!checkConnect()) {
        return false;
    }
    if(checkExistTaskRunning()){
        if(m_autoTestState == RequestResult::TESTING) {
            appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
        }else {
            appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
        }
        return false;
    }
    setApprearanceTesting(RequestResult::TESTING);
    return true;
}

bool AppController::buttonIntegrityChckingTest()
{
    if(!checkSingleTest())return false;
    if(!checkConnect()) {
        return false;
    }
    if(checkExistTaskRunning()){
        if(m_autoTestState == RequestResult::TESTING) {
            appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
        }else {
            appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
        }
        return false;
    }
    setButtonIntegrityChcking(RequestResult::TESTING);
    return true;
}

bool AppController::osdTest()
{
    if(!checkSingleTest())return false;
    if(!checkConnect()) {
        return false;
    }
    if(checkExistTaskRunning()){
        if(m_autoTestState == RequestResult::TESTING) {
            appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
        }else {
            appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
        }
        return false;
    }
    setOsdTestState(RequestResult::TESTING);
    return true;
}

bool AppController::screenBacklightTest()
{
    if(!checkSingleTest())return false;
    if(!checkConnect()) {
        return false;
    }
    if(checkExistTaskRunning()){
        if(m_autoTestState == RequestResult::TESTING) {
            appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
        }else {
            appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
        }
        return false;
    }
    setScreenBacklightTestState(RequestResult::TESTING);
    return true;
}

bool AppController::touchScreenTest()
{
    if(!checkSingleTest())return false;
    if(!checkConnect()) {
        return false;
    }
    if(checkExistTaskRunning()){
        if(m_autoTestState == RequestResult::TESTING) {
            appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
        }else {
            appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
        }
        return false;
    }
    setTouchScreenTestState(RequestResult::TESTING);
    return true;
}

bool AppController::hornTest()
{
    if(!checkSingleTest())return false;
    if(!checkConnect()) {
        return false;
    }
    if(checkExistTaskRunning()){
        if(m_autoTestState == RequestResult::TESTING) {
            appLog(GLOBAL_CONSTANT_BUSY_AUTOTEST, LogColor::COLOR_WARNING);
        }else {
            appLog(GLOBAL_CONSTANT_BUSY, LogColor::COLOR_WARNING);
        }
        return false;
    }
    setHornTestState(RequestResult::TESTING);
    return true;
}

bool AppController::checkAutoTestIsSuccess()
{
    //if(m_autoTestState == RequestResult::TESTING) return true;
    if( m_hwSettingState == RequestResult::FAILED ||
        m_electricityTestingState == RequestResult::FAILED ||
        m_voltageTestingState  == RequestResult::FAILED ||
        m_idleElectricityTestingState  == RequestResult::FAILED ||
        m_encoderSpinningState == RequestResult::FAILED ||
        m_keyboardTestingState == RequestResult::FAILED ||
        m_keyboardLightnessTestingState == RequestResult::FAILED ||
        m_workingIndicatorTestingState  == RequestResult::FAILED ||
        m_usbCommunicationTestingState  == RequestResult::FAILED ||
        m_hazardLightTestingState == RequestResult::FAILED ||
        m_typeAChargeTestingState == RequestResult::FAILED ||
        m_typeCChargeTestingState == RequestResult::FAILED ||
        m_tfCardCommunicationTestingState == RequestResult::FAILED ||
        m_apprearanceTesting == RequestResult::FAILED ||
        m_buttonIntegrityChcking == RequestResult::FAILED ||
        m_osdTestState == RequestResult::FAILED ||
        m_screenBacklightTestState == RequestResult::FAILED ||
        m_touchScreenTestState == RequestResult::FAILED ||
        m_hornTestState == RequestResult::FAILED
        ) {
        return false;
    }
    return true;
}


QString AppController::appVersion()
{
    return m_version;
}

int AppController::fixtureConnectState()
{
    return m_fixtureConnectState;
}

int AppController::connectState()
{
    return m_connectState;
}

int AppController::powerOn()
{
    return m_powerOnState;
}

int AppController::accAwakenTestState()
{
    return m_accAwakenState;
}

int AppController::msgAwakenTestState()
{
    return m_msgAwakenState;
}

int AppController::connect4GG9XTestState()
{
    return m_connect4GG9xState;
}

int AppController::usbNetWorkTestState()
{
    return m_usbNetWorkState;
}

int AppController::wifiTestState()
{
    return m_wifiState;
}

int AppController::sdCardTestState()
{
    return m_sdCardState;
}

int AppController::hsmEncryptionTestState()
{
    return m_hsmEncryptionState;
}

int AppController::hwSettingTestState()
{
    return m_hwSettingState;
}

int AppController::editDateSettingTestState()
{
    return m_editDateSettingState;
}

int AppController::deviceIdSettingTestState()
{
    return m_deviceIdSettingState;
}

bool AppController::exportState()
{
    return m_exportState;
}

int AppController::canTestState()
{
    return m_canNetworkState;
}

int AppController::t1TestState()
{
    return m_t1NetworkState;
}

int AppController::dialTestState()
{
    return m_dialNetworkState;
}

int AppController::searchSatelliteTestState()
{
    return m_searchSatelliteTestState;
}

int AppController::highLevelState()
{
    return m_highTestState;
}

int AppController::lowLevelState()
{
    return m_lowTestState;
}

int AppController::antennaOpenState()
{
    return m_antennaOpenTestState;
}


int AppController::batteryChargeTestState()
{
    return m_batteryChargeTestState;
}

bool AppController::singleTest()
{
    return m_bSingleTest;
}

int AppController::autoTestState()
{
    return m_autoTestState;
}

QString AppController::scannerDeviceId()
{
    return m_scannerDeviceId;
}

QString AppController::scannerHw()
{
    return m_scannerHw;
}

QString AppController::manufactureDate()
{
    return m_manufactureDate;
}

void AppController::setScannerHw(const QString &hw)
{
    m_scannerHw = hw;
    emit scannerHwChanged(hw);
}

void AppController::setScannerDeviceId(const QString &deviceId)
{
    m_scannerDeviceId = deviceId;
    emit scannerDeviceIdChanged(deviceId);
}

void AppController::setManufactureDate(const QString &date)
{
    m_manufactureDate = date;
    emit manufactureDateChanged(date);
}

void AppController::setAppVersion(const QString &version)
{
    m_version = version;
    emit appVersionChanged(version);
}

void AppController::setFixtureConnectState(int state, const QString &deviceID, const QString &appVersion, const QString &bootVersion, const QString &hardwareVersion, const QString &produceDate)
{
    appLog(QString("setFixtureConnectState : state: %1").arg(state),LogColor::COLOR_INFO, false);
    if(state != m_fixtureConnectState)
    {
        m_fixtureConnectState = state;
        if(m_fixtureConnectState == RequestResult::SUCCESS){
            appLog(QString("[提示]夹具设备连接成功! ..."), LogColor::COLOR_SUCCESS);
        }else if( m_fixtureConnectState == RequestResult::TIMEOUT){
            appLog(QString("[提示]夹具设备连接超时..."), LogColor::COLOR_TIPS);
        }else if( m_connectState == RequestResult::FAILED){
            appLog(QString("[提示]夹具设备连接失败..."), LogColor::COLOR_TIPS);
        }else if( m_connectState == RequestResult::TESTING) {
            appLog(QString("[提示]夹具设备连接中..."), LogColor::COLOR_TIPS);
        }
        m_sw = appVersion;
        m_scannerHw = hardwareVersion;
        m_scannerDeviceId = deviceID;
        emit fixtureConnectStateChanged(state, deviceID, appVersion, bootVersion, hardwareVersion, produceDate);
    }

}

void AppController::setConnectState(int state, const QString& deviceID, const QString & sw, const QString & hw )
{
    m_scannerDeviceId = deviceID;
    m_sw = sw;
    m_scannerHw = hw;
    appLog(QString("setConnectState : state: %1,  deviceID:%2, sw:%3, hw:%4").arg(state).arg(deviceID, sw, hw),LogColor::COLOR_INFO, false);
    if(state != m_connectState)
    {
        m_connectState = state;
        if(m_connectState == RequestResult::SUCCESS){
            appLog(QString("[提示]待测设备连接成功! ..."), LogColor::COLOR_SUCCESS);
        }else if( m_connectState == RequestResult::TIMEOUT){
            appLog(QString("[提示]待测设备连接超时..."), LogColor::COLOR_TIPS);
        }else if( m_connectState == RequestResult::FAILED){
            appLog(QString("[提示]待测设备连接失败..."), LogColor::COLOR_TIPS);
        }else if( m_connectState == RequestResult::TESTING) {
            appLog(QString("[提示]待测设备连接中..."), LogColor::COLOR_TIPS);
        }
        emit connectStateChanged(state, deviceID, sw, hw);
    }
}


void AppController::setAccAwakenTestState(int state,  const QString& mcuAcc,  const QString& mcuOn, const QString &g9x, const QString &ec20, const QString &mcu, const QString &g9xError, const QString &ec20Error, const QString &mcuError)
{
    m_taskTimeoutCounter = 0;
    m_accAwakenState = state;
    emit accAwakenTestStateChanged(state);
    if(state == RequestResult::SUCCESS) {
        appLog(QString("[测试项]ACC/ING唤醒测试通过 ... [MCU_ACC:%1] [MCU_ON:%2] [G9X:%3] [EC20:%4] [MCU:%5]").arg(mcuAcc, mcuOn, g9x, ec20, mcu), LogColor::COLOR_SUCCESS, true);
    }else if(state == RequestResult::FAILED) {
        appLog(QString("[测试项]ACC/ING唤醒测试失败 ...[MCU_ACC:%1] [MCU_ON:%2] [G9X:%3 error:%4] [EC20:%5 error:%6] [MCU:%7 error:%8]").arg(mcuAcc, mcuOn, g9x, g9xError).arg(ec20, ec20Error).arg(mcu, mcuError), LogColor::COLOR_FAILED, true);
    } else if(state == RequestResult::TESTING){
        appLog(QString("[测试项]启动ACC/ING唤醒测试 ..."), LogColor::COLOR_TEST);
    }else if(state == RequestResult::TIMEOUT){
        appLog(QString("[测试项]ACC/ING唤醒测试超时执行超时失败,请检查设备或网络连接 ..."), LogColor::COLOR_FAILED);
    }

}

void AppController::setMsgAwakenTestState(int state,  const QString& mcuAcc,  const QString& mcuOn, const QString &g9x, const QString &ec20, const QString &mcu, const QString &g9xError, const QString &ec20Error, const QString &mcuError)
{
    m_taskTimeoutCounter = 0;
    m_msgAwakenState = state;
    emit msgAwakenTestStateChanged(state);
    if(state == RequestResult::SUCCESS) {
        appLog(QString("[测试项]短信唤醒测试通过 ... [MCU_ACC:%1] [MCU_ON:%2] [G9X:%3] [EC20:%4] [MCU:%5]").arg(mcuAcc, mcuOn, g9x, ec20, mcu), LogColor::COLOR_SUCCESS, true);
    }else if (state == RequestResult::FAILED) {
        appLog(QString("[测试项]短信唤醒测试失败 ...[MCU_ACC:%1] [MCU_ON:%2] [G9X:%3 error:%4] [EC20:%5 error:%6] [MCU:%7 error:%8]").arg(mcuAcc, mcuOn, g9x, g9xError).arg(ec20, ec20Error).arg(mcu, mcuError), LogColor::COLOR_FAILED, true);
    } else if(state == RequestResult::TESTING) {
        appLog(QString("[测试项]启动短信唤醒测试 ..."), LogColor::COLOR_TEST);
    }else if(state == RequestResult::TIMEOUT) {
        appLog(QString("[测试项]短信唤醒超时执行超时失败,请检查设备或网络连接 ..."), LogColor::COLOR_FAILED);
    }

}

void AppController::setUsbNetWorkTestState(int state, const QString& error)
{
    m_taskTimeoutCounter = 0;
    m_usbNetWorkState = state;
    emit usbNetWorkTestStateChanged(state);

    if(state == RequestResult::SUCCESS) {
        appLog(QString("[测试项]USB网卡测试通过 ..."), LogColor::COLOR_SUCCESS, true);
    }else if (state == RequestResult::FAILED){
        appLog(QString("[测试项]USB网卡测试失败 ...[Error:%1]").arg(error), LogColor::COLOR_FAILED, true);
    } else if(state == RequestResult::TESTING) {
        appLog(QString("[测试项]启动USB网卡测试 ..."), LogColor::COLOR_TEST);
    }else if(state == RequestResult::TIMEOUT) {
        appLog(QString("[测试项]USB网卡测试执行超时失败,请检查设备或网络连接 ..."), LogColor::COLOR_FAILED);
    }

    if(m_autoTestState == RequestResult::TESTING){
        if(state == RequestResult::SUCCESS || m_appSettings->getAutoTest()) {
            sdCardTest();
        }else if((state == RequestResult::FAILED || state == RequestResult::TIMEOUT)&& !m_appSettings->getAutoTest()){
            setAutoTestState(RequestResult::FAILED);
        }
    }

}

void AppController::setHsmEncryptionTestState(int state, const QString& chipId , const QString& error)
{
    m_taskTimeoutCounter = 0;
    m_hsmEncryptionState = state;
    emit hsmEncryptionTestStateChanged(state);
    if(state == RequestResult::SUCCESS) {
        appLog(QString("[测试项]HSM加密测试通过 ...[ID:%1]").arg(chipId), LogColor::COLOR_SUCCESS, true);
    } else if (state == RequestResult::FAILED) {
        appLog(QString("[测试项]HSM加密测试失败 ...[ID:%1][Error:%2]").arg(chipId).arg(error), LogColor::COLOR_FAILED, true);
    } else if(state == RequestResult::TESTING) {
        appLog(QString("[测试项]启动HSM加密测试 ..."), LogColor::COLOR_TEST);
    }else if(state == RequestResult::TIMEOUT) {
        appLog(QString("[测试项]HSM加密测试执行超时失败,请检查设备或网络连接 ..."), LogColor::COLOR_FAILED);
    }

}

void AppController::setHwSettingTestState(int state, const QString &hw, const QString &deviceID, const QString &date, const QString& error )
{
    m_taskTimeoutCounter = 0;
    m_hwSettingState = state;

    emit hwSettingTestStateChanged(state, hw, deviceID, date);
    if(state == RequestResult::SUCCESS) {
        appLog(QString("[测试项]设置硬件版本号测试通过 ..."), LogColor::COLOR_SUCCESS, true);
    } else if (state == RequestResult::FAILED){
        appLog(QString("[测试项]设置硬件版本号测试失败 ... [Error:%1]").arg(error), LogColor::COLOR_FAILED, true);
    } else if(state == RequestResult::TESTING) {
        appLog(QString("[测试项]启动设置硬件版本号测试 ..."), LogColor::COLOR_TEST);
    } else if(state == RequestResult::TIMEOUT) {
        appLog(QString("[测试项]设置硬件版本号测试执行超时失败,请检查设备或网络连接 ..."), LogColor::COLOR_FAILED);
    }

    if(m_autoTestState == RequestResult::TESTING){
        if(state == RequestResult::SUCCESS || m_appSettings->getAutoTest()) {
            deviceIdSettingTest(m_scannerDeviceId);
        }else if((state == RequestResult::FAILED || state == RequestResult::TIMEOUT)&& !m_appSettings->getAutoTest()){
            setAutoTestState(RequestResult::FAILED);
        }
    }
}

void AppController::setEditDateSettingTestState(int state, const QString &hw, const QString &deviceID, const QString &date, const QString& error )
{
    m_taskTimeoutCounter = 0;
    m_editDateSettingState = state;

    emit editDateSettingTestStateChanged(state, hw, deviceID, date);
    if(state == RequestResult::SUCCESS) {
        appLog(QString("[测试项]设置生产日期测试通过 ..."), LogColor::COLOR_SUCCESS, true);
    } else if (state == RequestResult::FAILED){
        appLog(QString("[测试项]设置生产日期测试失败 ... [Error:%1]").arg(error), LogColor::COLOR_FAILED, true);
    } else if(state == RequestResult::TESTING) {
        appLog(QString("[测试项]启动设置生产日期测试 ..."), LogColor::COLOR_TEST);
    } else if(state == RequestResult::TIMEOUT) {
        appLog(QString("[测试项]设置生产日期测试执行超时失败,请检查设备或网络连接 ..."), LogColor::COLOR_FAILED);
    }
}

void AppController::setExportState(bool state)
{
    m_exportState = state;
    emit exportStateChanged(state, m_reportPath);
}

void AppController::setCanTestState(int state, const QString& can1, const QString& can2, const QString& can3, const QString& can4, const QString& can5, const QString& can6, const QString& error){
    m_taskTimeoutCounter = 0;
    m_canNetworkState = state;
    emit canTestStateChanged(state);

    if(state == RequestResult::SUCCESS) {
        appLog(QString("[测试项]CAN测试通过![can1:%1 can2:%2 can3:%3 can4:%4 can5:%5 can6:%6]").arg(can1, can2, can3, can4, can5, can6), LogColor::COLOR_SUCCESS);
    } else if (state == RequestResult::FAILED){
        appLog(QString("[测试项]CAN测试失败![can1:%1 can2:%2 can3:%3 can4:%4 can5:%5 can6:%6][error:%7]").arg(can1, can2, can3, can4, can5, can6, error), LogColor::COLOR_FAILED);
    } else if(state == RequestResult::TESTING) {
        appLog(QString("[测试项]启动CAN测试 ..."), LogColor::COLOR_TEST);
    } else if(state == RequestResult::TIMEOUT) {
        appLog(QString("[测试项]CAN测试执行超时失败,请检查设备或网络连接 ..."), LogColor::COLOR_FAILED);
    }

    if(m_autoTestState == RequestResult::TESTING){
        if(state == RequestResult::SUCCESS || m_appSettings->getAutoTest()) {
            searchSatelliteTest();
        }else if((state == RequestResult::FAILED || state == RequestResult::TIMEOUT)&& !m_appSettings->getAutoTest()){
            setAutoTestState(RequestResult::FAILED);
        }
    }

}

void AppController::setHighLevelState(int state, const QString& gpio1, const QString& gpio2, const QString& gpio3, const QString& gpio4, const QString &error)
{
    m_highTestState = state;
    emit highLevelStateChanged(state);

    if(state == RequestResult::SUCCESS) {
        appLog(QString("[测试项]高电平测试通过! [第1路:%1] [第2路:%2] [第3路：%3] [第4路:%4]").arg(gpio1, gpio2, gpio3, gpio4), LogColor::COLOR_SUCCESS);
    }else if (state == RequestResult::FAILED){
        appLog(QString("[测试项]高电平测试失败! [第1路:%1] [第2路:%2] [第3路：%3] [第4路:%4] [error:%5]").arg(gpio1, gpio2, gpio3, gpio4).arg(error), LogColor::COLOR_FAILED);
    } else if(state == RequestResult::TESTING) {
        appLog(QString("[测试项]启动高电平测试 ..."), LogColor::COLOR_TEST);
    } else if(state == RequestResult::TIMEOUT) {
        appLog(QString("[测试项]高电平测试执行超时失败,请检查设备或网络连接 ..."), LogColor::COLOR_FAILED);
    }

}

void AppController::setLowLevelState(int state, const QString& gpio1, const QString& gpio2, const QString& gpio3, const QString& gpio4, const QString &error)
{
    m_lowTestState = state;
    emit lowLevelStateChanged(state);

    if(state == RequestResult::SUCCESS) {
        appLog(QString("[测试项]低电平测试通过![第1路:%1] [第2路:%2] [第3路：%3] [第4路:%4]").arg(gpio1, gpio2, gpio3, gpio4), LogColor::COLOR_SUCCESS);
    }else if (state == RequestResult::FAILED){
        appLog(QString("[测试项]低电平测试失败! [第1路:%1] [第2路:%2] [第3路：%3] [第4路:%4] [error:%5]").arg(gpio1, gpio2, gpio3, gpio4).arg(error), LogColor::COLOR_FAILED);
    } else if(state == RequestResult::TESTING) {
        appLog(QString("[测试项]启动低电平测试 ..."), LogColor::COLOR_TEST);
    } else if(state == RequestResult::TIMEOUT) {
        appLog(QString("[测试项]低电平测试执行超时失败,请检查设备或网络连接 ..."), LogColor::COLOR_FAILED);
    }
}

void AppController::setAntennaOpenState(int state, const QString &error)
{
    m_antennaOpenTestState = state;
    emit antennaOpenStateChanged(state);

    if(state == RequestResult::SUCCESS) {
        appLog(QString("[测试项]天线开路测试通过!"), LogColor::COLOR_SUCCESS);
    }else if (state == RequestResult::FAILED){
        appLog(QString("[测试项]天线开路测试失败! [error:%1]").arg(error), LogColor::COLOR_FAILED);
    } else if(state == RequestResult::TESTING) {
        appLog(QString("[测试项]启动天线开路测试 ..."), LogColor::COLOR_TEST);
    } else if(state == RequestResult::TIMEOUT) {
        appLog(QString("[测试项]天线开路测试执行超时失败,请检查设备或网络连接 ..."), LogColor::COLOR_FAILED);
    }
}

void AppController::setBatteryChargeTestState(int state, const QString& error)
{
    m_batteryChargeTestState = state;
    emit batteryChargeTestStateChanged(state);

    if(state == RequestResult::SUCCESS) {
        appLog(QString("[测试项]备用电池充电测试通过!"), LogColor::COLOR_SUCCESS);
    }else if (state == RequestResult::FAILED){
        appLog(QString("[测试项]备用电池充电测试失败! [error:%1]").arg(error), LogColor::COLOR_FAILED);
    } else if(state == RequestResult::TESTING) {
        appLog(QString("[测试项]启动备用电池充电测试 ..."), LogColor::COLOR_TEST);
    } else if(state == RequestResult::TIMEOUT) {
        appLog(QString("[测试项]备用电池充电测试执行超时失败,请检查设备或网络连接 ..."), LogColor::COLOR_FAILED);
    }
    if(m_autoTestState == RequestResult::TESTING){
        if(state == RequestResult::SUCCESS || m_appSettings->getAutoTest()) {
            connect4GG9XTest();
        }else if((state == RequestResult::FAILED || state == RequestResult::TIMEOUT)&& !m_appSettings->getAutoTest()){
            setAutoTestState(RequestResult::FAILED);
        }
    }
}

void AppController::setSingleTest(bool enable)
{
    m_bSingleTest = enable;
    emit singleTestChanged(enable);

    if(enable) {
        appLog(QString("[提示]单项测试已开启!..."), LogColor::COLOR_SUCCESS);
    }else {
        appLog(QString("[提示]密码错误,单项测试已关闭!..."), LogColor::COLOR_WARNING);
    }
}

void AppController::setAutoTestState(int state, const QString& error)
{
    m_autoTestState = state;
    emit autoTestStateChanged(state);

    if(state == RequestResult::SUCCESS) {
        appLog(QString("[测试项]自动化测试完成!..."), LogColor::COLOR_SUCCESS);
        exportReport(m_appSettings->getReportPath());
    }else if (state == RequestResult::FAILED){
        appLog(QString("[测试项]自动化测试失败! [error:%1]").arg(error), LogColor::COLOR_FAILED);
        exportReport(m_appSettings->getReportPath());
    } else if(state == RequestResult::TESTING) {
        appLog(QString("[测试项]启动自动化测试 ..."), LogColor::COLOR_TEST);
    } else if(state == RequestResult::TIMEOUT) {
        exportReport(m_appSettings->getReportPath());
        appLog(QString("[测试项]自动化测试超时失败,请检查设备或网络连接 ..."), LogColor::COLOR_FAILED);
    }

    disconnectAllSignals();
}

void AppController::setElectricityTestingState(int state)
{
    m_electricityTestingState = state;
    emit electricityTestingStateChanged(state);

     if(state == RequestResult::SUCCESS) {
        appLog(QString("[测试项]整机电流测试!..."), LogColor::COLOR_SUCCESS);
    }else if (state == RequestResult::FAILED){
        appLog(QString("[测试项]整机电流测试失败!"), LogColor::COLOR_FAILED);
    } else if(state == RequestResult::TESTING) {
        appLog(QString("[测试项]启动整机电流测试..."), LogColor::COLOR_TEST);
    } else if(state == RequestResult::TIMEOUT) {
        appLog(QString("[测试项]整机电流测试超时失败,请检查设备或网络连接 ..."), LogColor::COLOR_FAILED);
    }
}

void AppController::setVoltageTestingState(int state)
{
    m_voltageTestingState = state;
    emit voltageTestingChanged(state);

    if(state == RequestResult::SUCCESS) {
        appLog(QString("[测试项]电压测试成功!..."), LogColor::COLOR_SUCCESS);
    }else if (state == RequestResult::FAILED){
        appLog(QString("[测试项]电压测试失败!"), LogColor::COLOR_FAILED);
    } else if(state == RequestResult::TESTING) {
        appLog(QString("[测试项]启动电压测试..."), LogColor::COLOR_TEST);
    } else if(state == RequestResult::TIMEOUT) {
        appLog(QString("[测试项]电压测试超时失败,请检查设备或网络连接 ..."), LogColor::COLOR_FAILED);
    }
}

void AppController::setIdleElectricityTestingState(int state)
{
    m_idleElectricityTestingState = state;
    emit idleElectricityTestingStateChanged(state);

    if(state == RequestResult::SUCCESS) {
        appLog(QString("[测试项]待机电流测试成功!..."), LogColor::COLOR_SUCCESS);
    }else if (state == RequestResult::FAILED){
        appLog(QString("[测试项]待机电流测试失败!"), LogColor::COLOR_FAILED);
    } else if(state == RequestResult::TESTING) {
        appLog(QString("[测试项]启动待机电流测试..."), LogColor::COLOR_TEST);
    } else if(state == RequestResult::TIMEOUT) {
        appLog(QString("[测试项]待机电流测试超时失败,请检查设备或网络连接 ..."), LogColor::COLOR_FAILED);
    }
}

void AppController::setEncoderSpinningState(int state)
{
    m_encoderSpinningState = state;
    emit encoderSpinningStateChanged(state);

    if(state == RequestResult::SUCCESS) {
        appLog(QString("[测试项]旋转编码器测试成功!..."), LogColor::COLOR_SUCCESS);
    }else if (state == RequestResult::FAILED){
        appLog(QString("[测试项]旋转编码器测试失败!"), LogColor::COLOR_FAILED);
    } else if(state == RequestResult::TESTING) {
        appLog(QString("[测试项]启动旋转编码器测试..."), LogColor::COLOR_TEST);
    } else if(state == RequestResult::TIMEOUT) {
        appLog(QString("[测试项]旋转编码器测试超时失败,请检查设备或网络连接 ..."), LogColor::COLOR_FAILED);
    }
}

void AppController::setKeyboardTestingState(int state)
{
    if (m_keyboardTestingState == state)
        return;

    m_keyboardTestingState = state;
    emit keyboardTestingStateChanged(state);

    if(state == RequestResult::SUCCESS) {
        appLog(QString("[测试项]按键测试成功!..."), LogColor::COLOR_SUCCESS);
    }else if (state == RequestResult::FAILED){
        appLog(QString("[测试项]按键测试失败!"), LogColor::COLOR_FAILED);
    } else if(state == RequestResult::TESTING) {
        appLog(QString("[测试项]启动按键测试..."), LogColor::COLOR_TEST);
    } else if(state == RequestResult::TIMEOUT) {
        appLog(QString("[测试项]按键测试超时失败,请检查设备或网络连接 ..."), LogColor::COLOR_FAILED);
    }
}

void AppController::setKeyboardLightnessTestingState(int state)
{
    m_keyboardLightnessTestingState = state;
    emit keyboardLightnessTestingStateChanged(state);

    if(state == RequestResult::SUCCESS) {
        appLog(QString("[测试项]按键背光测试成功!..."), LogColor::COLOR_SUCCESS);
    }else if (state == RequestResult::FAILED){
        appLog(QString("[测试项]按键背光测试失败!"), LogColor::COLOR_FAILED);
    } else if(state == RequestResult::TESTING) {
        appLog(QString("[测试项]启动按键测试..."), LogColor::COLOR_TEST);
    } else if(state == RequestResult::TIMEOUT) {
        appLog(QString("[测试项]按键背光测试超时失败,请检查设备或网络连接 ..."), LogColor::COLOR_FAILED);
    }
}

void AppController::setWorkingIndicatorTestingState(int state)
{
    m_workingIndicatorTestingState = state;
    emit workingIndicatorTestingStateChanged(state);

    if(state == RequestResult::SUCCESS) {
        appLog(QString("[测试项]按键工作指示灯测试成功!..."), LogColor::COLOR_SUCCESS);
    }else if (state == RequestResult::FAILED){
        appLog(QString("[测试项]按键工作指示灯测试失败!"), LogColor::COLOR_FAILED);
    } else if(state == RequestResult::TESTING) {
        appLog(QString("[测试项]启动按键工作指示灯测试..."), LogColor::COLOR_TEST);
    } else if(state == RequestResult::TIMEOUT) {
        appLog(QString("[测试项]按键工作指示灯测试超时失败,请检查设备或网络连接 ..."), LogColor::COLOR_FAILED);
    }
}

void AppController::setHazardLightTestingState(int state)
{
    m_hazardLightTestingState = state;
    emit hazardLightTestingStateChanged(state);

    if(state == RequestResult::SUCCESS) {
        appLog(QString("[测试项]危报背光指示灯、危报工作指示灯及危报开关测试成功!..."), LogColor::COLOR_SUCCESS);
    }else if (state == RequestResult::FAILED){
        appLog(QString("[测试项]危报背光指示灯、危报工作指示灯及危报开关测试失败!"), LogColor::COLOR_FAILED);
    } else if(state == RequestResult::TESTING) {
        appLog(QString("[测试项]启动危报背光指示灯、危报工作指示灯及危报开关测试..."), LogColor::COLOR_TEST);
    } else if(state == RequestResult::TIMEOUT) {
        appLog(QString("[测试项]危报背光指示灯、危报工作指示灯及危报开关测试超时失败,请检查设备或网络连接 ..."), LogColor::COLOR_FAILED);
    }
}

void AppController::setUsbCommunicationTestingState(int state)
{
    m_usbCommunicationTestingState = state;
    emit usbCommunicationTestingStateChanged(state);

    if(state == RequestResult::SUCCESS) {
        appLog(QString("[测试项]USB通讯测试成功!..."), LogColor::COLOR_SUCCESS);
    }else if (state == RequestResult::FAILED){
        appLog(QString("[测试项]USB通讯测试失败!"), LogColor::COLOR_FAILED);
    } else if(state == RequestResult::TESTING) {
        appLog(QString("[测试项]启动USB通讯测试..."), LogColor::COLOR_TEST);
    } else if(state == RequestResult::TIMEOUT) {
        appLog(QString("[测试项]USB通讯测试超时失败,请检查设备或网络连接 ..."), LogColor::COLOR_FAILED);
    }
}

void AppController::setTestMode(int state)
{
    if (m_testMode == state)
        return;
    m_testMode = state;
    m_scannerDeviceId = "未知";
    m_sw = "未知";
    m_manufactureDate = "未知";
    m_appSettings->setValue("testMode", m_testMode);
    emit testModeChanged(m_testMode);
}

void AppController::setTypeAChargeTestingState(int state)
{
    if (m_typeAChargeTestingState == state)
        return;

    m_typeAChargeTestingState = state;
    emit typeAChargeTestingStateChanged(state);

    if(state == RequestResult::SUCCESS) {
        appLog(QString("[测试项TYPE-A充电测试成功!..."), LogColor::COLOR_SUCCESS);
    }else if (state == RequestResult::FAILED){
        appLog(QString("[测试项TYPE-A充电测试失败!"), LogColor::COLOR_FAILED);
    } else if(state == RequestResult::TESTING) {
        appLog(QString("[测试项]启动TYPE-A充电测试..."), LogColor::COLOR_TEST);
    } else if(state == RequestResult::TIMEOUT) {
        appLog(QString("[测试项]TYPE-A充电测试超时失败,请检查设备或网络连接 ..."), LogColor::COLOR_FAILED);
    }
}

void AppController::setTypeCChargeTestingState(int state)
{
    if (m_typeCChargeTestingState == state)
        return;

    m_typeCChargeTestingState = state;
    emit typeCChargeTestingStateChanged(state);

    if(state == RequestResult::SUCCESS) {
        appLog(QString("[测试项]TYPE-C充电测试成功!..."), LogColor::COLOR_SUCCESS);
    }else if (state == RequestResult::FAILED){
        appLog(QString("[测试项]TYPE-C充电测试失败!"), LogColor::COLOR_FAILED);
    } else if(state == RequestResult::TESTING) {
        appLog(QString("[测试项]启动TYPE-C充电测试..."), LogColor::COLOR_TEST);
    } else if(state == RequestResult::TIMEOUT) {
        appLog(QString("[测试项]TYPE-C充电测试超时失败,请检查设备或网络连接 ..."), LogColor::COLOR_FAILED);
    }
}

void AppController::setTfCardCommunicationTestingState(int state)
{
    if (m_tfCardCommunicationTestingState == state)
        return;

    m_tfCardCommunicationTestingState = state;
    emit tfCardCommunicationTestingStateChanged(state);

    if(state == RequestResult::SUCCESS) {
        appLog(QString("[测试项]TF卡通讯测试成功!..."), LogColor::COLOR_SUCCESS);
    }else if (state == RequestResult::FAILED){
        appLog(QString("[测试项]TF卡通讯测试失败!"), LogColor::COLOR_FAILED);
    } else if(state == RequestResult::TESTING) {
        appLog(QString("[测试项]启动TF卡通讯测试..."), LogColor::COLOR_TEST);
    } else if(state == RequestResult::TIMEOUT) {
        appLog(QString("[测试项]TF卡通讯测试超时失败,请检查设备或网络连接 ..."), LogColor::COLOR_FAILED);
    }
}

void AppController::setApprearanceTesting(int state)
{
    if (m_apprearanceTesting == state)
        return;

    m_apprearanceTesting = state;
    emit apprearanceTestingChanged(state);

    if(state == RequestResult::SUCCESS) {
        appLog(QString("[测试项]外观检测成功!..."), LogColor::COLOR_SUCCESS);
    }else if (state == RequestResult::FAILED){
        appLog(QString("[测试项]外观检测失败!"), LogColor::COLOR_FAILED);
    } else if(state == RequestResult::TESTING) {
        appLog(QString("[测试项]启动外观检测..."), LogColor::COLOR_TEST);
    } else if(state == RequestResult::TIMEOUT) {
        appLog(QString("[测试项]外观检测超时失败,请检查设备或网络连接 ..."), LogColor::COLOR_FAILED);
    }
}

void AppController::setButtonIntegrityChcking(int state)
{
    if (m_buttonIntegrityChcking == state)
        return;

    m_buttonIntegrityChcking = state;
    emit buttonIntegrityChckingChanged(state);

    if(state == RequestResult::SUCCESS) {
        appLog(QString("[测试项]按键及旋钮机械结构检测成功!..."), LogColor::COLOR_SUCCESS);
    }else if (state == RequestResult::FAILED){
        appLog(QString("[测试项]按键及旋钮机械结构检测失败!"), LogColor::COLOR_FAILED);
    } else if(state == RequestResult::TESTING) {
        appLog(QString("[测试项]启动按键及旋钮机械结构检测..."), LogColor::COLOR_TEST);
    } else if(state == RequestResult::TIMEOUT) {
        appLog(QString("[测试项]按键及旋钮机械结构检测超时失败,请检查设备或网络连接 ..."), LogColor::COLOR_FAILED);
    }
}

void AppController::setOsdTestState(int state)
{
    if (m_osdTestState == state)
        return;

    m_osdTestState = state;
    emit osdTestStateChanged(state);

    if(state == RequestResult::SUCCESS) {
        appLog(QString("[测试项]屏幕显示测试成功!..."), LogColor::COLOR_SUCCESS);
    }else if (state == RequestResult::FAILED){
        appLog(QString("[测试项]屏幕显示测试失败!"), LogColor::COLOR_FAILED);
    } else if(state == RequestResult::TESTING) {
        appLog(QString("[测试项]启动屏幕显示测试..."), LogColor::COLOR_TEST);
    } else if(state == RequestResult::TIMEOUT) {
        appLog(QString("[测试项]屏幕显示测试超时失败,请检查设备或网络连接 ..."), LogColor::COLOR_FAILED);
    }
}

void AppController::setScreenBacklightTestState(int state)
{
    if (m_screenBacklightTestState == state)
        return;

    m_screenBacklightTestState = state;
    emit screenBacklightTestStateChanged(state);

    if(state == RequestResult::SUCCESS) {
        appLog(QString("[测试项]屏幕背光测试成功!..."), LogColor::COLOR_SUCCESS);
    }else if (state == RequestResult::FAILED){
        appLog(QString("[测试项]屏幕背光测试失败!"), LogColor::COLOR_FAILED);
    } else if(state == RequestResult::TESTING) {
        appLog(QString("[测试项]启动屏幕背光测试..."), LogColor::COLOR_TEST);
    } else if(state == RequestResult::TIMEOUT) {
        appLog(QString("[测试项]屏幕背光测试超时失败,请检查设备或网络连接 ..."), LogColor::COLOR_FAILED);
    }
}

void AppController::setTouchScreenTestState(int state)
{
    if (m_touchScreenTestState == state)
        return;

    m_touchScreenTestState = state;
    emit touchScreenTestStateChanged(state);

    if(state == RequestResult::SUCCESS) {
        appLog(QString("[测试项]触摸屏测试成功!..."), LogColor::COLOR_SUCCESS);
    }else if (state == RequestResult::FAILED){
        appLog(QString("[测试项]触摸屏测试失败!"), LogColor::COLOR_FAILED);
    } else if(state == RequestResult::TESTING) {
        appLog(QString("[测试项]启动触摸屏测试..."), LogColor::COLOR_TEST);
    } else if(state == RequestResult::TIMEOUT) {
        appLog(QString("[测试项]触摸屏测试超时失败,请检查设备或网络连接 ..."), LogColor::COLOR_FAILED);
    }
}

void AppController::setHornTestState(int state)
{
    if (m_hornTestState == state)
        return;

    m_hornTestState = state;
    emit hornTestStateChanged(state);

    if(state == RequestResult::SUCCESS) {
        appLog(QString("[测试项]喇叭测试成功!..."), LogColor::COLOR_SUCCESS);
    }else if (state == RequestResult::FAILED){
        appLog(QString("[测试项]喇叭测试失败!"), LogColor::COLOR_FAILED);
    } else if(state == RequestResult::TESTING) {
        appLog(QString("[测试项]启动喇叭测试..."), LogColor::COLOR_TEST);
    } else if(state == RequestResult::TIMEOUT) {
        appLog(QString("[测试项]喇叭测试超时失败,请检查设备或网络连接 ..."), LogColor::COLOR_FAILED);
    }
}

void AppController::setSeriesPorts(const QStringList &list)
{
    if (m_seriesPorts == list)
        return;

    m_seriesPorts = list;
    emit seriesPortsChanged(m_seriesPorts);
}

void AppController::setAutoTestKey(bool state)
{
    if (m_autoTestKey == state)
        return;

    m_autoTestKey = state;
    emit autoTestKeyChanged(m_autoTestKey);
}

void AppController::setSerialPortState(bool state)
{
    m_serialPortState = state;
    emit serialPortStateChanged(m_serialPortState);
}

void AppController::setUsedSeriesPort(const QString &value)
{
    m_usedSeriesPort = value;
    emit usedSeriesPortChanged(m_usedSeriesPort);
}

AppController::AppController(QObject *parent)
    : QObject{parent},
    m_heartBeatCounter(0),
    m_heartBeatCounterFixture(0),
    m_taskTimeoutCounter(0),
    m_powerOnState(RequestResult::UNTEST),
    m_standbyState(RequestResult::UNTEST),
    m_accAwakenState(RequestResult::UNTEST),
    m_msgAwakenState(RequestResult::UNTEST),
    m_connect4GG9xState(RequestResult::UNTEST),
    m_usbNetWorkState(RequestResult::UNTEST),
    m_wifiState(RequestResult::UNTEST),
    m_bakupBatteryState(RequestResult::UNTEST),
    m_sdCardState(RequestResult::UNTEST),
    m_hsmEncryptionState(RequestResult::UNTEST),
    m_hsmChipState(RequestResult::UNTEST),
    m_watchDogState(RequestResult::UNTEST),
    m_hwSettingState(RequestResult::UNTEST),
    m_editDateSettingState(RequestResult::UNTEST),
    m_connectState(RequestResult::UNTEST),
    m_fixtureConnectState(RequestResult::UNTEST),
    m_dialNetworkState(RequestResult::UNTEST),
    m_t1NetworkState(RequestResult::UNTEST),
    m_canNetworkState(RequestResult::UNTEST),
    m_highTestState(RequestResult::UNTEST),
    m_searchSatelliteTestState(RequestResult::UNTEST),
    m_batteryChargeTestState(RequestResult::UNTEST),
    m_autoTestState(RequestResult::UNTEST),
    m_electricityTestingState(RequestResult::UNTEST),
    m_voltageTestingState(RequestResult::UNTEST),
    m_idleElectricityTestingState(RequestResult::UNTEST),
    m_encoderSpinningState(RequestResult::UNTEST),
    m_encoderState{false, false, false, false},
    m_keyboardTestingState(RequestResult::UNTEST),
    m_keyState{false, false, false, false, false, false, false, false, false, false},
    m_keyboardLightnessTestingState(RequestResult::UNTEST),
    m_workingIndicatorTestingState(RequestResult::UNTEST),
    m_usbCommunicationTestingState(RequestResult::UNTEST),
    m_hazardLightTestingState(RequestResult::UNTEST),
    m_typeAChargeTestingState(RequestResult::UNTEST),
    m_typeCChargeTestingState(RequestResult::UNTEST),
    m_tfCardCommunicationTestingState(RequestResult::UNTEST),
    m_apprearanceTesting(RequestResult::UNTEST),
    m_buttonIntegrityChcking(RequestResult::UNTEST),
    m_osdTestState(RequestResult::UNTEST),
    m_screenBacklightTestState(RequestResult::UNTEST),
    m_touchScreenTestState(RequestResult::UNTEST),
    m_hornTestState(RequestResult::UNTEST),
    m_currentServiceID(-1),
    m_currentCmdID(-1),
    m_bWatchDogTesting(false),
    m_bAccAwakenTesting(false),
    m_bMsgAwakenTesting(false),
    m_reportPath(""),
    m_reportDir(""),
    m_exportState(false),
    m_scannerDeviceId(UNKNOWN_MESSAGE),
    m_sw(UNKNOWN_MESSAGE),
    m_scannerHw(UNKNOWN_MESSAGE),
    m_serverIP(UNKNOWN_MESSAGE),
    m_serverPort(0),
    m_checkSerialState(new QTimer(this)),
    m_editDateJudge(false)
{
    bool bSuccess = true;
    connect(m_checkSerialState, &QTimer::timeout, this, [this](){
        emit usedSeriesPortChanged(m_usedSeriesPort);
    });
    connect(this, &AppController::serialPortStateChanged, [this](bool state){
        if (!state) {
            m_checkSerialState->start(1000);
        } else {
            m_checkSerialState->stop();
        }
    });
    do {
        //appLog("Application init...");

        m_logModel = QSharedPointer<LogModel>::create(this);
        if(!m_logModel){
            logError("Create logModel failed");
            bSuccess = false;
            break;
        }
        m_threadPool = QSharedPointer<QThreadPool>::create(this);
        if(!m_threadPool){
            logError("Create logModel failed");
            bSuccess = false;
            break;
        }
        m_threadPool->setMaxThreadCount(MAX_THREAD_POOL_COUNT);
        m_msgWorker = QSharedPointer<MessageWorker>::create(this);
        if(!m_msgWorker) {
            logError("Create message worker failed");
            bSuccess = false;
            break;
        }
        m_msgWorker->start();

//        m_autoTestService = QSharedPointer<AutoTestService>::create(this);
//        if(!m_autoTestService) {
//            logError("Create auto test service failed");
//            bSuccess = false;
//            break;
//        }
//        connect(m_autoTestService.get(), &AutoTestService::autoTestFinished, this, &AppController::handleAutoTest);
        if(initSocketTimer()){
            appLog(QString("Init socket monitor timer failed"), LogColor::COLOR_FAILED,false);
        }
//        if(!initTestDeviceServer()){
//            appLog(QString("Init test device server failed"), LogColor::COLOR_FAILED,false);
//            bSuccess = false;
//            break;
//        }

        if(!initFixtureDeviceServer()) {
            appLog(QString("Init fixture device server failed"), LogColor::COLOR_FAILED,false);
            appLog(QString("夹具设备初始化失败..."), LogColor::COLOR_FAILED);
        }

        if(!initExportWork()) {
            appLog(QString("Init export worker failed"), LogColor::COLOR_FAILED,false);
            bSuccess = false;
            break;
        }

        if(!initSeriallScannerTimer()) {
            appLog(QString("Init scanner serial timer failed"), LogColor::COLOR_FAILED,false);
        }

        connectServer();
        connectFixtureServer();
    }while (0);
    if(bSuccess){
        appLog("PanelTool调试工具初始化成功! ...", LogColor::COLOR_SUCCESS);
    }else {
        appLog("PanelTool调试工具初始化失败! ...", LogColor::COLOR_FAILED);
    }
}

AppController::~AppController()
{
    //disconnect(this, 0, 0, 0);
    if(m_socketTimer->isActive())
        m_socketTimer->stop();
//    if(m_connectTimeOutCheck->isActive())
//        m_connectTimeOutCheck->stop();

    if(m_clientSocket){
        disconnect(m_clientSocket.data(), &QUdpSocket::readyRead, this, &AppController::handleReadyRead);
        m_clientSocket->close();
    }

    //m_clientSocket->deleteLater();
    if(m_msgWorker->isRunning()) {
        m_msgWorker->stop();
        m_msgWorker->quit();
        m_msgWorker->wait();
    }
    m_threadPool->waitForDone();
    if(m_exportWorker->isRunning()){
        m_exportWorker->quit();
        m_exportWorker->wait();
    }
}

QSharedPointer<Message> AppController::getMessage()
{
    QMutexLocker locker(&m_msgQueueMutex);
    QSharedPointer<Message> msg = nullptr;
    if (m_msgQueue.size() > 0)
        msg = m_msgQueue.dequeue();
    return msg;
}

void AppController::starProcess(MessageProcessor* msgProcessor)
{
    m_threadPool->start(msgProcessor);
}

bool AppController::checkThreadPoolIdle()
{
    if(m_threadPool->activeThreadCount() == MAX_THREAD_POOL_COUNT) {
        return false;
    }else {
        return true;
    }
}

QAbstractListModel *AppController::logModel() const
{
    return m_logModel.get();
}

void AppController::appLog(const QString& logMessage, LogColor logLevel, bool bShowOnUI)
{
    if(logMessage.isEmpty())
        return;
    QString logColor = "white";
    QDateTime time = QDateTime::currentDateTime();
    switch (logLevel) {
    case LogColor::COLOR_INFO:
        logInfo(logMessage.toStdString().c_str());
        logColor = "lightgray";
        break;
    case LogColor::COLOR_DEBUG:
        logDebug(logMessage.toStdString().c_str());
        break;
    case LogColor::COLOR_WARNING:
        logWarn(logMessage.toStdString().c_str());
        logColor = "yellow";
        break;
    case LogColor::COLOR_ERROR:
    case LogColor::COLOR_FAILED:
        logError(logMessage.toStdString().c_str());
        logColor = "#ff8080";
        break;
    case LogColor::COLOR_SUCCESS:
        logInfo(logMessage.toStdString().c_str());
        logColor = "#00ff00";
        break;
    case LogColor::COLOR_TEST:
        logInfo(logMessage.toStdString().c_str());
        logColor = "#45c5d5";
        break;
    case COLOR_TIPS:
        logInfo(logMessage.toStdString().c_str());
        logColor = "#ff6aad";
        break;
    default:
        break;
    }
    if(bShowOnUI)
         m_logModel->appendData(time.toString("yyyy-MM-dd hh:mm:ss zzz : ") + logMessage, logColor);
#ifdef QT_DEBUG
        qDebug() << logMessage ;
#endif
//    qDebug() << "m_logModel: " << m_logModel;
//    qDebug() << "thread id: " << QThread::currentThreadId() << "current thread" << QThread::currentThread();
    emit logModelChanged(m_logModel->rowCount());
}

void AppController::handleHeartBeatCounter()
{
    if(m_connectState == RequestResult::TESTING || m_connectState == RequestResult::FAILED || m_connectState == RequestResult::TIMEOUT) {
       setConnectState(RequestResult::SUCCESS, m_scannerDeviceId, m_sw, m_scannerHw);
    }else {
       m_heartBeatCounter =  0;
    }
    //appLog("Get heart beat from server ...", LogColor::COLOR_WARNING);
    if(m_bWatchDogTesting) {
         requestWatchDog(TEST_STEP_02);
    }
//    if(m_bAccAwakenTesting) {
//         requestAccAwaken(TEST_STEP_02);
//    }
//    if(m_bMsgAwakenTesting) {
//         requestMsgAwaken(TEST_STEP_02);
    //    }
}

void AppController::handleFixtureHeartBeatCounter()
{

    if(m_fixtureConnectState == RequestResult::TESTING || m_fixtureConnectState == RequestResult::FAILED || m_fixtureConnectState == RequestResult::TIMEOUT) {
        setFixtureConnectState(RequestResult::SUCCESS);
    }else {
        m_heartBeatCounterFixture = 0;
    }
}

void AppController::handleAccAwaken(int state,  const QString& mcuAcc,  const QString& mcuOn, const QString &g9x, const QString &ec20, const QString &mcu, const QString &g9xError, const QString &ec20Error, const QString &mcuError)
{
    setAccAwakenTestState(state, mcuAcc, mcuOn, g9x, ec20, mcu, g9xError, ec20Error, mcuError);
    m_bAccAwakenTesting = false;
}

void AppController::handleMsgAwaken(int state,  const QString& mcuAcc,  const QString& mcuOn, const QString &g9x, const QString &ec20, const QString &mcu, const QString &g9xError, const QString &ec20Error, const QString &mcuError)
{
    setMsgAwakenTestState(state, mcuAcc, mcuOn,  g9x, ec20, mcu, g9xError, ec20Error, mcuError);
    m_bMsgAwakenTesting = false;
}

void AppController::handleUsbNetwork(int state, const QString &error)
{
    setUsbNetWorkTestState(state, error);
    if(m_autoTestState == RequestResult::TESTING){
        if(state == RequestResult::SUCCESS) {
            sdCardTest();
        }else {
            if(m_autoTestState == RequestResult::TESTING){
                setAutoTestState(RequestResult::FAILED);
            }
        }
    }
}

void AppController::handleSDCard(int state, const QString& error)
{
}

void AppController::handleHsmEncryption(int state, const QString& chipId, const QString &error)
{
    setHsmEncryptionTestState(state, chipId, error);
}

void AppController::handleHwSetting(int state, const QString &hw, const QString &deviceID, const QString &date, const QString &error)
{
    appLog(QString("handleHwSetting state:%1 hw:%2 error:%3").arg(state).arg(hw, error),LogColor::COLOR_INFO, false);
    if(m_editDateJudge == true)
    {
        setEditDateSettingTestState(state, hw, deviceID, date, error);
    }
    else
    {
        setHwSettingTestState(state, hw, deviceID, date, error);
    }
}

void AppController::handleDeviceIdSetting(int state, const QString& deviceId, const QString &error)
{
    appLog(QString("handleDeviceIdSetting state:%1 deviceId:%2 error:%3").arg(state).arg(deviceId, error),LogColor::COLOR_INFO, false);
//    setDeviceIdSettingTestState(state, deviceId, error);
}

void AppController::handleExportExcel(bool state)
{
    appLog(QString("Export excel file %1").arg(state), LogColor::COLOR_DEBUG, false);
    if(state == RequestResult::SUCCESS) {
        appLog(QString("导出报告成功![%1]").arg(m_reportPath), LogColor::COLOR_SUCCESS);
    }else {
        appLog(QString("导出报告失败![%1]").arg(m_reportPath), LogColor::COLOR_FAILED);
    }
    emit exportStateChanged(state, m_reportPath);

    m_manufactureDate = "未知";
    setScannerHw("未知");
    setScannerDeviceId("未知");
    emit manufactureDateChanged(m_manufactureDate);
}

void AppController::handleExportLog(bool state)
{
    if(state == RequestResult::SUCCESS) {
        appLog(QString("导出日志成功![%1]").arg(m_logPath), LogColor::COLOR_SUCCESS);
    }else {
        appLog(QString("导出日志失败![%1]").arg(m_logPath), LogColor::COLOR_FAILED);
    }
}

void AppController::handleCanFixture(int state, const QString &activeResult, const QString &error)
{
    if(activeResult == "true") {
        if(state == RequestResult::SUCCESS){
            requestCan();
        }else {
            setCanTestState(RequestResult::FAILED);
        }
    }else if(activeResult == "false") {
        setCanTestState(state);
    }

}

void AppController::handleAdc(int state, const QString &voltage, const QString &error)
{
    appLog(QString("handleAntenna state:%1 voltage: %2 error:%3...").arg(state).arg(voltage, error),LogColor::COLOR_INFO, false);
}

void AppController::handleBatteryCharge(int state, const QString &error)
{
    appLog(QString("handleBatteryCharge state:%1 error:%2...").arg(state).arg(error),LogColor::COLOR_INFO, false);
    setBatteryChargeTestState(state, error);
}

void AppController::handleFixturePowerControl(int state, const QString& retAcc, const QString& retOn, const QString& retKl30, const QString &mpuError, const QString &mcuError)
{
    // appLog(QString("handleFixturePowerControl state:%1 mpu error:%2 mcu error:%3 retAcc %4 retOn %5 retKl30 %6 ...").arg(state).arg(mpuError, mcuError, retAcc, retOn, retKl30),LogColor::COLOR_INFO, false);
    // if(state == RequestResult::SUCCESS && retAcc == "off" && retOn == "off" && retKl30 == "off" ) {
    //     //requestCheckElecControl();
    //     requestStandby();

//        std::future<bool> result = std::async([&](){
//            static int timeOutCounter = 0;
//            bool bChecking = true;
//            while( timeOutCounter <= TIMEOUT_REBOOT || m_connectState != RequestResult::TIMEOUT){
//                if(timeOutCounter > TIMEOUT_REBOOT){
//                    return false;
//                }
//                if(m_connectState == RequestResult::TIMEOUT){
//                    return true;
//                }
//                std::this_thread::sleep_for(chrono::seconds(1));
//                timeOutCounter ++;
//            }
//            return false;
//        });

//        bool ret = result.get();
//        if(ret){
//            requestCheckElecControl();
//        }else {
//            setStandbyTestState(RequestResult::FAILED);
//            if(m_autoTestState == RequestResult::TESTING){
//                setAutoTestState(RequestResult::FAILED);
//            }
//        }
    // }else {
    //     setStandbyTestState(RequestResult::FAILED);
    // }
}


void AppController::handleAutoTest(int state, const QString &error)
{
    m_autoTestState = state;
    setAutoTestState(state, error);
}

void AppController::handleElectricityTestingResult(bool testResult, const QString &current_value)
{
    if (testResult) {
        setElectricityTestingState(SUCCESS);
    } else if (testResult == FAILED) {
        setElectricityTestingState(FAILED);
    }
}

void AppController::handleVoltageTestingResult(bool testResult, const QString &voltageValue,
        const QString &voltageValue1)
{
    bool ok = false;
    float v0 = voltageValue.toFloat();
    float v1 = voltageValue1.toFloat();
    if (compareFloats(v0, 3.3, 0.05)
        || compareFloats(v1, 5.0, 0.1)) {
        testResult = false;
    }
    m_voltageValue = QString("电压值1: %1, 电压值2: %2").arg(v0, 0, 'f', 3).arg(v1, 0, 'f', 3);
    if (testResult) {
        setVoltageTestingState(SUCCESS);
    } else{
        setVoltageTestingState(FAILED);
    }

    appLog(QString("电压值1: %1, 电压值2: %2").arg(v0, 0, 'f', 3).arg(v1, 0, 'f', 3));
}

void AppController::handleVoltageTestingResultForMultiScreen(bool testResult,
    const QString &voltageValue, const QString &voltageValue1, const QString &voltageValue2, const QString &voltageValue3)
{
    bool ok = false;
    float v0 = voltageValue.toFloat();
    float v1 = voltageValue1.toFloat();
    float v2 = voltageValue2.toFloat();
    float v3 = voltageValue3.toFloat();
    if (compareFloats(v1, 5, 5 * 0.05)
        || compareFloats(v2, 3.3, 3.3 * 0.05)
        || compareFloats(v3, 1.2, 1.2 * 0.05)
        || (v0 < 23 - 23 * 0.05) || (v0 > 30 + 30 * 0.05)) {
        testResult = false;
    }
    m_voltageValue = QString("电压值1: %1, 电压值2: %2, 电压值3: %3, 电压值4： %4").arg(v0, 0, 'f', 3).arg(v1, 0, 'f', 3).arg(v2, 0, 'f', 3).arg(v3, 0, 'f', 3);
    if (testResult) {
        setVoltageTestingState(SUCCESS);
    } else if (FAILED) {
        setVoltageTestingState(FAILED);
    }
    appLog(QString("电压值1: %1, 电压值2: %2, 电压值3: %3, 电压值4： %4").arg(v0, 0, 'f', 3).arg(v1, 0, 'f', 3).arg(v2, 0, 'f', 3).arg(v3, 0, 'f', 3));
}

void AppController::handleIdleElectricityTestingResult(bool testResult, const QString &current_value)
{
    if (testResult) {
        setIdleElectricityTestingState(SUCCESS);
    } else {
        setIdleElectricityTestingState(FAILED);
    }
}

void AppController::handleEncoderSpinningResult(bool testResult, const QString &type,
                                 const QString &action, const QString &error_msg)
{
    qDebug() << "m_currentServiceID: " << m_currentServiceID << "m_currentCmdID: " << m_currentCmdID;
    if (m_currentServiceID == static_cast<qint16>(SingleBoardServiceID::HardwareTesting) &&
        m_currentCmdID == static_cast<qint8>(HardwareTesting::KeyboardTesting)) {
        if (type == "1") {
            if (action == "anticlockwise") {
                m_encoderState[0] = true;
            } else if (action == "clockwise") {
                m_encoderState[1] = true;
            }
        } else if (type == "2") {
            if (action == "anticlockwise") {
                m_encoderState[2] = true;
            } else if (action == "clockwise") {
                m_encoderState[3] = true;
            }
        }

        bool ok = false;
        int typeValue = type.toInt(&ok);
        if (!ok) {
            appLog("键盘类型参数无效，无法转换为整型变量",LogColor::COLOR_WARNING);
            return;
        }

        if (typeValue > 2 || typeValue < 1) {
            appLog("键盘类型参数无效，范围错误",LogColor::COLOR_WARNING);
            return;
        }

        emit encoderKeyStateChanged(typeValue, action);

        int i = 0;
        for (; i < m_encoderState.size(); ++i) {
            if (!m_encoderState[i])
                break;
        }
        if (i >= m_encoderState.size()) {
            setEncoderSpinningState(RequestResult::SUCCESS);
            m_encoderState = {false,false,false,false,};
        }

        for (i = 0; i < m_keyState.size(); ++i) {
            if (!m_keyState[i])
                break;
        }

        if (i >= m_keyState.size() && m_encoderSpinningState == RequestResult::SUCCESS){
            setKeyboardTestingState(RequestResult::SUCCESS);
        }
    }

}

void AppController::handleKeyboardTestingResult(bool testResult, const QString &type,
                                 const QString &action, const QString &error_msg)
{
    if (m_currentServiceID == static_cast<qint16>(SingleBoardServiceID::HardwareTesting) &&
    m_currentCmdID == static_cast<qint8>(HardwareTesting::KeyboardTesting)) {
        bool ok = false;
        int typeValue = type.toInt(&ok);
        if (!ok) {
            appLog("键盘类型参数无效，无法转换为整型变量",LogColor::COLOR_WARNING);
            return;
        }

        if (typeValue > 10 || typeValue < 1) {
            appLog("键盘类型参数无效，范围错误",LogColor::COLOR_WARNING);
            return;
        }

        emit keyStateChanged(typeValue, true);
        m_keyState[typeValue - 1] = true;
        int i = 0;
        for (; i < m_keyState.size(); ++i) {
            if (!m_keyState[i])
                break;
        }
        if (i >= m_keyState.size() && m_encoderSpinningState == RequestResult::SUCCESS) {
            setKeyboardTestingState(RequestResult::SUCCESS);
        }
    }

}

void AppController::resetAllTestState()
{
    m_currentServiceID = -1;
    m_currentCmdID = -1;
    m_standbyState = RequestResult::UNTEST;
    m_voltageValue = "";

    m_autoTestState = RequestResult::UNTEST;
    setAutoTestState(m_autoTestState);

    m_msgAwakenState = RequestResult::UNTEST;
    setAccAwakenTestState(RequestResult::UNTEST);

    m_msgAwakenState = RequestResult::UNTEST;
    setMsgAwakenTestState(RequestResult::UNTEST);

    m_usbNetWorkState = RequestResult::UNTEST;
    setUsbNetWorkTestState(RequestResult::UNTEST);

    m_canNetworkState = RequestResult::UNTEST;
    setCanTestState(RequestResult::UNTEST);

    m_lowTestState = RequestResult::UNTEST;
    setLowLevelState(RequestResult::UNTEST);

    m_highTestState = RequestResult::UNTEST;
    setHighLevelState(RequestResult::UNTEST);

    m_antennaOpenTestState = RequestResult::UNTEST;
    setAntennaOpenState(RequestResult::UNTEST);

    m_hwSettingState = RequestResult::UNTEST;
    setHwSettingTestState(RequestResult::UNTEST, m_scannerHw);

    m_editDateSettingState = RequestResult::UNTEST;
    setEditDateSettingTestState(RequestResult::UNTEST);

    m_batteryChargeTestState = RequestResult::UNTEST;
    setBatteryChargeTestState(RequestResult::UNTEST);

    setElectricityTestingState(RequestResult::UNTEST);
    setVoltageTestingState(RequestResult::UNTEST);
    setIdleElectricityTestingState(RequestResult::UNTEST);
    setEncoderSpinningState(RequestResult::UNTEST);
    setKeyboardTestingState(RequestResult::UNTEST);
    setKeyboardLightnessTestingState(RequestResult::UNTEST);
    setWorkingIndicatorTestingState(RequestResult::UNTEST);
    setUsbCommunicationTestingState(RequestResult::UNTEST);
    setHazardLightTestingState(RequestResult::UNTEST);
    setTypeAChargeTestingState(RequestResult::UNTEST);
    setTypeCChargeTestingState(RequestResult::UNTEST);
    setTfCardCommunicationTestingState(RequestResult::UNTEST);
    setApprearanceTesting(RequestResult::UNTEST);
    setButtonIntegrityChcking(RequestResult::UNTEST);
    setOsdTestState(RequestResult::UNTEST);
    setScreenBacklightTestState(RequestResult::UNTEST);
    setTouchScreenTestState(RequestResult::UNTEST);
    setHornTestState(RequestResult::UNTEST);

    m_encoderState = {false, false, false, false};

    m_exportState = false;

    m_editDateJudge = false;
}

bool AppController::checkEnableSingleTest()
{
    if(!m_bSingleTest) {
        appLog("[提示]请点击单项测试按钮开启功能 ...",LogColor::COLOR_TIPS);
        emit singleTestChanged(m_bSingleTest);
    }
    return m_bSingleTest;
}

bool AppController::initExportWork()
{
    m_exportWorker = QSharedPointer<ExportWorker>::create(this);
    if(!m_exportWorker) {
        return false;
    }
    connect(m_exportWorker.get(), &ExportWorker::exportExcelFinished, this, &AppController::handleExportExcel);
    connect(m_exportWorker.get(), &ExportWorker::exportLogFinished, this, &AppController::handleExportLog);
    return true;
}

bool AppController::initSocketTimer()
{
    m_socketTimer = QSharedPointer<QTimer>::create(this);
    if(!m_socketTimer){
        logError("Create Socket Monitor Timer failed");
        return false;
    }

    connect(m_socketTimer.get(), SIGNAL(timeout()), this, SLOT(handleSocketTimeOut()));
    m_socketTimer->setInterval(TIMEOUT_INTERVAL);
    m_socketTimer->start();
    return true;
}

bool AppController::initSeriallScannerTimer()
{
    appLog(QString("[提示]等待连接扫码枪设备 ..."), LogColor::COLOR_TIPS);
    m_serialScannerTimer = QSharedPointer<QTimer>::create(this);
    if(!m_serialScannerTimer){
        logError("Create Serial sanner Monitor Timer failed");
        return false;
    }

    connect(m_serialScannerTimer.get(), SIGNAL(timeout()), this, SLOT(handleSerialScannerTimeOut()));
    m_serialScannerTimer->setInterval(TIMEOUT_SERIAL_SCANNER);
    m_serialScannerTimer->start();
    return true;
}

bool AppController::initTestDeviceServer()
{
    m_clientSocket = QSharedPointer<QUdpSocket>::create(this);
    if(!m_clientSocket){
        logError("Create Socket failed");
        return false;
    }
    if(!m_clientSocket->bind(QHostAddress::AnyIPv4, PANELTOOL_TEST_DEVICE_PORT)) {
        appLog("Bind socket failed...");
        return false;
    }
    m_clientSocket->setSocketOption(QAbstractSocket::LowDelayOption, 1);
    connect(m_clientSocket.data(), &QUdpSocket::readyRead, this, &AppController::handleReadyRead);
    //connect(m_clientSocket.data(), QOverload<QAbstractSocket::SocketError>::of(&QUdpSocket::errorOccurred), this, &AppController::handleError);

//    m_connectTimeOutCheck = QSharedPointer<QTimer>::create(this);
//    if(!m_connectTimeOutCheck) {
//        logError("Create connect  check Timer failed");
//        return false;
//    }
//    m_connectTimeOutCheck->setInterval(TIMEOUT_CONNECTION);
//    connect(m_connectTimeOutCheck.get(), SIGNAL(timeout()), this, SLOT(handleConnectTimeOut()));

    return true;
}

bool AppController::initFixtureDeviceServer()
{
    if(m_fixtureClientSocket){
        m_fixtureClientSocket->close();
        m_fixtureClientSocket = nullptr;
    }
    m_fixtureClientSocket = QSharedPointer<QUdpSocket>::create(this);
    if(!m_fixtureClientSocket) {
        appLog("Create fixture Socket failed ...",LogColor::COLOR_FAILED,false);
        return false;
    }
    if(!m_fixtureClientSocket->bind(QHostAddress::AnyIPv4, PANELTOOL_FIXTURE_DEVICE_PORT)) {
        appLog("Bind fixture socket failed ...",LogColor::COLOR_FAILED,false);
        return false;
    }

    m_fixtureClientSocket->setSocketOption(QAbstractSocket::LowDelayOption, 1);
    connect(m_fixtureClientSocket.data(), &QUdpSocket::readyRead, this, &AppController::handleReadyReadFixture);

    return true;
}

bool AppController::initScannerSerialPort()
{
    m_serialPort.setPortName(m_usedSeriesPort);
    m_serialPort.setBaudRate(QSerialPort::Baud9600);
    m_serialPort.setDataBits(QSerialPort::Data8);
    m_serialPort.setParity(QSerialPort::NoParity);
    m_serialPort.setStopBits(QSerialPort::OneStop);
    m_serialPort.setFlowControl(QSerialPort::NoFlowControl);
    static bool needPrint = true;
    if (m_serialPort.open(QIODevice::ReadWrite)) {

        m_scannerSerialReader = QSharedPointer<ScannerSerialReader>::create(&m_serialPort, this);
        QObject::connect(m_scannerSerialReader.get(), &ScannerSerialReader::errorOccurred, [this](){
            emit setSerialPortState(false);
        });

        QObject::connect(m_scannerSerialReader.get(), &ScannerSerialReader::newDataAvailable, [&](const QByteArray &data){
            qDebug() << "Received data: " << data;
            QString varValue = QString::fromUtf8(data);
            if (varValue.size() < 28) {
                appLog(QString("扫码枪信息错误"), LogColor::COLOR_ERROR);
                return false;
            }

            m_manufactureDate = varValue.sliced(0, 8);
            emit manufactureDateChanged(m_manufactureDate);
            m_scannerHw = varValue.sliced(8, 6);
            emit scannerHwChanged(m_scannerHw);
            m_scannerDeviceId = varValue.sliced(14);
            emit scannerDeviceIdChanged(m_scannerDeviceId);
            return true;
        });
        appLog("[提示]扫码枪连接成功...", LogColor::COLOR_SUCCESS);
        setSerialPortState(true);
        needPrint = true;
        return true;
    }

    if (needPrint) {
        appLog("[提示]扫码枪未连接...", LogColor::COLOR_TIPS);
        needPrint = false;
    }
    setSerialPortState(false);
    return false;
}

void AppController::handleConnected(int state, const QString& deviceID, const QString & sw, const QString & hw)
{
    appLog(QString("handleConnected state:%1 deviceId:%2 sw:%3 hw:%4").arg(state).arg(deviceID, sw, hw),LogColor::COLOR_INFO, false);

    if(state == RequestResult::SUCCESS){
        m_handShakeOkTestDevice  = true;
    }else {
        m_handShakeOkTestDevice  = false;
    }
    setConnectState(state, deviceID, sw, hw);
}

void AppController::handleFixtureConnected(int state, const QString &deviceID, const QString &appVersion, const QString &bootVersion, const QString &hardwareVersion, const QString &produceDate)
{
    if(state == RequestResult::SUCCESS){
        m_handShakeOKFixture  = true;
    }else {
        m_handShakeOKFixture  = false;
    }
    appLog(QString("handleConnected state:%1").arg(state),LogColor::COLOR_INFO, false);
    setFixtureConnectState(state, deviceID, appVersion, bootVersion, hardwareVersion, produceDate);
}

void AppController::handleDisConnected()
{
    appLog("Server is disconnected ...");
    m_socketTimer->stop();
}

void AppController::handleReadyRead()
{
    QByteArray data; // = m_clientSocket->readAll();
    data.resize(m_clientSocket->pendingDatagramSize());
    quint16 port;
    m_clientSocket->readDatagram(data.data(), data.size(), &m_serverAddr, &port);
    /// Process the received data.
    QSharedPointer<Message> msg = QSharedPointer<Message>::create();
    memcpy(msg.get(), data.data(), data.size());
    QMutexLocker locker(&m_msgQueueMutex);
    m_msgQueue.enqueue(msg);
}

void AppController::handleReadyReadFixture()
{
    QByteArray data; // = m_clientSocket->readAll();
    data.resize(m_fixtureClientSocket->pendingDatagramSize());
    quint16 port;
    m_fixtureClientSocket->readDatagram(data.data(), data.size(), &m_fixtureServerAddr, &port);
    /// Process the received data.
    QSharedPointer<Message> msg = QSharedPointer<Message>::create();
    //qDebug()<<"data"<<data;
    memcpy(msg.get(), data.data(), data.size());
    QMutexLocker locker(&m_msgQueueMutex);
    m_msgQueue.enqueue(msg);
}

void AppController::handleError(QAbstractSocket::SocketError error)
{
    const QMetaObject &metaObject = QAbstractSocket::staticMetaObject;
    int enumIndex = metaObject.indexOfEnumerator("SocketError");
    QMetaEnum socketErrorEnum = metaObject.enumerator(enumIndex);
    const char *errorString = socketErrorEnum.valueToKey(error);

    if (errorString) {
         appLog(QString("Socket error: %1").arg(errorString));
    } else {
         appLog(QString("Unknown socket error"));
    }
}

void AppController::handleSocketTimeOut()
{
    // if(!handleSpecialTest()) return;

    handleHandshakeWithTestDevice();

    hanldeHeartBeatWithTestDevice();

    handleHandshakeWithFixtureDevice();

    hanldeHeartBeatWithFixtureDevice();


    if(checkExistTaskRunning()){
        m_taskTimeoutCounter++;
    }

    if(m_taskTimeoutCounter > TIMEOUT_TASK) {
        appLog(" It's time out to test a task ! please check your device !", LogColor::COLOR_WARNING, false);
        if(checkExistTaskRunning()){
            setTaskFailed();
        }
    }
    if(m_handShakeOkTestDevice){
        requestHeartBeatTestDevice();
    }
    if(m_handShakeOKFixture){
        requestHeartBeatFixture();
    }

    //appLog("This is a heart beat messsage...");
}

void AppController::handleConnectTimeOut()
{
    setConnectState(RequestResult::TIMEOUT);
}

void AppController::handleSerialScannerTimeOut()
{
    QList<QSerialPortInfo> serialPortList = QSerialPortInfo::availablePorts();

    // 遍历串口列表
    QStringList allAvailableSeriesPorts;
    foreach (const QSerialPortInfo &serialPortInfo, serialPortList) {
        qDebug() << "serialPortInfo.portName() :" << serialPortInfo.portName();
        if (serialPortInfo.portName() != "COM1")
            allAvailableSeriesPorts.append(serialPortInfo.portName());
    }
    setSeriesPorts(allAvailableSeriesPorts);
}

void AppController::handleUsedSeriesPortChanged(const QString &port)
{
    m_serialPort.close();
    m_serialScannerConnect = initScannerSerialPort();
    m_appSettings->setValue("serialPort", port);

    if (!m_serialScannerConnect) {
        m_serialPort.close();
        m_serialScannerConnect = false;
    }
}

void AppController::handleMessage(int result, QString msg)
{
    if (!msg.isEmpty()) {
        //appLog(QString("Socket data info: %1 [result:%2]").arg(msg).arg(result), LogColor::COLOR_INFO, false);
    } else {
        appLog(QString("Unknown socket error  [result:%1]").arg(result), LogColor::COLOR_INFO, false);
    }
}

void AppController::handleHandshakeWithTestDevice()
{
    if(!m_handShakeOkTestDevice){
        if( (m_connectState == RequestResult::FAILED || m_connectState == RequestResult::TIMEOUT) && m_handshakeWithTestDeviceCounter > TIMEOUT_HAND_SHAKE) {
            requestConnect();
            m_handshakeWithFixtureDeviceCounter = 0;
        }else if((m_connectState == RequestResult::FAILED || m_connectState == RequestResult::TIMEOUT) && m_handshakeWithTestDeviceCounter <= TIMEOUT_HAND_SHAKE) {
            m_handshakeWithTestDeviceCounter++;
        }
        static int timeoutCounter = TIMEOUT_HAND_SHAKE;
        //if(m_connectState != RequestResult::SUCCESS) {
            if(timeoutCounter >= TIMEOUT_HAND_SHAKE){
                //initTestDeviceServer();
                requestConnect();
                //setConnectState(RequestResult::TESTING);
                timeoutCounter = 0;
            }
            timeoutCounter++;
        //}
    }
}

void AppController::hanldeHeartBeatWithTestDevice()
{
    if(!m_handShakeOkTestDevice) return;
    m_heartBeatCounter++;
    if(m_heartBeatCounter > TIMEOUT_HEART_BEAT) {
        setConnectState(RequestResult::TIMEOUT);
        appLog(" It's time out to connect with server ! please check your test device !", LogColor::COLOR_WARNING, false);
        if(checkExistTaskRunning()){
            setTaskFailed();
        }
        m_heartBeatCounter = 0;
        appLog(QString("待测设备连接超时,等待连接中..."), LogColor::COLOR_WARNING, false);
        m_handShakeOkTestDevice = false;
        //requestConnect();
    }
}

void AppController::handleHandshakeWithFixtureDevice()
{
    if(!m_handShakeOKFixture){
        if( (m_fixtureConnectState == RequestResult::FAILED || m_fixtureConnectState == RequestResult::TIMEOUT) && m_handshakeWithFixtureDeviceCounter > TIMEOUT_HAND_SHAKE) {
            requestFixtureConnect();
            m_handshakeWithFixtureDeviceCounter = 0;
        }else if((m_fixtureConnectState == RequestResult::FAILED || m_fixtureConnectState == RequestResult::TIMEOUT) && m_handshakeWithFixtureDeviceCounter <= TIMEOUT_HAND_SHAKE) {
            m_handshakeWithFixtureDeviceCounter++;
        }
        static int timeoutCounterFixture = TIMEOUT_HAND_SHAKE;
        //if(m_handShakeOKFixture != RequestResult::SUCCESS) {
            if(timeoutCounterFixture >= TIMEOUT_HAND_SHAKE){
                //initFixtureDeviceServer();
                requestFixtureConnect();
                //setFixtureConnectState(RequestResult::TESTING);
                timeoutCounterFixture = 0;
            }
            timeoutCounterFixture++;
        //}
    }
}

void AppController::hanldeHeartBeatWithFixtureDevice()
{
    if(!m_handShakeOKFixture) return;
    m_heartBeatCounterFixture++;
    if(m_heartBeatCounterFixture > TIMEOUT_HEART_BEAT) {
        setFixtureConnectState(RequestResult::TIMEOUT);
        appLog(" It's time out to connect with server ! please check your fiture device !", LogColor::COLOR_WARNING, false);
        if(checkExistTaskRunning()){
            setTaskFailed();
        }
        m_heartBeatCounterFixture = 0;
        appLog(QString("夹具设备连接超时,等待连接中..."), LogColor::COLOR_WARNING,false);
        m_handShakeOKFixture = false;
        requestFixtureConnect();
    }
}

void AppController::buildSingleBoardTestingExecutionChain()
{
    connect(this, &AppController::hwSettingTestStateChanged, this, &AppController::handleHwSettingTestStateChanged, Qt::UniqueConnection);
    connect(this, &AppController::voltageTestingChanged, this, &AppController::handleVoltageTestingChanged, Qt::UniqueConnection);
    connect(this, &AppController::electricityTestingStateChanged, this, &AppController::handleElectricityTestingStateChanged, Qt::UniqueConnection);
    connect(this, &AppController::idleElectricityTestingStateChanged, this, &AppController::handleIdleElectricityTestingStateChanged, Qt::UniqueConnection);
    connect(this, &AppController::keyboardTestingStateChanged, this, &AppController::handleKeyboardTestingStateChanged, Qt::UniqueConnection);
    connect(this, &AppController::keyboardLightnessTestingStateChanged, this, &AppController::handleKeyboardLightnessTestingStateChanged, Qt::UniqueConnection);
    connect(this, &AppController::workingIndicatorTestingStateChanged, this, &AppController::handleWorkingIndicatorTestingStateChanged, Qt::UniqueConnection);
    connect(this, &AppController::hazardLightTestingStateChanged, this, &AppController::handleHazardLightTestingStateChanged, Qt::UniqueConnection);
    connect(this, &AppController::usbCommunicationTestingStateChanged, this, &AppController::handleUsbCommunicationTestingStateChanged, Qt::UniqueConnection);
    connect(this, &AppController::typeAChargeTestingStateChanged, this, &AppController::handleTypeAChargeTestingStateChanged, Qt::UniqueConnection);
    connect(this, &AppController::typeCChargeTestingStateChanged, this, &AppController::handleTypeCChargeTestingStateChanged, Qt::UniqueConnection);
    connect(this, &AppController::tfCardCommunicationTestingStateChanged, this, &AppController::handleTfCardCommunicationTestingStateChanged, Qt::UniqueConnection);
}

void AppController::buildPanelAssemblingTestExecutionChain()
{
    connect(this, &AppController::electricityTestingStateChanged, this, &AppController::handleElectricityTestingStateChanged, Qt::UniqueConnection);
    connect(this, &AppController::idleElectricityTestingStateChanged, this, &AppController::handleIdleElectricityTestingStateChanged, Qt::UniqueConnection);
    connect(this, &AppController::keyboardTestingStateChanged, this, &AppController::handleKeyboardTestingStateChanged, Qt::UniqueConnection);
    connect(this, &AppController::keyboardLightnessTestingStateChanged, this, &AppController::handleKeyboardLightnessTestingStateChanged, Qt::UniqueConnection);
    connect(this, &AppController::workingIndicatorTestingStateChanged, this, &AppController::handleWorkingIndicatorTestingStateChanged, Qt::UniqueConnection);
    connect(this, &AppController::hazardLightTestingStateChanged, this, &AppController::handleHazardLightTestingStateChanged, Qt::UniqueConnection);
    connect(this, &AppController::usbCommunicationTestingStateChanged, this, &AppController::handleUsbCommunicationTestingStateChanged, Qt::UniqueConnection);
    connect(this, &AppController::typeAChargeTestingStateChanged, this, &AppController::handleTypeAChargeTestingStateChanged, Qt::UniqueConnection);
    connect(this, &AppController::typeCChargeTestingStateChanged, this, &AppController::handleTypeCChargeTestingStateChanged, Qt::UniqueConnection);
    connect(this, &AppController::tfCardCommunicationTestingStateChanged, this, &AppController::handleTfCardCommunicationTestingStateChanged, Qt::UniqueConnection);
    connect(this, &AppController::apprearanceTestingChanged, this, &AppController::handleApprearanceTestingChanged, Qt::UniqueConnection);
    connect(this, &AppController::buttonIntegrityChckingChanged, this, &AppController::handleButtonIntegrityChckingChanged, Qt::UniqueConnection);
}

void AppController::buildIviBoardTestExecutionChain()
{
    connect(this, &AppController::voltageTestingChanged, this, &AppController::handleVoltageTestingChanged, Qt::UniqueConnection);
    connect(this, &AppController::osdTestStateChanged, this, &AppController::handleOsdTestStateChanged, Qt::UniqueConnection);
    connect(this, &AppController::screenBacklightTestStateChanged, this, &AppController::handleScreenBacklightTestStateChanged, Qt::UniqueConnection);
    connect(this, &AppController::touchScreenTestStateChanged, this, &AppController::handleTouchScreenTestStateChanged, Qt::UniqueConnection);
}

void AppController::buildIcmBoardTestExecutionChain()
{
    connect(this, &AppController::voltageTestingChanged, this, &AppController::handleVoltageTestingChanged, Qt::UniqueConnection);
    connect(this, &AppController::osdTestStateChanged, this, &AppController::handleOsdTestStateChanged, Qt::UniqueConnection);
    connect(this, &AppController::screenBacklightTestStateChanged, this, &AppController::handleScreenBacklightTestStateChanged, Qt::UniqueConnection);
    connect(this, &AppController::hornTestStateChanged, this, &AppController::handleHornTestStateChanged, Qt::UniqueConnection);
}

void AppController::disconnectAllSignals()
{
    disconnect(this, &AppController::hwSettingTestStateChanged, this, &AppController::handleHwSettingTestStateChanged);
    disconnect(this, &AppController::voltageTestingChanged, this, &AppController::handleVoltageTestingChanged);
    disconnect(this, &AppController::electricityTestingStateChanged, this, &AppController::handleElectricityTestingStateChanged);
    disconnect(this, &AppController::idleElectricityTestingStateChanged, this, &AppController::handleIdleElectricityTestingStateChanged);
    disconnect(this, &AppController::keyboardTestingStateChanged, this, &AppController::handleKeyboardTestingStateChanged);
    disconnect(this, &AppController::keyboardLightnessTestingStateChanged, this, &AppController::handleKeyboardLightnessTestingStateChanged);
    disconnect(this, &AppController::workingIndicatorTestingStateChanged, this, &AppController::handleWorkingIndicatorTestingStateChanged);
    disconnect(this, &AppController::hazardLightTestingStateChanged, this, &AppController::handleHazardLightTestingStateChanged);
    disconnect(this, &AppController::usbCommunicationTestingStateChanged, this, &AppController::handleUsbCommunicationTestingStateChanged);
    disconnect(this, &AppController::typeAChargeTestingStateChanged, this, &AppController::handleTypeAChargeTestingStateChanged);
    disconnect(this, &AppController::typeCChargeTestingStateChanged, this, &AppController::handleTypeCChargeTestingStateChanged);
    disconnect(this, &AppController::tfCardCommunicationTestingStateChanged, this, &AppController::handleTfCardCommunicationTestingStateChanged);
    disconnect(this, &AppController::apprearanceTestingChanged, this, &AppController::handleApprearanceTestingChanged);
    disconnect(this, &AppController::buttonIntegrityChckingChanged, this, &AppController::handleButtonIntegrityChckingChanged);
    disconnect(this, &AppController::touchScreenTestStateChanged, this, &AppController::handleTouchScreenTestStateChanged);
    disconnect(this, &AppController::osdTestStateChanged, this, &AppController::handleOsdTestStateChanged);
    disconnect(this, &AppController::screenBacklightTestStateChanged, this, &AppController::handleScreenBacklightTestStateChanged);
    disconnect(this, &AppController::hornTestStateChanged, this, &AppController::handleHornTestStateChanged);
}

void AppController::handleHwSettingTestStateChanged(int state)
{
    if (state == SUCCESS || m_autoTestKey) {
        if (testMode() == 1) {
            keyboardTesting();
        } else {
            voltageTesting();
        }
    } else if (state == FAILED) {
        setAutoTestState(checkAutoTestIsSuccess() ? SUCCESS : FAILED);
    }
}

void AppController::handleElectricityTestingStateChanged(int state)
{
    if (state == SUCCESS || m_autoTestKey) {
        idleElectricityTesting();
    } else if (state == FAILED) {
        setAutoTestState(checkAutoTestIsSuccess() ? SUCCESS : FAILED);
    }
}

void AppController::handleVoltageTestingChanged(int state)
{
    if (state == SUCCESS || m_autoTestKey) {
        if (testMode() == 0) {
            keyboardTesting();
        } else {
            osdTest();
        }
    } else if (state == FAILED) {
        setAutoTestState(checkAutoTestIsSuccess() ? SUCCESS : FAILED);
    }
}

void AppController::handleIdleElectricityTestingStateChanged(int state)
{
    if (state == SUCCESS) {
        setAutoTestState(checkAutoTestIsSuccess() ? SUCCESS : FAILED);
    } else if (state == FAILED) {
        setAutoTestState(checkAutoTestIsSuccess() ? SUCCESS : FAILED);
    }
}

void AppController::handleKeyboardTestingStateChanged(int state)
{
    if (state == SUCCESS || m_autoTestKey) {
        keyboardLightnessTesting("all", "on");
    } else if (state == FAILED) {
        setAutoTestState(checkAutoTestIsSuccess() ? SUCCESS : FAILED);
    }
}

void AppController::handleKeyboardLightnessTestingStateChanged(int state)
{
    if (state == SUCCESS || m_autoTestKey) {
        keyboardLightnessTesting("all", "off");
        workingIndicatorTesting("all", "on");

    } else if (state == FAILED) {
        keyboardLightnessTesting("all", "off");
        setAutoTestState(checkAutoTestIsSuccess() ? SUCCESS : FAILED);
    }
}

void AppController::handleWorkingIndicatorTestingStateChanged(int state)
{
    if (state == SUCCESS || m_autoTestKey) {
        workingIndicatorTesting("all", "off");
        hazardLightTesting("on");
    } else if (state == FAILED) {
        workingIndicatorTesting("all", "off");
        setAutoTestState(checkAutoTestIsSuccess() ? SUCCESS : FAILED);
    }
}

void AppController::handleHazardLightTestingStateChanged(int state)
{

    if (state == SUCCESS || m_autoTestKey) {
        hazardLightTesting("off");
        usbCommunicationTesting();
    } else if (state == FAILED) {
        hazardLightTesting("off");
        setAutoTestState(checkAutoTestIsSuccess() ? SUCCESS : FAILED);
    }
}

void AppController::handleUsbCommunicationTestingStateChanged(int state)
{
    if (state == SUCCESS || m_autoTestKey) {
        typeAChargeTesting();
    } else if (state == FAILED) {
        setAutoTestState(checkAutoTestIsSuccess() ? SUCCESS : FAILED);
    }
}

void AppController::handleTypeAChargeTestingStateChanged(int state)
{
    if (state == SUCCESS || m_autoTestKey) {
        typeCChargeTesting();
    } else if (state == FAILED) {
        setAutoTestState(checkAutoTestIsSuccess() ? SUCCESS : FAILED);
    }
}

void AppController::handleTypeCChargeTestingStateChanged(int state)
{
    if (state == SUCCESS || m_autoTestKey) {
        tfCardCommunicationTesting();
    } else if (state == FAILED) {
        setAutoTestState(checkAutoTestIsSuccess() ? SUCCESS : FAILED);
    }
}

void AppController::handleTfCardCommunicationTestingStateChanged(int state)
{
    if (state == SUCCESS || m_autoTestKey) {
        if (testMode() == 0) {
            electricityTesting();
        } else if (testMode() == 1) {
            apprearanceTest();
        }
    } else if (state == FAILED) {
        setAutoTestState(checkAutoTestIsSuccess() ? SUCCESS : FAILED);
    }
}

void AppController::handleApprearanceTestingChanged(int state)
{
    if (state == SUCCESS || m_autoTestKey) {
        buttonIntegrityChckingTest();
    } else if (state == FAILED) {
        setAutoTestState(checkAutoTestIsSuccess() ? SUCCESS : FAILED);
    }
}

void AppController::handleButtonIntegrityChckingChanged(int state)
{
    if (state == SUCCESS || m_autoTestKey) {
        if (testMode() == 1) {
            electricityTesting();
        } else {
            setAutoTestState(checkAutoTestIsSuccess() ? SUCCESS : FAILED);
        }
    } else if (state == FAILED) {
        setAutoTestState(checkAutoTestIsSuccess() ? SUCCESS : FAILED);
    }
}

void AppController::handleOsdTestStateChanged(int state)
{
    if (state == SUCCESS || m_autoTestKey) {
        screenBacklightTest();
    } else if (state == FAILED) {
        setAutoTestState(checkAutoTestIsSuccess() ? SUCCESS : FAILED);
    }
}

void AppController::handleScreenBacklightTestStateChanged(int state)
{
    if (state == SUCCESS || m_autoTestKey) {
        if (testMode() == 2) {
            touchScreenTest();
        } else if (testMode() == 3) {
            hornTest();
        }
    } else if (state == FAILED) {
        setAutoTestState(checkAutoTestIsSuccess() ? SUCCESS : FAILED);
    }
}

void AppController::handleTouchScreenTestStateChanged(int state)
{
    if (state == SUCCESS || m_autoTestKey) {
        setAutoTestState(checkAutoTestIsSuccess() ? SUCCESS : FAILED);
    } else if (state == FAILED) {
        setAutoTestState(checkAutoTestIsSuccess() ? SUCCESS : FAILED);
    }
}

void AppController::handleHornTestStateChanged(int state)
{
    if (state == SUCCESS || m_autoTestKey) {
        setAutoTestState(checkAutoTestIsSuccess() ? SUCCESS : FAILED);
    } else if (state == FAILED) {
        setAutoTestState(checkAutoTestIsSuccess() ? SUCCESS : FAILED);
    }
}

void AppController::handleTestModeChanged(const QString &mode)
{

}

// bool AppController::handleSpecialTest()
// {
//     if(m_bWatchDogTesting == RequestResult::TESTING/* || m_standbyState == RequestResult::TESTING|| m_bAccAwakenTesting || m_bMsgAwakenTesting*/) {
//         m_taskTimeoutCounter = 0;
//         m_rebootCounter++;
//         if(m_rebootCounter > TIMEOUT_REBOOT) {
//             appLog(QString("rebootCounter : %1").arg(m_rebootCounter), LogColor::COLOR_INFO, false);
//             requestHeartBeatTestDevice();
//             requestHeartBeatFixture();
//             m_rebootCounter = 0;
//         }
//         return false;
//     }


//     if(m_standbyState == RequestResult::TESTING){
//         static int standByCounter = 0;

//         if(standByCounter > TIMEOUT_STANDBY) {
//             if(m_connectState == RequestResult::TIMEOUT) {
//                 //setStandbyTestState(RequestResult::SUCCESS);
//                 requestCheckElecControl();
//                 standByCounter = 0;
//             }
//         }
//         standByCounter++;
//     }
//     return true;
// }


void AppController::sendData(Message &msg, uint8_t serverType)
{
    msg.crc = crc32(msg.payload, MESSAGE_PAYLOAD_MAX_SIZE);

    if(serverType == ServerType::SERVER_TEST_DEVICE) {
        if(m_clientSocket) {
            qint64 sended = m_clientSocket->writeDatagram((const char*)&msg, sizeof(msg), QHostAddress(m_serverIP), m_serverPort);
            appLog(QString("Send data size %1 [m_serverAddr:%2]").arg(sended).arg(m_serverIP), LogColor::COLOR_INFO, false);
        }else {

        }
    }else if(serverType == ServerType::SERVER_FIXTURE_DEVICE){
        if(m_fixtureClientSocket) {
            qint64 sended = m_fixtureClientSocket->writeDatagram((const char*)&msg, sizeof(msg), QHostAddress(m_fixtureServerIP), m_fixtureServerPort);
            appLog(QString("Send data size %1 [m_fixtureServerAddr:%2]").arg(sended).arg(m_fixtureServerIP), LogColor::COLOR_INFO, false);
        }
    }

}

bool AppController::checkConnect()
{
    if(m_fixtureConnectState != RequestResult::SUCCESS) {
        appLog("设备未连接 ...", LogColor::COLOR_WARNING);
        return false;
    }
    return true;
}

bool AppController::checkSingleTest(bool enableSingleTest)
{
    if(m_autoTestState == RequestResult::TESTING) return true;
    if(!enableSingleTest){
        if(!checkEnableSingleTest()){
            return false;
        }
    }
    return true;
}

bool AppController::commomRequestWithoutPayload(uint16_t serviceId, uint16_t cmdId, uint8_t serverType, uint8_t msgType, uint32_t head)
{
    QString type = QString("msgType:%1").arg(msgType);
    QString info = QString("[Socket data info]Send message:serverid:%1, cmdid:%2 ").arg(serviceId, cmdId) + type;
    //appLog(info, LogColor::COLOR_DEBUG, false);
    Message msg;
    memset(&msg, 0, sizeof(msg));
    msg.head = head;
    msg.serviceID = serviceId;
    msg.cmdID = cmdId;
    msg.messageType = msgType;
    msg.payloadLength = 0;

    sendData(msg, serverType);
    return true;
}

bool AppController::commomRequestWithPayload(QJsonObject jsPayload, uint16_t serviceId, uint16_t cmdId, uint8_t serverType, uint8_t msgType, uint32_t head)
{
    QString type = QString("msgType:%1").arg(msgType);
    QString info = QString("[Socket data info]Send message:serverid:%1, cmdid:%2 ").arg(serviceId, cmdId) + type;
    appLog(info, LogColor::COLOR_DEBUG, false);
    Message msg;
    memset(&msg, 0, sizeof(Message));
    msg.head = head;
    msg.serviceID = serviceId;
    msg.cmdID = cmdId;
    msg.messageType = msgType;

    try {
        QJsonDocument jsDoc(jsPayload);
        QByteArray byteArray = jsDoc.toJson(QJsonDocument::Compact);
        msg.payloadLength = byteArray.length();
        memcpy(msg.payload, reinterpret_cast<const uint8_t*>(byteArray.data()), msg.payloadLength);
    } catch (const std::exception& e) {
        appLog(QString("Handle message error %1").arg(e.what()), LogColor::COLOR_ERROR, false);
    }

    sendData(msg, serverType);
    return true;
}

void AppController::requestFixtureConnect()
{
    commomRequestWithoutPayload(SERVICE_ID_FIXTURE_COMMUNICAT_MANAGER, CMD_ID_FIXTURE_HAND_SHAKE, ServerType::SERVER_FIXTURE_DEVICE);
}

void AppController::requestConnect()
{
    commomRequestWithoutPayload(SERVICE_ID_COMMUNICATION_MANAGER, CMD_ID_HAND_SHAKE);
}

void AppController::requestHeartBeatTestDevice()
{
    commomRequestWithoutPayload(SERVICE_ID_COMMUNICATION_MANAGER, CMD_ID_HEART_BEAT);
}

void AppController::requestHeartBeatFixture()
{
    commomRequestWithoutPayload(SERVICE_ID_FIXTURE_COMMUNICAT_MANAGER, CMD_ID_FIXTURE_HEART_BEAT, ServerType::SERVER_FIXTURE_DEVICE);
}

void AppController::requestPowerOn()
{
    commomRequestWithoutPayload(SERVICE_ID_POWER_TEST, CMD_ID_POWER_ON_TEST);
}

// void AppController::requestCheckElecControl()
// {
//     commomRequestWithoutPayload(SERVICE_ID_FIXTURE_CHECK_MANAGER, CMD_ID_FIXTURE_CHECK_STANDBY_ELEC, ServerType::SERVER_FIXTURE_DEVICE);
// }

// void AppController::requestStandbyControl(bool onSwitch)
// {
//     QJsonObject jsonObj;
//     QJsonObject jsArray;
//     QJsonObject jsAcc, jsOn, jsKl30;
//     QJsonObject ctrlCmdObject;
//     if(onSwitch) {
//         ctrlCmdObject["acc"] = "on";
//         ctrlCmdObject["on"] = "on";
//         ctrlCmdObject["kl30"] = "on";
//     }else {
//         ctrlCmdObject["acc"] = "off";
//         ctrlCmdObject["on"] = "off";
//         ctrlCmdObject["kl30"] = "off";
//     }
//     jsonObj["ctrl_cmd"] = ctrlCmdObject;
//     //QJsonDocument jsonDoc = QJsonDocument(jsonObj);
//     //qDebug() << jsonDoc.toJson();
//     commomRequestWithPayload(jsonObj, SERVICE_ID_FIXTURE_CONTROL_MANAGER, CMD_ID_FIXTURE_POWER_CONTROL, ServerType::SERVER_FIXTURE_DEVICE);
// }

void AppController::requestStandby()
{
    commomRequestWithoutPayload(SERVICE_ID_POWER_TEST, CMD_ID_STANDBY_TEST);
}

void AppController::requestAccAwaken(const QString& step)
{
    QJsonObject jsObj;
    jsObj.insert("cmd_step", QJsonValue::fromVariant(step));
    commomRequestWithPayload(jsObj,SERVICE_ID_POWER_TEST, CMD_ID_ACC_AWAKEN_TEST);
}

void AppController::requestMsgAwaken(const QString& step)
{
    QJsonObject jsObj;
    jsObj.insert("cmd_step", QJsonValue::fromVariant(step));
    commomRequestWithPayload(jsObj, SERVICE_ID_POWER_TEST, CMD_ID_MSG_AWAKEN_TEST);
}

void AppController::requestUsbNetwork()
{
    commomRequestWithoutPayload(SERVICE_ID_COMMUNICATION_TEST, CMD_ID_USB_NETWORK_CARD_TEST);
}

void AppController::requestWifiConnect()
{
    commomRequestWithoutPayload(SERVICE_ID_COMMUNICATION_TEST, CMD_ID_WIFI_TEST);
}

void AppController::requestBackupBattery()
{
    commomRequestWithoutPayload(SERVICE_ID_POWER_TEST, CMD_ID_BACKUP_BATTERY_TEST);
}

// void AppController::requestBackupBatteryFixture(const QString &active)
// {
//     QJsonObject jsonObj;
//     QJsonObject ctrlCmdObject;
//     ctrlCmdObject["switch"] = active;
//     jsonObj["ctrl_cmd"] = ctrlCmdObject;
//     commomRequestWithPayload(jsonObj, SERVICE_ID_FIXTURE_CONTROL_MANAGER, CMD_ID_FIXTURE_BACKUP_BATTERY_CONTROL, ServerType::SERVER_FIXTURE_DEVICE);
// }

void AppController::requestSdCard()
{
    commomRequestWithoutPayload(SERVICE_ID_EXTERNAL_STORAGE_TEST, CMD_ID_SD_CARD_TEST);
}

void AppController::requestHsmEncryption()
{
    commomRequestWithoutPayload(SERVICE_ID_HSM_TEST, CMD_ID_HSM_ENCRYPTION_TEST);
}

void AppController::requestHsmChipId()
{
    commomRequestWithoutPayload(SERVICE_ID_HSM_TEST, CMD_ID_HSM_CHIP_ID_TEST);
}

void AppController::requestWatchDog(const QString& step)
{
    QJsonObject jsObj;
    jsObj.insert("cmd_step", QJsonValue::fromVariant(step));

    commomRequestWithPayload(jsObj, SERVICE_ID_POWER_TEST, CMD_ID_WATCH_DOG_TEST);
}

void AppController::requestSetHw(const QString &hw, const QString &version, const QString &date)
{
    QJsonObject jsObj;
    jsObj.insert("deviceId", QJsonValue::fromVariant(version));
    jsObj.insert("hardware_version", QJsonValue::fromVariant(hw));
    jsObj.insert("produce_date", QJsonValue::fromVariant(date));
    commomRequestWithPayload(jsObj, SERVICE_ID_OFFLINE_SETTING, CMD_ID_SET_HW_TEST);
}

void AppController::requestSetDeviceId(const QString &deviceId)
{
    QJsonObject jsObj;
    jsObj.insert("deviceId", QJsonValue::fromVariant(deviceId));
    commomRequestWithPayload(jsObj, SERVICE_ID_OFFLINE_SETTING, CMD_ID_SET_DEVICE_ID_TEST);
}

void AppController::requestCan()
{
    commomRequestWithoutPayload(SERVICE_ID_COMMUNICATION_TEST, CMD_ID_CAN_TEST);
}

// void AppController::requestCanFixture(const QString &active)
// {
//     QJsonObject jsonObj;
//     QJsonObject ctrlCmdObject;
//     ctrlCmdObject["active"] = active;
//     jsonObj["ctrl_cmd"] = ctrlCmdObject;
//     commomRequestWithPayload(jsonObj, SERVICE_ID_FIXTURE_CONTROL_MANAGER, CMD_ID_FIXTURE_CAN_CONTROL, ServerType::SERVER_FIXTURE_DEVICE);
// }

void AppController::requestT1()
{
    commomRequestWithoutPayload(SERVICE_ID_COMMUNICATION_TEST, CMD_ID_T1_NETWORK_TEST);
}

void AppController::requestDial()
{
    commomRequestWithoutPayload(SERVICE_ID_COMMUNICATION_TEST, CMD_ID_DIAL_UP_TEST);
}

void AppController::requestSearchSatellite()
{
    commomRequestWithoutPayload(SERVICE_ID_GNSS_TEST, CMD_ID_SEARCH_SATELLITE_TEST);
}

void AppController::requestHighLevel()
{
    commomRequestWithoutPayload(SERVICE_ID_IO_TEST, CMD_ID_HIGH_LEVELS_TEST);
}

void AppController::requestLowLevel()
{
    commomRequestWithoutPayload(SERVICE_ID_IO_TEST, CMD_ID_LOW_LEVELS_TEST);
}

void AppController::requestAdc()
{
    commomRequestWithoutPayload(SERVICE_ID_IO_TEST, CMD_ID_ADC_TEST);
}

void AppController::requestAntennaConnect()
{
    commomRequestWithoutPayload(SERVICE_ID_ANTENNA_TEST, CMD_ID_ANTENNA_CONNECT_TEST);
}

void AppController::requestAntennaOpen()
{
    commomRequestWithoutPayload(SERVICE_ID_ANTENNA_TEST, CMD_ID_ANTENNA_OPEN_TEST);
}

void AppController::requestAntennaShort()
{
    commomRequestWithoutPayload(SERVICE_ID_ANTENNA_TEST, CMD_ID_ANTENNA_SHORT_TEST);
}

// void AppController::requestAntennaShortFixture(const QString &shortCmd)
// {
//     QJsonObject jsonObj;
//     QJsonObject ctrlCmdObject;
//     ctrlCmdObject["short"] = shortCmd;
//     jsonObj["ctrl_cmd"] = ctrlCmdObject;
//     commomRequestWithPayload(jsonObj, SERVICE_ID_FIXTURE_CONTROL_MANAGER, CMD_ID_FIXTURE_ANTENNA_CONTROL, ServerType::SERVER_FIXTURE_DEVICE);
// }

void AppController::requestLin()
{
    commomRequestWithoutPayload(SERVICE_ID_COMMUNICATION_TEST, CMD_ID_LIN_TEST);
}

// void AppController::requestLinFixture(const QString &active)
// {
//     QJsonObject jsonObj;
//     QJsonObject ctrlCmdObject;
//     ctrlCmdObject["active"] = active;
//     jsonObj["ctrl_cmd"] = ctrlCmdObject;
//     commomRequestWithPayload(jsonObj, SERVICE_ID_FIXTURE_CONTROL_MANAGER, CMD_ID_FIXTURE_LIN_CONTROL, ServerType::SERVER_FIXTURE_DEVICE);
// }

void AppController::requestBatteryCharge()
{
    commomRequestWithoutPayload(SERVICE_ID_POWER_TEST, CMD_ID_BAKUP_BATTERY_CHARGE_TEST);
}

// void AppController::requestHighLevelFromFixture()
// {
//     QJsonObject jsonObj;
//     QJsonObject ctrlCmdObject;
//     ctrlCmdObject["io_ctrl"] = "high";
//     jsonObj["ctrl_cmd"] = ctrlCmdObject;
//     commomRequestWithPayload(jsonObj, SERVICE_ID_FIXTURE_CONTROL_MANAGER, CMD_ID_FIXTURE_IO_CONTROL, ServerType::SERVER_FIXTURE_DEVICE);
// }

// void AppController::requestLowLevelFromFixture()
// {
//     QJsonObject jsonObj;
//     QJsonObject ctrlCmdObject;
//     ctrlCmdObject["io_ctrl"] = "low";
//     jsonObj["ctrl_cmd"] = ctrlCmdObject;
//     commomRequestWithPayload(jsonObj, SERVICE_ID_FIXTURE_CONTROL_MANAGER, CMD_ID_FIXTURE_IO_CONTROL, ServerType::SERVER_FIXTURE_DEVICE);
// }

void AppController::requestEc20GPIO3FromDevice()
{
    QJsonObject jsonObj;
    jsonObj["ctrl_cmd"] = "high";
    commomRequestWithPayload(jsonObj, SERVICE_ID_CONTROL_MANAGE, CMD_ID_EC20_GPIO3_LEVEL);
}

void AppController::requestElectricityTesting()
{
    commomRequestWithoutPayload(static_cast<qint16>(SingleBoardServiceID::SingleBoardTesting),
                                static_cast<qint8>(SingleBoardTesting::ElectricityTesting));
}

void AppController::requestVoltageTesting()
{
    if (m_testMode == 0 || m_testMode == 1) {
        commomRequestWithoutPayload(static_cast<qint16>(SingleBoardServiceID::SingleBoardTesting),
                             static_cast<qint8>(SingleBoardTesting::VoltageTesting));
    } else if (m_testMode == 2 || m_testMode == 3) {
        commomRequestWithoutPayload(static_cast<qint16>(MultiScreenTestingServiceID::MultiScreenTesting),
                                 static_cast<qint8>(MultiScreenTesting::VoltageControl));
    }

}

void AppController::requestIdleElectricityTesting()
{
    commomRequestWithoutPayload(static_cast<qint16>(SingleBoardServiceID::SingleBoardTesting),
                                 static_cast<qint8>(SingleBoardTesting::IdleElectricityTesting));
}

void AppController::requestEncoderSpinning()
{
    commomRequestWithoutPayload(static_cast<qint16>(SingleBoardServiceID::HardwareTesting),
                                 static_cast<qint8>(HardwareTesting::EncoderSpinning));
    for (int i = 0; i < m_encoderState.count(); ++i) {
        m_encoderState[i] = false;
    }
}

void AppController::requestKeyboardTesting()
{
    m_currentServiceID = static_cast<qint16>(SingleBoardServiceID::HardwareTesting);
    m_currentCmdID = static_cast<qint8>(HardwareTesting::KeyboardTesting);

    for (int i = 0; i < m_keyState.count(); ++i) {
        m_keyState[i] = false;
    }
}

void AppController::requestKeyboardLightnessTesting(const QString &buttonBacklight, const QString &action)
{
    QJsonObject jsonObj;
    QJsonObject ctrlCmdObject;
    ctrlCmdObject["button_backlight"] = buttonBacklight;
    ctrlCmdObject["action"] = action;
    jsonObj["ctrl_cmd"] = ctrlCmdObject;

    m_currentServiceID = static_cast<qint16>(SingleBoardServiceID::HardwareTesting);
    m_currentCmdID = static_cast<qint8>(HardwareTesting::KeyboardLightnessTesting);

    commomRequestWithPayload(jsonObj, static_cast<qint16>(SingleBoardServiceID::HardwareTesting),
                                 static_cast<qint8>(HardwareTesting::KeyboardLightnessTesting));
}

void AppController::requestWorkingIndicatorTesting(const QString &buttonBacklight, const QString &action)
{
    QJsonObject jsonObj;
    QJsonObject ctrlCmdObject;
    ctrlCmdObject["button_backlight"] = buttonBacklight;
    ctrlCmdObject["action"] = action;
    jsonObj["ctrl_cmd"] = ctrlCmdObject;

    m_currentServiceID = static_cast<qint16>(SingleBoardServiceID::HardwareTesting);
    m_currentCmdID = static_cast<qint8>(HardwareTesting::WorkingIndicatorTesting);

    commomRequestWithPayload(jsonObj, static_cast<qint16>(SingleBoardServiceID::HardwareTesting),
                                static_cast<qint8>(HardwareTesting::WorkingIndicatorTesting));
}

void AppController::requestHazardLightTesting(const QString &action)
{
    QJsonObject jsonObj;
    QJsonObject ctrlCmdObject;
    ctrlCmdObject["action"] = action;
    jsonObj["ctrl_cmd"] = ctrlCmdObject;

    m_currentServiceID = static_cast<qint16>(SingleBoardServiceID::HardwareTesting);
    m_currentCmdID = static_cast<qint8>(HardwareTesting::HazardLightTesting);

    commomRequestWithPayload(jsonObj, m_currentServiceID, m_currentCmdID);
}

void AppController::exportTestResult(QXlsx::Document& xlsx, const QString &colunm, int state, int& successCounter, int& failedCounter, int& untestCounter , QString voltageValue)
{
    if(state == RequestResult::SUCCESS) {
        xlsx.write(colunm, QString("通过  ") + voltageValue, m_formatResultSuccess);
        successCounter++;
    }else if(state == RequestResult::UNTEST){
        xlsx.write(colunm, QString("未测试"), m_formatUnTest);
        untestCounter++;
    }else {
        xlsx.write(colunm, QString("失败"), m_formatResultFailed);
        failedCounter++;
    }
}

bool AppController::checkExistTaskRunning()
{
    //if(m_autoTestState == RequestResult::TESTING) return true;
    if( m_hwSettingState == RequestResult::TESTING ||
        m_editDateSettingState == RequestResult::TESTING ||
        m_deviceIdSettingState == RequestResult::TESTING ||
        m_electricityTestingState == RequestResult::TESTING ||
        m_voltageTestingState  == RequestResult::TESTING ||
        m_idleElectricityTestingState  == RequestResult::TESTING ||
//        m_encoderSpinningState == RequestResult::TESTING ||
        m_keyboardTestingState == RequestResult::TESTING ||
        m_keyboardLightnessTestingState == RequestResult::TESTING ||
        m_workingIndicatorTestingState  == RequestResult::TESTING ||
        m_usbCommunicationTestingState  == RequestResult::TESTING ||
        m_hazardLightTestingState == RequestResult::TESTING ||
        m_typeAChargeTestingState == RequestResult::TESTING ||
        m_typeCChargeTestingState == RequestResult::TESTING ||
        m_tfCardCommunicationTestingState == RequestResult::TESTING ||
        m_apprearanceTesting == RequestResult::TESTING ||
        m_buttonIntegrityChcking == RequestResult::TESTING ||
        m_osdTestState == RequestResult::TESTING ||
        m_screenBacklightTestState == RequestResult::TESTING ||
        m_touchScreenTestState == RequestResult::TESTING ||
        m_hornTestState == RequestResult::TESTING
        ) {

        return true;
    }
    return false;
}

void AppController::setTaskFailed()
{
    if( m_accAwakenState == RequestResult::TESTING ) {
        setAccAwakenTestState(RequestResult::TIMEOUT);
    }
    if( m_msgAwakenState == RequestResult::TESTING ) {
        setMsgAwakenTestState(RequestResult::TIMEOUT);
    }
    if( m_usbNetWorkState == RequestResult::TESTING ) {
        setUsbNetWorkTestState(RequestResult::TIMEOUT);
    }
    if( m_canNetworkState == RequestResult::TESTING ) {
        setCanTestState(RequestResult::TIMEOUT);
    }
    if( m_lowTestState == RequestResult::TESTING ) {
        setLowLevelState(RequestResult::TIMEOUT);
    }
    if( m_highTestState == RequestResult::TESTING ) {
        setHighLevelState(RequestResult::TIMEOUT);
    }
    if( m_antennaOpenTestState == RequestResult::TESTING ) {
        setAntennaOpenState(RequestResult::TIMEOUT);
    }
    if( m_hsmEncryptionState == RequestResult::TESTING ) {
        setHsmEncryptionTestState(RequestResult::TIMEOUT);
    }
    if( m_hwSettingState == RequestResult::TESTING ) {
        setHwSettingTestState(RequestResult::TIMEOUT);
    }
    if( m_batteryChargeTestState == RequestResult::TESTING ) {
        setBatteryChargeTestState(RequestResult::TIMEOUT);
    }

    if( m_editDateSettingState == RequestResult::TESTING ) {
        setEditDateSettingTestState(RequestResult::TIMEOUT);
    }

    if (m_electricityTestingState == RequestResult::TESTING) {
        setElectricityTestingState(RequestResult::TIMEOUT);
    }

    if (m_voltageTestingState  == RequestResult::TESTING) {
        setVoltageTestingState(RequestResult::TIMEOUT);
    }

    if (m_idleElectricityTestingState  == RequestResult::TESTING) {
        setIdleElectricityTestingState(RequestResult::TIMEOUT);
    }

    if (m_encoderSpinningState == RequestResult::TESTING) {
        setEncoderSpinningState(RequestResult::TIMEOUT);
    }

    if (m_keyboardTestingState == RequestResult::TESTING) {
        setKeyboardTestingState(RequestResult::TIMEOUT);
    }

    if (m_keyboardLightnessTestingState == RequestResult::TESTING) {
        setKeyboardLightnessTestingState(RequestResult::TIMEOUT);
    }
}

bool AppController::initAutoTest()
{
    return false;
}

bool AppController::initTestChain()
{
    bool ok = true;
//    ok = connect(this, &AppController::encoderSpinningStateChanged, this, [this](int state){
//        if (state == SUCCESS && m_exportState) {
//            keyboardTesting();
//        }
//    });
//    ok = connect(this, &AppController::keyboardTestingStateChanged, this, [this](int state){
//        if (state == SUCCESS && m_exportState) {
//            keyboardLightnessTesting("all", "on");
//        }
//    });
//    ok = connect(this, &AppController::keyboardLightnessTestingStateChanged, this, [this](int state){
//        keyboardLightnessTesting("all", "off");
//        if (state == SUCCESS && m_exportState) {
//            workingIndicatorTesting("all", "on");
//        }
//    });
//    ok = connect(this, &AppController::workingIndicatorTestingStateChanged, this, [this](int state){
//        workingIndicatorTesting("all", "off");
//        if (state == SUCCESS && m_exportState) {
//        }
//    });
    return ok;
}

void AppController::AppendTask(uint8_t serviceId, uint8_t cmdId, std::function<bool ()> func)
{
//    AutoTestTask autoTestTask;
//    autoTestTask.m_taskId = m_autoTestList.size();
//    autoTestTask.m_serviceId = serviceId;
//    autoTestTask.m_cmdId = cmdId;
//    autoTestTask.m_func = func;

//    m_autoTestList.push_back(autoTestTask);

//    printf("add task count : %d", autoTestTask.m_taskId);
}

void AppController::runAutoTest()
{
//    QString errorMsg = "";
//    while(m_running) {
//        std::unique_lock<std::mutex> lock(m_cvMutex);
//        if(exeOneTask()){
//            if(m_cv.wait_for(lock, std::chrono::seconds(AUTO_TEST_TASK_TIMEOUT)) == std::cv_status::timeout) {
//                printf("Execute task timeout ! [id:%d]", m_currentTaskId);
//                //errorMsg = QString("Execute task timeout ! [id:%1] [serverid:%2] [cmdid:%3]").arg(m_currentTaskId, m_autoTestList[m_currentTaskId].m_serviceId, m_autoTestList[m_currentTaskId].m_cmdId);
//                m_running = false;
//                m_autoTestState = 2;
//            }
//            m_currentTaskId++;
//            if(m_currentTaskId >= m_autoTestList.size()) {
//                m_running = false;
//                m_autoTestState = 0;
//            }
//        }else {
//            printf("Auto test task error ! [id:%d]", m_currentTaskId);
//            //errorMsg = QString("Execute task timeout ! [id:%1] [serverid:%2] [cmdid:%3]").arg(m_currentTaskId, m_autoTestList[m_currentTaskId].m_serviceId, m_autoTestList[m_currentTaskId].m_cmdId);
//            m_autoTestState = 1;
//        }
//    }
//    printf("Auto test execute end ...");
//    emit setAutoTestState(m_autoTestState, errorMsg);
}

bool AppController::exeOneTask()
{
//    if(m_autoTestList.size() <= 0 || m_currentTaskId >= m_autoTestList.size())
//        return false;
//    if(m_autoTestList[m_currentTaskId].m_func){
//        m_autoTestList[m_currentTaskId].m_func();
//    }else {
//        printf("task func error [id:%d]", m_currentTaskId);
//    }
    return true;
}

bool AppController::exportExcel()
{
    int successCounter = 0, failedCounter = 0, unTestCounter = 0;
    QXlsx::Document xlsx;
    xlsx.setColumnWidth(1, 3, 20.0);
    xlsx.renameSheet("Sheet1", "测试报告");

    QXlsx::Format format, formatTitle, formatService, formatFeature;
    format.setHorizontalAlignment(Format::AlignHCenter);
    format.setVerticalAlignment(Format::AlignVCenter);
    format.setFontBold(true);
    format.setFontSize(20);
    format.setFontColor(QColor(Qt::white));
    format.setPatternBackgroundColor(QColor("#668f32"));

    formatTitle.setHorizontalAlignment(Format::AlignHCenter);
    formatTitle.setVerticalAlignment(Format::AlignVCenter);
    formatTitle.setFontBold(true);
    formatTitle.setFontSize(14);
    formatTitle.setPatternBackgroundColor(QColor("#00aaff"));

    formatService.setHorizontalAlignment(Format::AlignHCenter);
    formatService.setVerticalAlignment(Format::AlignVCenter);
    formatService.setFontBold(true);
    formatService.setFontSize(12);

    formatFeature.setHorizontalAlignment(Format::AlignHCenter);
    formatFeature.setVerticalAlignment(Format::AlignVCenter);
    formatFeature.setFontSize(12);

    m_formatResultSuccess.setHorizontalAlignment(Format::AlignHCenter);
    m_formatResultSuccess.setVerticalAlignment(Format::AlignVCenter);
    m_formatResultSuccess.setFontSize(10);
    m_formatResultSuccess.setFontBold(true);
    m_formatResultSuccess.setFontColor(QColor("#00FF00"));

    m_formatResultFailed.setHorizontalAlignment(Format::AlignHCenter);
    m_formatResultFailed.setVerticalAlignment(Format::AlignVCenter);
    m_formatResultFailed.setFontSize(10);
    m_formatResultFailed.setFontBold(true);
    m_formatResultFailed.setFontColor(QColor("#FF0000"));

    m_formatUnTest.setHorizontalAlignment(Format::AlignHCenter);
    m_formatUnTest.setVerticalAlignment(Format::AlignVCenter);
    m_formatUnTest.setFontSize(10);
    m_formatUnTest.setFontBold(true);
    m_formatUnTest.setFontColor(QColor("#666666"));

    m_formatNormal.setHorizontalAlignment(Format::AlignHCenter);
    m_formatNormal.setVerticalAlignment(Format::AlignVCenter);
    m_formatNormal.setFontSize(10);
    m_formatNormal.setFontBold(true);
    m_formatNormal.setFontColor(QColor("#0000FF"));

    xlsx.write("A1", "测试报告", format);
    xlsx.mergeCells("A1:C3");
    xlsx.write("A4", "服务名称", formatTitle);
    xlsx.write("B4", "测试项目", formatTitle);
    xlsx.write("C4", "测试结果", formatTitle);

    if (testMode() == 0) {
        xlsx.write("A5", "面板单板测试", formatService);
        xlsx.mergeCells("A5:A18");
        xlsx.write("B5", "电压测试", formatFeature);
        xlsx.write("B6", "整机电流测试", formatFeature);
        exportTestResult(xlsx, "C5", voltageTestingState(), successCounter, failedCounter, unTestCounter, m_voltageValue);
        exportTestResult(xlsx, "C6", electricityTestingState(), successCounter, failedCounter, unTestCounter);

        xlsx.write("B7", "待机电流测试", formatFeature);
        xlsx.write("B8", "按键旋钮测试", formatFeature);
        xlsx.write("B9", "按键背光测试", formatFeature);
        xlsx.write("B10", "按键工作指示灯测试", formatFeature);

        exportTestResult(xlsx, "C7", idleElectricityTestingState(), successCounter, failedCounter, unTestCounter);
        exportTestResult(xlsx, "C8", keyboardTestingState(), successCounter, failedCounter, unTestCounter);
        exportTestResult(xlsx, "C9", keyboardLightnessTestingState(), successCounter, failedCounter, unTestCounter);
        exportTestResult(xlsx, "C10", workingIndicatorTestingState(), successCounter, failedCounter, unTestCounter);

        xlsx.write("B11", "危报背光指示灯、危报工作指示灯及危报开关测试", formatFeature);
        xlsx.write("B12", "USB通讯测试", formatFeature);
        xlsx.write("B13", "TYPE-A充电测试", formatFeature);
        xlsx.write("B14", "TYPE-C充电测试", formatFeature);
        xlsx.write("B15", "TF卡通讯测试", formatFeature);

        qDebug() << "idleElectricityTestingState(): " << idleElectricityTestingState();
        exportTestResult(xlsx, "C11", hazardLightTestingState(), successCounter, failedCounter, unTestCounter);
        exportTestResult(xlsx, "C12", usbCommunicationTestingState(), successCounter, failedCounter, unTestCounter);
        exportTestResult(xlsx, "C13", typeAChargeTestingState(), successCounter, failedCounter, unTestCounter);
        exportTestResult(xlsx, "C14", typeCChargeTestingState(), successCounter, failedCounter, unTestCounter);
        exportTestResult(xlsx, "C15", tfCardCommunicationTestingState(), successCounter, failedCounter, unTestCounter);
    } else if (testMode() == 1) {
        xlsx.write("A6", "面板装配测试", formatService);
        xlsx.mergeCells("A6:A17");
        xlsx.write("B6", "整机电流测试", formatFeature);
        exportTestResult(xlsx, "C6", electricityTestingState(), successCounter, failedCounter, unTestCounter);

        xlsx.write("B7", "待机电流测试", formatFeature);
        xlsx.write("B8", "按键旋钮测试", formatFeature);
        xlsx.write("B9", "按键背光测试", formatFeature);
        xlsx.write("B10", "按键工作指示灯测试", formatFeature);

        exportTestResult(xlsx, "C7", idleElectricityTestingState(), successCounter, failedCounter, unTestCounter);
        exportTestResult(xlsx, "C8", keyboardTestingState(), successCounter, failedCounter, unTestCounter);
        exportTestResult(xlsx, "C9", keyboardLightnessTestingState(), successCounter, failedCounter, unTestCounter);
        exportTestResult(xlsx, "C10", workingIndicatorTestingState(), successCounter, failedCounter, unTestCounter);

        xlsx.write("B11", "危报背光指示灯、危报工作指示灯及危报开关测试", formatFeature);
        xlsx.write("B12", "USB通讯测试", formatFeature);
        xlsx.write("B13", "TYPE-A充电测试", formatFeature);
        xlsx.write("B14", "TYPE-C充电测试", formatFeature);
        xlsx.write("B15", "TF卡通讯测试", formatFeature);
        xlsx.write("B16", "外观检测", formatFeature);
        xlsx.write("B17", "按键及旋钮机械结构检测", formatFeature);

        exportTestResult(xlsx, "C11", hazardLightTestingState(), successCounter, failedCounter, unTestCounter);
        exportTestResult(xlsx, "C12", usbCommunicationTestingState(), successCounter, failedCounter, unTestCounter);
        exportTestResult(xlsx, "C13", typeAChargeTestingState(), successCounter, failedCounter, unTestCounter);
        exportTestResult(xlsx, "C14", typeCChargeTestingState(), successCounter, failedCounter, unTestCounter);
        exportTestResult(xlsx, "C15", tfCardCommunicationTestingState(), successCounter, failedCounter, unTestCounter);
        exportTestResult(xlsx, "C16", apprearanceTesting(), successCounter, failedCounter, unTestCounter);
        exportTestResult(xlsx, "C17", buttonIntegrityChcking(), successCounter, failedCounter, unTestCounter);
    } else if (testMode() == 2) {
        xlsx.write("A5", "双联屏IVI测试", formatService);
        xlsx.mergeCells("A5:A8");
        xlsx.write("B5", "电压测试", formatFeature);
        xlsx.write("B6", "屏幕显示测试", formatFeature);
        xlsx.write("B7", "屏幕背光测试", formatFeature);
        xlsx.write("B8", "触摸屏测试", formatFeature);

        exportTestResult(xlsx, "C5", voltageTestingState(), successCounter, failedCounter, unTestCounter, m_voltageValue);
        exportTestResult(xlsx, "C6", osdTestState(), successCounter, failedCounter, unTestCounter);
        exportTestResult(xlsx, "C7", screenBacklightTestState(), successCounter, failedCounter, unTestCounter);
        exportTestResult(xlsx, "C8", touchScreenTestState(), successCounter, failedCounter, unTestCounter);
    } else if (testMode() == 3) {
        xlsx.write("A5", "双联屏ICM测试", formatService);
        xlsx.mergeCells("A5:A8");
        xlsx.write("B5", "电压测试", formatFeature);
        xlsx.write("B6", "屏幕显示测试", formatFeature);
        xlsx.write("B7", "屏幕背光测试", formatFeature);
        xlsx.write("B8", "喇叭测试", formatFeature);

        exportTestResult(xlsx, "C5", voltageTestingState(), successCounter, failedCounter, unTestCounter, m_voltageValue);
        exportTestResult(xlsx, "C6", osdTestState(), successCounter, failedCounter, unTestCounter);
        exportTestResult(xlsx, "C7", screenBacklightTestState(), successCounter, failedCounter, unTestCounter);
        exportTestResult(xlsx, "C8", hornTestState(), successCounter, failedCounter, unTestCounter);
    }

//    xlsx.write("A28", "下线配置测试", formatService);
//    xlsx.mergeCells("A28:A29");
//    xlsx.write("B28", "设备ID测试", formatFeature);
//    xlsx.write("B29", "硬件版本号测试", formatFeature);

//    exportTestResult(xlsx, "C28", m_deviceIdSettingState, successCounter, failedCounter, unTestCounter);
//    exportTestResult(xlsx, "C29", m_hwSettingState, successCounter, failedCounter, unTestCounter);

    QXlsx::Format formatSumary;
    formatSumary.setHorizontalAlignment(Format::AlignHCenter);
    formatSumary.setVerticalAlignment(Format::AlignVCenter);
    formatSumary.setFontBold(true);
    formatSumary.setFontSize(20);
    formatSumary.setFontColor(QColor(Qt::white));
    formatSumary.setPatternBackgroundColor(QColor("#668f32"));
    xlsx.write("A20", "测试汇总", format);
    xlsx.mergeCells("A20:C20");
    xlsx.write("B23", "条数", formatService);
    xlsx.write("A24", "测试通过", formatService);
    xlsx.write("A25", "测试失败", formatService);
    xlsx.write("A26", "未测试条数", formatService);
    xlsx.write("A27", "已测试条数", formatService);
    xlsx.write("A28", "测试通过率", formatService);
    xlsx.write("B24", successCounter, m_formatResultSuccess);
    xlsx.write("B25", failedCounter, m_formatResultFailed);
    xlsx.write("B26", unTestCounter, m_formatNormal);
    xlsx.write("B27", successCounter+failedCounter, m_formatNormal);
    if((successCounter+failedCounter) == 0) {
        xlsx.write("B28", "0%", m_formatNormal);
    }else {
        xlsx.write("B28", QString("%1%").arg(successCounter*100 / (successCounter + failedCounter) ), m_formatNormal);
    }

    xlsx.write("A29", "图形统计", format);
    xlsx.mergeCells("A29:C31");

    Chart *pieChart = xlsx.insertChart(32, 0, QSize(400, 300));
    pieChart->setChartType(Chart::CT_BarChart);
    pieChart->setChartLegend(Chart::Top);
    pieChart->setChartTitle("统计结果");
    pieChart->addSeries(CellRange("A23:B26"), NULL, true, true, true);

    QDateTime dateTime = QDateTime::currentDateTime();
    xlsx.write("A49", "设备信息", format);
    xlsx.mergeCells("A49:C51");

    xlsx.write("A52", "设备ID", formatService);
    xlsx.write("A53", "软件版本号", formatService);
    xlsx.write("A54", "硬件版本号", formatService);
    xlsx.write("A55", "夹具设备IP地址", formatService);
    xlsx.write("A56", "夹具设备IP端口", formatService);
    xlsx.write("A57", "报告日期", formatService);
    xlsx.write("B52", m_scannerDeviceId, m_formatNormal);
    xlsx.mergeCells("B52:C52");
    xlsx.write("B53", m_sw, m_formatNormal);
    xlsx.mergeCells("B53:C53");
    xlsx.write("B54", m_scannerHw, m_formatNormal);
    xlsx.mergeCells("B54:C54");
    xlsx.write("B55", m_fixtureServerIP, m_formatNormal);
    xlsx.mergeCells("B55:C55");
    xlsx.mergeCells("B56:C56");
    QString port = UNKNOWN_MESSAGE;
    if(m_fixtureServerPort != 0){
        port = std::to_string(m_fixtureServerPort).c_str();
    }
    xlsx.write("B56", m_fixtureServerPort, m_formatNormal);
    xlsx.write("B57", dateTime.toString("yyyy年MM月dd日 hh:mm:ss"), m_formatNormal);
    xlsx.mergeCells("B57:C57");

    if (failedCounter == 0 && unTestCounter == 0) {
        m_reportPath.append(QString("_通过") + QString(".xlsx"));
    } else {
        m_reportPath.append(QString("_不通过") + QString(".xlsx"));
    }
    m_reportPath.replace("\r", "");
    if(xlsx.saveAs(m_reportPath)){
        return RequestResult::SUCCESS;
    }else {
        return RequestResult::FAILED;
    }
}

bool AppController::exportLog()
{
    QDir exeDir = QDir::currentPath();
    QDateTime dateTime = QDateTime::currentDateTime();
    QString logFile = exeDir.filePath( QString("PanelToolApp.log"));
    QString targetFile = m_reportDir.filePath( dateTime.toString("测试日志_yyyyMMdd_hhmmss_zzz") + QString(".log"));
    targetFile.replace("\\", "/");
    m_logPath = targetFile;
    if(QFile::exists(logFile)){
        if(QFile::exists(targetFile))
            QFile::remove(targetFile);
        if(QFile::copy(logFile, targetFile)) {
            return RequestResult::SUCCESS;
        }
    }
    return RequestResult::FAILED;
}

void AppController::handleHeartBeat()
{

}

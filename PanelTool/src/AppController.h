/**
 * @file       AppController.h
* @brief    	Handle All the bessiness
* @details  	contain the tcp/ip socket communitation and task logic.
*               Due to the non-universal definition of the protocol, there is a lot of redundant code.
* @author		xuqiang
* @email		xu.qiang@zlingsmart.com
* @date        2023-08-09
* @version     V0.0.1
* @copyright	Copyright (c) 2023-2024  ZlingSmart Company Ltd.
**********************************************************************************
* @attention    linux
* 硬件平台: (可选) \n
* SDK版本： (可选)
* @par 修改日志:
* <table>
* <tr><th>Date        <th>Version  <th>Author    <th>Description
* <tr><td>2023/04/17  <td>1.0      <td>zlingsmart  <td>创建初始版本
* </table>
*
**********************************************************************************
*/
#ifndef APPCONTROLLER_H
#define APPCONTROLLER_H

#include <QObject>
#include <QQmlApplicationEngine>
#include <QtNetwork/QTcpSocket>
#include <QtNetwork/QUdpSocket>
#include <QtSerialPort/QSerialPort>
#include <QtSerialPort/QSerialPortInfo>
#include <QSharedPointer>
#include <QThreadPool>
#include <QRunnable>
#include <QMutex>
#include <QQueue>
#include <QMutexLocker>
#include <QTimer>
#include <QAtomicInt>
#include <QDir>
#include <QJsonObject>
#include <xlsxdocument.h>
#include <QSettings>
#include "CommonDefine.h"
#include "LogModel.h"
#include "ExportWorker.h"
#include "AutoTestService.h"
#include "ScannerSerialReader.h"

class ExportWorker;
class MessageWorker;
class MessageProcessor;
class SettingsWrapper;
class AppController : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString appVersion READ appVersion WRITE setAppVersion NOTIFY appVersionChanged FINAL)
    Q_PROPERTY(int fixtureConnectState READ fixtureConnectState WRITE setFixtureConnectState NOTIFY fixtureConnectStateChanged FINAL)
    Q_PROPERTY(int connectState READ connectState WRITE setConnectState NOTIFY connectStateChanged FINAL)
    Q_PROPERTY(QAbstractListModel* logModel READ logModel NOTIFY logModelChanged FINAL)
    Q_PROPERTY(int accAwakenTestState READ accAwakenTestState WRITE setAccAwakenTestState NOTIFY accAwakenTestStateChanged FINAL)
    Q_PROPERTY(int msgAwakenTestState READ msgAwakenTestState WRITE setMsgAwakenTestState NOTIFY msgAwakenTestStateChanged FINAL)
    Q_PROPERTY(int usbNetWorkTestState READ usbNetWorkTestState WRITE setUsbNetWorkTestState NOTIFY usbNetWorkTestStateChanged FINAL)
    Q_PROPERTY(int hsmEncryptionTestState READ hsmEncryptionTestState WRITE setHsmEncryptionTestState NOTIFY hsmEncryptionTestStateChanged FINAL)
    Q_PROPERTY(int hwSettingTestState READ hwSettingTestState WRITE setHwSettingTestState NOTIFY hwSettingTestStateChanged FINAL)
    Q_PROPERTY(int editDateSettingTestState READ editDateSettingTestState WRITE setEditDateSettingTestState NOTIFY editDateSettingTestStateChanged FINAL)
    Q_PROPERTY(bool exportState READ exportState WRITE setExportState NOTIFY exportStateChanged FINAL)
    Q_PROPERTY(int canTestState READ canTestState WRITE setCanTestState NOTIFY canTestStateChanged FINAL)
    Q_PROPERTY(int highLevelState READ highLevelState WRITE setHighLevelState NOTIFY highLevelStateChanged FINAL)
    Q_PROPERTY(int lowLevelState READ lowLevelState WRITE setLowLevelState NOTIFY lowLevelStateChanged FINAL)
    Q_PROPERTY(int antennaOpenState READ antennaOpenState WRITE setAntennaOpenState NOTIFY antennaOpenStateChanged FINAL)
    Q_PROPERTY(int batteryChargeTestState READ batteryChargeTestState WRITE setBatteryChargeTestState NOTIFY batteryChargeTestStateChanged FINAL)
    Q_PROPERTY(bool singleTest READ singleTest WRITE setSingleTest NOTIFY singleTestChanged FINAL)
    Q_PROPERTY(int autoTestState READ autoTestState WRITE setAutoTestState NOTIFY autoTestStateChanged FINAL)
    Q_PROPERTY(QString scannerHw READ scannerHw WRITE setScannerHw NOTIFY scannerHwChanged FINAL)
    Q_PROPERTY(QString scannerDeviceId READ scannerDeviceId WRITE setScannerDeviceId NOTIFY scannerDeviceIdChanged FINAL)
    Q_PROPERTY(QString manufactureDate READ manufactureDate WRITE setManufactureDate NOTIFY manufactureDateChanged FINAL)

    Q_PROPERTY(int electricityTestingState READ electricityTestingState WRITE setElectricityTestingState NOTIFY electricityTestingStateChanged)
    Q_PROPERTY(int voltageTestingState READ voltageTestingState WRITE setVoltageTestingState NOTIFY voltageTestingChanged)
    Q_PROPERTY(int idleElectricityTestingState READ idleElectricityTestingState WRITE setIdleElectricityTestingState NOTIFY idleElectricityTestingStateChanged)
    Q_PROPERTY(int encoderSpinningState READ encoderSpinningState WRITE setEncoderSpinningState NOTIFY encoderSpinningStateChanged)
    Q_PROPERTY(int keyboardTestingState READ keyboardTestingState WRITE setKeyboardTestingState NOTIFY keyboardTestingStateChanged)
    Q_PROPERTY(int keyboardLightnessTestingState READ keyboardLightnessTestingState WRITE setKeyboardLightnessTestingState NOTIFY keyboardLightnessTestingStateChanged)
    Q_PROPERTY(int workingIndicatorTestingState READ workingIndicatorTestingState WRITE setWorkingIndicatorTestingState NOTIFY workingIndicatorTestingStateChanged)
    Q_PROPERTY(int hazardLightTestingState READ hazardLightTestingState WRITE setHazardLightTestingState NOTIFY hazardLightTestingStateChanged)
    Q_PROPERTY(int usbCommunicationTestingState READ usbCommunicationTestingState WRITE setUsbCommunicationTestingState NOTIFY usbCommunicationTestingStateChanged FINAL)
    Q_PROPERTY(int testMode READ testMode NOTIFY testModeChanged WRITE setTestMode FINAL)
    Q_PROPERTY(int typeAChargeTestingState READ typeAChargeTestingState WRITE setTypeAChargeTestingState NOTIFY typeAChargeTestingStateChanged FINAL)
    Q_PROPERTY(int typeCChargeTestingState READ typeCChargeTestingState WRITE setTypeCChargeTestingState NOTIFY typeCChargeTestingStateChanged FINAL)
    Q_PROPERTY(int tfCardCommunicationTestingState READ tfCardCommunicationTestingState WRITE setTfCardCommunicationTestingState NOTIFY tfCardCommunicationTestingStateChanged FINAL)
    Q_PROPERTY(int apprearanceTesting READ apprearanceTesting WRITE setApprearanceTesting NOTIFY apprearanceTestingChanged FINAL)
    Q_PROPERTY(int buttonIntegrityChcking READ buttonIntegrityChcking WRITE setButtonIntegrityChcking NOTIFY buttonIntegrityChckingChanged FINAL)
    Q_PROPERTY(int osdTestState READ osdTestState WRITE setOsdTestState NOTIFY osdTestStateChanged FINAL)
    Q_PROPERTY(int screenBacklightTestState READ screenBacklightTestState WRITE setScreenBacklightTestState NOTIFY screenBacklightTestStateChanged FINAL)
    Q_PROPERTY(int touchScreenTestState READ touchScreenTestState WRITE setTouchScreenTestState NOTIFY touchScreenTestStateChanged FINAL)
    Q_PROPERTY(int hornTestState READ hornTestState WRITE setHornTestState NOTIFY hornTestStateChanged FINAL)
    Q_PROPERTY(QStringList seriesPorts READ seriesPorts WRITE setSeriesPorts NOTIFY seriesPortsChanged FINAL)
    Q_PROPERTY(QString usedSeriesPort READ usedSeriesPort WRITE setUsedSeriesPort NOTIFY usedSeriesPortChanged FINAL)
    Q_PROPERTY(bool autoTestKey READ autoTestKey WRITE setAutoTestKey NOTIFY autoTestKeyChanged)
    Q_PROPERTY(bool serialPortState READ serialPortState WRITE setSerialPortState NOTIFY serialPortStateChanged)

public:
    static AppController& getInstance();
    /**
    * @brief Init qml engine context
    * @param[in] engine the qml engine.
    * @return false: failed; true : success
    */
    void initQMLEngineContext(QQmlEngine* engine);
signals:
    void scannerHwChanged(const QString& hw);
    void scannerDeviceIdChanged(const QString& deviceId);
    void manufactureDateChanged(const QString &date);
    void appVersionChanged(const QString& version);
    void connectStateChanged(int state, const QString& deviceId, const QString & sw, const QString & hw);
    void fixtureConnectStateChanged(int state, const QString &deviceID = "", const QString &appVersion = "", const QString &bootVersion = "", const QString &hardwareVersion = "", const QString &produceDate = "");
    void logModelChanged(int value);
    void powerOnChanged(int state);
    void accAwakenTestStateChanged(int state);
    void msgAwakenTestStateChanged(int state);
    void connect4GG9XTestStateChanged(int state);
    void usbNetWorkTestStateChanged(int state);
    void wifiTestStateChanged(int state);
    void sdCardTestStateChanged(int state);
    void hsmEncryptionTestStateChanged(int state);
    void watchDogTestStateChanged(int state);
    void hwSettingTestStateChanged(int state,  const QString &hw, const QString &deviceID, const QString &date);
    void editDateSettingTestStateChanged(int state,  const QString &hw, const QString &deviceID, const QString &date);
    void deviceIdSettingTestStateChanged(int state, const QString& deviceId);
    void exportStateChanged(bool state, const QString& savePath);
    void canTestStateChanged(int state);
    void t1TestStateChanged(int state);
    void dialTestStateChanged(int state);
    void searchSatelliteTestStateChanged(int state);
    void highLevelStateChanged(int state);
    void lowLevelStateChanged(int state);
    void antennaConnectStateChanged(int state);
    void antennaOpenStateChanged(int state);
    void antennaShortStateChanged(int state);
    void batteryChargeTestStateChanged(int state);
    void singleTestChanged(bool enable);
    void autoTestStateChanged(int state);
    void serialPortStateChanged(bool state);

    void electricityTestingStateChanged(int state);
    void voltageTestingChanged(int state);
    void idleElectricityTestingStateChanged(int state);
    void encoderSpinningStateChanged(int state);
    void encoderKeyStateChanged(int keyValue, const QString &status);
    void keyboardTestingStateChanged(int state);
    void keyboardLightnessTestingStateChanged(int state);
    void workingIndicatorTestingStateChanged(int state);
    void keyStateChanged(int keyValue, bool status);
    void hazardLightTestingStateChanged(int state);
    void usbCommunicationTestingStateChanged(int state);
    void typeAChargeTestingStateChanged(int state);
    void typeCChargeTestingStateChanged(int state);
    void tfCardCommunicationTestingStateChanged(int state);
    void apprearanceTestingChanged(int state);
    void buttonIntegrityChckingChanged(int state);
    void osdTestStateChanged(int state);
    void screenBacklightTestStateChanged(int state);
    void touchScreenTestStateChanged(int state);
    void hornTestStateChanged(int state);
    void testModeChanged(int mode);
    void seriesPortsChanged(const QStringList &seriesPorts);
    void usedSeriesPortChanged(const QString &usedSeriesPort);
    void autoTestKeyChanged(bool state);

private:
    /**
    * @brief Connect the server
    * @detail QML should input server IP and Port.
    * @param[in] ip the server ip.
    * @param[in] port the server port.
    * @return false: failed; true : success
    */
    bool connectServer(const QString& ip = TEST_DEVICE_SERVER_IP, const QString & port = FIXTURE_SERVER_PORT );

    /**
    * @brief Connect the fiture server
    * @detail use default server IP and Port.
    * @param[in] ip the server ip.
    * @param[in] port the server port.
    * @return false: failed; true : success
    */
    bool connectFixtureServer(const QString& ip = FIXTURE_SERVER_IP, const QString & port = FIXTURE_SERVER_PORT );
public:
    /**
    * @brief Proactively disconnect.
    * @return false: failed; true : success
    */
    Q_INVOKABLE bool disConnectServer();
    /**
    * @brief acc/ing awaken Test.
    * @return false: failed; true : success
    */
    Q_INVOKABLE bool accAwakenTest();
    /**
    * @brief short message awaken Test.
    * @return false: failed; true : success
    */
    Q_INVOKABLE bool msgAwakenTest();
    /**
    * @brief Connect 4G and G9x Test.
    * @return false: failed; true : success
    */
    Q_INVOKABLE bool connect4GG9XTest();
    /**
    * @brief The USB network Test.
    * @return false: failed; true : success
    */
    Q_INVOKABLE bool usbNetworkTest();
    /**
    * @brief SD card Test.
    * @return false: failed; true : success
    */
    Q_INVOKABLE bool sdCardTest();

    /**
    * @brief HSM encryption Test.
    * @return false: failed; true : success
    */
    Q_INVOKABLE bool hsmEncryptionTest();
    /**
    * @brief Hardware setting Test.
    * @param[in] hw :  the hardware version.
    * @return false: failed; true : success
    */
    Q_INVOKABLE bool hwSettingTest(const QString &hw, const QString &deviceID, const QString &date);
    /**
    * @brief EditDate setting Test.
    * @param[in] hw :  the hardware version.
    * @return false: failed; true : success
    */
    Q_INVOKABLE bool editDateSettingTest(const QString &date);
    /**
    * @brief Device ID setting Test.
    * @param[in] deviceId :  the device id .
    * @return false: failed; true : success
    */
    Q_INVOKABLE bool deviceIdSettingTest(const QString& deviceId);

    /**
    * @brief Export the test result.
    * @param[in] savePath :  the export file save path .
    * @return false: failed; true : success
    */
    Q_INVOKABLE bool exportReport(const QString& savePath);
    /**
    * @brief GNSS search satellite test.
    * @return false: failed; true : success
    */
    Q_INVOKABLE bool searchSatelliteTest();
    /**
    * @brief high level test.
    * @return void
    */
    Q_INVOKABLE bool highLevelTest();
    /**
    * @brief low level test.
    * @return false: failed; true : success
    */
    Q_INVOKABLE bool lowLevelTest();
    /**
    * @brief antenna  open test.
    * @return false: failed; true : success
    */
    Q_INVOKABLE bool antennaOpenTest();

    /**
    * @brief The backup battery charge test.
    * @return false: failed; true : success
    */
    Q_INVOKABLE bool batteryChargeTest();

    /**
    * @brief The single test.
    * @param[in] pwd :  the password.
    * @return false: failed; true : success
    */
    Q_INVOKABLE bool singleTestCheck(const QString& pwd);
    /**
    * @brief The auto test.
    * @return false: failed; true : success
    */
    Q_INVOKABLE bool autoTest();
    /**
    * @brief Check whether have a test task is running.
    * @return true: exist / false : none
    */
    Q_INVOKABLE bool checkExistTaskRunning();


    Q_INVOKABLE bool electricityTesting();
    Q_INVOKABLE bool voltageTesting();
    Q_INVOKABLE bool idleElectricityTesting();
    Q_INVOKABLE bool keyboardTesting();
    Q_INVOKABLE bool keyboardLightnessTesting(const QString &buttonBacklight, const QString &action);
    Q_INVOKABLE bool workingIndicatorTesting(const QString &buttonBacklight, const QString &action);
    Q_INVOKABLE bool hazardLightTesting(const QString &action);
    Q_INVOKABLE bool usbCommunicationTesting();
    Q_INVOKABLE bool typeAChargeTesting();
    Q_INVOKABLE bool typeCChargeTesting();
    Q_INVOKABLE bool tfCardCommunicationTesting();
    Q_INVOKABLE bool apprearanceTest();
    Q_INVOKABLE bool buttonIntegrityChckingTest();
    Q_INVOKABLE bool osdTest();
    Q_INVOKABLE bool screenBacklightTest();
    Q_INVOKABLE bool touchScreenTest();
    Q_INVOKABLE bool hornTest();

    bool checkAutoTestIsSuccess();

public:
    QString appVersion();
    int fixtureConnectState();
    int connectState();
    int powerOn();
    int accAwakenTestState();
    int msgAwakenTestState();
    int connect4GG9XTestState();
    int usbNetWorkTestState();
    int wifiTestState();
    int sdCardTestState();
    int hsmEncryptionTestState();
    int hwSettingTestState();
    int editDateSettingTestState();
    int deviceIdSettingTestState();
    bool exportState();
    int canTestState();
    int t1TestState();
    int dialTestState();
    int searchSatelliteTestState();
    int highLevelState();
    int lowLevelState();
    int antennaConnectState();
    int antennaOpenState();
    int antennaShortState();
    int batteryChargeTestState();
    bool singleTest();
    int autoTestState();
    QString scannerDeviceId();
    QString scannerHw();
    QString manufactureDate();
    void setScannerHw(const QString& hw);
    void setScannerDeviceId(const QString& deviceId);
    void setManufactureDate(const QString& date);
    /**
    * @brief set application's version.
    * @param[in] version :  the application version.
    * @return void
    */
    void setAppVersion(const QString& version);

    /**
    * @brief set connect the server status.
    * @param[in] state :  the connection status, ref<ConnectStatus>.
    * @return void
    */
    void setFixtureConnectState(int state, const QString &deviceID = "", const QString &appVersion = "", const QString &bootVersion = "", const QString &hardwareVersion = "", const QString &produceDate = "");
    /**
    * @brief set connect the server status.
    * @param[in] state :  the connection status, ref<ConnectStatus>.
    * @param[in] deviceID : the device ID.
    * @param[in] sw : the software ID.
    * @param[in] hw : the hardware ID.
    * @return void
    */
    void setConnectState(int state, const QString& deviceID = UNKNOWN_MESSAGE, const QString & sw = UNKNOWN_MESSAGE, const QString & hw = UNKNOWN_MESSAGE );
    /**
    * @brief set acc awaken test status.
    * @param[in] state :  the status of  test result.
    * @return void
    */
    void setAccAwakenTestState(int state, const QString& mcuAcc= UNKNOWN_MESSAGE,  const QString& mcuOn= UNKNOWN_MESSAGE, const QString& g9x = UNKNOWN_MESSAGE,  const QString& g9xError = UNKNOWN_MESSAGE, const QString & ec20 = UNKNOWN_MESSAGE,  const QString & ec20Error = UNKNOWN_MESSAGE, const QString & mcu = UNKNOWN_MESSAGE, const QString & mcuError = UNKNOWN_MESSAGE);

    /**
    * @brief Set short message awaken test status.
    * @param[in] state :  the status of  test result.
    * @return void
    */
    void setMsgAwakenTestState(int state, const QString& mcuAcc= UNKNOWN_MESSAGE,  const QString& mcuOn= UNKNOWN_MESSAGE, const QString& g9x = UNKNOWN_MESSAGE,  const QString& g9xError = UNKNOWN_MESSAGE, const QString & ec20 = UNKNOWN_MESSAGE,  const QString & ec20Error = UNKNOWN_MESSAGE, const QString & mcu = UNKNOWN_MESSAGE, const QString & mcuError = UNKNOWN_MESSAGE);
    /**
    * @brief Set USB network test status.
    * @param[in] state :  the status of  test result.
    * @return void
    */
    void setUsbNetWorkTestState(int state, const QString& error = UNKNOWN_MESSAGE);
    /**
    * @brief Set HSM encryption test status.
    * @param[in] state :  the status of  test result.
    * @param[in] state :  the chipId of  test result.
    * @param[in] error :  the error info of  test result.
    * @return void
    */
    void setHsmEncryptionTestState(int state, const QString& chipId = UNKNOWN_MESSAGE, const QString& error = UNKNOWN_MESSAGE);
    /**
    * @brief Set Hardware version setting test status.
    * @param[in] state :  the status of  test result.
    * @param[in] hw : the hardware version.
    * @return void
    */
    void setHwSettingTestState(int state, const QString &hw = UNKNOWN_MESSAGE,
        const QString &deviceID = UNKNOWN_MESSAGE, const QString &date = UNKNOWN_MESSAGE, const QString& error = UNKNOWN_MESSAGE );
        /**
    * @brief Set EditDate setting test status.
    * @param[in] state :  the status of  test result.
    * @param[in] hw : the hardware version.
    * @return void
    */
    void setEditDateSettingTestState(int state, const QString &hw = UNKNOWN_MESSAGE,
        const QString &deviceID = UNKNOWN_MESSAGE, const QString &date = UNKNOWN_MESSAGE, const QString& error = UNKNOWN_MESSAGE );
    /**
    * @brief Set export report test status.
    * @param[in] state :  the status of  test result.
    * @return void
    */
    void setExportState(bool state);
    /**
    * @brief Set can test status.
    * @param[in] state :  the status of  test result.
    * @return void
    */
    void setCanTestState(int state, const QString& can1 = UNKNOWN_MESSAGE, const QString& can2 = UNKNOWN_MESSAGE, const QString& can3 = UNKNOWN_MESSAGE, const QString& can4 = UNKNOWN_MESSAGE, const QString& can5 = UNKNOWN_MESSAGE, const QString& can6 = UNKNOWN_MESSAGE, const QString& error = UNKNOWN_MESSAGE);
    /**
    * @brief Set high level test status.
    * @param[in] state :  the status of  test result.
    * @return void
    */
    void setHighLevelState(int state, const QString& gpio1 = UNKNOWN_MESSAGE, const QString& gpio2 = UNKNOWN_MESSAGE, const QString& gpio3 = UNKNOWN_MESSAGE, const QString& gpio4 = UNKNOWN_MESSAGE, const QString& error = UNKNOWN_MESSAGE);

    /**
    * @brief Set low level test status.
    * @param[in] state :  the status of  test result.
    * @return void
    */
    void setLowLevelState(int state, const QString& gpio1 = UNKNOWN_MESSAGE, const QString& gpio2 = UNKNOWN_MESSAGE, const QString& gpio3 = UNKNOWN_MESSAGE, const QString& gpio4 = UNKNOWN_MESSAGE, const QString& error = UNKNOWN_MESSAGE);


    /**
    * @brief Set antenna test status.
    * @param[in] state :  the status of  test result.
    * @return void
    */
    void setAntennaOpenState(int state, const QString& error = UNKNOWN_MESSAGE);

    /**
    * @brief Set battery charge test status.
    * @param[in] state :  the status of  test result.
    * @return void
    */
    void setBatteryChargeTestState(int state, const QString& error = UNKNOWN_MESSAGE);
    /**
    * @brief Set single test status.
    * @param[in] enable :  the enable of  single test.
    * @return void
    */
    void setSingleTest(bool enable);
    /**
    * @brief Set auto test status.
    * @param[in] state :  the state of  single test.
    * @param[in] error : the error infomation.
    * @return void
    */
    void setAutoTestState(int state, const QString& error = UNKNOWN_MESSAGE);

    int electricityTestingState() { return m_electricityTestingState; }
    int voltageTestingState() { return m_voltageTestingState; }
    int idleElectricityTestingState() { return m_idleElectricityTestingState; }
    int encoderSpinningState() { return m_encoderSpinningState; }
    int keyboardTestingState() { return m_keyboardTestingState; }
    int keyboardLightnessTestingState() { return m_keyboardLightnessTestingState; }
    int workingIndicatorTestingState() { return m_workingIndicatorTestingState; }
    int hazardLightTestingState() { return m_hazardLightTestingState; }
    int usbCommunicationTestingState() { return m_usbCommunicationTestingState; }
    int testMode() { return m_testMode; }
    int typeAChargeTestingState() { return m_typeAChargeTestingState; }
    int typeCChargeTestingState() { return m_typeCChargeTestingState; }
    int tfCardCommunicationTestingState() { return m_tfCardCommunicationTestingState; }
    int apprearanceTesting() { return m_apprearanceTesting; }
    int buttonIntegrityChcking() { return m_buttonIntegrityChcking; }
    int osdTestState() { return m_osdTestState; }
    int screenBacklightTestState() { return m_screenBacklightTestState; }
    int touchScreenTestState() { return m_touchScreenTestState; }
    int hornTestState() { return m_hornTestState; }
    QStringList seriesPorts() { return m_seriesPorts; }
    bool autoTestKey() { return m_autoTestKey; }
    bool serialPortState() { return m_serialPortState; }
    QString usedSeriesPort() { return m_usedSeriesPort; }

    void setElectricityTestingState(int state);
    void setVoltageTestingState(int state);
    void setIdleElectricityTestingState(int state);
    void setEncoderSpinningState(int state);
    void setKeyboardTestingState(int state);
    void setKeyboardLightnessTestingState(int state);
    void setWorkingIndicatorTestingState(int state);
    void setHazardLightTestingState(int state);
    void setUsbCommunicationTestingState(int state);
    void setTestMode(int state);
    void setTypeAChargeTestingState(int state);
    void setTypeCChargeTestingState(int state);
    void setTfCardCommunicationTestingState(int state);
    void setApprearanceTesting(int state);
    void setButtonIntegrityChcking(int state);
    void setOsdTestState(int state);
    void setScreenBacklightTestState(int state);
    void setTouchScreenTestState(int state);
    void setHornTestState(int state);
    void setSeriesPorts(const QStringList &list);
    void setAutoTestKey(bool state);
    void setSerialPortState(bool state);
    void setUsedSeriesPort(const QString &value);

public:
    explicit AppController(QObject *parent = nullptr);
    ~AppController();
public:

    /**
    * @brief get message from queue.
    * @return false: failed; true : success
    */
    QSharedPointer<Message> getMessage();

    /**
    * @brief Use the threadpool to process message.
    * @param[in] msgProcessor the message process object
    * @return void
    */
    void starProcess(MessageProcessor* msgProcessor);

    /**
    * @brief check whether threadpool has idle thread.
    * @return true:exist false:do not exist
    */
    bool checkThreadPoolIdle();
public:

    /**
    * @brief Get the log model pointer
    * @return model pointer
    */
    QAbstractListModel* logModel() const;

    /**
    * @brief append log message to UI.
    * @param[in] logLevel the log level
    * @param[in] log the message
    * @param[in] bShowOnUI to show the log on UI
    * @return void
    */
    Q_INVOKABLE void appLog(const QString& logMessage, LogColor logLevel = COLOR_INFO, bool bShowOnUI = true);
public:
    /**
    * @brief export the excel file.
    * @return true: success / false : failed
    */
    bool exportExcel();
    /**
    * @brief export the log file.
    * @return true: success / false : failed
    */
    bool exportLog();
public slots:
    ///@brief handle network.
    void handleConnected(int state, const QString& deviceID, const QString & sw, const QString & hw);
    void handleFixtureConnected(int state, const QString &deviceID, const QString &appVersion, const QString &bootVersion, const QString &hardwareVersion, const QString &produceDate);
    void handleDisConnected();
    void handleReadyRead();
    void handleReadyReadFixture();
    void handleError(QAbstractSocket::SocketError error);
    void handleSocketTimeOut();
    void handleConnectTimeOut();
    void handleSerialScannerTimeOut();
    void handleUsedSeriesPortChanged(const QString &port);
    void handleMessage(int result, QString msg);
    void handleHandshakeWithTestDevice();
    void hanldeHeartBeatWithTestDevice();
    void handleHandshakeWithFixtureDevice();
    void hanldeHeartBeatWithFixtureDevice();

    void buildSingleBoardTestingExecutionChain();
    void buildPanelAssemblingTestExecutionChain();
    void buildIviBoardTestExecutionChain();
    void buildIcmBoardTestExecutionChain();
    void disconnectAllSignals();

    void handleHwSettingTestStateChanged(int state);
    void handleElectricityTestingStateChanged(int state);
    void handleVoltageTestingChanged(int state);
    void handleIdleElectricityTestingStateChanged(int state);
    void handleKeyboardTestingStateChanged(int state);
    void handleKeyboardLightnessTestingStateChanged(int state);
    void handleWorkingIndicatorTestingStateChanged(int state);
    void handleHazardLightTestingStateChanged(int state);
    void handleUsbCommunicationTestingStateChanged(int state);
    void handleTypeAChargeTestingStateChanged(int state);
    void handleTypeCChargeTestingStateChanged(int state);
    void handleTfCardCommunicationTestingStateChanged(int state);
    void handleApprearanceTestingChanged(int state);
    void handleButtonIntegrityChckingChanged(int state);
    void handleOsdTestStateChanged(int state);
    void handleScreenBacklightTestStateChanged(int state);
    void handleTouchScreenTestStateChanged(int state);
    void handleHornTestStateChanged(int state);
    void handleTestModeChanged(const QString &mode);

    /**
    * @brief Set the heart beat counter value --
    * @return void
    */
    void handleHeartBeatCounter();

    /**
    * @brief Set the heart beat counter value --
    * @return void
    */
    void handleFixtureHeartBeatCounter();
    /**
    * @brief Set ACC/ING awaken test status.
    * @param[in] state :  the status of  test result.
    * @param[in] g9x :  the status of  g9x result.
    * @param[in] g9xError :  the error message of  g9x result.
    * @param[in] ec20 :  the status of  ec20 result.
    * @param[in] ec20Error :  the error message of  ec20 result.
    * @param[in] mcu :  the status of  mcu result.
    * @param[in] mcuError :  the error message of  mcu result.
    * @return void
    */
    void handleAccAwaken(int state, const QString& mcuAcc= UNKNOWN_MESSAGE,  const QString& mcuOn= UNKNOWN_MESSAGE, const QString& g9x = UNKNOWN_MESSAGE, const QString & ec20 = UNKNOWN_MESSAGE, const QString & mcu = UNKNOWN_MESSAGE,  const QString& g9xError = UNKNOWN_MESSAGE,  const QString & ec20Error = UNKNOWN_MESSAGE, const QString & mcuError = UNKNOWN_MESSAGE);

    /**
    * @brief Set short message awaken test status.
    * @param[in] state :  the status of  test result.
    * @param[in] g9x :  the status of  g9x result.
    * @param[in] g9xError :  the error message of  g9x result.
    * @param[in] ec20 :  the status of  ec20 result.
    * @param[in] ec20Error :  the error message of  ec20 result.
    * @param[in] mcu :  the status of  mcu result.
    * @param[in] mcuError :  the error message of  mcu result.
    * @return void
    */
    void handleMsgAwaken(int state, const QString& mcuAcc= UNKNOWN_MESSAGE,  const QString& mcuOn= UNKNOWN_MESSAGE, const QString& g9x = UNKNOWN_MESSAGE, const QString & ec20 = UNKNOWN_MESSAGE, const QString & mcu = UNKNOWN_MESSAGE,  const QString& g9xError = UNKNOWN_MESSAGE,  const QString & ec20Error = UNKNOWN_MESSAGE, const QString & mcuError = UNKNOWN_MESSAGE);

    /**
    * @brief Set USB network connection test status.
    * @param[in] state :  the status of  test result.
    * @param[in] error :  the status of  error message result.
    * @return void
    */
    void handleUsbNetwork(int state, const QString& error = UNKNOWN_MESSAGE);
    /**
    * @brief Set SD Card test status.
    * @param[in] state :  the status of  test result.
    * @param[in] error :  the status of  error message result.
    * @return void
    */
    void handleSDCard(int state, const QString& error = UNKNOWN_MESSAGE);

    /**
    * @brief Handle hsm encyption test result.
    * @param[in] state :  the status of  test result.
    * @param[in] chipId :  the chipId of  test result.
    * @param[in] error :  the status of  error message result.
    * @return void
    */
    void handleHsmEncryption(int state, const QString& chipId = UNKNOWN_MESSAGE, const QString& error = UNKNOWN_MESSAGE);
    /**
    * @brief Set Hardware version setting test status.
    * @param[in] state :  the status of  test result.
    * @param[in] hw :  the hardware number.
    * @param[in] error :  the status of  error message result.
    * @return void
    */
    void handleHwSetting(int state, const QString &hw = UNKNOWN_MESSAGE,
                const QString &deviceID = UNKNOWN_MESSAGE, const QString &date = UNKNOWN_MESSAGE, const QString& error = UNKNOWN_MESSAGE);

    /**
    * @brief Set Device ID setting test status.
    * @param[in] state :  the status of  test result.
    * @param[in] error :  the status of  error message result.
    * @return void
    */
    void handleDeviceIdSetting(int state, const QString& deviceId = UNKNOWN_MESSAGE, const QString& error = UNKNOWN_MESSAGE);

    /**
    * @brief Handle the export excel besiness.
    * @param[in] state :  the status of  test result.true:success/false:failed
    * @return void
    */
    void handleExportExcel(bool state);

    /**
    * @brief Handle the export log besiness.
    * @param[in] state :  the status of  test result.true:success/false:failed
    * @return void
    */
    void handleExportLog(bool state);

    /**
    * @brief Handle can with fixture besiness.
    * @param[in] state :  the status of  test result.true:success/false:failed
    * @param[in] activeResult :  the status of  ctrl_cmd_return  result.
    * @param[in] error :  the status of  error message result.
    * @return void
    */
    void handleCanFixture(int state, const QString& activeResult = UNKNOWN_MESSAGE, const QString& error = UNKNOWN_MESSAGE);
    /**
    * @brief Set adc  test status.
    * @param[in] state :  the status of  test result.
    * @param[in] voltage :  the voltage of  adc test.
    * @param[in] error :  the status of  error message result.
    * @return void
    */
    void handleAdc(int state, const QString& voltage = UNKNOWN_MESSAGE, const QString& error = UNKNOWN_MESSAGE);


    /**
    * @brief Set backup battery charge  test status.
    * @param[in] state :  the status of  test result.
    * @param[in] error :  the status of  error message result.
    * @return void
    */
    void handleBatteryCharge(int state, const QString& error = UNKNOWN_MESSAGE);

    /**
    * @brief Set fixture power controller.
    * @param[in] state :  the status of  test result.
    * @param[in] mpuError :  the status of mpu error message result.
    * @param[in] mcuError :  the status of mcu error message result.
    * @return void
    */
    void handleFixturePowerControl(int state, const QString& retAcc = UNKNOWN_MESSAGE, const QString& retOn = UNKNOWN_MESSAGE, const QString& retKl30 = UNKNOWN_MESSAGE, const QString& mpuError = UNKNOWN_MESSAGE, const QString& mcuError = UNKNOWN_MESSAGE);

    /**
    * @brief Set fixture G9_sys_wake10 controller.
    * @param[in] state :  the status of  test result.
    * @param[in] error :  the status of error  message result.
    * @return void
    **/
    void handleAutoTest(int state, const QString& error = UNKNOWN_MESSAGE);



    void handleElectricityTestingResult(bool testResult, const QString &current_value);
    void handleVoltageTestingResult(bool testResult, const QString &,
        const QString &);
    void handleVoltageTestingResultForMultiScreen(bool testResult, const QString &voltage_value,
        const QString &voltage_value1, const QString &voltage_value2, const QString &voltage_value3);
    void handleIdleElectricityTestingResult(bool testResult, const QString &current_value);
    void handleEncoderSpinningResult(bool testResult, const QString &tpye,
                                     const QString &action, const QString &error_msg);
    void handleKeyboardTestingResult(bool testResult, const QString &tpye,
                                     const QString &action, const QString &error_msg);
    /**
    * @brief Reset all the test state.
    * @return void .
    */
    Q_INVOKABLE void resetAllTestState();
    /**
    * @brief Check Single test switch is opened.
    * @return true: open false: unopen.
    */
    bool checkEnableSingleTest();
    /**
    * @briefttilise the export work.
    * @return true : success false: failed.
    */
    bool initExportWork();
    /**
    * @brief Initilise the socket time which can monitor handshake heartbeat and so on.
    * @return true : success false: failed.
    */
    bool initSocketTimer();
    /**
    * @brief Initilise the serial time which can monitor handshake heartbeat and so on.
    * @return true : success false: failed.
    */
    bool initSeriallScannerTimer();
    /**
    * @brief Initilise the test device server.
    * @return true : success false: failed.
    */
    bool initTestDeviceServer();

    /**
    * @brief Initilise the fixture device server.
    * @return true : success false: failed.
    */
    bool initFixtureDeviceServer();

    /**
    * @brief Initilise the scanner serial port device.
    * @return true : success false: failed.
    */
    bool initScannerSerialPort();
    /**
    * @brief Send data to server.
    * @param[in] msg the message that will be send.
    * @param[in] serverType: ref<ServerType>.
    * @return void
    */
    void sendData(Message& msg, uint8_t serverType = ServerType::SERVER_TEST_DEVICE);
    /**
    * @brief check the network.
    * @return void
    */
    bool checkConnect();
    /**
    * @brief check the network.
    * @param[in] enableSingleTest : true is enable false: do not.
    * @return void
    */
    bool checkSingleTest(bool enableSingleTest = false);
    /**
    * @brief A common API to send request message without payload.
    * @param[in] serviceId the message that will be send.
    * @param[in] cmdId: the message idthat will be send.
    * @param[in] serverType: ref<ServerType>.
    * @param[in] msgType: the message type that will be send.
    * @param[in] head : the message head that will be send.
    * @return void
    */
    bool commomRequestWithoutPayload(uint16_t serviceId, uint16_t cmdId, uint8_t serverType = ServerType::SERVER_FIXTURE_DEVICE,  uint8_t msgType = MessageType::REQUEST_TYPE, uint32_t head = MESSAHE_HEAD);

    /**
    * @brief A common API to send request message with payload.
    * @param[in] jsPayload : the message payload that will be send.
    * @param[in] serviceId the message that will be send.
    * @param[in] cmdId: the message idthat will be send.
    * @param[in] serverType: ref<ServerType>.
    * @param[in] msgType: the message type that will be send.
    * @param[in] head : the message head that will be send.
    * @return void
    */
    bool commomRequestWithPayload(QJsonObject jsPayload, uint16_t serviceId, uint16_t cmdId, uint8_t serverType = ServerType::SERVER_FIXTURE_DEVICE, uint8_t msgType = MessageType::REQUEST_TYPE, uint32_t head = MESSAHE_HEAD);
    /**
    * @brief request connect to server,and send data to server.
    * @return void
    */
    void requestFixtureConnect();
    void requestConnect();
    void requestHeartBeatTestDevice();
    void requestHeartBeatFixture();
    void requestPowerOn();
    void requestStandby();
    void requestAccAwaken(const QString& step);
    void requestMsgAwaken(const QString& step);
    void requestUsbNetwork();
    void requestWifiConnect();
    void requestBackupBattery();
    void requestSdCard();
    void requestHsmEncryption();
    void requestHsmChipId();
    void requestWatchDog(const QString& step);
    void requestSetHw(const QString &hw, const QString &version, const QString &date);
    void requestSetDeviceId(const QString& deviceId);
    void requestCan();
    void requestT1();
    void requestDial();
    void requestSearchSatellite();
    void requestHighLevel();
    void requestLowLevel();
    void requestAdc();
    void requestAntennaConnect();
    void requestAntennaOpen();
    void requestAntennaShort();
    void requestLin();
    void requestBatteryCharge();
    void requestEc20GPIO3FromDevice();

    void requestElectricityTesting();
    void requestVoltageTesting();
    void requestIdleElectricityTesting();
    void requestEncoderSpinning();
    void requestKeyboardTesting();
    void requestKeyboardLightnessTesting(const QString &buttonBacklight, const QString &action);
    void requestWorkingIndicatorTesting(const QString &buttonBacklight, const QString &action);
    void requestHazardLightTesting(const QString &action);

private:
    /**
    * @brief Handle the export test result.
    * @param[in] xlsx : the xlsx file you need to write.
    * @param[in] colunm : the colum you need to write.
    * @param[in] state :  the status of  test result.true:success/false:failed
    * @param[out] successCounter : the counter of success.
    * @param[out] failedCounter : the counter of failed.
    * @param[out] unTestCounter : the counter of untest.
    * @return void
    */
    void exportTestResult( QXlsx::Document& xlsx, const QString& colunm, int state, int& successCounter, int& failedCounter, int& untestCounter, QString voltageValue = "");
    /**
    * @brief Set running task failed.
    */
    void setTaskFailed();

    /**
    * @brief Initilize the auto test enviromment.
    * @return true: success / false : failed
    */
    bool initAutoTest();
    bool initTestChain();
    /**
    * @brief Append the tasks.
    * @param[in] serviceId :  the service id
    * @param[in] cmdId :  the cmd id
    * @param[in] &func :  the test function
    * @return false: failed; true : success
    */
    void AppendTask(uint8_t serviceId, uint8_t cmdId, std::function<bool(void)> func);

    /**
    * @brief Run auto test.
    * @return void
    */
    void runAutoTest();

    /**
    * @brief The backup battery charge test.
    * @return false: failed; true : success
    */
    bool exeOneTask();
private:
    /// Be related to udp/ip socket
    QHostAddress m_serverAddr;
    QString m_serverIP; /// server's ip address.
    quint16 m_serverPort; /// server's ip port.
    QSharedPointer<QUdpSocket> m_clientSocket; /// socket as client.
    QHostAddress m_fixtureServerAddr;
    QString m_fixtureServerIP; /// server's ip address.
    quint16 m_fixtureServerPort; /// server's ip PORT.
    QSharedPointer<QUdpSocket> m_fixtureClientSocket; /// socket as client.
//    QString m_deviceId = QString("未知");
    QString m_manufactureDate = QString("未知");
    QString m_sw = QString("未知");
    int m_fixtureConnectState;
    int m_connectState; /// socket connect state. ref<ConnectStatus>
    int m_powerOnState; /// the state of power on.
    int m_standbyState; /// the state of standby test.
    int m_accAwakenState; /// the state of acc awaken test.
    int m_msgAwakenState; /// the state of msg awaken test.
    int m_connect4GG9xState; /// the state of 4g and g9x connection test.
    int m_usbNetWorkState; /// the state of usb network test.
    int m_wifiState; /// the state of wifi connect test.
    int m_dialNetworkState; /// dial to connect to network;
    int m_t1NetworkState; /// T1 network test
    int m_canNetworkState; /// can test.
    int m_lowTestState; /// LOW test.
    int m_highTestState; /// Hight test.
    int m_antennaOpenTestState; /// antenna  open test.
    int m_bakupBatteryState; /// the state of bakup battery test.
    int m_sdCardState; /// the state of SD card test.
    int m_hsmEncryptionState; /// the state of HSM encryption test.
    int m_hsmChipState; /// the state of HSM chip test.
    int m_watchDogState; /// the state of watch dog test.
    int m_hwSettingState; /// the state of hardware setting test.
    int m_editDateSettingState; /// the state of date setting test.
    int m_deviceIdSettingState; /// the state of device id setting test.
    int m_searchSatelliteTestState; /// search satellite test.
    int m_batteryChargeTestState; /// the backup battery charge test.
    int m_autoTestState; /// the state of auto test.
    QString m_scannerDeviceId; /// canner text
    QString m_scannerHw; ///canner text

    int m_electricityTestingState;
    int m_voltageTestingState;
    int m_idleElectricityTestingState;
    int m_encoderSpinningState;
    QVector<bool> m_encoderState;
    int m_keyboardTestingState;
    QVector<bool> m_keyState;
    int m_keyboardLightnessTestingState;
    int m_workingIndicatorTestingState;
    int m_usbCommunicationTestingState;
    int m_hazardLightTestingState;
    int m_typeAChargeTestingState;
    int m_typeCChargeTestingState;
    int m_tfCardCommunicationTestingState;
    int m_apprearanceTesting;
    int m_buttonIntegrityChcking;
    int m_osdTestState;
    int m_screenBacklightTestState;
    int m_touchScreenTestState;
    int m_hornTestState;
    int m_currentServiceID;
    int m_currentCmdID;
    int m_testMode;

    bool m_autoTestKey;
    bool m_serialPortState;

    bool m_editDateJudge; //true: Date burning; false: Hardware burning

    QStringList m_seriesPorts;
    QString m_voltageValue;
    QString m_usedSeriesPort;

    QSharedPointer<QTimer> m_socketTimer; /// the timer for heart beat.
    QSharedPointer<QTimer> m_connectTimeOutCheck; /// the timer for connection timeout check.
    QSharedPointer<QTimer> m_serialScannerTimer;
    ///@brief handle received heart beat..
    void handleHeartBeat();
    QAtomicInt m_heartBeatCounter;
    QAtomicInt m_heartBeatCounterFixture;
    QAtomicInt m_rebootCounter;
    QAtomicInt m_taskTimeoutCounter;
    QAtomicInt m_handshakeWithTestDeviceCounter = 0;
    QAtomicInt m_handshakeWithFixtureDeviceCounter = 0;
    bool m_handShakeOkTestDevice = false;
    bool m_heartBeatOkTestDevice = false;
    bool m_handShakeOKFixture = false;
    bool m_heartBeatOkFixture = false;
    bool m_serialScannerConnect = false;
private:
    /// Be related to Message.
    QQueue<QSharedPointer<Message>> m_msgQueue; /// message queue.
    QMutex m_msgQueueMutex; /// message mutex.
    QSharedPointer<MessageWorker> m_msgWorker;
    QSharedPointer<QThreadPool> m_threadPool;
    QSharedPointer<AutoTestService> m_autoTestService;
private:
    /// Be related to log
    QSharedPointer<LogModel> m_logModel;
    QMutex m_logMutex; /// log mutex.
private:
    /// To handle watch dog specially.
    bool m_bWatchDogTesting;
    bool m_bAccAwakenTesting;
    bool m_bMsgAwakenTesting;
private:
    /// To handle export
    QString m_reportPath;
    QString m_logPath;
    QDir m_reportDir;
    QSharedPointer<ExportWorker> m_exportWorker;
    bool m_exportState;
    QXlsx::Format m_formatResultSuccess;
    QXlsx::Format m_formatResultFailed;
    QXlsx::Format m_formatUnTest;
    QXlsx::Format m_formatNormal;
private:
    QString m_version;
    std::mutex m_autoTestMutex;
private:
    QSerialPort m_serialPort;
    QSharedPointer<ScannerSerialReader> m_scannerSerialReader;
    /// password
    bool m_bSingleTest = false;
private:
    QSharedPointer<SettingsWrapper> m_appSettings;
    QTimer *m_checkSerialState;
//    std::vector<AutoTestTask> m_autoTestList;
//    uint8_t m_currentTaskId = 0;
//    uint8_t m_taskCount = 0;
//    std::condition_variable m_cv;
//    std::mutex m_cvMutex;
//    /// keep test state 0: success, 1: failed, 2: timeout.
//    //uint8_t m_autoTestState = 0;
//    bool m_running = true;
//    AppController* m_appController;
};

#endif // APPCONTROLLER_H

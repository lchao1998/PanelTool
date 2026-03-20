import QtQuick 6.2
import QtQuick.Controls 6.2
Rectangle {
    color: "#1d545c"
    width: 1024
    height: 100
    //property alias btnShake: shakeAnimation
    Row {
        id: rootRow
        //anchors.verticalCenter: parent.verticalCenter
        spacing: 4
        Column {
            //anchors.fill: parent
            //spacing: 8
            id: columnItem
            spacing: 5
            Row {
                leftPadding: 10
                topPadding: 0
                spacing: 10
                //anchors.verticalCenter: parent.verticalCenter

                Label {
                    id: labelFixtureIP
                    x: 10
                    text: qsTr("夹具设备服务器地址:")
                    anchors.verticalCenter: parent.verticalCenter
                    //font.pointSize: 11
                    color: "white"
                    font.pixelSize: 16 // 设置初始字体大小
                    onScaleChanged: {
                        labelFixtureIP.font.pixelSize = Math.max(12, labelFixtureIP.width * labelFixtureIP.scale) // 确保字体大小至少为12像素
                    }

                }

                ZLIPInput {
                    id: zLFixtureIPInput
                    height: 30
                    anchors.verticalCenter: parent.verticalCenter
                    ipText: "192.168.222.100"
                    width: 200
                }

                Label {
                    id: labelFiturePort
                    text: qsTr("夹具设备服务器端口:")
                    color: "white"
                    font.pointSize: 11
                    anchors.verticalCenter: parent.verticalCenter
                    font.pixelSize: 16 // 设置初始字体大小
                    onScaleChanged: {
                        labelFiturePort.font.pixelSize = Math.max(12, labelFiturePort.width * labelFiturePort.scale) // 确保字体大小至少为12像素
                    }
                }
                Rectangle {
                    id: rectangleFixturePort
                    width: 60
                    height: 30
                    color: "white"
                    border.color: "#656666"
                    border.width: 2
                    anchors.verticalCenter: parent.verticalCenter
                    TextInput {
                        id: textFixtureEditPort
                        anchors.fill: parent
                        text: qsTr("35600")
                        anchors.verticalCenter: parent.verticalCenter
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                        validator: RegularExpressionValidator {
                            regularExpression: /^\d{0,6}$/
                        }
                        font.pixelSize: 16 // 设置初始字体大小
                        onScaleChanged: {
                            textFixtureEditPort.font.pixelSize = Math.max(12, textFixtureEditPort.width * textFixtureEditPort.scale) // 确保字体大小至少为12像素
                        }
                        onFocusChanged: {
                            if( text === qsTr("输入端口号")){
                                text = qsTr("")
                            }
                            else if(text === qsTr(""))
                                text = qsTr("输入端口号")
                            if(!focus) {
                                if(text === qsTr(""))
                                    text = qsTr("输入端口号")
                                rectangleFixturePort.border.color = "#656666"
                                color = "#00aaff"
                            }else {
                                rectangleFixturePort.border.color =  "#00ffff"
                                color = "red"
                            }
                        }
                        color: "#00aaff"
                    }
                }

                Column {
                    id: column
                    width: 164
                    height: 64

                    Row {
                        id: row
                        width: 164
                        height: 32
                        spacing: 10

                        Label {
                            id: labelFixtureConnecttate
                            text: qsTr("夹具设备连接状态:")
                            color: "white"
                            font.pointSize: 11
                            anchors.verticalCenter: parent.verticalCenter
                            font.pixelSize: 16 // 设置初始字体大小
                            onScaleChanged: {
                                labelFixtureConnecttate.font.pixelSize = Math.max(12, labelFixtureConnecttate.width * labelFixtureConnecttate.scale) // 确保字体大小至少为12像素
                            }
                        }

                        ZLLinkStatus {
                            id: testFixtureStatus
                            anchors.verticalCenter: parent.verticalCenter
                            state: "error"
                        }
                    }

                    Row {
                        id: row1
                        width: 164
                        height: 32
                        spacing: 25

                        Label {
                            id: labelScannerConnectstate
                            color: "#ffffff"
                            text: qsTr("扫码枪连接状态:")
                            anchors.verticalCenter: parent.verticalCenter
                            font.pixelSize: 16
                            onScaleChanged: {
                                labelScannerConnectstate.font.pixelSize = Math.max(12, labelScannerConnectstate.width * labelScannerConnectstate.scale) // 确保字体大小至少为12像素
                            }
                            font.pointSize: 11
                        }

                        ZLLinkStatus {
                            id: testScannerStatus
                            anchors.verticalCenter: parent.verticalCenter
                            state: "error"

                            Component.onCompleted: {
                                if(app.serialPortState){
                                    testScannerStatus.state = "ok"
                                }else {
                                    testScannerStatus.state = "error"
                                }
                            }
                        }
                    }


                }
            }
            Row {
                leftPadding: 10
                spacing: 5

                Row {
                    anchors.leftMargin: 6
                    spacing: 5

                    Label {
                        id: labelHardwareVersion
                        text: qsTr("硬件版本号:")
                        anchors.verticalCenter: parent.verticalCenter
                        //font.pointSize: 11
                        color: "white"
                        font.pixelSize: 16 // 设置初始字体大小
                        onScaleChanged: {
                            labelHardwareVersion.font.pixelSize = Math.max(labelFontSize, labelHardwareVersion.width * labelHardwareVersion.scale) // 确保字体大小至少为12像素
                        }
                    }

                    Label {
                        id: valueHardwareVersion
                        text: qsTr("未知")
                        anchors.verticalCenter: parent.verticalCenter
                        color: "#00ffff"
                        width: 70
                        height: 30
                        elide: Text.ElideRight
                        font.pixelSize: txtFontSize
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter // 设置初始字体大小
                        onScaleChanged: {
                            valueHardwareVersion.font.pixelSize = Math.max(txtFontSize, valueHardwareVersion.width * valueHardwareVersion.scale) // 确保字体大小至少为12像素
                        }

                    }
                }


                Row {
                    anchors.topMargin: 5
                    spacing: 5
                    Label {
                        id: labelDeviceId
                        text: qsTr("序列号:")
                        color: "white"
                        font.pixelSize: 16 // 设置初始字体大小
                        anchors.verticalCenter: parent.verticalCenter
                        onScaleChanged: {
                            labelDeviceId.font.pixelSize = Math.max(labelFontSize, labelDeviceId.width * labelDeviceId.scale) // 确保字体大小至少为12像素
                        }

                    }

                    Label {
                        id: valueDeviceId
                        text: qsTr("未知")
                        //font.pointSize: 7
                        color: "#00ffff"
                        width: 130
                        height: 30
                        elide: Text.ElideRight
                        font.pixelSize: txtFontSize
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter // 设置初始字体大小
                        anchors.verticalCenter: parent.verticalCenter
                        onScaleChanged: {
                            valueDeviceId.font.pixelSize = Math.max(txtFontSize, valueDeviceId.width * valueDeviceId.scale) // 确保字体大小至少为12像素
                        }
                    }
                }

                Row {
                    anchors.margins: 10
                    spacing: 5
                    Label {
                        id: labeProduceDate
                        text: qsTr("制造日期:")
                        color: "white"
                        font.pixelSize: 16 // 设置初始字体大小
                        anchors.verticalCenter: parent.verticalCenter
                        onScaleChanged: {
                            labeProduceDate.font.pixelSize = Math.max(labelFontSize, labeProduceDate.width * labeProduceDate.scale) // 确保字体大小至少为12像素
                        }
                    }

                    Label {
                        id: valueProduceDate
                        text: qsTr("未知")
                        anchors.verticalCenter: parent.verticalCenter
                        //font.pointSize: 7
                        color: "#00ffff"
                        width: 80
                        height: 30
                        elide: Text.ElideRight
                        font.pixelSize: txtFontSize
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter // 设置初始字体大小
                        onScaleChanged: {
                            valueProduceDate.font.pixelSize = Math.max(txtFontSize, valueProduceDate.width * valueProduceDate.scale) // 确保字体大小至少为12像素
                        }
                    }
                }

                Row {
                    Label {
                        id: labelAppSoftware
                        color: "#ffffff"
                        text: qsTr("软件版本号:")
                        anchors.verticalCenter: parent.verticalCenter
                        font.pixelSize: 16
                        onScaleChanged: {
                            labelAppSoftware.font.pixelSize = Math.max(labelFontSize, labelAppSoftware.width * labelAppSoftware.scale) // 确保字体大小至少为12像素
                        }
                    }

                    Label {
                        id: valueAppSoftware
                        width: 70
                        height: 30
                        color: "#00ffff"
                        text: qsTr("未知")
                        elide: Text.ElideRight
                        anchors.verticalCenter: parent.verticalCenter
                        font.pixelSize: txtFontSize
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                        onScaleChanged: {
                            valueAppSoftware.font.pixelSize = Math.max(txtFontSize, valueAppSoftware.width * valueAppSoftware.scale) // 确保字体大小至少为12像素
                        }
                    }
                    anchors.leftMargin: 6
                    spacing: 5
                }

                Row {
                    anchors.margins: 10
                    Label {
                        id: labeBootVersion
                        color: "#ffffff"
                        text: qsTr("boot版本号:")
                        anchors.verticalCenter: parent.verticalCenter
                        font.pixelSize: 16
                        onScaleChanged: {
                            labeBootVersion.font.pixelSize = Math.max(labelFontSize, labeBootVersion.width * labeBootVersion.scale) // 确保字体大小至少为12像素
                        }
                    }

                    Label {
                        id: valueBootVersion
                        width: 70
                        height: 30
                        color: "#00ffff"
                        text: qsTr("未知")
                        elide: Text.ElideRight
                        anchors.verticalCenter: parent.verticalCenter
                        font.pixelSize: txtFontSize
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                        onScaleChanged: {
                            valueBootVersion.font.pixelSize = Math.max(txtFontSize, valueBootVersion.width * valueBootVersion.scale) // 确保字体大小至少为12像素
                        }
                    }
                    spacing: 5
                }

            }
        }

    }

    Column {
        anchors.right: parent.right
        spacing: 20
        anchors.rightMargin: 15
        Row {
            spacing: 10
            ZLButton {
                id: button
                height: 40
                text: qsTr("开始")
                anchors.verticalCenter: parent.verticalCenter
                // anchors.right: autoTestStatus.left
                icon.color: "#60f9e3e3"
                //anchors.rightMargin: 20
                //disable: true
                onClicked: {
                    if(app.autoTest()){
                        autoTestStatus.state = "loading"
                        if(app.autoTestState === 6)
                        {
                            testingTipsPopup.open()
                            autoTestStatus.state = "error"
                        }
                    }
                }
            }

            ZLTestStatus {
                id: autoTestStatus
                anchors.verticalCenter: parent.verticalCenter
                //anchors.rightMargin: 15
                //anchors.right: parent.right
                y: 5
            }
        }
        Row {
            spacing: 10
            ZLButton {
                id: btnSingleTest
                height: 40
                text: qsTr("解锁单项测试")
                anchors.verticalCenter: parent.verticalCenter
                icon.color: "#60f9e3e3"
                onClicked: {
                    pwDlg.open()
                }
            }

            ZLLockStatus {
                id: autoTestStatus2
                anchors.verticalCenter: parent.verticalCenter
                state: "lock"
                y: 5
            }
        }
    }

    PassWord {
        id: pwDlg
    }

    PropertyAnimation {
        id: shakeAnimation
        property int originVal
        target: btnSingleTest
        property: "rotation"
        from: originVal - 10
        to: originVal + 10
        duration: 60
        easing.type: Easing.InOutQuad
        loops: 10
        onFinished: target["rotation"] = originVal
        onStarted: {
            btnSingleTest.borderColer = "red"
        }
        onStopped: {
            btnSingleTest.borderColer = "#00000000"
        }
    }

    Connections {
        target: app

        onHwSettingTestStateChanged: {
            if(state === 0) {
                valueHardwareVersion.text = hw
                valueDeviceId.text = deviceID
                valueProduceDate.text = date
            }
        }

        onEditDateSettingTestStateChanged: {
            if(state === 0) {
//                valueHardwareVersion.text = hw
//                valueDeviceId.text = deviceID
                valueProduceDate.text = date
            }
        }

        onFixtureConnectStateChanged : {
            if(state === 0) {
                testFixtureStatus.state = "ok"
                console.log("Fixture=" + testFixtureStatus.state)
                valueDeviceId.text = deviceID
                valueAppSoftware.text = appVersion
                valueBootVersion.text = bootVersion
                valueHardwareVersion.text = hardwareVersion
                valueProduceDate.text = produceDate
            }else {
                testFixtureStatus.state = "error"
                console.log("FixtureError=" + testFixtureStatus.state)
                valueDeviceId.text = qsTr("未知")
                valueAppSoftware.text = qsTr("未知")
                valueBootVersion.text = qsTr("未知")
                valueHardwareVersion.text = qsTr("未知")
                valueProduceDate.text = qsTr("未知")
            }
        }
        onSerialPortStateChanged : {
           if(state) {
               testScannerStatus.state = "ok"
           }else {
               testScannerStatus.state = "error"
           }
        }

        onSingleTestChanged : {
            if(enable) {
                autoTestStatus2.state = "unlock"

            }else {
                autoTestStatus2.state = "lock"
                shakeAnimation.start()
            }
        }

        onAutoTestStateChanged: {
            if(state === 0) {
                autoTestStatus.state = "ok"
            }
            else if(state === 5)
            {
                autoTestStatus.state = "lock"
            }
            else {
                autoTestStatus.state = "error"
            }
        }
    }

    TestingTipsPopup {
        id: testingTipsPopup
    }
}

/*##^##
Designer {
    D{i:0;formeditorZoom:0.9;height:100;width:1024}
}
##^##*/

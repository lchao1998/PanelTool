import QtQuick 6.2
import QtQuick.Controls 6.2
import QtQuick.Layouts

ColumnLayout {
    id: panelSingleBoard
    width: 1024
    height: 395
    spacing: 0

    Rectangle {
        id: rowLayout1
        Layout.fillHeight: true
        Layout.fillWidth: true
        color: bkColor
        border.color: borderColor
        Row {
            anchors.fill: parent
            Layout.fillHeight: true
            Layout.fillWidth: true
            anchors.leftMargin: leftMarginValue
            spacing: spaceItem

            Label {
                id: labelHw
                color: "#ffffff"
                text: qsTr("供应商硬件号:")
                anchors.verticalCenter: parent.verticalCenter
                anchors.left: parent.left
                font.pixelSize: 14
                anchors.leftMargin: spaceItem
            }

            Rectangle {
                id: editHw
                width: 140
                height: 30
                color: "#2e2f30"
                border.color: "#656666"
                border.width: 2
                anchors.verticalCenter: parent.verticalCenter
                anchors.left: labelHw.right
                anchors.leftMargin: spaceItem - 4

                TextInput {
                    id: textEditHW
                    anchors.fill: parent
                    text: qsTr("输入硬件版本号")
                    anchors.verticalCenter: parent.verticalCenter
                    font.pixelSize: 14
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    maximumLength: 16
                    onFocusChanged: {
                        if( text === qsTr("输入硬件版本号")){
                            text = qsTr("")
                        }
                        else if(text === qsTr(""))
                            text = qsTr("输入硬件版本号")
                        if(!focus) {
                            if(text === qsTr(""))
                                text = qsTr("输入硬件版本号")
                            editHw.border.color = "#656666"
                            color = "white"
                        }else {
                            editHw.border.color =  "#1d545c"
                            color = "red"
                        }
                    }
                    onAccepted: {
                        app.scannerHw = this.text
                    }
                    color: "white"
                }
            }

            Label {
                id: labelDeviceID
                color: "#ffffff"
                text: qsTr("序列号:")
                anchors.verticalCenter: parent.verticalCenter
                anchors.left: editHw.right
                font.pixelSize: 14
                anchors.leftMargin: spaceItem
            }

            Rectangle {
                id: editDeviceID
                width: 140
                height: 30
                color: "#2e2f30"
                anchors.verticalCenter: parent.verticalCenter
                anchors.left: labelDeviceID.right
                anchors.leftMargin: spaceItem - 4
                border.color: "#656666"
                border.width: 2
                TextInput {
                    id: textEditDeviceID
                    anchors.fill: parent
                    text: qsTr("输入序列号")
                    anchors.verticalCenter: parent.verticalCenter
                    font.pixelSize: 14
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    maximumLength: 16
                    onFocusChanged: {
                        if( text === qsTr("输入序列号")){
                            text = qsTr("")
                        }
                        else if(text === qsTr(""))
                            text = qsTr("输入序列号")
                        if(!focus) {
                            if(text === qsTr(""))
                                text = qsTr("输入序列号")
                            editDeviceID.border.color = "#656666"
                            color = "white"
                        }else {
                            editDeviceID.border.color =  "#1d545c"
                            color = "red"
                        }
                    }
                    onAccepted: {
                        app.scannerDeviceId = this.text
                    }
                    color: "white"
                }
            }

            Label {
                id: labelMakeDate
                color: "#ffffff"
                text: qsTr("制造日期:")
                anchors.verticalCenter: parent.verticalCenter
                anchors.left: editDeviceID.right
                font.pixelSize: 14
                anchors.leftMargin: spaceItem
            }

            Rectangle {
                id: editMakeDate
                width: 100
                height: 30
                color: "#2e2f30"
                border.color: "#656666"
                border.width: 2
                anchors.verticalCenter: parent.verticalCenter
                anchors.left: labelMakeDate.right
                anchors.leftMargin: spaceItem - 4
                TextInput {
                    id: textEditMakeDate
                    color: "#ffffff"
                    text: qsTr("输入日期")
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.fill: parent
                    font.pixelSize: 14
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    maximumLength: 16
                    onFocusChanged: {
                        if( text === qsTr("输入日期")){
                            text = qsTr("")
                        }
                        else if(text === qsTr(""))
                            text = qsTr("输入日期")
                        if(!focus) {
                            if(text === qsTr(""))
                                text = qsTr("输入日期")
                            editMakeDate.border.color = "#656666"
                            color = "white"
                        }else {
                            editMakeDate.border.color =  "#1d545c"
                            color = "red"
                        }
                    }
                    onAccepted: {
                        app.manufactureDate = this.text
                    }
                }
            }
        }
    }

    Rectangle {
        id: rowLayout2
        Layout.fillHeight: true
        Layout.fillWidth: true
        color: bkColor
        border.color: borderColor
        Row {
            id: row1
            anchors.verticalCenter: parent.verticalCenter
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.leftMargin: leftMarginValue

            Layout.fillHeight: true
            Layout.fillWidth: true
            spacing: spaceItem

            ZLButton {
                id: zLButton_Voltage
                text: qsTr("电压测试")
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {
                    if(app.voltageTesting()) {
                        zLTestStatus_Voltage.state = loadingState
                    }
                }
            }

            ZLTestStatus {
                id: zLTestStatus_Voltage
                anchors.verticalCenter: parent.verticalCenter
            }

        }
    }

    Rectangle{
        id: rowLayout3
        Layout.fillWidth:true
        Layout.fillHeight: true
        color: bkColor
        border.color: borderColor//21e1c0
        border.width: 1


        Row {
            id: row
            anchors.verticalCenter: parent.verticalCenter
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.leftMargin: leftMarginValue

            Layout.fillHeight: true
            Layout.fillWidth: true
            spacing: spaceItem

            ZLButton {
                id: zLButton_ScreenDisplay
                text: qsTr("屏幕显示测试")
                anchors.verticalCenter: parent.verticalCenter

                onClicked: {
                    if(app.osdTest()){
                        testStatus_ScreenDisplay.state = loadingState
                    }

                }
            }

            ZLTestStatus {
                id: testStatus_ScreenDisplay
                anchors.verticalCenter: parent.verticalCenter

            }

            ZLButton {
                id: zLButton_ScreenBacklight
                text: qsTr("屏幕背光测试")
                anchors.verticalCenter: parent.verticalCenter

                onClicked: {
                    if(app.screenBacklightTest()){
                        zLTestStatus_ScreenBacklight.state = loadingState
                    }

                }
            }

            ZLTestStatus {
                id: zLTestStatus_ScreenBacklight
                anchors.verticalCenter: parent.verticalCenter

            }

        }
    }

    Rectangle {
        id: rowLayout4
        Layout.fillHeight: true
        Layout.fillWidth: true
        color: bkColor
        border.color: borderColor
        Row {
            id: row2
            anchors.fill: parent
            Layout.fillHeight: true
            Layout.fillWidth: true
            spacing: spaceItem
            anchors.leftMargin: leftMarginValue

            ZLButton {
                id: zLButton_Horn
                text: qsTr("喇叭测试")
                anchors.verticalCenter: parent.verticalCenter

                onClicked: {
                    if(app.hornTest()){
                        zLTestStatus_Horn.state = loadingState
                    }
                }
            }

            ZLTestStatus {
                id: zLTestStatus_Horn
                anchors.verticalCenter: parent.verticalCenter

            }
        }
    }


    Rectangle {
        id: rowLayout5
        Layout.fillHeight: true
        Layout.fillWidth: true
        color: bkColor
        border.color: borderColor
        Row {
            anchors.fill: parent
            Layout.fillHeight: true
            Layout.fillWidth: true
            anchors.leftMargin: leftMarginValue
            spacing: spaceItem
        }
    }

    Rectangle {
        id: rowLayout6
        Layout.fillHeight: true
        Layout.fillWidth: true
        color: bkColor
        border.color: borderColor
        Row {
            anchors.fill: parent
            Layout.fillHeight: true
            Layout.fillWidth: true
            spacing: spaceItem
            anchors.leftMargin: leftMarginValue
        }
    }

    ManualJudgmentPopup {
        id: manualJudgmentPopup
    }

    Timer {
        id: timer_PopupOpen
        repeat: false
        interval: 100
        onTriggered: {
            manualJudgmentPopup.open()
        }
    }

    Connections {
        target: app

        onScannerHwChanged : {
            textEditHW.text = hw
        }

        onScannerDeviceIdChanged: {
            textEditDeviceID.text = deviceId
        }

        onManufactureDateChanged: {
            textEditMakeDate.text = date
        }

        onVoltageTestingChanged: {
            console.log("onPowerOnChanged " + state)
            stateFunc(zLTestStatus_Voltage, state)
        }

        onOsdTestStateChanged: {
            stateFunc(testStatus_ScreenDisplay, state)
            if(state === 3)
            {
                timer_PopupOpen.start()
                manualJudgmentPopup.label.text = zLButton_ScreenDisplay.text
                manualJudgmentPopup.label1.text = qsTr("显示屏状态是否正常")
            }
        }

        onScreenBacklightTestStateChanged: {
            stateFunc(zLTestStatus_ScreenBacklight, state)
            if(state === 3)
            {
                timer_PopupOpen.start()
                manualJudgmentPopup.label.text = zLButton_ScreenBacklight.text
                manualJudgmentPopup.label1.text = qsTr("显示屏背光状态是否正常")
            }
        }

        onHornTestStateChanged: {
            stateFunc(zLTestStatus_Horn, state)
            if(state === 3)
            {
                timer_PopupOpen.start()
                manualJudgmentPopup.label.text = zLButton_Horn.text
                manualJudgmentPopup.label1.text = qsTr("喇叭状态是否正常")
            }
        }
    }

}


/*##^##
Designer {
    D{i:0;formeditorZoom:0.9;height:385;width:1024}
}
##^##*/

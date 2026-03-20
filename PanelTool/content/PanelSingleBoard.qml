import QtQuick 6.2
import QtQuick.Controls 6.2
import QtQuick.Layouts
import QtQml 2.15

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
                id: row1
                anchors.fill: parent
                Layout.fillHeight: true
                Layout.fillWidth: true
                spacing: 10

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

                            focus = false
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

                            focus = false
                        }

                        color: "white"
                    }
                }

//                Label {
//                    id: labelMakeDate
//                    color: "#ffffff"
//                    text: qsTr("制造日期:")
//                    anchors.verticalCenter: parent.verticalCenter
//                    anchors.left: editDeviceID.right
//                    font.pixelSize: 14
//                    anchors.leftMargin: spaceItem
//                }
//
//                Rectangle {
//                    id: editMakeDate
//                    width: 100
//                    height: 30
//                    color: "#2e2f30"
//                    border.color: "#656666"
//                    border.width: 2
//                    anchors.verticalCenter: parent.verticalCenter
//                    anchors.left: labelMakeDate.right
//                    anchors.leftMargin: spaceItem - 4
//                    TextInput {
//                        id: textEditMakeDate
//                        color: "#ffffff"
//                        text: qsTr("输入日期")
//                        anchors.verticalCenter: parent.verticalCenter
//                        anchors.fill: parent
//                        font.pixelSize: 14
//                        horizontalAlignment: Text.AlignHCenter
//                        verticalAlignment: Text.AlignVCenter
//                        maximumLength: 16
//                        onFocusChanged: {
//                            if( text === qsTr("输入日期")){
//                                text = qsTr("")
//                            }
//                            else if(text === qsTr(""))
//                                text = qsTr("输入日期")
//                            if(!focus) {
//                                if(text === qsTr(""))
//                                    text = qsTr("输入日期")
//                                editMakeDate.border.color = "#656666"
//                                color = "white"
//                            }else {
//                                editMakeDate.border.color =  "#1d545c"
//                                color = "red"
//                            }
//                        }

//                        onAccepted: {
//                            app.manufactureDate = this.text
//                        }
//                    }
//                }


                ZLButton {
                    id: zLButtonHwSetting
                    x: 515
                    text: qsTr("硬件烧录")
                    anchors.verticalCenter: parent.verticalCenter
                    onClicked: {
                        textEditHW.focus = false
                        onClicked: {
                            if(app.hwSettingTest(textEditHW.text, textEditDeviceID.text, "")){
                                zLTestStatusHwSetting.state = loadingState
                            }
                        }
                    }
                }

                ZLTestStatus {
                    id: zLTestStatusHwSetting
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.left: zLButtonHwSetting.right
                    anchors.leftMargin: spaceItem
                }
            }
        }
        Rectangle{
            id: rowLayout2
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

        Rectangle {
            id: rowLayout3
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

                ZLButton {
                    id: zLButton_Key
                    text: qsTr("按键旋钮测试")
                    anchors.verticalCenter: parent.verticalCenter

                    onClicked: {
                        if(app.keyboardTesting()){
                            zLTestStatus_Key.state = loadingState
                        }

                    }
                }

                ZLTestStatus {
                    id: zLTestStatus_Key
                    anchors.verticalCenter: parent.verticalCenter

                }

                ZLButton {
                    id: zLButton_KeyBackLight
                    text: qsTr("按键背光测试")
                    anchors.verticalCenter: parent.verticalCenter

                    onClicked: {
                        if(app.keyboardLightnessTesting("all","on")){
                            zLTestStatus_KeyBackLight.state = loadingState
                        }
                    }
                }

                ZLTestStatus {
                    id: zLTestStatus_KeyBackLight
                    anchors.verticalCenter: parent.verticalCenter

                }

                ZLButton {
                    id: zLButton_KeyIndicatorLight
                    text: qsTr("按键指示灯测试")
                    anchors.verticalCenter: parent.verticalCenter

                    onClicked: {
                        if(app.workingIndicatorTesting("all","on")){
                            zLTestStatus_KeyIndicatorLight.state = loadingState
                        }
                    }
                }

                ZLTestStatus {
                    id: zLTestStatus_KeyIndicatorLight
                    anchors.verticalCenter: parent.verticalCenter

                }

                ZLButton {
                    id: zLButton_HazardLight
                    text: qsTr("危报指示灯测试")
                    anchors.verticalCenter: parent.verticalCenter

                    onClicked: {
                        if(app.hazardLightTesting("on")){
                            zLTestStatus_HazardLight.state = loadingState
                        }
                    }
                }

                ZLTestStatus {
                    id: zLTestStatus_HazardLight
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
                anchors.fill: parent
                Layout.fillHeight: true
                Layout.fillWidth: true
                anchors.leftMargin: leftMarginValue
                spacing: spaceItem
                ZLButton {
                    id: zLButton_USB
                    text: qsTr("USB通讯测试")
                    anchors.verticalCenter: parent.verticalCenter
                    onClicked: {
                        if(app.usbCommunicationTesting()){
                            zLTestStatus_USB.state = loadingState
                        }
                    }
                }

                ZLTestStatus {
                    id: zLTestStatus_USB
                    anchors.verticalCenter: parent.verticalCenter
                }

                ZLButton {
                    id: zLButton_TypeA
                    text: qsTr("TYPE-A充电测试")
                    anchors.verticalCenter: parent.verticalCenter

                    onClicked: {
                        if(app.typeAChargeTesting()){
                            zLTestStatus_TypeA.state = loadingState
                        }
                    }
                }

                ZLTestStatus {
                    id: zLTestStatus_TypeA
                    anchors.verticalCenter: parent.verticalCenter

                }

                ZLButton {
                    id: zLButton_TypeC
                    text: qsTr("TYPE-C充电测试")
                    anchors.verticalCenter: parent.verticalCenter
                    onClicked: {
                        if(app.typeCChargeTesting()){
                            zLTestStatus_TypeC.state = loadingState
                        }
                    }
                }

                ZLTestStatus {
                    id: zLTestStatus_TypeC
                    anchors.verticalCenter: parent.verticalCenter
                }

                ZLButton {
                    id: zLButton_TFSD
                    text: qsTr("TF卡通讯测试")
                    anchors.verticalCenter: parent.verticalCenter
                    onClicked: {
                        if(app.tfCardCommunicationTesting()){
                            zLTestStatus_TFSD.state = loadingState
                        }
                    }
                }

                ZLTestStatus {
                    id: zLTestStatus_TFSD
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

                ZLButton {
                    id: zLButton_WholeMachineCurrent
                    text: qsTr("整机电流测试")
                    anchors.verticalCenter: parent.verticalCenter
                    onClicked: {
                        if(app.electricityTesting()){
                            zLTestStatus_WholeMachineCurrent.state = loadingState
                        }
                    }
                }

                ZLTestStatus {
                    id: zLTestStatus_WholeMachineCurrent
                    anchors.verticalCenter: parent.verticalCenter
                }

                ZLButton {
                    id: zLButton_StandbyCurrent
                    text: qsTr("待机电流测试")
                    anchors.verticalCenter: parent.verticalCenter
                    onClicked: {
                                        if(app.idleElectricityTesting()){
                                            zLTestStatus_StandbyCurrent.state = loadingState
                                        }
                    }
                }

                ZLTestStatus {
                    id: zLTestStatus_StandbyCurrent
                    anchors.verticalCenter: parent.verticalCenter
                }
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
                spacing: 20
                anchors.leftMargin: leftMarginValue

                Label {
                    id: labelMakeDate
                    color: "#ffffff"
                    text: qsTr("制造日期:")
                    anchors.verticalCenter: parent.verticalCenter
                    font.pixelSize: 14
                    anchors.leftMargin: spaceItem
                }

                Rectangle {
                    id: editDate
                    width: 100
                    height: 30
                    color: "#2e2f30"
                    border.color: "#656666"
                    border.width: 2
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.left: labelMakeDate.right
                    anchors.leftMargin: spaceItem - 4
                    TextInput {
                        id: textEditDate
                        color: "#ffffff"
                        text: qsTr("")
                        anchors.verticalCenter: parent.verticalCenter
                        anchors.fill: parent
                        font.pixelSize: 14
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                        maximumLength: 16
                        validator: RegularExpressionValidator {
                            regularExpression: /^\d{8}$/}
                        onFocusChanged: {
                            if(!focus) {
                                editDate.border.color = "#656666"
                                color = "white"
                            }else {
                                editDate.border.color =  "#1d545c"
                                color = "red"
                            }
                        }

                        onAccepted: {
                            app.manufactureDate = this.text

                            focus = false
                        }

                        Component.onCompleted: {
                            var now = new Date();
                            var year = now.getFullYear().toString();
                            var month = (now.getMonth() + 1).toString().padStart(2, '0'); // 月份+1并转换为字符串，不足两位补0
                            var day = now.getDate().toString().padStart(2, '0'); // 获取日并转换为字符串，不足两位补0
                            var formattedDate = year + month + day; // 拼接成yyyymmdd格式

                            // 将格式化后的日期字符串设置给Text控件的text属性
                            textEditDate.text = formattedDate;
                        }
                    }
                }


                ZLButton {
                    id: zLButtonEditDate
                    x: 200
                    text: qsTr("日期烧录")
                    anchors.verticalCenter: parent.verticalCenter
                    onClicked: {
                        textEditHW.focus = false
                        onClicked: {
                            if(app.editDateSettingTest(textEditDate.text)){
                                zLTestStatusEditDate.state = loadingState
                            }
                        }
                    }
                }

                ZLTestStatus {
                    id: zLTestStatusEditDate
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.left: zLButtonEditDate.right
                    anchors.leftMargin: spaceItem
                }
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

            onHwSettingTestStateChanged: {
                console.log("onHwSettingTestStateChanged value " + state + " hw: "+ hw)
                stateFunc(zLTestStatusHwSetting, state)
            }

            onEditDateSettingTestStateChanged: {
                stateFunc(zLTestStatusEditDate, state)
            }

            onScannerHwChanged : {
                textEditHW.text = hw
            }

            onScannerDeviceIdChanged: {
                textEditDeviceID.text = deviceId
            }

//            onManufactureDateChanged: {
//                textEditMakeDate.text = date
//            }

            onVoltageTestingChanged: {
                console.log("onPowerOnChanged " + state)
                stateFunc(zLTestStatus_Voltage, state)
            }
            onElectricityTestingStateChanged: {
                stateFunc(zLTestStatus_WholeMachineCurrent, state)
                if(state === 3)
                {
                    timer_PopupOpen.start()
                    manualJudgmentPopup.label.text = zLButton_WholeMachineCurrent.text
                    manualJudgmentPopup.label1.text = qsTr("整机电流值是否正常")
                }
            }
            onIdleElectricityTestingStateChanged: {
                stateFunc(zLTestStatus_StandbyCurrent, state)
                if(state === 3)
                {
                    timer_PopupOpen.start()
                    manualJudgmentPopup.label.text = zLButton_StandbyCurrent.text
                    manualJudgmentPopup.label1.text = qsTr("待机电流值是否正常")
                }
            }
            onKeyboardTestingStateChanged: {
                stateFunc(zLTestStatus_Key, state)
                if(state === 3)
                {
                    createKeyPanel(panelSingleBoard)
                }
            }
            onKeyboardLightnessTestingStateChanged: {
                stateFunc(zLTestStatus_KeyBackLight, state)
                if(state === 3)
                {
                    timer_PopupOpen.start()
                    manualJudgmentPopup.label.text = zLButton_KeyBackLight.text
                    manualJudgmentPopup.label1.text = qsTr("按键背光灯是否全亮")
                }
            }

            onWorkingIndicatorTestingStateChanged: {
                stateFunc(zLTestStatus_KeyIndicatorLight, state)
                if(state === 3)
                {
                    timer_PopupOpen.start()
                    manualJudgmentPopup.label.text = zLButton_KeyIndicatorLight.text
                    manualJudgmentPopup.label1.text = qsTr("按键工作指示灯是否全亮")
                }
            }
            onHazardLightTestingStateChanged: {
                stateFunc(zLTestStatus_HazardLight, state)
                if(state === 3)
                {
                    timer_PopupOpen.start()
                    manualJudgmentPopup.label.text = zLButton_HazardLight.text
                    manualJudgmentPopup.label1.text = qsTr("危报指示灯是否状态正常")
                }
            }
            onUsbCommunicationTestingStateChanged: {
                stateFunc(zLTestStatus_USB, state)
                console.log("enter!")
                if(state === 3)
                {
                    console.log("enter1111!")
                    timer_PopupOpen.start()
                    manualJudgmentPopup.label.text = zLButton_USB.text
                    manualJudgmentPopup.label1.text = qsTr("手机识别USB状态是否正常")
                }
            }
            onTypeAChargeTestingStateChanged: {
                stateFunc(zLTestStatus_TypeA, state)
                if(state === 3)
                {
                    timer_PopupOpen.start()
                    manualJudgmentPopup.label.text = zLButton_TypeA.text
                    manualJudgmentPopup.label1.text = qsTr("Type-A充电是否正常")
                }
            }
            onTypeCChargeTestingStateChanged: {
                stateFunc(zLTestStatus_TypeC, state)
                if(state === 3)
                {
                    timer_PopupOpen.start()
                    manualJudgmentPopup.label.text = zLButton_TypeC.text
                    manualJudgmentPopup.label1.text = qsTr("Type-C充电是否正常")
                }
            }
            onTfCardCommunicationTestingStateChanged: {
                stateFunc(zLTestStatus_TFSD, state)
                if(state === 3)
                {
                    timer_PopupOpen.start()
                    manualJudgmentPopup.label.text = zLButton_TFSD.text
                    manualJudgmentPopup.label1.text = qsTr("电脑识别TF卡状态是否正常")
                }
            }
        }

    }


/*##^##
Designer {
    D{i:0;formeditorZoom:0.9;height:385;width:1024}
}
##^##*/

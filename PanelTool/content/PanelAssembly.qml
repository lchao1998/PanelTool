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
        id: rowLayout2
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
        id: rowLayout3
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
                id: zLButton_Appearance
                text: qsTr("外观测试")
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {
                    if(app.apprearanceTest()) {
                        zLTestStatus_Appearance.state = loadingState
                    }
                }
            }

            ZLTestStatus {
                id: zLTestStatus_Appearance
                anchors.verticalCenter: parent.verticalCenter
            }

            ZLButton {
                id: zLButton_KeyNnobStructure
                text: qsTr("旋钮结构测试")
                anchors.verticalCenter: parent.verticalCenter
                onClicked: {
                    if(app.buttonIntegrityChckingTest()) {
                        zLTestStatus_KeyNnobStructure.state = loadingState
                    }
                }
            }

            ZLTestStatus {
                id: zLTestStatus_KeyNnobStructure
                anchors.verticalCenter: parent.verticalCenter
            }
        }
    }

    Rectangle{
        id: rowLayout4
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
        id: rowLayout5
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

    Rectangle {
        id: rowLayout6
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
        onApprearanceTestingChanged: {
            stateFunc(zLTestStatus_Appearance, state)
            if(state === 3)
            {
                timer_PopupOpen.start()
                manualJudgmentPopup.label.text = zLButton_Appearance.text
                manualJudgmentPopup.label1.text = qsTr("结构外观状态是否正常")
            }
        }
        onButtonIntegrityChckingChanged: {
            stateFunc(zLTestStatus_KeyNnobStructure, state)
            if(state === 3)
            {
                timer_PopupOpen.start()
                manualJudgmentPopup.label.text = zLButton_KeyNnobStructure.text
                manualJudgmentPopup.label1.text = qsTr("按键及旋钮机械结构状态是否正常")
            }
        }
    }

}


/*##^##
Designer {
    D{i:0;formeditorZoom:0.9;height:385;width:1024}
}
##^##*/

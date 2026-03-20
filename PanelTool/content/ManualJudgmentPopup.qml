import QtQuick 2.15
import QtQuick.Controls 2.15

Popup {
    id: root
    width: 600
    height: 300
    parent: Overlay.overlay
    anchors.centerIn: parent
    modal: true
    closePolicy: Popup.CloseOnEscape //设置弹窗关闭方式

    property alias label: label
    property alias label1: label1
    background:Rectangle {
        id: backGround
        //color: "blue"
        Rectangle{
            id: titleRect
            width: 600
            height: 25
            color: "white"
            anchors.left: backGround.left

            Image {
                id: name
                x: 3
                y: 2
                source: "images/logo.ico"
                width: 20
                height: 20
            }

            Label {
                id: label
                x: 27
                y: 4
                text: qsTr("测试页面")
                //font.bold: true
                color: "black"
            }
        }
        Rectangle{
            id:contentRect
            width: 600
            height: 275
            color: "lightgray"
            anchors.top: titleRect.bottom

            ZLButton {
                x: 179
                y: 104
                id: btnSuccess
                text: qsTr("测试成功")
                onClicked: {
                    testContentJudgment(0)
                }
            }

            ZLButton {
                x: 340
                y: 104
                id: btnFailed
                text: qsTr("测试失败")
                onClicked: {
                    testContentJudgment(1)
                }
            }
        }
    }

    Label {
        id: label1
        y: 70
        text: qsTr("请人工确认结果")
        anchors.horizontalCenter: parent.horizontalCenter
        font.pointSize: 14
        font.bold: true
    }


    Button {
        id: button
        x: 490
        y: 231
        width: 87
        height: 40
        text: qsTr("关闭")
        onClicked: {
            testContentJudgment(1)
        }
    }

    function testContentJudgment(m_status)
    {
        console.log("label.text===" + label.text)

        if(label.text === qsTr("整机电流测试"))
        {
            app.electricityTestingState = m_status
        }
        else if(label.text === qsTr("待机电流测试"))
        {
            app.idleElectricityTestingState = m_status
        }
        else if(label.text === qsTr("按键背光测试"))
        {
            app.keyboardLightnessTestingState = m_status
            app.keyboardLightnessTesting("all", "off")
        }
        else if(label.text === qsTr("按键指示灯测试"))
        {
            app.workingIndicatorTestingState = m_status
            app.workingIndicatorTesting("all", "off")
        }
        else if(label.text === qsTr("危报指示灯测试"))
        {
            app.hazardLightTestingState = m_status
            app.hazardLightTesting("off")
        }
        else if(label.text === qsTr("USB通讯测试"))
        {
            app.usbCommunicationTestingState = m_status
        }
        else if(label.text === qsTr("TYPE-A充电测试"))
        {
            app.typeAChargeTestingState = m_status
        }
        else if(label.text === qsTr("TYPE-C充电测试"))
        {
            app.typeCChargeTestingState = m_status
        }
        else if(label.text === qsTr("TF卡通讯测试"))
        {
            app.tfCardCommunicationTestingState = m_status
        }
        else if(label.text === qsTr("外观测试"))
        {
            app.apprearanceTesting = m_status
        }
        else if(label.text === qsTr("旋钮结构测试"))
        {
            app.buttonIntegrityChcking = m_status
        }
        else if(label.text === qsTr("屏幕显示测试"))
        {
            app.osdTestState = m_status
        }
        else if(label.text === qsTr("屏幕背光测试"))
        {
            app.screenBacklightTestState = m_status
        }
        else if(label.text === qsTr("触摸屏测试"))
        {
            app.touchScreenTestState = m_status
        }
        else if(label.text === qsTr("喇叭测试"))
        {
            app.hornTestState = m_status
        }

        root.close()
    }
}


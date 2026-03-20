import QtQuick 2.15
import QtQuick.Controls 2.15

Window {
    id: root
    property color name: "#ffffff"
    width: 900
    height: 332
    color: "#00ffffff"
    maximumWidth: 900
    maximumHeight: 332
    minimumWidth: 900
    minimumHeight: 332
    modality: Qt.WindowModal //设置模态，未关闭时不允许与有继承关系的窗口交互

    property alias rotaryEncoder: rotaryEncoder
    property alias key: key

    property string passColor: "#4C66FF66"
    property string notPassColor: "#4cff3333"

    Image {
        id: background_Panel
        x: 0
        y: 0
        source: "images/background_Panel.png"
        fillMode: Image.PreserveAspectFit

        Image {
            id: background
            x: 0
            y: 122
            source: "images/background.png"
            fillMode: Image.PreserveAspectFit
        }

        Image {
            id: foreground
            x: 0
            y: 122
            source: "images/foreground.png"
            fillMode: Image.PreserveAspectFit
        }

        Image {
            id: background_Right
            x: 690
            y: 122
            source: "images/background_Right.png"
            fillMode: Image.PreserveAspectFit
        }

        Image {
            id: foreground_Right
            x: 690
            y: 122
            source: "images/foreground_Right.png"
            fillMode: Image.PreserveAspectFit
        }

        Item {
            id: key
            anchors.fill: parent

            Rectangle {
                id: rectangle1
                x: 77
                y: 40
                width: 114
                height: 41
                color: notPassColor
                radius: 5
            }

            Rectangle {
                id: rectangle2
                x: 204
                y: 40
                width: 114
                height: 41
                color: notPassColor
                radius: 5
            }

            Rectangle {
                id: rectangle3
                x: 330
                y: 40
                width: 114
                height: 41
                color: notPassColor
                radius: 5
            }

            Rectangle {
                id: rectangle4
                x: 457
                y: 40
                width: 114
                height: 41
                color: notPassColor
                radius: 5
            }

            Rectangle {
                id: rectangle5
                x: 583
                y: 40
                width: 114
                height: 41
                color: notPassColor
                radius: 5
            }

            Rectangle {
                id: rectangle6
                x: 710
                y: 40
                width: 114
                height: 41
                color: notPassColor
                radius: 5
            }

            Rectangle {
                id: rectangle7
                x: 242
                y: 137
                width: 124
                height: 52
                color: notPassColor
                radius: 5
            }

            Rectangle {
                id: rectangle8
                x: 533
                y: 137
                width: 124
                height: 52
                color: notPassColor
                radius: 5
            }

            Rectangle {
                id: rectangle9
                x: 48
                y: 170
                width: 114
                height: 114
                color: notPassColor
                radius: 57
            }

            Rectangle {
                id: rectangle10
                x: 738
                y: 170
                width: 114
                height: 114
                color: notPassColor
                radius: 57
            }
        }

        Item {
            id: rotaryEncoder
            anchors.fill: parent

            Rectangle {
                id: rectangle12
                x: 20
                y: 307
                width: 50
                height: 17
                color: notPassColor
                radius: 2

                Text {
                    id: text1
                    text: qsTr("顺时针")
                    anchors.verticalCenter: parent.verticalCenter
                    font.pixelSize: 12
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    anchors.horizontalCenter: parent.horizontalCenter
                }
            }

            Rectangle {
                id: rectangle13
                x: 136
                y: 307
                width: 50
                height: 17
                color: notPassColor
                radius: 2
                Text {
                    id: text2
                    text: qsTr("逆时针")
                    anchors.verticalCenter: parent.verticalCenter
                    font.pixelSize: 12
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    anchors.horizontalCenter: parent.horizontalCenter
                }
            }

            Rectangle {
                id: rectangle14
                x: 715
                y: 307
                width: 50
                height: 17
                color: notPassColor
                radius: 2
                Text {
                    id: text3
                    text: qsTr("顺时针")
                    anchors.verticalCenter: parent.verticalCenter
                    font.pixelSize: 12
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    anchors.horizontalCenter: parent.horizontalCenter
                }
            }

            Rectangle {
                id: rectangle15
                x: 831
                y: 307
                width: 50
                height: 17
                color: notPassColor
                radius: 2
                Text {
                    id: text4
                    text: qsTr("逆时针")
                    anchors.verticalCenter: parent.verticalCenter
                    font.pixelSize: 12
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    anchors.horizontalCenter: parent.horizontalCenter
                }
            }
        }

        Rectangle {
            id: rectangle11
            x: 405
            y: 129
            width: 90
            height: 68
            color: "#e6999999"
            radius: 10
        }

        PropertyAnimation {
            id: propertyAnimation
            target: foreground
            property: "rotation"
            duration: 1000
            to: foreground.rotation + 90
        }

        PropertyAnimation {
            id: propertyAnimation1
            target: foreground
            property: "rotation"
            duration: 1000
            to: foreground.rotation - 90
        }

        PropertyAnimation {
            id: propertyAnimation2
            target: foreground_Right
            property: "rotation"
            duration: 1000
            to: foreground_Right.rotation + 90
        }

        PropertyAnimation {
            id: propertyAnimation3
            target: foreground_Right
            property: "rotation"
            duration: 1000
            to: foreground_Right.rotation - 90
        }
    }

    Connections {
        target: app

        onKeyStateChanged:
        {
            console.log("onKeyStateChanged keyvalue " + keyValue + " status: "+ status)
            if(status === true)
            {
                switch(keyValue){
                    case 1:
                        rectangle9.color = passColor
                        break
                    case 2:
                        rectangle1.color = passColor
                        break
                    case 3:
                        rectangle6.color = passColor
                        break
                    case 4:
                        rectangle5.color = passColor
                        break
                    case 5:
                        rectangle2.color = passColor
                        break
                    case 6:
                        rectangle3.color = passColor
                        break
                    case 7:
                        rectangle7.color = passColor
                        break
                    case 8:
                        rectangle4.color = passColor
                        break
                    case 9:
                        rectangle10.color = passColor
                        break
                    case 10:
                        rectangle8.color = passColor
                        break
                    default:
                        break
                }
            }
        }

        onKeyboardTestingStateChanged: {
            if(state === 0)
            {
                root.close()
            }
        }

        onEncoderKeyStateChanged: {
            if(keyValue === 1)//左侧旋钮
            {
                if(status === "clockwise")
                {
                    propertyAnimation.start()
                    rectangle12.color = passColor
                }
                if(status === "anticlockwise")
                {
                    propertyAnimation1.start()
                    rectangle13.color = passColor
                }
            }
            if(keyValue === 2)//右侧旋钮
            {
                if(status === "clockwise")
                {
                    propertyAnimation2.start()
                    rectangle14.color = passColor
                }
                if(status === "anticlockwise")
                {
                    propertyAnimation3.start()
                    rectangle15.color = passColor
                }
            }
        }
    }
}



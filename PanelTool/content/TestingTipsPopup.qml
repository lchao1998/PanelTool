import QtQuick 2.15
import QtQuick.Controls 2.15

Popup {
    id: root
    width: 300
    height: 200
    parent: Overlay.overlay
    anchors.centerIn: parent
    modal: true
    closePolicy: Popup.CloseOnEscape //设置弹窗关闭方式

    background:Rectangle {
        id: backGround
        //color: "blue"
        Rectangle{
            id: titleRect
            width: 300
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
                text: qsTr("提示")
                //font.bold: true
                color: "black"
            }
        }
        Rectangle{
            id:contentRect
            width: 300
            height: 175
            color: "lightgray"
            anchors.top: titleRect.bottom
        }
    }

    Label {
        id: label1
        color: "#ddff0404"
        text: qsTr("请扫码！")
        anchors.verticalCenter: parent.verticalCenter
        anchors.horizontalCenter: parent.horizontalCenter
        font.pointSize: 18
        font.bold: true
    }


    Button {
        id: button
        x: 190
        y: 51
        width: 87
        height: 40
        text: qsTr("确认")
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 0
        onClicked: {
            root.close()
        }
    }
}


/*##^##
Designer {
    D{i:0;formeditorZoom:3}D{i:6}
}
##^##*/

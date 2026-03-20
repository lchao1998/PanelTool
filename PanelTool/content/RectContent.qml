import QtQuick 6.2
import QtQuick.Layouts
import QtQuick.Controls 6.2

Rectangle {
    color: "#8df9fbfb"
    border.width: 2
    width: 1024
    height: 425
    id: root
    property int spaceValue: 20
    property string bkColor: "#2e2f30"
    property string loadingState: "loading"
    property string okState: "ok"
    property string errorState: "error"
    property string blockState: "block"
    property string borderColor: "#666666"
    property int spaceItem: 14
    property int leftMarginValue: 10


    Rectangle {
        id: rectangle
        height: 40
        color: "#666666"
        anchors.left: parent.left
        anchors.right: parent.right


        Rectangle {
            id: testItemDisplay
            width: 140
            color: "#939393"
            anchors.left: parent.left
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            anchors.leftMargin: 0

            Text {
                id: displayText
                width: 140
                text: qsTr("面板单板测试")
                anchors.top: parent.top
                anchors.bottom: parent.bottom
                font.pixelSize: 16
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                anchors.topMargin: 0
            }
        }
        ComboBox {
            id: comboBox
            x: 874
            y: 0
            width: 170
            height: 40
            anchors.right: parent.right
            anchors.rightMargin: 5
            currentIndex: 0
            model: ["面板单板测试", "面板装配测试", "双联屏IVI测试", "双联屏ICM测试"]
            onActivated: {
                if(!app.checkExistTaskRunning())
                {
                    console.log("当前选项已更改: " + currentText)
                    displayText.text = currentText

                    if(currentIndex === 0)
                    {
                        loader.source = "PanelSingleBoard.qml"
                    }
                    if(currentIndex === 1)
                    {
                        loader.source = "PanelAssembly.qml"
                    }
                    if(currentIndex === 2)
                    {
                        loader.source = "IVISingleBoard.qml"
                    }
                    if(currentIndex === 3)
                    {
                        loader.source = "ICMSingleBoard.qml"
                    }

                    app.testMode = currentIndex
                    app.resetAllTestState()
                }
                else if(app.checkExistTaskRunning())
                {
                    currentIndex = app.testMode
                }
            }
            onCurrentIndexChanged:{
                if(!app.checkExistTaskRunning())
                {
                    console.log("当前选项已更改: " + currentText)
                    displayText.text = currentText

                    if(currentIndex === 0)
                    {
                        loader.source = "PanelSingleBoard.qml"
                    }
                    if(currentIndex === 1)
                    {
                        loader.source = "PanelAssembly.qml"
                    }
                    if(currentIndex === 2)
                    {
                        loader.source = "IVISingleBoard.qml"
                    }
                    if(currentIndex === 3)
                    {
                        loader.source = "ICMSingleBoard.qml"
                    }

                    app.testMode = currentIndex
                    app.resetAllTestState()
                }

                else if(app.checkExistTaskRunning())
                {
                    currentIndex = app.testMode
                }

            }


            background: Rectangle {

            }

            Component.onCompleted:{
                comboBox.currentIndex = app.testMode
                displayText.text = comboBox.currentText
            }
        }
    }

    Loader {
        id: loader
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: rectangle.bottom
        anchors.bottom: parent.bottom
        source: "PanelSingleBoard.qml"
    }

    function stateFunc( btnTest,  state) {
        if(state === 0) {
            btnTest.state = "ok"
        } else if(state === 1 || state === 4) {
            btnTest.state = "error"
        } else if (state === 2) {
            btnTest.state = "error"
            //rectServer.btnShake.start()

        } else if (state === 3) {
            console.log("btnTest--state : " + state)
            btnTest.state = "loading"
            //rectServer.btnShake.start()

        }else {
            btnTest.state = "block"
        }
    }

    function createKeyPanel(parent)
    {
        var component = Qt.createComponent(
                    "KeyPanel.qml")
        if (component.status !== Component.Ready) {
            if (component.status === Component.Error)
                console.debug(
                            "Error:"
                            + component.errorString(
                                ))
            return // or maybe throw
        }
        var win = component.createObject(parent);

        win.closing.connect(
                    function () {
                        console.log(qsTr("窗口关闭了"))
                            if(app.keyboardTestingState === 3)
                            {
                                app.keyboardTestingState = 1
                            }
                    })
        win.show()
    }
}

/*##^##
Designer {
    D{i:0;formeditorZoom:0.9;height:425;width:1024}
}
##^##*/

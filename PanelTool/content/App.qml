// Copyright (C) 2021 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR GPL-3.0-only

import QtQuick 6.2
import PanelTool
Window {
    width: Constants.width
    height: Constants.height
    visible: true
    title: "PanelTool(面板&双联屏测试工具)"

    maximumWidth: Constants.width
    maximumHeight: Constants.height
    minimumWidth: Constants.width
    minimumHeight: Constants.height

    Screen01 {
        id: mainScreen
        anchors.fill: parent
    }

}


/*##^##
Designer {
    D{i:0;formeditorZoom:0.75}
}
##^##*/

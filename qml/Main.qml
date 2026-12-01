import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Window

ApplicationWindow {
    id: window
    width: 1440
    height: 900
    minimumWidth: 1080
    minimumHeight: 700
    visible: true
    title: "TUFF CONTROL CENTER"
    color: "#090a0f"

    property string page: "Overview"
    property string city: ""
    property string destination: ""
    property color violet: "#9b78ff"
    property color muted: "#85879a"
    property color panel: "#141620"
    property color panel2: "#191c29"

    function go(name) { page = name }

    component Panel: Rectangle {
        radius: 18
        color: "#141620"
        border.color: "#252838"
        border.width: 1
    }
    component ActionButton: Button {
        id: control
        property color accent: "#9b78ff"
        contentItem: Text {
            text: control.text
            color: control.enabled ? "#f4f2ff" : muted
            font.pixelSize: 13
            font.weight: Font.DemiBold
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }
        background: Rectangle {
            radius: 11
            color: control.down ? Qt.darker(control.accent, 1.5) : control.hovered ? "#343047" : "#252235"
            border.color: control.hovered ? control.accent : "#39334e"
            Behavior on color { ColorAnimation { duration: 130 } }
        }
    }
    component MetricCard: Panel {
        property string label: ""
        property string value: ""
        property string detail: ""
        property real amount: 0
        property string glyph: "•"
        Column {
            anchors.fill: parent
            anchors.margins: 19
            spacing: 9
            RowLayout {
                width: parent.width
                Text { text: glyph; color: "#9b78ff"; font.pixelSize: 19; font.bold: true }
                Text { text: label; color: muted; font.pixelSize: 12; font.letterSpacing: 1; font.bold: true }
                Item { Layout.fillWidth: true }
                Rectangle { width: 7; height: 7; radius: 4; color: "#7e68d8" }
            }
            Text { text: value; color: "#f4f2ff"; font.pixelSize: 28; font.bold: true }
            Text { text: detail; color: "#85879a"; font.pixelSize: 11 }
            Rectangle {
                width: parent.width; height: 5; radius: 3; color: "#292b39"
                Rectangle {
                    width: parent.width * Math.max(0, Math.min(100, amount)) / 100
                    height: parent.height; radius: 3; color: violet
                    Behavior on width { NumberAnimation { duration: 350 } }
                }
            }
        }
    }

    Rectangle {
        anchors.fill: parent
        gradient: Gradient {
            GradientStop { position: 0; color: "#0d0e15" }
            GradientStop { position: 1; color: "#08090d" }
        }
    }

    RowLayout {
        anchors.fill: parent
        spacing: 0

        Rectangle {
            Layout.preferredWidth: 236
            Layout.fillHeight: true
            color: "#10111a"
            border.color: "#202230"
            border.width: 1

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 20
                spacing: 0
                RowLayout {
                    Layout.bottomMargin: 38
                    Rectangle {
                        width: 39; height: 39; radius: 12
                        gradient: Gradient {
                            GradientStop { position: 0; color: "#b59aff" }
                            GradientStop { position: 1; color: "#6745c9" }
                        }
                        Text { anchors.centerIn: parent; text: "T"; color: "white"; font.pixelSize: 23; font.bold: true }
                    }
                    Column {
                        spacing: 2
                        Text { text: "TUFF"; color: "#f6f3ff"; font.pixelSize: 19; font.bold: true; font.letterSpacing: 3 }
                        Text { text: "CONTROL CENTER"; color: muted; font.pixelSize: 8; font.letterSpacing: 1.7 }
                    }
                }
                Text { text: "WORKSPACE"; color: "#66697c"; font.pixelSize: 9; font.bold: true; font.letterSpacing: 2; Layout.bottomMargin: 12 }
                Repeater {
                    model: [
                        {name:"Overview", title:"Обзор", icon:"◈"},
                        {name:"Games", title:"Игры", icon:"⌘"},
                        {name:"Music", title:"Музыка", icon:"♫"},
                        {name:"Weather", title:"Погода", icon:"☼"},
                        {name:"Map", title:"Карта и маршрут", icon:"⌖"}
                    ]
                    delegate: Button {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 47
                        Layout.bottomMargin: 5
                        text: modelData.title
                        onClicked: go(modelData.name)
                        background: Rectangle {
                            radius: 11
                            color: page === modelData.name ? "#29233d" : parent.hovered ? "#1a1c28" : "transparent"
                            border.color: page === modelData.name ? "#57447f" : "transparent"
                        }
                        contentItem: RowLayout {
                            spacing: 13
                            Text { text: modelData.icon; color: page === modelData.name ? "#c4aaff" : "#85879a"; font.pixelSize: 18 }
                            Text { text: modelData.title; color: page === modelData.name ? "#f4efff" : "#a5a7b6"; font.pixelSize: 13; font.weight: page === modelData.name ? Font.DemiBold : Font.Normal }
                            Item { Layout.fillWidth: true }
                            Rectangle { visible: page === modelData.name; width: 4; height: 21; radius: 2; color: violet }
                        }
                    }
                }
                Item { Layout.fillHeight: true }
                Panel {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 102
                    Column {
                        anchors.fill: parent; anchors.margins: 13; spacing: 7
                        Text { text: "TUFF SYSTEM"; color: muted; font.pixelSize: 9; font.bold: true; font.letterSpacing: 1.4 }
                        Text { text: "Windows 10 / 11"; color: "#efedfa"; font.pixelSize: 12 }
                        Text { text: "BUILD 0.2.0  •  C++20"; color: "#77798d"; font.pixelSize: 9 }
                    }
                }
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 0
            RowLayout {
                Layout.fillWidth: true
                Layout.preferredHeight: 76
                Layout.leftMargin: 30
                Layout.rightMargin: 30
                Text {
                    text: page === "Overview" ? "Главная панель" : page === "Games" ? "Игровой центр" : page === "Music" ? "Музыка" : page === "Weather" ? "Погода" : "Карта и маршруты"
                    color: "#f4f2ff"; font.pixelSize: 21; font.bold: true
                }
                Item { Layout.fillWidth: true }
                Rectangle {
                    Layout.preferredWidth: 228; Layout.preferredHeight: 43
                    radius: 22; color: "#050609"; border.color: "#353044"
                    RowLayout {
                        anchors.fill: parent; anchors.leftMargin: 13; anchors.rightMargin: 13; spacing: 8
                        Rectangle { width: 7; height: 7; radius: 4; color: "#a98aff" }
                        Text { text: "DYNAMIC ISLAND"; color: "#d6caff"; font.pixelSize: 9; font.bold: true; font.letterSpacing: 1 }
                        Item { Layout.fillWidth: true }
                        Text { text: "♫"; color: "#b59aff"; font.pixelSize: 17 }
                        Text { text: Qt.formatTime(new Date(), "hh:mm"); color: "#eeeeF8"; font.pixelSize: 12; font.bold: true }
                    }
                    MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor; onClicked: { go("Music"); systemInfo.openYandexMusic() } }
                }
                Rectangle {
                    Layout.leftMargin: 13
                    Layout.preferredWidth: 40; Layout.preferredHeight: 40; radius: 12
                    color: "#1b1c29"; border.color: "#303244"
                    Text { anchors.centerIn: parent; text: "⚙"; color: "#bcb2d9"; font.pixelSize: 18 }
                    MouseArea { anchors.fill: parent; onClicked: systemInfo.openSystemSettings(); cursorShape: Qt.PointingHandCursor }
                }
            }

            StackLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.leftMargin: 30
                Layout.rightMargin: 30
                Layout.bottomMargin: 25
                currentIndex: ["Overview","Games","Music","Weather","Map"].indexOf(page)

                Flickable {
                    clip: true; contentWidth: width; contentHeight: overviewColumn.implicitHeight
                    ColumnLayout {
                        id: overviewColumn; width: parent.width; spacing: 18
                        Panel {
                            Layout.fillWidth: true; Layout.preferredHeight: 178
                            Rectangle {
                                anchors.right: parent.right; anchors.top: parent.top
                                width: 320; height: parent.height; radius: 18; opacity: 0.28
                                gradient: Gradient { GradientStop { position: 0; color: "#7253c9" } GradientStop { position: 1; color: "transparent" } }
                            }
                            Column {
                                anchors.left: parent.left; anchors.leftMargin: 25; anchors.verticalCenter: parent.verticalCenter; spacing: 9
                                Text { text: "YOUR GAMING SPACE"; color: "#b9a2ff"; font.pixelSize: 10; font.bold: true; font.letterSpacing: 2 }
                                Text { text: "Добро пожаловать в TUFF"; color: "#f6f3ff"; font.pixelSize: 25; font.bold: true }
                                Text { text: "Всё состояние твоего ПК — в одном месте."; color: "#a5a4b6"; font.pixelSize: 12 }
                                ActionButton { text: "Открыть игровой центр"; width: 190; height: 36; onClicked: go("Games") }
                            }
                            Text { anchors.right: parent.right; anchors.rightMargin: 32; anchors.verticalCenter: parent.verticalCenter; text: "T"; color: "#bba6ff"; opacity: 0.16; font.pixelSize: 150; font.bold: true }
                        }
                        RowLayout {
                            Layout.fillWidth: true; spacing: 14
                            MetricCard { Layout.fillWidth: true; Layout.preferredHeight: 151; label: "CPU LOAD"; glyph: "◉"; value: systemInfo.cpuUsage + "%"; detail: systemInfo.processorName; amount: systemInfo.cpuUsage }
                            MetricCard { Layout.fillWidth: true; Layout.preferredHeight: 151; label: "RAM USAGE"; glyph: "▤"; value: systemInfo.memoryPercent + "%"; detail: systemInfo.memoryText; amount: systemInfo.memoryPercent }
                            MetricCard { Layout.fillWidth: true; Layout.preferredHeight: 151; label: "GPU LOAD"; glyph: "▧"; value: systemInfo.gpuUsage; detail: "Данные GPU подключаются отдельно"; amount: 0 }
                        }
                        RowLayout {
                            Layout.fillWidth: true; spacing: 14
                            Panel {
                                Layout.fillWidth: true; Layout.preferredHeight: 205
                                Column {
                                    anchors.fill: parent; anchors.margins: 19; spacing: 12
                                    Text { text: "ТЕМПЕРАТУРЫ"; color: "#e9e5f7"; font.pixelSize: 12; font.bold: true; font.letterSpacing: 1 }
                                    RowLayout {
                                        width: parent.width
                                        Column { Layout.fillWidth: true; spacing: 7; Text { text: "CPU"; color: muted; font.pixelSize: 11 } Text { text: systemInfo.cpuTemperature; color: "#f4f1ff"; font.pixelSize: 22; font.bold: true } }
                                        Rectangle { width: 1; height: 52; color: "#303244" }
                                        Column { Layout.fillWidth: true; spacing: 7; Text { text: "GPU"; color: muted; font.pixelSize: 11 } Text { text: systemInfo.gpuTemperature; color: "#f4f1ff"; font.pixelSize: 22; font.bold: true } }
                                    }
                                    Text { text: "Показания появятся при наличии доступного датчика."; color: muted; font.pixelSize: 10; wrapMode: Text.WordWrap }
                                }
                            }
                            Panel {
                                Layout.fillWidth: true; Layout.preferredHeight: 205
                                Column {
                                    anchors.fill: parent; anchors.margins: 19; spacing: 11
                                    Text { text: "БЫСТРЫЙ ЗАПУСК"; color: "#e9e5f7"; font.pixelSize: 12; font.bold: true; font.letterSpacing: 1 }
                                    RowLayout {
                                        width: parent.width
                                        ActionButton { Layout.fillWidth: true; height: 43; text: "Steam"; onClicked: systemInfo.launchSteam() }
                                        ActionButton { Layout.fillWidth: true; height: 43; text: "Discord"; onClicked: systemInfo.launchDiscord() }
                                    }
                                    ActionButton { Layout.fillWidth: true; height: 43; text: "Yandex Music"; onClicked: { go("Music"); systemInfo.openYandexMusic() } }
                                }
                            }
                        }
                        Text { text: "ДАННЫЕ ОБНОВЛЯЮТСЯ АВТОМАТИЧЕСКИ  •  " + systemInfo.osName; color: "#696c7e"; font.pixelSize: 9; font.letterSpacing: 1 }
                    }
                }

                Flickable {
                    clip: true; contentWidth: width; contentHeight: gamesColumn.implicitHeight
                    ColumnLayout {
                        id: gamesColumn; width: parent.width; spacing: 18
                        Panel {
                            Layout.fillWidth: true; Layout.preferredHeight: 150
                            Column { anchors.fill: parent; anchors.margins: 24; spacing: 10
                                Text { text: "GAME HUB"; color: "#b9a2ff"; font.pixelSize: 10; font.bold: true; font.letterSpacing: 2 }
                                Text { text: "Твои игры. Твой центр."; color: "#f6f3ff"; font.pixelSize: 25; font.bold: true }
                                Text { text: "Быстрый запуск установленных игровых платформ."; color: muted; font.pixelSize: 12 }
                            }
                        }
                        RowLayout {
                            Layout.fillWidth: true; spacing: 14
                            Panel { Layout.fillWidth: true; Layout.preferredHeight: 180
                                Column { anchors.centerIn: parent; spacing: 12
                                    Text { anchors.horizontalCenter: parent.horizontalCenter; text: "◉"; color: violet; font.pixelSize: 34 }
                                    Text { anchors.horizontalCenter: parent.horizontalCenter; text: "STEAM"; color: "#f4f2ff"; font.pixelSize: 17; font.bold: true; font.letterSpacing: 2 }
                                    ActionButton { anchors.horizontalCenter: parent.horizontalCenter; width: 150; height: 38; text: "Запустить"; onClicked: systemInfo.launchSteam() }
                                }
                            }
                            Panel { Layout.fillWidth: true; Layout.preferredHeight: 180
                                Column { anchors.centerIn: parent; spacing: 12
                                    Text { anchors.horizontalCenter: parent.horizontalCenter; text: "◈"; color: violet; font.pixelSize: 34 }
                                    Text { anchors.horizontalCenter: parent.horizontalCenter; text: "DISCORD"; color: "#f4f2ff"; font.pixelSize: 17; font.bold: true; font.letterSpacing: 2 }
                                    ActionButton { anchors.horizontalCenter: parent.horizontalCenter; width: 150; height: 38; text: "Запустить"; onClicked: systemInfo.launchDiscord() }
                                }
                            }
                        }
                        Text { text: "Автоопределение дополнительных игр и пользовательские пути добавим следующим этапом."; color: muted; font.pixelSize: 11; wrapMode: Text.WordWrap }
                    }
                }

                Flickable {
                    clip: true; contentWidth: width; contentHeight: musicColumn.implicitHeight
                    ColumnLayout {
                        id: musicColumn; width: parent.width; spacing: 18
                        Panel {
                            Layout.fillWidth: true; Layout.preferredHeight: 270
                            Column { anchors.centerIn: parent; spacing: 15
                                Text { anchors.horizontalCenter: parent.horizontalCenter; text: "♫"; color: "#b99cff"; font.pixelSize: 68 }
                                Text { anchors.horizontalCenter: parent.horizontalCenter; text: "TUFF MUSIC"; color: "#f6f3ff"; font.pixelSize: 24; font.bold: true; font.letterSpacing: 3 }
                                Text { anchors.horizontalCenter: parent.horizontalCenter; text: "Твоя музыка — в одном клике."; color: muted; font.pixelSize: 12 }
                                ActionButton { anchors.horizontalCenter: parent.horizontalCenter; width: 190; height: 42; text: "Открыть Яндекс Музыку"; onClicked: systemInfo.openYandexMusic() }
                            }
                        }
                        Text { text: "Яндекс Музыка откроется в браузере. Встроенный плеер и управление медиасессиями Windows — отдельный этап интеграции."; color: muted; font.pixelSize: 11; wrapMode: Text.WordWrap }
                    }
                }

                Flickable {
                    clip: true; contentWidth: width; contentHeight: weatherColumn.implicitHeight
                    ColumnLayout {
                        id: weatherColumn; width: parent.width; spacing: 18
                        Panel {
                            Layout.fillWidth: true; Layout.preferredHeight: 245
                            Column { anchors.fill: parent; anchors.margins: 25; spacing: 14
                                Text { text: "WEATHER HUD"; color: "#b9a2ff"; font.pixelSize: 10; font.bold: true; font.letterSpacing: 2 }
                                Text { text: "Погода в твоём городе"; color: "#f6f3ff"; font.pixelSize: 24; font.bold: true }
                                Text { text: "Введи город, чтобы открыть актуальный прогноз."; color: muted; font.pixelSize: 12 }
                                TextField {
                                    id: cityField; Layout.fillWidth: true; Layout.preferredHeight: 45
                                    placeholderText: "Например, Berlin"
                                    color: "#f5f2ff"; placeholderTextColor: "#77798d"
                                    background: Rectangle { radius: 10; color: "#0d0f17"; border.color: "#34364a" }
                                }
                                ActionButton { text: "Посмотреть погоду"; width: 190; height: 39; onClicked: systemInfo.openWeather(cityField.text) }
                            }
                        }
                    }
                }

                Flickable {
                    clip: true; contentWidth: width; contentHeight: mapColumn.implicitHeight
                    ColumnLayout {
                        id: mapColumn; width: parent.width; spacing: 18
                        Panel {
                            Layout.fillWidth: true; Layout.preferredHeight: 300
                            Column { anchors.fill: parent; anchors.margins: 25; spacing: 14
                                Text { text: "NAVIGATION"; color: "#b9a2ff"; font.pixelSize: 10; font.bold: true; font.letterSpacing: 2 }
                                Text { text: "Построй маршрут"; color: "#f6f3ff"; font.pixelSize: 24; font.bold: true }
                                Text { text: "Укажи адрес или место назначения."; color: muted; font.pixelSize: 12 }
                                TextField {
                                    id: destinationField; Layout.fillWidth: true; Layout.preferredHeight: 47
                                    placeholderText: "Куда направляемся?"
                                    color: "#f5f2ff"; placeholderTextColor: "#77798d"
                                    background: Rectangle { radius: 10; color: "#0d0f17"; border.color: "#34364a" }
                                    onAccepted: systemInfo.openMap(text)
                                }
                                ActionButton { text: "Построить маршрут"; width: 190; height: 41; onClicked: systemInfo.openMap(destinationField.text) }
                                Text { text: "Маршрут откроется в Google Maps. Встроенная интерактивная карта — следующий этап."; color: muted; font.pixelSize: 10; wrapMode: Text.WordWrap }
                            }
                        }
                    }
                }
            }
        }
    }
}

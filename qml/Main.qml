import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Window
import QtWebEngine

ApplicationWindow {
    id: root
    width: 1480
    height: 940
    minimumWidth: 1120
    minimumHeight: 760
    visible: true
    title: "TUFF CONTROL CENTER 0.5.0"
    color: "#080711"

    property string page: "home"
    property bool english: false
    property bool islandExpanded: false
    property string weatherCity: ""
    property string weatherUrl: ""
    property color violet: "#9b35ff"
    property color violetLight: "#c38aff"
    property color muted: "#a69bbd"
    property color card: "#151020"
    property color cardBorder: "#38234f"

    function tr(ru, en) { return english ? en : ru }
    function go(p) { page = p }

    component GlassCard: Rectangle {
        radius: 22
        color: "#c9151022"
        border.color: "#49305f"
        border.width: 1
    }
    component AccentButton: Button {
        id: b
        property bool quiet: false
        contentItem: Text {
            text: b.text
            color: "#ffffff"
            font.pixelSize: 12
            font.weight: Font.DemiBold
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }
        background: Rectangle {
            radius: 13
            color: b.quiet ? "#281a38" : (b.down ? "#6d20b7" : b.hovered ? "#a54cff" : "#842de0")
            border.color: b.quiet ? "#654486" : "#b66aff"
            Behavior on color { ColorAnimation { duration: 150 } }
        }
    }
    component NavButton: Button {
        id: nav
        property string glyph: "•"
        property bool selected: false
        contentItem: RowLayout {
            spacing: 14
            Text { text: nav.glyph; color: nav.selected ? "#ffffff" : "#a99bbd"; font.pixelSize: 20; Layout.leftMargin: 13 }
            Text { text: nav.text; color: nav.selected ? "#ffffff" : "#b9aec9"; font.pixelSize: 13; font.weight: nav.selected ? Font.DemiBold : Font.Normal }
            Item { Layout.fillWidth: true }
        }
        background: Rectangle {
            radius: 15
            color: nav.selected ? "#56209a" : nav.hovered ? "#24182f" : "transparent"
            border.color: nav.selected ? "#a54cff" : "transparent"
            Rectangle { width: 3; radius: 2; anchors.left: parent.left; anchors.top: parent.top; anchors.bottom: parent.bottom; color: "#d18aff"; visible: nav.selected }
        }
    }
    component MetricCard: GlassCard {
        property string glyph: "◈"
        property string label: ""
        property string value: "—"
        property string detail: ""
        property real percent: 0
        Column {
            anchors.fill: parent
            anchors.margins: 17
            spacing: 7
            Row {
                spacing: 10
                Text { text: glyph; color: "#bd72ff"; font.pixelSize: 19 }
                Text { text: label; color: "#b7a9ca"; font.pixelSize: 10; font.bold: true; font.letterSpacing: 1.2 }
            }
            Text { text: value; color: "#ffffff"; font.pixelSize: 25; font.bold: true }
            Text { text: detail; color: "#998da9"; font.pixelSize: 10; elide: Text.ElideRight; width: parent.width }
            Rectangle {
                width: parent.width; height: 5; radius: 3; color: "#34253f"
                Rectangle { width: parent.width * Math.max(0, Math.min(100, percent)) / 100; height: parent.height; radius: 3; color: "#a33eff"; Behavior on width { NumberAnimation { duration: 450 } } }
            }
        }
    }

    Rectangle {
        anchors.fill: parent
        gradient: Gradient {
            GradientStop { position: 0; color: "#10091d" }
            GradientStop { position: 0.55; color: "#090713" }
            GradientStop { position: 1; color: "#05050b" }
        }
    }
    Repeater {
        model: 7
        delegate: Rectangle {
            width: 2
            height: 400 + index * 38
            radius: 2
            rotation: 28 + index * 7
            x: root.width * (0.08 + index * 0.14)
            y: -130
            opacity: 0.11
            gradient: Gradient { GradientStop { position: 0; color: "transparent" } GradientStop { position: 0.5; color: "#a43bff" } GradientStop { position: 1; color: "transparent" } }
        }
    }

    RowLayout {
        anchors.fill: parent
        anchors.margins: 18
        spacing: 14

        Rectangle {
            Layout.preferredWidth: 228
            Layout.fillHeight: true
            radius: 24
            color: "#e90c0915"
            border.color: "#39244e"
            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 17
                spacing: 9
                RowLayout {
                    Layout.bottomMargin: 20
                    Rectangle {
                        width: 48; height: 48; radius: 15
                        gradient: Gradient { GradientStop { position: 0; color: "#d28aff" } GradientStop { position: 1; color: "#6e20c8" } }
                        Text { anchors.centerIn: parent; text: "♛"; color: "white"; font.pixelSize: 31 }
                    }
                    Column {
                        spacing: 2
                        Text { text: "TUFF"; color: "white"; font.pixelSize: 23; font.bold: true; font.letterSpacing: 2 }
                        Text { text: "LAUNCHER"; color: "#b58ae2"; font.pixelSize: 9; font.letterSpacing: 2 }
                    }
                }
                Text { text: tr("РАБОЧЕЕ ПРОСТРАНСТВО", "WORKSPACE"); color: "#776985"; font.pixelSize: 9; font.bold: true; font.letterSpacing: 1.6; Layout.bottomMargin: 7 }
                NavButton { Layout.fillWidth: true; Layout.preferredHeight: 47; text: tr("Главная", "Home"); glyph: "⌂"; selected: page === "home"; onClicked: go("home") }
                NavButton { Layout.fillWidth: true; Layout.preferredHeight: 47; text: tr("Мой ПК", "My PC"); glyph: "▤"; selected: page === "pc"; onClicked: go("pc") }
                NavButton { Layout.fillWidth: true; Layout.preferredHeight: 47; text: tr("Игровой центр", "Games"); glyph: "♧"; selected: page === "games"; onClicked: go("games") }
                NavButton { Layout.fillWidth: true; Layout.preferredHeight: 47; text: tr("Музыка", "Music"); glyph: "♫"; selected: page === "music"; onClicked: go("music") }
                NavButton { Layout.fillWidth: true; Layout.preferredHeight: 47; text: tr("Погода", "Weather"); glyph: "☁"; selected: page === "weather"; onClicked: go("weather") }
                NavButton { Layout.fillWidth: true; Layout.preferredHeight: 47; text: tr("Карты", "Maps"); glyph: "⌖"; selected: page === "maps"; onClicked: go("maps") }
                NavButton { Layout.fillWidth: true; Layout.preferredHeight: 47; text: tr("Новости TUFF", "TUFF News"); glyph: "▣"; selected: page === "news"; onClicked: go("news") }
                Item { Layout.fillHeight: true }
                GlassCard {
                    Layout.fillWidth: true; Layout.preferredHeight: 105
                    Column {
                        anchors.fill: parent; anchors.margins: 14; spacing: 7
                        Text { text: tr("МОЙ ПК", "MY PC"); color: "#b994d8"; font.pixelSize: 9; font.bold: true; font.letterSpacing: 1.5 }
                        Text { text: systemInfo.processorName; color: "#eee7f7"; font.pixelSize: 10; wrapMode: Text.WordWrap; maximumLineCount: 2 }
                        Text { text: "Windows 10 / 11  •  x64"; color: "#8d829b"; font.pixelSize: 9 }
                    }
                }
                RowLayout {
                    Layout.fillWidth: true
                    AccentButton { text: english ? "EN" : "RU"; quiet: true; Layout.preferredWidth: 58; onClicked: english = !english }
                    Text { text: "v0.5.0"; color: "#82748f"; font.pixelSize: 10 }
                    Item { Layout.fillWidth: true }
                    AccentButton { text: "⚙"; quiet: true; Layout.preferredWidth: 43; onClicked: go("settings") }
                }
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 14
            RowLayout {
                Layout.fillWidth: true
                Layout.preferredHeight: 54
                Column {
                    spacing: 2
                    Text { text: page === "home" ? tr("Главная панель", "Dashboard") : page === "pc" ? tr("Мой компьютер", "My PC") : page === "games" ? tr("Игровой центр", "Game center") : page === "music" ? tr("Музыкальный центр", "Music center") : page === "weather" ? tr("Погода", "Weather") : page === "maps" ? tr("Карты и маршруты", "Maps & routes") : page === "news" ? tr("Новости TUFF", "TUFF News") : tr("Настройки", "Settings"); color: "white"; font.pixelSize: 21; font.bold: true }
                    Text { text: tr("ТВОЁ ПРОСТРАНСТВО. ТВОИ ПРАВИЛА.", "YOUR SPACE. YOUR RULES."); color: "#917ba6"; font.pixelSize: 8; font.letterSpacing: 1.5 }
                }
                Item { Layout.fillWidth: true }
                Text { text: Qt.formatTime(new Date(), "hh:mm"); color: "#ffffff"; font.pixelSize: 22; font.bold: true }
                AccentButton { text: "⚙"; quiet: true; Layout.preferredWidth: 44; onClicked: go("settings") }
            }

            StackLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                currentIndex: ["home","pc","games","music","weather","maps","news","settings"].indexOf(page)

                Flickable {
                    clip: true
                    contentWidth: width
                    contentHeight: homeColumn.implicitHeight
                    ScrollBar.vertical: ScrollBar { }
                    ColumnLayout {
                        id: homeColumn
                        width: parent.width
                        spacing: 14
                        GlassCard {
                            Layout.fillWidth: true; Layout.preferredHeight: 174
                            clip: true
                            Rectangle { anchors.right: parent.right; anchors.top: parent.top; width: 440; height: parent.height; radius: 100; rotation: -12; color: "#38205e"; opacity: 0.55 }
                            Text { id: homeFan; anchors.right: parent.right; anchors.rightMargin: 70; anchors.verticalCenter: parent.verticalCenter; text: "✥"; color: "#c184ff"; opacity: 0.55; font.pixelSize: 125; NumberAnimation on rotation { from: 0; to: 360; duration: 2200; loops: Animation.Infinite } }
                            Column {
                                anchors.left: parent.left; anchors.leftMargin: 25; anchors.verticalCenter: parent.verticalCenter; spacing: 9
                                Text { text: tr("ДОБРО ПОЖАЛОВАТЬ", "WELCOME BACK"); color: "#c48aff"; font.pixelSize: 10; font.bold: true; font.letterSpacing: 2 }
                                Text { text: tr("В TUFF Launcher!", "TO TUFF Launcher!"); color: "white"; font.pixelSize: 30; font.bold: true }
                                Text { text: tr("Твой игровой центр и панель управления ПК.", "Your gaming hub and PC control center."); color: "#b9a9c8"; font.pixelSize: 12 }
                            }
                        }
                        GridLayout {
                            Layout.fillWidth: true
                            columns: width < 900 ? 2 : 4
                            columnSpacing: 12; rowSpacing: 12
                            MetricCard { Layout.fillWidth: true; Layout.preferredHeight: 139; glyph: "▣"; label: "CPU"; value: systemInfo.cpuUsage + "%"; detail: tr("Загрузка процессора", "Processor load"); percent: systemInfo.cpuUsage }
                            MetricCard { Layout.fillWidth: true; Layout.preferredHeight: 139; glyph: "▤"; label: "RAM"; value: systemInfo.memoryPercent + "%"; detail: systemInfo.memoryText; percent: systemInfo.memoryPercent }
                            MetricCard { Layout.fillWidth: true; Layout.preferredHeight: 139; glyph: "◈"; label: "GPU"; value: systemInfo.gpuUsage; detail: tr("Загрузка видеокарты", "GPU utilization"); percent: 0 }
                            MetricCard { Layout.fillWidth: true; Layout.preferredHeight: 139; glyph: "♨"; label: tr("ТЕМПЕРАТУРА", "TEMPERATURE"); value: systemInfo.cpuTemperature; detail: tr("Датчик CPU", "CPU sensor"); percent: 0 }
                        }
                        GridLayout {
                            Layout.fillWidth: true
                            columns: width < 900 ? 1 : 2
                            columnSpacing: 14; rowSpacing: 14
                            GlassCard {
                                Layout.fillWidth: true; Layout.preferredHeight: 205
                                Column {
                                    anchors.fill: parent; anchors.margins: 18; spacing: 13
                                    RowLayout {
                                        Text { text: "♧"; color: "#bf75ff"; font.pixelSize: 23 }
                                        Text { text: tr("Игровой центр", "Game center"); color: "white"; font.pixelSize: 16; font.bold: true }
                                        Item { Layout.fillWidth: true }
                                        Text { text: tr("БЫСТРЫЙ ЗАПУСК", "QUICK LAUNCH"); color: "#a989c2"; font.pixelSize: 8 }
                                    }
                                    RowLayout {
                                        width: parent.width
                                        Repeater {
                                            model: ["Steam","Discord","Roblox"]
                                            delegate: AccentButton {
                                                Layout.fillWidth: true; Layout.preferredHeight: 62
                                                text: modelData
                                                onClicked: if (modelData === "Steam") systemInfo.launchSteam(); else if (modelData === "Discord") systemInfo.launchDiscord()
                                            }
                                        }
                                    }
                                    Text { text: tr("Ярлыки запуска Steam и Discord. Roblox можно добавить вручную позже.", "Steam and Discord launch shortcuts. Roblox can be added manually later."); color: "#94869f"; font.pixelSize: 10; wrapMode: Text.WordWrap }
                                }
                            }
                            GlassCard {
                                Layout.fillWidth: true; Layout.preferredHeight: 205
                                Column {
                                    anchors.fill: parent; anchors.margins: 18; spacing: 10
                                    RowLayout { Text { text: "♫"; color: "#c37aff"; font.pixelSize: 23 } Text { text: tr("Музыка", "Music"); color: "white"; font.pixelSize: 16; font.bold: true }
Item { Layout.fillWidth: true }
Text { text: "YANDEX MUSIC"; color: "#a989c2"; font.pixelSize: 8 } }
                                    Text { text: tr("Твой музыкальный центр", "Your music center"); color: "#e9def5"; font.pixelSize: 17; font.bold: true }
                                    Text { text: tr("Воспроизведение будет встроено в TUFF. Внешний браузер не используется.", "Playback will be embedded in TUFF. No external browser."); color: "#a99bb5"; font.pixelSize: 11; wrapMode: Text.WordWrap }
                                    AccentButton { text: tr("Открыть музыку", "Open music"); width: 150; height: 35; onClicked: go("music") }
                                }
                            }
                            GlassCard {
                                Layout.fillWidth: true; Layout.preferredHeight: 192
                                Column {
                                    anchors.fill: parent; anchors.margins: 18; spacing: 9
                                    RowLayout { Text { text: "☁"; color: "#c37aff"; font.pixelSize: 23 } Text { text: tr("Погода", "Weather"); color: "white"; font.pixelSize: 16; font.bold: true }
Item { Layout.fillWidth: true }
Text { text: tr("ПРОГНОЗ", "FORECAST"); color: "#a989c2"; font.pixelSize: 8 } }
                                    Text { text: tr("Добавь город для прогноза", "Add a city for forecast"); color: "#e9def5"; font.pixelSize: 16; font.bold: true }
                                    Text { text: tr("Реальная погода и эффекты интерфейса будут зависеть от выбранного города.", "Live weather and interface effects will use your selected city."); color: "#a99bb5"; font.pixelSize: 11; wrapMode: Text.WordWrap }
                                    AccentButton { text: tr("Настроить погоду", "Set up weather"); width: 160; height: 35; onClicked: go("weather") }
                                }
                            }
                            GlassCard {
                                Layout.fillWidth: true; Layout.preferredHeight: 192
                                Column {
                                    anchors.fill: parent; anchors.margins: 18; spacing: 9
                                    RowLayout { Text { text: "⌖"; color: "#ff6da9"; font.pixelSize: 23 } Text { text: tr("Яндекс Карты", "Yandex Maps"); color: "white"; font.pixelSize: 16; font.bold: true }
Item { Layout.fillWidth: true }
Text { text: tr("МАРШРУТЫ", "ROUTES"); color: "#a989c2"; font.pixelSize: 8 } }
                                    Text { text: tr("Планируй поездки внутри TUFF", "Plan trips inside TUFF"); color: "#e9def5"; font.pixelSize: 16; font.bold: true }
                                    Text { text: tr("Поиск адреса, карта и построение маршрута будут отображаться в окне приложения.", "Address search, map and route planning will stay inside the app."); color: "#a99bb5"; font.pixelSize: 11; wrapMode: Text.WordWrap }
                                    AccentButton { text: tr("Открыть карты", "Open maps"); width: 145; height: 35; onClicked: go("maps") }
                                }
                            }
                        }
                    }
                }

                Item {
                    Flickable { anchors.fill: parent; clip: true; contentWidth: width; contentHeight: pcColumn.implicitHeight
                        ColumnLayout { id: pcColumn; width: parent.width; spacing: 13
                            GlassCard { Layout.fillWidth: true; Layout.preferredHeight: 115
                                Column { anchors.fill: parent; anchors.margins: 18; spacing: 8
                                    Text { text: tr("ИНФОРМАЦИЯ ОБ УСТРОЙСТВЕ", "DEVICE INFORMATION"); color: "#c48aff"; font.pixelSize: 9; font.bold: true; font.letterSpacing: 1.5 }
                                    Text { text: systemInfo.processorName; color: "white"; font.pixelSize: 18; font.bold: true; wrapMode: Text.WordWrap }
                                    Text { text: "Windows 10 / 11 · x64"; color: "#8d829b"; font.pixelSize: 10 }
                                }
                            }
                            GridLayout { Layout.fillWidth: true; columns: 2; columnSpacing: 12; rowSpacing: 12
                                MetricCard { Layout.fillWidth: true; Layout.preferredHeight: 135; label: "CPU"; value: systemInfo.cpuUsage + "%"; detail: tr("Загрузка процессора", "CPU utilization") }
                                MetricCard { Layout.fillWidth: true; Layout.preferredHeight: 135; label: "GPU"; value: systemInfo.gpuUsage; detail: tr("Загрузка видеокарты", "GPU utilization") }
                                MetricCard { Layout.fillWidth: true; Layout.preferredHeight: 135; label: "RAM"; value: systemInfo.memoryPercent + "%"; detail: systemInfo.memoryText }
                                MetricCard { Layout.fillWidth: true; Layout.preferredHeight: 135; label: tr("ТЕМПЕРАТУРА CPU", "CPU TEMPERATURE"); value: systemInfo.cpuTemperature; detail: tr("При наличии датчика", "If sensor is available") }
                                MetricCard { Layout.fillWidth: true; Layout.preferredHeight: 135; label: tr("ТЕМПЕРАТУРА GPU", "GPU TEMPERATURE"); value: systemInfo.gpuTemperature; detail: tr("Датчик пока не подключён", "Sensor backend not connected") }
                            }
                        }
                    }
                }
                Item {
                    ColumnLayout {
                        anchors.fill: parent; spacing: 14
                        GlassCard { Layout.fillWidth: true; Layout.preferredHeight: 150
                            Column { anchors.centerIn: parent; spacing: 10; Text { anchors.horizontalCenter: parent.horizontalCenter; text: "♧"; color: "#c37aff"; font.pixelSize: 36 }
Text { anchors.horizontalCenter: parent.horizontalCenter; text: tr("Игровой центр", "Game center"); color: "white"; font.pixelSize: 24; font.bold: true }
Text { anchors.horizontalCenter: parent.horizontalCenter; text: tr("Библиотека и автоопределение игр — следующий этап интеграции.", "Game library and auto-detection are next integration steps."); color: muted; font.pixelSize: 12 } }
                        }
                        RowLayout { Layout.fillWidth: true; AccentButton { Layout.fillWidth: true; Layout.preferredHeight: 70; text: "Steam"; onClicked: systemInfo.launchSteam() }
AccentButton { Layout.fillWidth: true; Layout.preferredHeight: 70; text: "Discord"; onClicked: systemInfo.launchDiscord() } }
                    }
                }
                Item {
                    ColumnLayout { anchors.fill: parent; spacing: 12
                        GlassCard { Layout.fillWidth: true; Layout.preferredHeight: 72
                            RowLayout { anchors.fill: parent; anchors.margins: 18
                                Column { spacing: 4
                                    Text { text: "YANDEX MUSIC"; color: "#c48aff"; font.pixelSize: 10; font.bold: true; font.letterSpacing: 2 }
                                    Text { text: tr("Встроенный музыкальный сервис", "Embedded music service"); color: "white"; font.pixelSize: 17; font.bold: true }
                                }
                                Item { Layout.fillWidth: true }
                                AccentButton { text: tr("Перезагрузить", "Reload"); onClicked: musicView.reload() }
                            }
                        }
                        GlassCard { Layout.fillWidth: true; Layout.fillHeight: true; clip: true
                            WebEngineView { id: musicView; anchors.fill: parent; url: "https://music.yandex.ru/"; settings.playbackRequiresUserGesture: false }
                        }
                    }
                }
                Flickable {
                    clip: true; contentWidth: width; contentHeight: weatherColumn.implicitHeight
                    ColumnLayout { id: weatherColumn; width: parent.width; spacing: 13
                        GlassCard { Layout.fillWidth: true; Layout.preferredHeight: 82
                            RowLayout { anchors.fill: parent; anchors.margins: 15
                                TextField { id: cityField; Layout.fillWidth: true; placeholderText: tr("Введи город: Москва, Берлин, Лондон…", "Enter a city…"); color: "white"; placeholderTextColor: "#897b99"; selectByMouse: true
                                    background: Rectangle { radius: 12; color: "#21172e"; border.color: cityField.activeFocus ? "#a45bff" : "#49305f" }
                                    onAccepted: systemInfo.openWeather(text)
                                }
                                AccentButton { text: tr("Показать", "Get weather"); Layout.preferredWidth: 130; onClicked: systemInfo.openWeather(cityField.text) }
                            }
                        }
                        GlassCard { Layout.fillWidth: true; Layout.preferredHeight: 205
                            RowLayout { anchors.fill: parent; anchors.margins: 22
                                Column { Layout.fillWidth: true; spacing: 8
                                    Text { text: systemInfo.weatherCity || tr("ТВОЙ ГОРОД", "YOUR CITY"); color: "#c48aff"; font.pixelSize: 10; font.bold: true; font.letterSpacing: 1.5 }
                                    Text { text: systemInfo.weatherTemperature; color: "white"; font.pixelSize: 58; font.bold: true }
                                    Text { text: systemInfo.weatherDescription; color: "#e9def5"; font.pixelSize: 16; font.bold: true }
                                    Text { text: systemInfo.weatherHighLow; color: "#a99bb5"; font.pixelSize: 11 }
                                }
                                Text { text: "☀"; color: "#c58aff"; font.pixelSize: 92 }
                            }
                        }
                        GridLayout { Layout.fillWidth: true; columns: 3; columnSpacing: 10; rowSpacing: 10
                            MetricCard { Layout.fillWidth: true; Layout.preferredHeight: 112; label: tr("ОЩУЩАЕТСЯ", "FEELS LIKE"); value: systemInfo.weatherFeelsLike; detail: tr("Температура", "Temperature") }
                            MetricCard { Layout.fillWidth: true; Layout.preferredHeight: 112; label: tr("ВЛАЖНОСТЬ", "HUMIDITY"); value: systemInfo.weatherHumidity; detail: tr("Воздух", "Air") }
                            MetricCard { Layout.fillWidth: true; Layout.preferredHeight: 112; label: tr("ВЕТЕР", "WIND"); value: systemInfo.weatherWind; detail: tr("Скорость", "Speed") }
                        }
                        GlassCard { Layout.fillWidth: true; Layout.preferredHeight: 150
                            Column { anchors.fill: parent; anchors.margins: 16; spacing: 10
                                Text { text: tr("ПРОГНОЗ НА 5 ДНЕЙ", "5-DAY FORECAST"); color: "#c48aff"; font.pixelSize: 9; font.bold: true; font.letterSpacing: 1.5 }
                                RowLayout { width: parent.width; spacing: 6
                                    Repeater { model: systemInfo.weatherForecast
                                        delegate: GlassCard { Layout.fillWidth: true; Layout.preferredHeight: 82
                                            Column { anchors.centerIn: parent; spacing: 5
                                                Text { anchors.horizontalCenter: parent.horizontalCenter; text: modelData.day; color: "#a99bb5"; font.pixelSize: 9 }
                                                Text { anchors.horizontalCenter: parent.horizontalCenter; text: modelData.icon; color: "#c48aff"; font.pixelSize: 17 }
                                                Text { anchors.horizontalCenter: parent.horizontalCenter; text: modelData.high + " / " + modelData.low; color: "white"; font.pixelSize: 9 }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        Text { text: systemInfo.weatherStatus === "loading" ? tr("Загружаем прогноз…", "Loading forecast…") : systemInfo.weatherStatus === "error" ? systemInfo.weatherDescription : ""; color: "#c48aff"; font.pixelSize: 10 }
                    }
                }
                Item {
                    ColumnLayout { anchors.fill: parent; spacing: 12
                        GlassCard { Layout.fillWidth: true; Layout.preferredHeight: 86
                            RowLayout { anchors.fill: parent; anchors.margins: 15
                                TextField { id: mapSearch; Layout.fillWidth: true; placeholderText: tr("Поиск адреса или места…", "Search address or place…"); color: "white"; placeholderTextColor: "#897b99"; selectByMouse: true
                                    background: Rectangle { radius: 12; color: "#21172e"; border.color: mapSearch.activeFocus ? "#a45bff" : "#49305f" }
                                    onAccepted: mapView.url = "https://www.openstreetmap.org/search?query=" + encodeURIComponent(text)
                                }
                                AccentButton { text: tr("Найти", "Search"); Layout.preferredWidth: 105; onClicked: if (mapSearch.text.trim().length > 0) mapView.url = "https://www.openstreetmap.org/search?query=" + encodeURIComponent(mapSearch.text.trim()) }
                                AccentButton { text: tr("Главная карта", "Map home"); quiet: true; Layout.preferredWidth: 115; onClicked: mapView.url = "https://www.openstreetmap.org/" }
                            }
                        }
                        GlassCard { Layout.fillWidth: true; Layout.fillHeight: true; clip: true
                            WebEngineView { id: mapView; anchors.fill: parent; url: "https://www.openstreetmap.org/" }
                        }
                    }
                }
                Flickable {
                    clip: true; contentWidth: width; contentHeight: newsColumn.implicitHeight
                    ScrollBar.vertical: ScrollBar { }
                    ColumnLayout { id: newsColumn; width: parent.width; spacing: 13
                        GlassCard { Layout.fillWidth: true; Layout.preferredHeight: 145; clip: true
                            Rectangle { anchors.right: parent.right; anchors.top: parent.top; width: 300; height: parent.height; radius: 90; color: "#39205d"; opacity: 0.55 }
                            Column { anchors.left: parent.left; anchors.leftMargin: 22; anchors.verticalCenter: parent.verticalCenter; spacing: 8
                                Text { text: "TUFF / NEWS"; color: "#c48aff"; font.pixelSize: 10; font.bold: true; font.letterSpacing: 2 }
                                Text { text: tr("Новости и обновления лаунчера", "Launcher news & updates"); color: "white"; font.pixelSize: 23; font.bold: true }
                                Text { text: tr("Изменения проекта, новые возможности и планы разработки.", "Project updates, new features and development notes."); color: "#b9a9c8"; font.pixelSize: 11 }
                            }
                        }
                        Text { text: tr("ПОСЛЕДНИЕ ОБНОВЛЕНИЯ", "LATEST UPDATES"); color: "#b994d8"; font.pixelSize: 9; font.bold: true; font.letterSpacing: 1.6 }
                        Repeater {
                            model: [
                                {tagRu:"РАЗРАБОТКА",tagEn:"DEVELOPMENT",titleRu:"Обновление визуального стиля",titleEn:"Visual design update",bodyRu:"Приводим разделы TUFF к единому аккуратному стилю: тёмные панели, фиолетовые акценты и понятная навигация.",bodyEn:"Unifying TUFF sections with a clean dark interface, violet accents and clear navigation.",date:"TUFF 0.5.x"},
                                {tagRu:"НОВЫЙ РАЗДЕЛ",tagEn:"NEW SECTION",titleRu:"Новости TUFF",titleEn:"TUFF News",bodyRu:"Теперь в лаунчере есть отдельное место для объявлений проекта, заметок о версиях и будущих улучшений.",bodyEn:"The launcher now has a dedicated place for project announcements, release notes and upcoming improvements.",date:"В ЭТОЙ ВЕРСИИ"},
                                {tagRu:"В РАБОТЕ",tagEn:"IN PROGRESS",titleRu:"Дальнейшее развитие",titleEn:"What’s next",bodyRu:"Продолжаем улучшать стабильность, мониторинг системы и удобство встроенных разделов. Готовность функций будет отмечаться честно.",bodyEn:"We’re continuing to improve stability, system monitoring and built-in sections. Feature status will be communicated clearly.",date:"ПЛАНЫ ПРОЕКТА"}
                            ]
                            delegate: GlassCard {
                                Layout.fillWidth: true; Layout.preferredHeight: 142
                                Column { anchors.fill: parent; anchors.margins: 17; spacing: 8
                                    RowLayout { width: parent.width
                                        Text { text: root.english ? modelData.tagEn : modelData.tagRu; color: "#c48aff"; font.pixelSize: 9; font.bold: true; font.letterSpacing: 1 }
                                        Item { Layout.fillWidth: true }
                                        Text { text: modelData.date; color: "#83748f"; font.pixelSize: 9 }
                                    }
                                    Text { text: root.english ? modelData.titleEn : modelData.titleRu; color: "white"; font.pixelSize: 16; font.bold: true }
                                    Text { text: root.english ? modelData.bodyEn : modelData.bodyRu; color: "#b9aec9"; font.pixelSize: 11; wrapMode: Text.WordWrap; width: parent.width }
                                }
                            }
                        }
                    }
                }
                Item {
                    ColumnLayout { anchors.fill: parent; spacing: 14
                        GlassCard { Layout.fillWidth: true; Layout.preferredHeight: 220
                            Column { anchors.fill: parent; anchors.margins: 24; spacing: 15
                                Text { text: tr("ПЕРСОНАЛИЗАЦИЯ", "PERSONALIZATION"); color: "#c48aff"; font.pixelSize: 10; font.bold: true; font.letterSpacing: 2 }
                                RowLayout { Text { text: tr("Язык интерфейса", "Interface language"); color: "white"; font.pixelSize: 14 }
Item { Layout.fillWidth: true }
AccentButton { text: "RU / EN"; onClicked: english = !english } }
                                RowLayout { Text { text: tr("Dynamic Island", "Dynamic Island"); color: "white"; font.pixelSize: 14 }
Item { Layout.fillWidth: true }
AccentButton { text: islandExpanded ? tr("Свернуть", "Collapse") : tr("Развернуть", "Expand"); onClicked: islandExpanded = !islandExpanded } }
                                Text { text: tr("Размер Island адаптируется к состоянию музыки и уведомлений. Оверлей можно отключить в будущих настройках.", "Island size adapts to music and notifications. Overlay toggle will be added in settings."); color: muted; font.pixelSize: 11; wrapMode: Text.WordWrap }
                            }
                        }
                    }
                }
            }
        }
    }

    Window {
        id: island
        width: root.islandExpanded ? 560 : 330
        height: root.islandExpanded ? 86 : 58
        x: (Screen.width - width) / 2
        y: 12
        visible: true
        color: "transparent"
        flags: Qt.Tool | Qt.FramelessWindowHint | Qt.WindowStaysOnTopHint
        transientParent: root
        title: "TUFF Dynamic Island"
        Behavior on width { NumberAnimation { duration: 220; easing.type: Easing.OutCubic } }
        Rectangle {
            anchors.fill: parent
            radius: height / 2
            color: "#f5090710"
            border.color: "#a45bff"
            border.width: 1
            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 16; anchors.rightMargin: 16
                spacing: 10
                Rectangle { width: 32; height: 32; radius: 10; color: "#6f24b8"; Text { anchors.centerIn: parent; text: "♛"; color: "white"; font.pixelSize: 21 } }
                Column {
                    spacing: 2
                    Text { text: "TUFF"; color: "white"; font.pixelSize: 11; font.bold: true; font.letterSpacing: 1 }
                    Text { text: root.islandExpanded ? root.tr("Музыка и погода", "Music & weather") : root.tr("Готов к работе", "Ready"); color: "#b8a6c9"; font.pixelSize: 9 }
                }
                Item { Layout.fillWidth: true }
                Text { visible: root.islandExpanded; text: "♫  " + root.tr("Yandex Music", "Yandex Music"); color: "#d7baff"; font.pixelSize: 10 }
                Text { text: "☁  —°"; color: "#d7baff"; font.pixelSize: 11 }
                Text { text: Qt.formatTime(new Date(), "hh:mm"); color: "white"; font.pixelSize: 12; font.bold: true }
                Text { text: root.islandExpanded ? "⌄" : "⌃"; color: "#d7baff"; font.pixelSize: 15 }
            }
            MouseArea { anchors.fill: parent; onClicked: root.islandExpanded = !root.islandExpanded; cursorShape: Qt.PointingHandCursor }
        }
    }
}
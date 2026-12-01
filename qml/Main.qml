import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    id: root
    width: 1440
    height: 900
    minimumWidth: 1050
    minimumHeight: 680
    visible: true
    title: "TUFF CONTROL CENTER"
    color: "#090a0e"

    property string activePage: "OVERVIEW"
    property color accent: "#a99aff"

    function pageSubtitle(page) {
        switch (page) {
        case "OVERVIEW": return "YOUR SPACE. YOUR CONTROL."
        case "GAMES": return "YOUR GAME LIBRARY"
        case "MUSIC": return "MUSIC AND PLAYBACK"
        case "WEATHER": return "LIVE WEATHER EXPERIENCE"
        case "MAP": return "PLACES AND ROUTES"
        default: return "TUFF CONTROL CENTER"
        }
    }

    Rectangle {
        anchors.fill: parent
        gradient: Gradient {
            GradientStop { position: 0.0; color: "#0c0d12" }
            GradientStop { position: 1.0; color: "#08090c" }
        }
    }

    RowLayout {
        anchors.fill: parent
        spacing: 0

        Rectangle {
            Layout.preferredWidth: 248
            Layout.fillHeight: true
            color: "#0b0c11"
            border.color: "#20212a"
            border.width: 1

            ColumnLayout {
                anchors.fill: parent
                anchors.leftMargin: 22
                anchors.rightMargin: 18
                anchors.topMargin: 28
                anchors.bottomMargin: 22
                spacing: 0

                RowLayout {
                    spacing: 12
                    Rectangle {
                        Layout.preferredWidth: 38
                        Layout.preferredHeight: 38
                        radius: 11
                        color: "#191722"
                        border.color: "#403957"
                        Text {
                            anchors.centerIn: parent
                            text: "T"
                            color: "#d8d0ff"
                            font.pixelSize: 21
                            font.weight: Font.DemiBold
                        }
                    }
                    Column {
                        spacing: 3
                        Text {
                            text: "TUFF"
                            color: "#f2f0f8"
                            font.pixelSize: 17
                            font.weight: Font.Bold
                            font.letterSpacing: 2.8
                        }
                        Text {
                            text: "CONTROL CENTER"
                            color: "#777986"
                            font.pixelSize: 8
                            font.letterSpacing: 1.7
                        }
                    }
                }

                Item { Layout.preferredHeight: 54 }
                Text {
                    text: "WORKSPACE"
                    color: "#555966"
                    font.pixelSize: 9
                    font.letterSpacing: 2
                    leftPadding: 8
                }
                Item { Layout.preferredHeight: 13 }

                Repeater {
                    model: [
                        { name: "OVERVIEW", glyph: "⌂" },
                        { name: "GAMES", glyph: "▣" },
                        { name: "MUSIC", glyph: "♫" },
                        { name: "WEATHER", glyph: "◌" },
                        { name: "MAP", glyph: "⌖" }
                    ]
                    delegate: Rectangle {
                        required property var modelData
                        Layout.fillWidth: true
                        Layout.preferredHeight: 47
                        radius: 9
                        color: root.activePage === modelData.name ? "#1a1924" : "transparent"
                        border.color: root.activePage === modelData.name ? "#383247" : "transparent"

                        Row {
                            anchors.fill: parent
                            anchors.leftMargin: 14
                            spacing: 14
                            Text {
                                width: 20
                                anchors.verticalCenter: parent.verticalCenter
                                text: modelData.glyph
                                color: root.activePage === modelData.name ? root.accent : "#777986"
                                font.pixelSize: 17
                            }
                            Text {
                                anchors.verticalCenter: parent.verticalCenter
                                text: modelData.name
                                color: root.activePage === modelData.name ? "#f0edf8" : "#898b97"
                                font.pixelSize: 10
                                font.letterSpacing: 1.5
                                font.weight: Font.DemiBold
                            }
                        }
                        MouseArea {
                            anchors.fill: parent
                            cursorShape: Qt.PointingHandCursor
                            onClicked: root.activePage = modelData.name
                        }
                    }
                }

                Item { Layout.fillHeight: true }
                Rectangle { Layout.fillWidth: true; height: 1; color: "#20212a" }
                Item { Layout.preferredHeight: 17 }
                Text {
                    text: "TUFF CORE  /  0.1.0"
                    color: "#686a76"
                    font.pixelSize: 9
                    font.letterSpacing: 1.1
                }
                Text {
                    text: "YOUR GAMING SPACE"
                    color: "#454752"
                    font.pixelSize: 8
                    font.letterSpacing: 1.5
                    topPadding: 6
                }
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 0

            RowLayout {
                Layout.fillWidth: true
                Layout.preferredHeight: 88
                Layout.leftMargin: 38
                Layout.rightMargin: 38

                Column {
                    spacing: 5
                    Text {
                        text: root.activePage
                        color: "#f0eef6"
                        font.pixelSize: 12
                        font.weight: Font.DemiBold
                        font.letterSpacing: 2.2
                    }
                    Text {
                        text: root.pageSubtitle(root.activePage)
                        color: "#696b77"
                        font.pixelSize: 8
                        font.letterSpacing: 1.5
                    }
                }
                Item { Layout.fillWidth: true }
                Rectangle {
                    Layout.preferredWidth: 132
                    Layout.preferredHeight: 34
                    radius: 8
                    color: "#11131a"
                    border.color: "#292b36"
                    Row {
                        anchors.centerIn: parent
                        spacing: 8
                        Rectangle {
                            width: 6; height: 6; radius: 3
                            color: "#a99aff"
                            anchors.verticalCenter: parent.verticalCenter
                        }
                        Text {
                            text: "TUFF READY"
                            color: "#aaa8b5"
                            font.pixelSize: 8
                            font.letterSpacing: 1.1
                            anchors.verticalCenter: parent.verticalCenter
                        }
                    }
                }
            }

            Rectangle { Layout.fillWidth: true; height: 1; color: "#20212a" }

            Item {
                Layout.fillWidth: true
                Layout.fillHeight: true

                Column {
                    anchors.centerIn: parent
                    spacing: 14
                    Text {
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: "TUFF"
                        color: "#252431"
                        font.pixelSize: 76
                        font.weight: Font.Black
                        font.letterSpacing: 13
                    }
                    Rectangle {
                        width: 54; height: 2; radius: 1
                        color: "#8f82c9"
                        anchors.horizontalCenter: parent.horizontalCenter
                    }
                    Text {
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: root.activePage === "OVERVIEW" ? "WORKSPACE READY" : root.activePage + "  /  COMING SOON"
                        color: "#858391"
                        font.pixelSize: 10
                        font.letterSpacing: 2.4
                    }
                    Text {
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: "THIS AREA IS READY FOR THE NEXT DEVELOPMENT STAGE."
                        color: "#4e505b"
                        font.pixelSize: 8
                        font.letterSpacing: 1.1
                    }
                }
            }

            Rectangle {
                Layout.fillWidth: true
                height: 1
                color: "#20212a"
            }
            RowLayout {
                Layout.fillWidth: true
                Layout.preferredHeight: 38
                Layout.leftMargin: 38
                Layout.rightMargin: 38
                Text {
                    text: "TUFF CONTROL CENTER"
                    color: "#555763"
                    font.pixelSize: 8
                    font.letterSpacing: 1.4
                }
                Item { Layout.fillWidth: true }
                Text {
                    text: "BUILD 0.1.0  ·  WINDOWS"
                    color: "#555763"
                    font.pixelSize: 8
                    font.letterSpacing: 1.2
                }
            }
        }
    }
}

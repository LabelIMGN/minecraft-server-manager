#include <QApplication>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("Minecraft Server Manager");

    auto *layout = new QVBoxLayout(&window);
    auto *label = new QLabel("Hello, W0rld!");
    auto *button = new QPushButton("Click me");

    QObject::connect(button, &QPushButton::clicked, [label]() {
        label->setText("Button clicked!");
    });

    layout->addWidget(label);
    layout->addWidget(button);

    window.resize(300, 150);
    window.show();

    return app.exec();
}

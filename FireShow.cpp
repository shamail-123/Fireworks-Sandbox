#include "FireShow.h"
#include <qpushbutton.h>
#include <QVBoxLayout>
FireShow::FireShow(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);

    // Step 1 每 Create a container widget
    QWidget* container = new QWidget(this);

    // Step 2 每 Create a layout for the container
    QVBoxLayout* layout = new QVBoxLayout(container);

    // Step 3 每 Add your OpenGL render widget
    FireShowRendering* render = new FireShowRendering(container);
    layout->addWidget(render);

    // Step 4 每 Create a button
    QPushButton* button = new QPushButton("Launch Firework", container);
    layout->addWidget(button);

    connect(button, &QPushButton::clicked, render, &FireShowRendering::spawnFirework);
    // Step 5 每 Set container as central widget
    setCentralWidget(container);
   

}

FireShow::~FireShow()
{}


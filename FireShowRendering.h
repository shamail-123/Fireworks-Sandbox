//#pragma once
//
//#include <QOpenGLWidget>
//#include "ui_FireShowRendering.h"
//#include <QOpenGLFunctions_3_3_Core>
//#include <QOpenGLShaderProgram>
//#include <QOpenGLBuffer>
//#include <QOpenGLVertexArrayObject>
//
//class FireShowRendering : public QOpenGLWidget, protected QOpenGLFunctions_3_3_Core
//{
//	Q_OBJECT
//
//public:
//	FireShowRendering(QWidget *parent = nullptr);
//	~FireShowRendering();
//protected:
//	void initializeGL() override;
//	void resizeGL(int w, int h) override;
//	void paintGL() override;
//
//
//private:
//	Ui::FireShowRenderingClass ui;
//	QOpenGLShaderProgram program;
//	GLuint VAO = 0;
//	GLuint VBO = 0;
//};
//

#pragma once
#include <QOpenGLWidget>
#include <QOpenGLFunctions_3_3_Core>
#include <QOpenGLShaderProgram>
#include <QTimer>
#include <vector>

struct Particle {
    QVector3D pos;
    QVector3D vel;
    QVector3D color;
    float life;
};

class FireShowRendering : public QOpenGLWidget, protected QOpenGLFunctions_3_3_Core
{
    Q_OBJECT

public:
    FireShowRendering(QWidget* parent = nullptr);
    void spawnFirework();

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;

private:
    QOpenGLShaderProgram program;

    GLuint VAO, VBO;

    QTimer timer;

    std::vector<Particle> rockets;
    std::vector<Particle> explosionParticles;

    void updateSimulation();
};

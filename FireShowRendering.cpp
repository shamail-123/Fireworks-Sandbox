//#include "FireShowRendering.h"
//
//FireShowRendering::FireShowRendering(QWidget *parent)
//	: QOpenGLWidget(parent),VAO(0),VBO(0)
//{
//	ui.setupUi(this);
//}
//
//FireShowRendering::~FireShowRendering()
//{}
//
//void FireShowRendering::initializeGL()
//{
//	initializeOpenGLFunctions();
//
//	glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
//
//	/*float vertices[] = {
//		-0.5,-0.5,0.0,
//		-0.5,0.5,0.0,
//		0.5,-0.5,0.0
//
//	};*/
//	float vertices[] = {
//	0.0f, 0.0f, 0.0f,
//	1.0f,1.0f,0.0f// A point at center
//	};
//
//	program.addShaderFromSourceCode(QOpenGLShader::Vertex, R"(
//	#version 330 core
//	layout (location =0 )in vec3 aPos;
//	
//	void main()
//	{ gl_Position=vec4(aPos,1.0); }
//)");
//
//	program.addShaderFromSourceCode(QOpenGLShader::Fragment, R"(
//	#version 330 core
//	out vec4 color;
//	void main()
//	{
//	color=vec4(0.3,0.7,0.3,1.0);	}
//
//)");
//
//	program.link();
//	glGenBuffers(1, &VBO);
//	glGenVertexArrays(1,&VAO);
//
//	glBindBuffer(GL_ARRAY_BUFFER,VBO);
//	glBindVertexArray(VAO);
//
//	
//	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
//	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
//	glEnableVertexAttribArray(0);
//	glBindBuffer(GL_ARRAY_BUFFER,0);
//	glBindVertexArray(0);
//
//}
//
//void FireShowRendering::paintGL()
//{
//
//
//	glClear(GL_COLOR_BUFFER_BIT);
//
//	program.bind();
//	glBindVertexArray(VAO);
//	/*glDrawArrays(GL_TRIANGLES, 0, 3);*/
//	//glPointSize(50.0f);       // size of point (optional)
//	//glDrawArrays(GL_POINTS, 0, 1);
//	glDrawArrays(GL_LINES, 0, 2);
//
//
//}
//
//void FireShowRendering::resizeGL(int w, int h)
//{
//	glViewport(0, 0, w, h);
//
//}

#include "FireShowRendering.h"
#include <cmath>
#include <random>

FireShowRendering::FireShowRendering(QWidget* parent)
    : QOpenGLWidget(parent), VAO(0), VBO(0)
{
    connect(&timer, &QTimer::timeout, this, &FireShowRendering::updateSimulation);
    timer.start(16); // ~60 FPS
}

void FireShowRendering::initializeGL()
{
    initializeOpenGLFunctions();

    glClearColor(0.05f, 0.05f, 0.08f, 1.0f);

    // Simple shader (color + point)
    program.addShaderFromSourceCode(QOpenGLShader::Vertex, R"(
        #version 330 core
        layout (location = 0) in vec3 aPos;
        layout (location = 1) in vec3 aColor;

        out vec3 vColor;

        void main()
        {
            gl_Position = vec4(aPos, 1.0f);
            gl_PointSize = 6.0f;
            vColor = aColor;
        }
    )");

    program.addShaderFromSourceCode(QOpenGLShader::Fragment, R"(
        #version 330 core
        in vec3 vColor;
        out vec4 FragColor;
        void main()
        {
            FragColor = vec4(vColor, 1.0);
        }
    )");

    program.link();

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
}

void FireShowRendering::resizeGL(int w, int h)
{
    glViewport(0, 0, w, h);
}

void FireShowRendering::spawnFirework()
{
    Particle rocket;
    rocket.pos = QVector3D(-0.9f, -0.9f, 0.0f);
    rocket.vel = QVector3D(
        0.03f + (rand() % 5) * 0.1f,  
        0.12f + (rand() % 5) * 0.2f,   
        0.0f
    );


    rocket.color = QVector3D(1.0f, 1.0f, 1.0f);
    rocket.life = 1.0f;

    rockets.push_back(rocket);
}

void FireShowRendering::updateSimulation()
{
    float dt = 0.016f;

    // Update rockets
    for (int i = 0; i < rockets.size();)
    {
        rockets[i].pos += rockets[i].vel * dt;
        rockets[i].life -= 0.01f;

        // If rocket reaches center ¡ú EXPLODE
        if (rockets[i].pos.y() >= 0.1f)
        {
            // Create many particles
            for (int j = 0; j < 80; j++)
            {
                float angle = (float)j / 80.0f * 2 * M_PI;

                Particle p;
                p.pos = rockets[i].pos;

                float speed = 0.6f * ((rand() % 100) / 100.0f);

                p.vel = QVector3D(cos(angle) * speed,
                    sin(angle) * speed,
                    0);

                // Random color
                p.color = QVector3D(
                    (rand() % 100) / 100.0f,
                    (rand() % 100) / 100.0f,
                    (rand() % 100) / 100.0f
                );

                p.life = 1.0f;
                explosionParticles.push_back(p);
            }

            rockets.erase(rockets.begin() + i);
        }
        else
            i++;
    }

    // Update explosion particles
    for (int i = 0; i < explosionParticles.size();)
    {
        explosionParticles[i].pos += explosionParticles[i].vel * dt;
        explosionParticles[i].vel *= 0.97f;
        explosionParticles[i].life -= 0.02f;

        if (explosionParticles[i].life <= 0)
            explosionParticles.erase(explosionParticles.begin() + i);
        else
            i++;
    }

    update();
}

void FireShowRendering::paintGL()
{
    glClear(GL_COLOR_BUFFER_BIT);

    std::vector<float> gpuBuffer;
    glPointSize(12.0);
    // Fill buffer with particle positions + colors
    auto pushParticle = [&](const Particle& p)
        {
            gpuBuffer.push_back(p.pos.x());
            gpuBuffer.push_back(p.pos.y());
            gpuBuffer.push_back(p.pos.z());

            gpuBuffer.push_back(p.color.x());
            gpuBuffer.push_back(p.color.y());
            gpuBuffer.push_back(p.color.z());
        };

    for (auto& r : rockets)
        pushParticle(r);

    for (auto& e : explosionParticles)
        pushParticle(e);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(GL_ARRAY_BUFFER, gpuBuffer.size() * sizeof(float), gpuBuffer.data(), GL_DYNAMIC_DRAW);

    program.bind();

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glDrawArrays(GL_POINTS, 0, gpuBuffer.size() / 6);
}

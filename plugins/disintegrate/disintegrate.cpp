#include "disintegrate.h"
#include "glwidget.h"

void Disintegrate::onPluginLoad()
{
	GLWidget &g = *glwidget();
    g.makeCurrent();
    
    // Compile Shaders
    vs = new QOpenGLShader(QOpenGLShader::Vertex, this);
    vs->compileSourceFile(g.getPluginPath() + "/../disintegrate/disintegrate.vert");
    gs = new QOpenGLShader(QOpenGLShader::Geometry, this);
    gs->compileSourceFile(g.getPluginPath() + "/../disintegrate/disintegrate.geom");
    fs = new QOpenGLShader(QOpenGLShader::Fragment, this);
    fs->compileSourceFile(g.getPluginPath() + "/../disintegrate/disintegrate.frag");

    program = new QOpenGLShaderProgram(this);
    program->addShader(vs);
    program->addShader(gs);
    program->addShader(fs);
    program->link();

	time = 0.0f;
    
    // Start update timer in GLWidget to ensure continuous refresh
    QTimer *timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), glwidget(), SLOT(update()));
    timer->start();
}

void Disintegrate::preFrame()
{
	program->bind();
    program->setUniformValue("modelViewProjectionMatrix", camera()->projectionMatrix() * camera()->viewMatrix());
    
    // Update and pass time
    time += 0.05f; // Increment time (speed can be adjusted)
    program->setUniformValue("time", time);
}

void Disintegrate::postFrame()
{
	program->release();
}

void Disintegrate::onObjectAdd()
{
	
}

bool Disintegrate::drawScene()
{
	return false; // return true only if implemented
}

bool Disintegrate::drawObject(int)
{
	return false; // return true only if implemented
}

bool Disintegrate::paintGL()
{
	return false; // return true only if implemented
}

void Disintegrate::keyPressEvent(QKeyEvent* e)
{
	if (e->key() == Qt::Key_R) {
        time = 0.0f;
    }
}

void Disintegrate::mouseMoveEvent(QMouseEvent *)
{
	
}


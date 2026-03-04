#include "ghostlight.h"
#include "glwidget.h"

void Ghostlight::onPluginLoad()
{
	GLWidget &g = *glwidget();
    g.makeCurrent();
    
    // Create and compile shaders
    vs = new QOpenGLShader(QOpenGLShader::Vertex, this);
    vs->compileSourceFile(g.getPluginPath() + "/../ghostlight/ghostlight.vert");

    fs = new QOpenGLShader(QOpenGLShader::Fragment, this);
    fs->compileSourceFile(g.getPluginPath() + "/../ghostlight/ghostlight.frag");

    program = new QOpenGLShaderProgram(this);
    program->addShader(vs);
    program->addShader(fs);
    program->link();
}

void Ghostlight::preFrame()
{
	GLWidget& g = *glwidget() ;

    g.glClearColor(0.8f, 0.8f, 0.8f, 1.0f);

	g.glDisable(GL_DEPTH_TEST);
   	g.glBlendEquation(GL_FUNC_ADD);
    g.glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    g.glEnable(GL_CULL_FACE);
    g.glEnable(GL_BLEND);

	program->bind() ;
	program->setUniformValue("modelViewProjectionMatrix", camera()->projectionMatrix()*camera()->viewMatrix()) ;
	program->setUniformValue("normalMatrix", camera()->viewMatrix().normalMatrix());
    program->setUniformValue("mousePos", QVector2D(mouseX, g.height() - mouseY)) ;
}

void Ghostlight::postFrame()
{
	GLWidget& g = *glwidget() ;

	g.glEnable(GL_DEPTH_TEST);
    g.glDisable(GL_BLEND);
    g.glBlendFunc(GL_ONE, GL_ZERO);
    g.glDisable(GL_CULL_FACE);

	program->release() ;
}

void Ghostlight::onObjectAdd()
{
	
}

bool Ghostlight::drawScene()
{
	return false; // return true only if implemented
}

bool Ghostlight::drawObject(int)
{
	return false; // return true only if implemented
}

bool Ghostlight::paintGL()
{
    GLWidget &g = *glwidget();
    
    // 1. CLEAR BACKGROUND (Dark Grey)
    // Since we control the loop, this will persist.
    g.glClearColor(0.15f, 0.15f, 0.15f, 1.0f);
    g.glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);

    // 2. SETUP STATE (Blending)
    g.glEnable(GL_BLEND);
    g.glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    // 3. BIND SHADER & UNIFORMS
    program->bind();
    
    // MVP Matrix
    QMatrix4x4 MVP = camera()->projectionMatrix() * camera()->viewMatrix();
    program->setUniformValue("modelViewProjectionMatrix", MVP);
    
    // Normal Matrix (for lighting fix)
    program->setUniformValue("normalMatrix", camera()->viewMatrix().normalMatrix());
    
    // Mouse Position
    program->setUniformValue("mousePos", QVector2D(mouseX, g.height() - mouseY));

    // 4. DRAW SCENE
    if (drawPlugin()) drawPlugin()->drawScene();

    // 5. CLEANUP
    program->release();
    g.glDisable(GL_BLEND);
    
    // Return true to tell the viewer "I have handled the drawing, don't do anything else"
    return true; 
}

void Ghostlight::keyPressEvent(QKeyEvent *)
{
	
}

void Ghostlight::mouseMoveEvent(QMouseEvent* e)
{
	mouseX = float(e->x()) ;
	mouseY = float(e->y()) ;
    glwidget()->update() ;
}
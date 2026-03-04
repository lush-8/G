#include "depthnormal.h"
#include "glwidget.h"

void Depthnormal::onPluginLoad()
{
	GLWidget& g = *glwidget() ;
    g.makeCurrent() ;

	vsDepth = new QOpenGLShader(QOpenGLShader::Vertex, this) ;
    vsDepth->compileSourceFile(g.getPluginPath() + "/../Depthnormal/depth.vert") ;

	fsDepth = new QOpenGLShader(QOpenGLShader::Fragment, this) ;
    fsDepth->compileSourceFile(g.getPluginPath() + "/../Depthnormal/depth.frag") ;

	programDepth = new QOpenGLShaderProgram(this) ;
    programDepth->addShader(vsDepth) ;
    programDepth->addShader(fsDepth) ;
    programDepth->link() ;

	vsNormal = new QOpenGLShader(QOpenGLShader::Vertex, this) ;
    vsNormal->compileSourceFile(g.getPluginPath() + "/../Depthnormal/normal.vert") ;

    fsNormal = new QOpenGLShader(QOpenGLShader::Fragment, this) ;
    fsNormal->compileSourceFile(g.getPluginPath() + "/../Depthnormal/normal.frag") ;

    programNormal = new QOpenGLShaderProgram(this) ;
    programNormal->addShader(vsNormal) ;
    programNormal->addShader(fsNormal) ;
    programNormal->link() ;
}

void Depthnormal::preFrame()
{
	
}

void Depthnormal::postFrame()
{
	
}

void Depthnormal::onObjectAdd()
{
	
}

bool Depthnormal::drawScene()
{
	return false; // return true only if implemented
}

bool Depthnormal::drawObject(int)
{
	return false; // return true only if implemented
}

bool Depthnormal::paintGL()
{
	GLWidget& g = *glwidget() ;

	int w = g.width() ;
	int h = g.height() ;

	g.glClearColor(0, 0, 0, 1) ;
	g.glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT) ;

	float aspectRatio = float(w)/float(h) ;
	g.camera()->setAspectRatio(aspectRatio*0.5) ;

	QMatrix4x4 MVP = g.camera()->projectionMatrix()*g.camera()->viewMatrix() ;

	glViewport(0, 0, w/2, h) ;
	programDepth->bind() ;
	programDepth->setUniformValue("modelViewProjectionMatrix", MVP) ;

	if (drawPlugin()) drawPlugin()->drawScene() ;
	programDepth->release() ;

	glViewport(w/2, 0, w/2, h) ;
	programNormal->bind() ;
	programNormal->setUniformValue("modelViewProjectionMatrix", MVP) ;

	if (drawPlugin()) drawPlugin()->drawScene() ;
	programNormal->release() ;

	return true; // return true only if implemented
}

void Depthnormal::keyPressEvent(QKeyEvent *)
{
	
}

void Depthnormal::mouseMoveEvent(QMouseEvent *)
{
	
}


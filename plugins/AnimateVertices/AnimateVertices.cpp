#include "AnimateVertices.h"
#include "glwidget.h"

void AnimateVertices::onPluginLoad()
{
	QString vs_src =
	"#version 330 core\n"

	"layout (location = 0) in vec3 vertex;"
	"layout (location = 1) in vec3 normal;"
	"layout (location = 2) in vec3 color;"
	"layout (location = 3) in vec2 texCoord;"

	"out vec4 frontColor;"
	"out vec2 vtexCoord;"

	"uniform mat4 modelViewProjectionMatrix;"
	"uniform mat3 normalMatrix;"

	"uniform float amplitude = 0.1 ;"
	"uniform float freq = 1 ;"
	"uniform float time ;"

	"const float PI = 3.141592653589793 ;"

	"void main()"
	"{"
    	"vec3 N = normalize(normalMatrix * normal);"

    	"float d = amplitude*sin(2*PI*freq*time) ;"

    	"frontColor = vec4(vec3(N.z), 1.0) ;"

    	"vtexCoord = texCoord;"
    	"gl_Position = modelViewProjectionMatrix * vec4(vertex + normal*d, 1.0) ;"
	"}" ;
    vs = new QOpenGLShader(QOpenGLShader::Vertex, this);
    vs->compileSourceCode(vs_src);
    cout << "VS log:" << vs->log().toStdString() << endl;

    QString fs_src =
    "#version 330 core\n"

	"in vec4 frontColor;"
	"out vec4 fragColor;"

	"void main()"
	"{"
    	"fragColor = frontColor;"
	"}" ;
    fs = new QOpenGLShader(QOpenGLShader::Fragment, this);
    fs->compileSourceCode(fs_src);
    cout << "FS log:" << fs->log().toStdString() << endl;

    program = new QOpenGLShaderProgram(this);
    program->addShader(vs);
    program->addShader(fs);
    program->link();
    cout << "Link log:" << program->log().toStdString() << endl;
	timer.start() ;
}

void AnimateVertices::preFrame()
{
	program->bind() ;
	QMatrix4x4 MVP = camera()->projectionMatrix()*camera()->viewMatrix() ;
    QMatrix3x3 N = camera()->viewMatrix().normalMatrix() ;
    program->setUniformValue("modelViewProjectionMatrix", MVP) ; 
	program->setUniformValue("normalMatrix", N) ; 
	program->setUniformValue("amplitude", 0.1f) ;
	program->setUniformValue("freq", 1) ;
	float t = float(timer.elapsed())/1000.0f ;
	program->setUniformValue("time", t) ;
}

void AnimateVertices::postFrame()
{
	program->release();
}

void AnimateVertices::onObjectAdd()
{
	
}

bool AnimateVertices::drawScene()
{
	return false; // return true only if implemented
}

bool AnimateVertices::drawObject(int)
{
	return false; // return true only if implemented
}

bool AnimateVertices::paintGL()
{
	return false; // return true only if implemented
}

void AnimateVertices::keyPressEvent(QKeyEvent *)
{
	
}

void AnimateVertices::mouseMoveEvent(QMouseEvent *)
{
	
}


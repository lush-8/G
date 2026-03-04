#include "IlluminacioPerFragmentAmbShaders.h"
#include "glwidget.h"

void IlluminacioPerFragmentAmbShaders::onPluginLoad()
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

	"uniform mat4 modelViewMatrix ;"
	"uniform vec4 lightPosition ;"
	"out vec3 N ;"
	"out vec3 L ;"
	"out vec3 V ;"

	"void main()"
	"{"
    	"N = normalMatrix * normal ;"
    
    	"vec3 eyeVertex = vec3(modelViewMatrix*vec4(vertex, 1)) ;"
    	"L = vec3(lightPosition) - eyeVertex ;"

    	"V = -eyeVertex ;"

    	"frontColor = vec4(color,1.0) ;"
    	"vtexCoord = texCoord;"
    	"gl_Position = modelViewProjectionMatrix * vec4(vertex, 1.0);"
	"}" ;
    vs = new QOpenGLShader(QOpenGLShader::Vertex, this);
    vs->compileSourceCode(vs_src);
    cout << "VS log:" << vs->log().toStdString() << endl;

    QString fs_src =
    "#version 330 core\n"

	"in vec4 frontColor;"
	"out vec4 fragColor;"

	"in vec3 N ;"
	"in vec3 L ;"
	"in vec3 V ;"

	"vec4 Phong() {"

    	"vec3 Nn = normalize(N) ;"
    	"vec3 Ln = normalize(L) ;"
    	"vec3 Vn = normalize(V) ;"

    	"vec4 Ambient = frontColor*0.8 ;"
    
    	"float aux = max(0, dot(Nn, Ln)) ;"
    	"vec4 Diffuse = frontColor*aux ;"

    	"vec4 Specular = vec4(0) ;"
    	"vec3 R = 2*aux*Nn - Ln ;"

    	"if (dot(Nn, Ln) >= 0) Specular = vec4(1)*pow(max(0, dot(R, Vn)), 64) ;"
    	"return Ambient + Diffuse + Specular ;"
	"}"

	"void main()"
	"{"
    	"fragColor = Phong() ;"
	"}" ;
    fs = new QOpenGLShader(QOpenGLShader::Fragment, this);
    fs->compileSourceCode(fs_src);
    cout << "FS log:" << fs->log().toStdString() << endl;

    program = new QOpenGLShaderProgram(this);
    program->addShader(vs);
    program->addShader(fs);
    program->link();
    cout << "Link log:" << program->log().toStdString() << endl;
}

void IlluminacioPerFragmentAmbShaders::preFrame()
{
	program->bind() ;
	QMatrix4x4 MVP = camera()->projectionMatrix()*camera()->viewMatrix() ;
    QMatrix3x3 N = camera()->viewMatrix().normalMatrix() ;
	QMatrix4x4 MV = camera()->viewMatrix() ;
    program->setUniformValue("modelViewProjectionMatrix", MVP) ; 
	program->setUniformValue("normalMatrix", N) ;
	program->setUniformValue("modelViewMatrix", MV) ; 
	program->setUniformValue("lightPosition", QVector4D(0, 0, 0, 1)) ;
}

void IlluminacioPerFragmentAmbShaders::postFrame()
{
	program->release();
}

void IlluminacioPerFragmentAmbShaders::onObjectAdd()
{
	
}

bool IlluminacioPerFragmentAmbShaders::drawScene()
{
	return false; // return true only if implemented
}

bool IlluminacioPerFragmentAmbShaders::drawObject(int)
{
	return false; // return true only if implemented
}

bool IlluminacioPerFragmentAmbShaders::paintGL()
{
	return false; // return true only if implemented
}

void IlluminacioPerFragmentAmbShaders::keyPressEvent(QKeyEvent *)
{
	
}

void IlluminacioPerFragmentAmbShaders::mouseMoveEvent(QMouseEvent *)
{
	
}


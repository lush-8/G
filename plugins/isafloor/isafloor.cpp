#include "isafloor.h"
#include "glwidget.h"

float triangleArea(QVector3D v1, QVector3D v2, QVector3D v3) {
    return 0.5f * QVector3D::crossProduct(v2 - v1, v3 - v1).length();
}

void Isafloor::onPluginLoad()
{
	const Object& obj = scene()->objects()[0] ;
	float areaTerra = 0 ;
	float areaTotal = 0 ;

	for (const Face& face : obj.faces()) {
		QVector3D v0 = obj.vertices()[face.vertexIndex(0)].coord() ;
		QVector3D v1 = obj.vertices()[face.vertexIndex(1)].coord() ;
		QVector3D v2 = obj.vertices()[face.vertexIndex(2)].coord() ;
		
		QVector3D normal = QVector3D::crossProduct(v1 - v0, v2 - v0).normalized() ;

		float area = triangleArea(v0, v1, v2) ;
		
		if (normal.z() > 0.7) {
			areaTerra += area ;
		}
		areaTotal += area ;
	}
	lambda = areaTerra/areaTotal ;
	std::cout << "TERRA: " << lambda << std::endl ;

	GLWidget& g = *glwidget() ;
	g.makeCurrent() ;
	vs = new QOpenGLShader(QOpenGLShader::Vertex, this);
    vs->compileSourceFile(g.getPluginPath() + "/../isafloor/isafloor.vert");
    fs = new QOpenGLShader(QOpenGLShader::Fragment, this);
    fs->compileSourceFile(g.getPluginPath() + "/../isafloor/isafloor.frag");
    program = new QOpenGLShaderProgram(this);
    program->addShader(vs);
    program->addShader(fs);
    program->link();
}

void Isafloor::preFrame()
{
	program->bind() ;
	program->setUniformValue("lambda", lambda) ;

	QMatrix4x4 MVP = camera()->projectionMatrix() * camera()->viewMatrix();
    program->setUniformValue("modelViewProjectionMatrix", MVP);
    
    // We also need Normal Matrix for the lighting calculation in VS
    QMatrix3x3 NM = camera()->viewMatrix().normalMatrix();
    program->setUniformValue("normalMatrix", NM);
}

void Isafloor::postFrame()
{
	program->release() ;
}

void Isafloor::onObjectAdd()
{
	const Object& obj = scene()->objects()[0] ;
	float areaTerra = 0 ;
	float areaTotal = 0 ;

	for (const Face& face : obj.faces()) {
		QVector3D v0 = obj.vertices()[face.vertexIndex(0)].coord() ;
		QVector3D v1 = obj.vertices()[face.vertexIndex(1)].coord() ;
		QVector3D v2 = obj.vertices()[face.vertexIndex(2)].coord() ;
		
		QVector3D normal = QVector3D::crossProduct(v1 - v0, v2 - v0).normalized() ;

		float area = triangleArea(v0, v1, v2) ;
		
		if (normal.z() > 0.7) {
			areaTerra += area ;
		}
		areaTotal += area ;
	}
	lambda = areaTerra/areaTotal ;
	std::cout << "TERRA: " << lambda << std::endl ;
}

bool Isafloor::drawScene()
{
	return false; // return true only if implemented
}

bool Isafloor::drawObject(int)
{
	return false; // return true only if implemented
}

bool Isafloor::paintGL()
{
	return false; // return true only if implemented
}

void Isafloor::keyPressEvent(QKeyEvent *)
{
	
}

void Isafloor::mouseMoveEvent(QMouseEvent *)
{
	
}


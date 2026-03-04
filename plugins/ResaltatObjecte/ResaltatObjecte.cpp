#include "ResaltatObjecte.h"
#include "glwidget.h"

void ResaltatObjecte::onPluginLoad()
{
	GLWidget & g = *glwidget() ;
    g.makeCurrent() ;

	vs = new QOpenGLShader(QOpenGLShader::Vertex, this) ;
    vs->compileSourceFile(g.getPluginPath()+"/../ResaltatObjecte/vs.vert") ;

	fs = new QOpenGLShader(QOpenGLShader::Fragment, this) ;
    fs->compileSourceFile(g.getPluginPath()+"/../ResaltatObjecte/fs.frag") ;

	program = new QOpenGLShaderProgram(this) ;
	program->addShader(vs) ;
	program->addShader(fs) ;
	program->link() ;

	QVector3D cube_vertices[] = {
		// Front face (z = 1)
        QVector3D(0, 0, 1), QVector3D(1, 0, 1), QVector3D(1, 1, 1),
        QVector3D(0, 0, 1), QVector3D(1, 1, 1), QVector3D(0, 1, 1),
        // Back face (z = 0)
        QVector3D(1, 0, 0), QVector3D(0, 0, 0), QVector3D(0, 1, 0),
        QVector3D(1, 0, 0), QVector3D(0, 1, 0), QVector3D(1, 1, 0),
        // Left face (x = 0)
        QVector3D(0, 0, 0), QVector3D(0, 0, 1), QVector3D(0, 1, 1),
        QVector3D(0, 0, 0), QVector3D(0, 1, 1), QVector3D(0, 1, 0),
        // Right face (x = 1)
        QVector3D(1, 0, 1), QVector3D(1, 0, 0), QVector3D(1, 1, 0),
        QVector3D(1, 0, 1), QVector3D(1, 1, 0), QVector3D(1, 1, 1),
        // Bottom face (y = 0)
        QVector3D(0, 0, 0), QVector3D(1, 0, 0), QVector3D(1, 0, 1),
        QVector3D(0, 0, 0), QVector3D(1, 0, 1), QVector3D(0, 0, 1),
        // Top face (y = 1)
        QVector3D(0, 1, 0), QVector3D(0, 1, 1), QVector3D(1, 1, 1),
        QVector3D(0, 1, 0), QVector3D(1, 1, 1), QVector3D(1, 1, 0)
    } ;
	numVertices = 36 ;

	g.glGenVertexArrays(1, &vao) ;
	g.glBindVertexArray(vao) ;

	g.glGenBuffers(1, &vbo) ;
	g.glBindBuffer(GL_ARRAY_BUFFER, vbo) ;
	g.glBufferData(GL_ARRAY_BUFFER, sizeof(cube_vertices), cube_vertices, GL_STATIC_DRAW) ;

	g.glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0) ;
	g.glEnableVertexAttribArray(0) ;

	g.glBindVertexArray(0) ;
	g.glBindBuffer(GL_ARRAY_BUFFER, 0) ;
}

void ResaltatObjecte::preFrame()
{
	
}

void ResaltatObjecte::postFrame()
{
	int selectedIndex = scene()->selectedObject() ;

	if (selectedIndex == -1 or selectedIndex >= (int)scene()->objects().size()) return ;
	program->bind() ;

	QMatrix4x4 Proj = camera()->projectionMatrix() ;
	QMatrix4x4 View = camera()->viewMatrix() ;
	program->setUniformValue("projectionViewMatrix", Proj*View) ;

	GLWidget& g = *glwidget() ;
	g.glPolygonMode(GL_FRONT_AND_BACK, GL_LINE) ;
	g.glBindVertexArray(vao) ;
	
	const Object& obj = scene()->objects()[selectedIndex] ;

	QVector3D min = obj.boundingBox().min() ;
	QVector3D max = obj.boundingBox().max() ;

	QVector3D scale = max - min ;
	QVector3D center = min ;

	QMatrix4x4 model ;
	model.translate(center) ;
	model.scale(scale) ;

	program->setUniformValue("modelMatrix", model) ;

	g.glDrawArrays(GL_TRIANGLES, 0, numVertices) ;
	
	g.glBindVertexArray(0) ;
	g.glPolygonMode(GL_FRONT_AND_BACK, GL_FILL) ;
	program->release() ;
}

void ResaltatObjecte::onObjectAdd()
{
	
}

bool ResaltatObjecte::drawScene()
{
	return false; // return true only if implemented
}

bool ResaltatObjecte::drawObject(int)
{
	return false; // return true only if implemented
}

bool ResaltatObjecte::paintGL()
{
	return false; // return true only if implemented
}

void ResaltatObjecte::keyPressEvent(QKeyEvent *)
{
	
}

void ResaltatObjecte::mouseMoveEvent(QMouseEvent *)
{
	
}


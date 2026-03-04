#include "DrawBoundingBox.h"
#include "glwidget.h"

void DrawBoundingBox::onPluginLoad()
{
	QString vs_src =
	"#version 330 core\n"

	"layout (location = 0) in vec3 vertex;"

	"uniform mat4 projectionViewMatrix;"
	"uniform mat4 modelMatrix;"

	"void main()"
	"{"
    	"gl_Position = projectionViewMatrix*modelMatrix*vec4(vertex, 1.0) ;"
	"}" ;
    vs = new QOpenGLShader(QOpenGLShader::Vertex, this);
    vs->compileSourceCode(vs_src);
    cout << "VS log:" << vs->log().toStdString() << endl;

    QString fs_src =
    "#version 330 core\n"

	"out vec4 fragColor;"

	"void main()"
	"{"
    	"fragColor = vec4(0, 0, 0, 1) ;"
	"}" ;
    fs = new QOpenGLShader(QOpenGLShader::Fragment, this);
    fs->compileSourceCode(fs_src);
    cout << "FS log:" << fs->log().toStdString() << endl;

    program = new QOpenGLShaderProgram(this);
    program->addShader(vs);
    program->addShader(fs);
    program->link();
    cout << "Link log:" << program->log().toStdString() << endl;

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

	GLWidget& g = *glwidget() ;
	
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

void DrawBoundingBox::preFrame()
{
	
}

void DrawBoundingBox::postFrame()
{
	program->bind() ;
	
	QMatrix4x4 P = camera()->projectionMatrix() ;
	QMatrix4x4 V = camera()->viewMatrix() ;
	program->setUniformValue("projectionViewMatrix", P*V) ;

	GLWidget& g = *glwidget() ;

	g.glPolygonMode(GL_FRONT_AND_BACK, GL_LINE) ;
	g.glBindVertexArray(vao) ;

	Scene* sc = scene() ;
	const vector<Object>& objects = sc->objects() ;

	for (int i = 0 ; i < objects.size() ; ++i) {
		const Object& obj = objects[i] ;

		QVector3D min = obj.boundingBox().min() ;
		QVector3D max = obj.boundingBox().max() ;

		QVector3D scale = max - min ;
		QVector3D center = min ;

		QMatrix4x4 model ;
		model.translate(center) ;
		model.scale(scale) ;

		program->setUniformValue("modelMatrix", model) ;
		
		g.glDrawArrays(GL_TRIANGLES, 0, numVertices) ;
	}
	g.glBindVertexArray(0) ;
	g.glPolygonMode(GL_FRONT_AND_BACK, GL_FILL) ;

	program->release() ;
}

void DrawBoundingBox::onObjectAdd()
{
	
}

bool DrawBoundingBox::drawScene()
{
	return false; // return true only if implemented
}

bool DrawBoundingBox::drawObject(int)
{
	return false; // return true only if implemented
}

bool DrawBoundingBox::paintGL()
{
	return false; // return true only if implemented
}

void DrawBoundingBox::keyPressEvent(QKeyEvent *)
{
	
}

void DrawBoundingBox::mouseMoveEvent(QMouseEvent *)
{
	
}


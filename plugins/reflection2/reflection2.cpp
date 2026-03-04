#include "reflection2.h"
#include "glwidget.h"
#include <QCoreApplication>

const int IMAGE_WIDTH = 1024;
const int IMAGE_HEIGHT = IMAGE_WIDTH;

void Reflection2::onPluginLoad()
{
	GLWidget & g = *glwidget();
	g.makeCurrent();
	
	// Load shaders, compile & link 
	vs = new QOpenGLShader(QOpenGLShader::Vertex, this);
	vs->compileSourceFile(g.getPluginPath()+"/../reflection2/reflection.vert");

	fs = new QOpenGLShader(QOpenGLShader::Fragment, this);
	fs->compileSourceFile(g.getPluginPath()+"/../reflection2/reflection.frag");

	program = new QOpenGLShaderProgram(this);
	program->addShader(vs);
	program->addShader(fs);
	program->link();

	g.glActiveTexture(GL_TEXTURE0);
	
	// Texture for Y mirror (floor)
	g.glGenTextures(1, &textureIdY);
	g.glBindTexture(GL_TEXTURE_2D, textureIdY);
	g.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	g.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	g.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	g.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	g.glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, IMAGE_WIDTH, IMAGE_HEIGHT, 0, GL_RGB, GL_FLOAT, NULL);
	
	// Texture for X mirror (left)
	g.glGenTextures(1, &textureIdX);
	g.glBindTexture(GL_TEXTURE_2D, textureIdX);
	g.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	g.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	g.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	g.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	g.glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, IMAGE_WIDTH, IMAGE_HEIGHT, 0, GL_RGB, GL_FLOAT, NULL);
	
	// Texture for Z mirror (back)
	g.glGenTextures(1, &textureIdZ);
	g.glBindTexture(GL_TEXTURE_2D, textureIdZ);
	g.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	g.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	g.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	g.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	g.glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, IMAGE_WIDTH, IMAGE_HEIGHT, 0, GL_RGB, GL_FLOAT, NULL);
	
	g.glBindTexture(GL_TEXTURE_2D, 0);
	
	// Resize to power-of-two viewport
	g.resize(IMAGE_WIDTH, IMAGE_HEIGHT);
}

void Reflection2::preFrame()
{
	
}

void Reflection2::postFrame()
{
	
}

void Reflection2::onObjectAdd()
{
	
}

bool Reflection2::drawScene()
{
	return false; // return true only if implemented
}

bool Reflection2::drawObject(int)
{
	return false; // return true only if implemented
}

// Draw mirror rectangle for Y plane (floor)
void drawMirrorRectY(GLWidget &g, float minX, float maxX, float minZ, float maxZ, float y)
{
	static bool created = false;
	static GLuint VAO_mirror;
	static GLuint VBO_coords;

	if (!created)
	{
		created = true;
		g.glGenVertexArrays(1, &VAO_mirror);
		g.glGenBuffers(1, &VBO_coords);
	}

	float coords[] = { 
		minX, y, minZ,
		maxX, y, minZ, 
		minX, y, maxZ, 
		maxX, y, maxZ
	};

	g.glBindVertexArray(VAO_mirror);
	g.glBindBuffer(GL_ARRAY_BUFFER, VBO_coords);
	g.glBufferData(GL_ARRAY_BUFFER, sizeof(coords), coords, GL_DYNAMIC_DRAW);
	g.glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	g.glEnableVertexAttribArray(0);

	g.glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
	g.glBindVertexArray(0);
}

// Draw mirror rectangle for X plane (left)
void drawMirrorRectX(GLWidget &g, float x, float minY, float maxY, float minZ, float maxZ)
{
	static bool created = false;
	static GLuint VAO_mirror;
	static GLuint VBO_coords;

	if (!created)
	{
		created = true;
		g.glGenVertexArrays(1, &VAO_mirror);
		g.glGenBuffers(1, &VBO_coords);
	}

	float coords[] = { 
		x, minY, minZ,
		x, minY, maxZ, 
		x, maxY, minZ, 
		x, maxY, maxZ
	};

	g.glBindVertexArray(VAO_mirror);
	g.glBindBuffer(GL_ARRAY_BUFFER, VBO_coords);
	g.glBufferData(GL_ARRAY_BUFFER, sizeof(coords), coords, GL_DYNAMIC_DRAW);
	g.glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	g.glEnableVertexAttribArray(0);

	g.glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
	g.glBindVertexArray(0);
}

// Draw mirror rectangle for Z plane (back)
void drawMirrorRectZ(GLWidget &g, float minX, float maxX, float minY, float maxY, float z)
{
	static bool created = false;
	static GLuint VAO_mirror;
	static GLuint VBO_coords;

	if (!created)
	{
		created = true;
		g.glGenVertexArrays(1, &VAO_mirror);
		g.glGenBuffers(1, &VBO_coords);
	}

	float coords[] = { 
		minX, minY, z,
		maxX, minY, z, 
		minX, maxY, z, 
		maxX, maxY, z
	};

	g.glBindVertexArray(VAO_mirror);
	g.glBindBuffer(GL_ARRAY_BUFFER, VBO_coords);
	g.glBufferData(GL_ARRAY_BUFFER, sizeof(coords), coords, GL_DYNAMIC_DRAW);
	g.glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	g.glEnableVertexAttribArray(0);

	g.glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
	g.glBindVertexArray(0);
}

bool Reflection2::paintGL()
{
	GLWidget & g = *glwidget();
	
	Box bbox = scene()->boundingBox();
	Point bmin = bbox.min();
	Point bmax = bbox.max();
	
	float minX = bmin.x();
	float minY = bmin.y();
	float minZ = bmin.z();
	float maxX = bmax.x();
	float maxY = bmax.y();
	float maxZ = bmax.z();

	QMatrix4x4 MVP = camera()->projectionMatrix() * camera()->viewMatrix();

	// 1: Render reflection for Y=minY mirror (floor)
	g.glClearColor(1, 1, 1, 1);
	g.glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);

	// Reflection matrix for Y plane: y' = 2*minY - y
	QMatrix4x4 reflectionMatrixY;
	reflectionMatrixY.translate(0.0f, 2.0f * minY, 0.0f);
	reflectionMatrixY.scale(1.0f, -1.0f, 1.0f);

	QMatrix4x4 reflectedMVP_Y = MVP * reflectionMatrixY;

	g.glFrontFace(GL_CW);
	g.defaultProgram()->bind();
	g.defaultProgram()->setUniformValue("modelViewProjectionMatrix", reflectedMVP_Y);
	if (drawPlugin()) drawPlugin()->drawScene();
	g.glFrontFace(GL_CCW);

	g.glBindTexture(GL_TEXTURE_2D, textureIdY);
	g.glCopyTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 0, 0, IMAGE_WIDTH, IMAGE_HEIGHT);
	g.glGenerateMipmap(GL_TEXTURE_2D);

	// 2: Render reflection for X=minX mirror (left)
	g.glClearColor(1, 1, 1, 1);
	g.glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);

	// Reflection matrix for X plane: x' = 2*minX - x
	QMatrix4x4 reflectionMatrixX;
	reflectionMatrixX.translate(2.0f * minX, 0.0f, 0.0f);
	reflectionMatrixX.scale(-1.0f, 1.0f, 1.0f);

	QMatrix4x4 reflectedMVP_X = MVP * reflectionMatrixX;

	g.glFrontFace(GL_CW);
	g.defaultProgram()->bind();
	g.defaultProgram()->setUniformValue("modelViewProjectionMatrix", reflectedMVP_X);
	if (drawPlugin()) drawPlugin()->drawScene();
	g.glFrontFace(GL_CCW);

	g.glBindTexture(GL_TEXTURE_2D, textureIdX);
	g.glCopyTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 0, 0, IMAGE_WIDTH, IMAGE_HEIGHT);
	g.glGenerateMipmap(GL_TEXTURE_2D);

	// 3: Render reflection for Z=minZ mirror (back)
	g.glClearColor(1, 1, 1, 1);
	g.glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);

	// Reflection matrix for Z plane: z' = 2*minZ - z
	QMatrix4x4 reflectionMatrixZ;
	reflectionMatrixZ.translate(0.0f, 0.0f, 2.0f * minZ);
	reflectionMatrixZ.scale(1.0f, 1.0f, -1.0f);

	QMatrix4x4 reflectedMVP_Z = MVP * reflectionMatrixZ;

	g.glFrontFace(GL_CW);
	g.defaultProgram()->bind();
	g.defaultProgram()->setUniformValue("modelViewProjectionMatrix", reflectedMVP_Z);
	if (drawPlugin()) drawPlugin()->drawScene();
	g.glFrontFace(GL_CCW);

	g.glBindTexture(GL_TEXTURE_2D, textureIdZ);
	g.glCopyTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 0, 0, IMAGE_WIDTH, IMAGE_HEIGHT);
	g.glGenerateMipmap(GL_TEXTURE_2D);

	// 4: Draw scene
	g.glClearColor(1, 1, 1, 1.0f);
	g.glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);
	g.defaultProgram()->bind();
	g.defaultProgram()->setUniformValue("modelViewProjectionMatrix", MVP);
	if (drawPlugin()) drawPlugin()->drawScene();

	// 5: Draw mirror quads 
	program->bind();
	program->setUniformValue("colorMap", 0);
	program->setUniformValue("SIZE", float(IMAGE_WIDTH)) ;
	program->setUniformValue("modelViewProjectionMatrix", MVP);

	// Draw Y mirror (floor)
	g.glBindTexture(GL_TEXTURE_2D, textureIdY);
	drawMirrorRectY(g, minX, maxX, minZ, maxZ, minY);

	// Draw X mirror (left)
	g.glBindTexture(GL_TEXTURE_2D, textureIdX);
	drawMirrorRectX(g, minX, minY, maxY, minZ, maxZ);

	// Draw Z mirror (back)
	g.glBindTexture(GL_TEXTURE_2D, textureIdZ);
	drawMirrorRectZ(g, minX, maxX, minY, maxY, minZ);

	g.defaultProgram()->bind();
	g.glBindTexture(GL_TEXTURE_2D, 0);

	return true;
}

void Reflection2::keyPressEvent(QKeyEvent *)
{
	
}

void Reflection2::mouseMoveEvent(QMouseEvent *)
{
	
}
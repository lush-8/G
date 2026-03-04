#include "skyplane.h"
#include "glwidget.h"

void drawRect(GLWidget &g)
{
    static bool created = false;
    static GLuint VAO_rect;

    // 1. Create VBO Buffers
    if (!created)
    {
        created = true;
        

        // Create & bind empty VAO
        g.glGenVertexArrays(1, &VAO_rect);
        g.glBindVertexArray(VAO_rect);

        // Create VBO with (x,y,z) coordinates
		float z = 0.9999999f ;
        float coords[] = { -1, -1, z, 
                            1, -1, z, 
                           -1,  1, z, 
                            1,  1, z};

        GLuint VBO_coords;
        g.glGenBuffers(1, &VBO_coords);
        g.glBindBuffer(GL_ARRAY_BUFFER, VBO_coords);
        g.glBufferData(GL_ARRAY_BUFFER, sizeof(coords), coords, GL_STATIC_DRAW);
        g.glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
        g.glEnableVertexAttribArray(0);
        g.glBindVertexArray(0);
    }

    // 2. Draw
    g.glBindVertexArray (VAO_rect);
    g.glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    g.glBindVertexArray(0);
}

void Skyplane::onPluginLoad()
{
	GLWidget& g = *glwidget() ;
	g.makeCurrent() ;

	vsSky = new QOpenGLShader(QOpenGLShader::Vertex, this) ;
    vsSky->compileSourceFile(g.getPluginPath() + "/../skyplane/sky.vert") ;
    fsSky = new QOpenGLShader(QOpenGLShader::Fragment, this) ;
    fsSky->compileSourceFile(g.getPluginPath() + "/../skyplane/sky.frag") ;

	programSky = new QOpenGLShaderProgram(this) ;
    programSky->addShader(vsSky) ;
    programSky->addShader(fsSky) ;
    programSky->link() ;

	vsMirror = new QOpenGLShader(QOpenGLShader::Vertex, this) ;
    vsMirror->compileSourceFile(g.getPluginPath() + "/../skyplane/mirror.vert") ;
    fsMirror = new QOpenGLShader(QOpenGLShader::Fragment, this) ;
    fsMirror->compileSourceFile(g.getPluginPath() + "/../skyplane/mirror.frag") ;

    programMirror = new QOpenGLShaderProgram(this) ;
    programMirror->addShader(vsMirror) ;
    programMirror->addShader(fsMirror) ;
    programMirror->link() ;

	QString filename = QFileDialog::getOpenFileName(0, "Open Image", "/assig/grau-g/Textures", "Image file (*.png *.jpg)");	
	QImage img0(filename);	
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
	QImage img = img0.convertToFormat(QImage::Format_ARGB32).rgbSwapped().mirrored();
#else
	QImage img = img0.convertToFormat(QImage::Format_ARGB32).rgbSwapped().flipped(Qt::Vertical);
#endif
        g.makeCurrent();
	g.glActiveTexture(GL_TEXTURE0);
	g.glGenTextures( 1, &textureId);
	g.glBindTexture(GL_TEXTURE_2D, textureId);
	g.glTexImage2D( GL_TEXTURE_2D, 0, GL_RGB, img.width(), img.height(), 0, GL_RGBA, GL_UNSIGNED_BYTE, img.bits());
	g.glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR );
	g.glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR );
	g.glBindTexture(GL_TEXTURE_2D, 0);
}

void Skyplane::preFrame()
{
	
}

void Skyplane::postFrame()
{
	
}

void Skyplane::onObjectAdd()
{
	
}

bool Skyplane::drawScene()
{
	return false; // return true only if implemented
}

bool Skyplane::drawObject(int)
{
	return false; // return true only if implemented
}

bool Skyplane::paintGL()
{
	GLWidget& g = *glwidget() ;

	g.glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT) ;

	QMatrix4x4 MVP = g.camera()->projectionMatrix()*g.camera()->viewMatrix() ;
	QMatrix4x4 MV = g.camera()->viewMatrix() ;

	programSky->bind() ;
	programSky->setUniformValue("modelViewProjectionMatrix", MVP) ;
	programSky->setUniformValue("modelViewMatrix", MV) ;
	programSky->setUniformValue("sampler0", 0) ;

	g.glActiveTexture(GL_TEXTURE0) ;
	g.glBindTexture(GL_TEXTURE_2D, textureId) ;

	drawRect(g) ;

	programSky->release() ;

	programMirror->bind() ;
	programMirror->setUniformValue("modelViewProjectionMatrix", MVP) ;
	programMirror->setUniformValue("modelViewMatrix", MV) ;
	programMirror->setUniformValue("sampler0", 0) ;

	g.glActiveTexture(GL_TEXTURE0) ;
	g.glBindTexture(GL_TEXTURE_2D, textureId) ;

	if (drawPlugin()) drawPlugin()->drawScene() ;

	programMirror->release() ;

	g.glBindTexture(GL_TEXTURE_2D, 0) ;

	return true; // return true only if implemented
}

void Skyplane::keyPressEvent(QKeyEvent *)
{
	
}

void Skyplane::mouseMoveEvent(QMouseEvent *)
{
	
}


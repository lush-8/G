#include "TextureSplatting.h"
#include "glwidget.h"

void TextureSplatting::onPluginLoad()
{
	GLWidget& g = *glwidget() ;
	g.makeCurrent() ;

	vs = new QOpenGLShader(QOpenGLShader::Vertex, this) ;
    vs->compileSourceFile(g.getPluginPath()+"/../TextureSplatting/splatting.vert");

    fs = new QOpenGLShader(QOpenGLShader::Fragment, this);
    fs->compileSourceFile(g.getPluginPath()+"/../TextureSplatting/splatting.frag");

	program = new QOpenGLShaderProgram(this) ;
	program->addShader(vs) ;
	program->addShader(fs) ;
	program->link() ;

	// Load Texture 1
	QString filename = QFileDialog::getOpenFileName(0, "Open Image", "/assig/grau-g/Textures", "Image file (*.png *.jpg)");	
	QImage img0(filename);	
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
	QImage im0 = img0.convertToFormat(QImage::Format_ARGB32).rgbSwapped().mirrored();
#else
	QImage im0 = img0.convertToFormat(QImage::Format_ARGB32).rgbSwapped().flipped(Qt::Vertical);
#endif
        g.makeCurrent();
	g.glActiveTexture(GL_TEXTURE0);
	g.glGenTextures( 1, &textureId0);
	g.glBindTexture(GL_TEXTURE_2D, textureId0);
	g.glTexImage2D( GL_TEXTURE_2D, 0, GL_RGB, im0.width(), im0.height(), 0, GL_RGBA, GL_UNSIGNED_BYTE, im0.bits());
	g.glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR );
	g.glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR );
	g.glBindTexture(GL_TEXTURE_2D, 0);

	// Load Texture 2
	QString filename1 = QFileDialog::getOpenFileName(0, "Open Image 2", "/assig/grau-g/Textures", "Image file (*.png *.jpg)");	
	QImage img1(filename1);	
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
	QImage im1 = img1.convertToFormat(QImage::Format_ARGB32).rgbSwapped().mirrored();
#else
	QImage im1 = img1.convertToFormat(QImage::Format_ARGB32).rgbSwapped().flipped(Qt::Vertical);
#endif
        g.makeCurrent();
	g.glActiveTexture(GL_TEXTURE1);
	g.glGenTextures( 1, &textureId1);
	g.glBindTexture(GL_TEXTURE_2D, textureId1);
	g.glTexImage2D( GL_TEXTURE_2D, 0, GL_RGB, im1.width(), im1.height(), 0, GL_RGBA, GL_UNSIGNED_BYTE, im1.bits());
	g.glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR );
	g.glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR );
	g.glBindTexture(GL_TEXTURE_2D, 0);

	// Load Texture 3
	QString filename2 = QFileDialog::getOpenFileName(0, "Open Image 3", "/assig/grau-g/Textures", "Image file (*.png *.jpg)");	
	QImage img2(filename2);	
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
	QImage im2 = img2.convertToFormat(QImage::Format_ARGB32).rgbSwapped().mirrored();
#else
	QImage im2 = img2.convertToFormat(QImage::Format_ARGB32).rgbSwapped().flipped(Qt::Vertical);
#endif
        g.makeCurrent();
	g.glActiveTexture(GL_TEXTURE2);
	g.glGenTextures( 1, &textureId2);
	g.glBindTexture(GL_TEXTURE_2D, textureId2);
	g.glTexImage2D( GL_TEXTURE_2D, 0, GL_RGB, im2.width(), im2.height(), 0, GL_RGBA, GL_UNSIGNED_BYTE, im2.bits());
	g.glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR );
	g.glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR );
	g.glBindTexture(GL_TEXTURE_2D, 0);
}

void TextureSplatting::preFrame()
{
	GLWidget &g = *glwidget();
    g.makeCurrent();

    // bind shader and define uniforms
    program->bind();
    program->setUniformValue("noise0", 0);  // texture unit del primer sampler 
    program->setUniformValue("rock1", 1);  // texture unit del segon  sampler 
	program->setUniformValue("grass2", 2) ;
    // program->setUniformValue("radius", float(scene()->boundingBox().radius()));  // radi d'una esfera que engloba l'escena
    program->setUniformValue("modelViewProjectionMatrix", g.camera()->projectionMatrix() * g.camera()->viewMatrix());
    program->setUniformValue("normalMatrix", g.camera()->viewMatrix().normalMatrix()) ;
	// bind textures
    g.glActiveTexture(GL_TEXTURE0);
    g.glBindTexture(GL_TEXTURE_2D, textureId0);
    g.glActiveTexture(GL_TEXTURE1);
    g.glBindTexture(GL_TEXTURE_2D, textureId1);
	g.glActiveTexture(GL_TEXTURE2) ;
	g.glBindTexture(GL_TEXTURE_2D, textureId2) ;
}

void TextureSplatting::postFrame()
{
	GLWidget &g = *glwidget();
    g.makeCurrent();

    // bind default shaders
    g.defaultProgram()->bind();
    // unbind textures
    g.glActiveTexture(GL_TEXTURE0);
    g.glBindTexture(GL_TEXTURE_2D, 0);
    g.glActiveTexture(GL_TEXTURE1);
    g.glBindTexture(GL_TEXTURE_2D, 0);
	g.glActiveTexture(GL_TEXTURE2) ;
	g.glBindTexture(GL_TEXTURE_2D, 0) ;
}

void TextureSplatting::onObjectAdd()
{
	
}

bool TextureSplatting::drawScene()
{
	return false; // return true only if implemented
}

bool TextureSplatting::drawObject(int)
{
	return false; // return true only if implemented
}

bool TextureSplatting::paintGL()
{
	return false; // return true only if implemented
}

void TextureSplatting::keyPressEvent(QKeyEvent *)
{
	
}

void TextureSplatting::mouseMoveEvent(QMouseEvent *)
{
	
}


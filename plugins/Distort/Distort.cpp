#include "Distort.h"
#include "glwidget.h"

const int IMAGE_WIDTH = 1024;
const int IMAGE_HEIGHT = IMAGE_WIDTH;

void Distort::onPluginLoad()
{
	GLWidget& g = *glwidget() ;
	g.makeCurrent() ;
    // Carregar shader, compile & link
	vs = new QOpenGLShader(QOpenGLShader::Vertex, this) ;
    vs->compileSourceFile(g.getPluginPath()+"/../Distort/distort.vert");

    fs = new QOpenGLShader(QOpenGLShader::Fragment, this);
    fs->compileSourceFile(g.getPluginPath()+"/../Distort/distort.frag");

	program = new QOpenGLShaderProgram(this) ;
	program->addShader(vs) ;
	program->addShader(fs) ;
	program->link() ;

	// Setup texture
    g.glActiveTexture(GL_TEXTURE0);
    g.glGenTextures( 1, &textureId);
    g.glBindTexture(GL_TEXTURE_2D, textureId);

    g.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    g.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    g.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR );
    g.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR );
    g.glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, IMAGE_WIDTH, IMAGE_HEIGHT, 0, GL_RGB, GL_FLOAT, NULL);
    g.glBindTexture(GL_TEXTURE_2D, 0);
    // Resize to power-of-two viewport
    g.resize(IMAGE_WIDTH,IMAGE_HEIGHT);

	float coords[] = { -1, -1, 0, 
                        1, -1, 0, 
                       -1,  1, 0, 
                        1,  1, 0};

    g.glGenVertexArrays(1, &vao);
    g.glBindVertexArray(vao);
    g.glGenBuffers(1, &vbo);
    g.glBindBuffer(GL_ARRAY_BUFFER, vbo);
    g.glBufferData(GL_ARRAY_BUFFER, sizeof(coords), coords, GL_STATIC_DRAW);
    g.glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
    g.glEnableVertexAttribArray(0);
    g.glBindVertexArray(0);
    g.glBindBuffer(GL_ARRAY_BUFFER, 0);

    timer.start();
}

void Distort::preFrame()
{
	
}

void Distort::postFrame()
{
	
}

void Distort::onObjectAdd()
{
	
}

bool Distort::drawScene()
{
	return false; // return true only if implemented
}

bool Distort::drawObject(int)
{
	return false; // return true only if implemented
}

bool Distort::paintGL()
{
	GLWidget& g = *glwidget() ;
    // Pass 1. Draw scene
	g.glClearColor(0, 0, 0, 0) ;
	g.glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT) ;

    if (drawPlugin()) drawPlugin()->drawScene() ;

    // Get texture
    g.glBindTexture(GL_TEXTURE_2D, textureId) ;
    g.glCopyTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 0, 0, IMAGE_WIDTH, IMAGE_HEIGHT) ;
    g.glGenerateMipmap(GL_TEXTURE_2D) ;

    // Pass 2. Draw quad using texture
    g.glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT) ;

    program->bind() ;
    program->setUniformValue("colorMap", 0) ;
	program->setUniformValue("time", float(timer.elapsed())/1000.0f) ;
    program->setUniformValue("SIZE", float(g.width())) ; 
    
// quad covering viewport  
    program->setUniformValue("modelViewProjectionMatrix", QMatrix4x4()) ;  

	g.glBindVertexArray(vao) ;
	g.glDrawArrays(GL_TRIANGLE_STRIP, 0, 4) ;
	g.glBindVertexArray(0) ;

    g.defaultProgram()->bind();
    g.glBindTexture(GL_TEXTURE_2D, 0);
	
	return true; // return true only if implemented
}

void Distort::keyPressEvent(QKeyEvent *)
{
	
}

void Distort::mouseMoveEvent(QMouseEvent *)
{
	
}


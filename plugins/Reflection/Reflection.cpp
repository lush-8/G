#include "Reflection.h"
#include "glwidget.h"

const int IMAGE_WIDTH = 1024 ;
const int IMAGE_HEIGHT = IMAGE_WIDTH ;

void Reflection::onPluginLoad()
{
	GLWidget& g = *glwidget() ;
	g.makeCurrent() ;

	vs = new QOpenGLShader(QOpenGLShader::Vertex, this) ;
    vs->compileSourceFile(g.getPluginPath() + "/../Reflection/reflection.vert") ;

	fs = new QOpenGLShader(QOpenGLShader::Fragment, this) ;
    fs->compileSourceFile(g.getPluginPath() + "/../Reflection/reflection.frag") ;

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
    g.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
		      GL_LINEAR_MIPMAP_LINEAR );
    g.glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR );
    g.glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, IMAGE_WIDTH, IMAGE_HEIGHT,
		   0, GL_RGB, GL_FLOAT, NULL);
    g.glBindTexture(GL_TEXTURE_2D, 0);
    // Resize to power-of-two viewport
    g.resize(IMAGE_WIDTH,IMAGE_HEIGHT);
}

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
        float coords[] = { -1, 0, -1, 
                           -1, 0,  1, 
                            1,  0,-1, 
                            1,  0, 1};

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

bool Reflection::paintGL()
{
    GLWidget& g = *glwidget() ;

    g.glClearColor(1, 1, 1, 0) ;
    g.glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT) ;

	scene()->computeBoundingBox() ;
	Point pBase = scene()->boundingBox().center() ;
	pBase.setY(scene()->boundingBox().min().y()) ;

	QMatrix4x4 M ;
	M.translate(pBase) ;
	M.scale(1, -1, 1) ;
	M.translate(-pBase) ;

	QMatrix4x4 PV = camera()->projectionMatrix()*camera()->viewMatrix() ;
	g.glFrontFace(GL_CW) ;
    g.defaultProgram()->setUniformValue("modelViewProjectionMatrix", PV*M) ;

    if (drawPlugin()) drawPlugin()->drawScene() ;

    g.glFrontFace(GL_CCW) ;

    g.glBindTexture(GL_TEXTURE_2D, textureId) ;
    g.glCopyTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 0, 0, IMAGE_WIDTH, IMAGE_HEIGHT, 0);
    g.glGenerateMipmap(GL_TEXTURE_2D) ;

    g.glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT) ;
	g.defaultProgram()->setUniformValue("modelViewProjectionMatrix", PV) ;
	
    if (drawPlugin()) drawPlugin()->drawScene() ;

	QMatrix4x4 M2 ;
	M2.translate(pBase) ;
	M2.scale(scene()->boundingBox().radius()) ;

    program->bind() ;
    program->setUniformValue("colorMap", 0) ;
    program->setUniformValue("SIZE", float(IMAGE_WIDTH)) ;
    program->setUniformValue("modelViewProjectionMatrix", PV*M2) ;

    g.glActiveTexture(GL_TEXTURE0) ;
    g.glBindTexture(GL_TEXTURE_2D, textureId) ;

	drawRect(g) ;

    g.glBindTexture(GL_TEXTURE_2D, 0) ;
    g.defaultProgram()->bind() ;

    return true; // return true only if implemented
}
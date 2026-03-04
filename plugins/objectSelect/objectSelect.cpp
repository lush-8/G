// GLarena, a plugin based platform to teach OpenGL programming
// © Copyright 2012-2018, ViRVIG Research Group, UPC, https://www.virvig.eu
//
// This file is part of GLarena
//
// GLarena is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

#include "objectSelect.h"
#include <QCoreApplication>


void ObjectSelect::encodeID(const unsigned int i, GLubyte * color) {
	// complete this method to encode the object index (i) as a color
    GLubyte R = i & 0xFF ; // complete
    GLubyte G = (i >> 8) & 0xFF ; // complete
    GLubyte B = (i >> 16) & 0xFF ; // complete
    color[0] = R;
    color[1] = G;
    color[2] = B;
    color[3] = 255;
}

void ObjectSelect::decodeID(const GLubyte *color, unsigned int &i) {
	// complete this method to decode the object index from the color 
    unsigned int R = (unsigned int) color[0];
    unsigned int G = (unsigned int) color[1] << 8 ;
    unsigned int B = (unsigned int) color[2] << 16 ;
	// compute i from R, G, B
    i = R | G | B ; 
}

void ObjectSelect::onPluginLoad() {
    std::cout << "[ObjectSelect plugin] Ctrl + Right Click - Select object" << std::endl;

    GLWidget &g = *glwidget();
    g.makeCurrent();

    // Carregar shader, compile & link
    vs = new QOpenGLShader(QOpenGLShader::Vertex, this);
    vs->compileSourceFile(g.getPluginPath() + "/../objectSelect/objectSelect.vert");

    fs = new QOpenGLShader(QOpenGLShader::Fragment, this);
    fs->compileSourceFile(g.getPluginPath() + "/../objectSelect/objectSelect.frag");

    program = new QOpenGLShaderProgram(this);
    program->addShader(vs);
    program->addShader(fs);
    program->link();
    if (!program->isLinked())
        std::cout << "Shader link error" << std::endl;
    
    QVector3D cube_vertices[] = {
        QVector3D(0, 0, 1), QVector3D(1, 0, 1), QVector3D(1, 1, 1),
        QVector3D(0, 0, 1), QVector3D(1, 1, 1), QVector3D(0, 1, 1),
   
        QVector3D(1, 0, 0), QVector3D(0, 0, 0), QVector3D(0, 1, 0),
        QVector3D(1, 0, 0), QVector3D(0, 1, 0), QVector3D(1, 1, 0),
       
        QVector3D(0, 0, 0), QVector3D(0, 0, 1), QVector3D(0, 1, 1),
        QVector3D(0, 0, 0), QVector3D(0, 1, 1), QVector3D(0, 1, 0),
        
        QVector3D(1, 0, 1), QVector3D(1, 0, 0), QVector3D(1, 1, 0),
        QVector3D(1, 0, 1), QVector3D(1, 1, 0), QVector3D(1, 1, 1),
       
        QVector3D(0, 0, 0), QVector3D(1, 0, 0), QVector3D(1, 0, 1),
        QVector3D(0, 0, 0), QVector3D(1, 0, 1), QVector3D(0, 0, 1),
        
        QVector3D(0, 1, 0), QVector3D(0, 1, 1), QVector3D(1, 1, 1),
        QVector3D(0, 1, 0), QVector3D(1, 1, 1), QVector3D(0, 1, 0)
    };

    g.glGenVertexArrays(1, &vao);
    g.glBindVertexArray(vao);
    g.glGenBuffers(1, &vbo);
    g.glBindBuffer(GL_ARRAY_BUFFER, vbo);
    g.glBufferData(GL_ARRAY_BUFFER, sizeof(cube_vertices), cube_vertices, GL_STATIC_DRAW);
    g.glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
    g.glEnableVertexAttribArray(0);
    g.glBindVertexArray(0);
    g.glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void ObjectSelect::selectDraw(GLWidget & g) {
    // (b)
    g.glClearColor(1, 1, 1, 0) ;
    g.glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);

    // (c)
    program->bind();

    // (d)
    QMatrix4x4 MVP = camera()->projectionMatrix() * camera()->viewMatrix();
    program->setUniformValue("modelViewProjectionMatrix", MVP);

    // (e)
    for (unsigned int i=0; i<scene()->objects().size(); ++i){
        GLubyte color[4];
        encodeID(i,color);
        program->setUniformValue("color", QVector4D(color[0]/255.0, color[1]/255., color[2]/255., 1.0));
        drawPlugin()->drawObject(i);
    }
}

void ObjectSelect::mouseReleaseEvent(QMouseEvent* e) {
    // (a)
    if (!(e->button() & Qt::RightButton)) return;
    if (e->modifiers() & (Qt::ShiftModifier)) return;
    if (!(e->modifiers() & Qt::ControlModifier)) return;

    GLWidget &g = *glwidget();
    g.makeCurrent();

    // (b) through (e)
    selectDraw(g);

    // (f)
    int x = e->x();
    int y = g.height() - e->y();
    GLubyte read[4];
    glReadPixels(x, y, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, read);

    // (g)
    if(read[3] == 255){
        // Not the background, thus an object has been selected
        unsigned int id;
        decodeID(read, id);

        if (id < scene()->objects().size()) {
            scene()->setSelectedObject((int) id) ;
            std::cout << id << std::endl ;
        }
        else {
            scene()->setSelectedObject(-1);
            std::cout << -1 << std::endl;
        }
    }

    // (h)
    g.update();
}

void ObjectSelect::postFrame() {

    int selectedIndex = scene()->selectedObject() ;

    if (selectedIndex < 0 or selectedIndex >= (int)scene()->objects().size()) return ;
    program->bind() ;

    QMatrix4x4 Proj = camera()->projectionMatrix() ;
    QMatrix4x4 View = camera()->viewMatrix() ;

    const Object& obj = scene()->objects()[selectedIndex] ;
    QVector3D min = obj.boundingBox().min() ;
    QVector3D max = obj.boundingBox().max() ;
    QVector3D scale = max - min ;
    QVector3D center = min ;

    QMatrix4x4 model ;
    model.translate(center) ;
    model.scale(scale) ;

    program->setUniformValue("modelViewProjectionMatrix", Proj*View*model) ;
    program->setUniformValue("color", QVector4D(0, 0, 0, 1)) ;

    GLWidget& g = *glwidget() ;
    g.makeCurrent() ;

    g.glPolygonMode(GL_FRONT_AND_BACK, GL_LINE) ;
    g.glBindVertexArray(vao) ;
    g.glDrawArrays(GL_TRIANGLES, 0, 36) ;
    g.glBindVertexArray(0) ;
    g.glPolygonMode(GL_FRONT_AND_BACK, GL_FILL) ;

    program->release() ;
}
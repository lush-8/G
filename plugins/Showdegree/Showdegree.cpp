#include "Showdegree.h"
#include "glwidget.h"

void Showdegree::onPluginLoad() 
{
	calculateDegree() ;
}

void Showdegree::preFrame()
{

}

void Showdegree::postFrame()
{
	QPainter painter ;
	painter.begin(glwidget()) ;

	QFont font ;
  	font.setPixelSize(32) ;
  	painter.setFont(font) ;
  	
	int x = 5 ;
  	int y = 30 ;
  	painter.drawText(x, y, QString("%1").arg(avgDegree)) ;    
  	painter.end() ;
}

void Showdegree::onObjectAdd()
{

}

void Showdegree::calculateDegree()
{
	avgDegree = 0.0f ;
	Scene* sc = scene() ;
	const vector<Object>& objects = sc->objects() ;

	if (objects.empty()) return ;
	const Object& obj = objects[0] ;
	int numVertices = obj.vertices().size() ;

	if (numVertices == 0) return ;
	int totalDegree = 0 ;
	const vector<Face>& faces = obj.faces() ;

	for (long unsigned int i = 0 ; i < faces.size() ; ++i) {
		totalDegree += faces[i].numVertices() ;
	}
	avgDegree = (float)totalDegree/numVertices ;
}

bool Showdegree::drawScene()
{
	return false; // return true only if implemented
}

bool Showdegree::drawObject(int)
{
	return false; // return true only if implemented
}

bool Showdegree::paintGL()
{
	return false; // return true only if implemented
}

void Showdegree::keyPressEvent(QKeyEvent *)
{
	
}

void Showdegree::mouseMoveEvent(QMouseEvent *)
{
	
}


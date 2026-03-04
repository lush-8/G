#include "ModelInfo2.h"
#include "glwidget.h"

void ModelInfo2::onPluginLoad()
{
	updateStats() ;
}

void ModelInfo2::preFrame()
{
	updateStats() ;
}

void ModelInfo2::postFrame()
{
	QPainter painter ;
	painter.begin(glwidget()) ;

	QFont font ;
  	font.setPixelSize(14) ;
  	painter.setFont(font) ;
  	
	int x = 10 ;
  	int y = 20 ;
	int spacing = 20 ;
  	painter.drawText(x, y, QString("Total Objects: %1").arg(totalObjects)) ;
	painter.drawText(x, y + spacing, QString("Total Polygons: %1").arg(totalPolygons)) ;
	painter.drawText(x, y + 2*spacing, QString("Total Vertices: %1").arg(totalVertices)) ;
	painter.drawText(x, y + 3*spacing, QString("Triangles: %1%").arg(percentage)) ;    
  	painter.end() ;
}

void ModelInfo2::updateStats() 
{
	totalObjects = 0 ;
	totalPolygons = 0 ;
	totalVertices = 0 ;
	totalTriangles = 0 ;
	percentage = 0 ;

	Scene* sc = scene() ;
	const vector<Object>& objects = sc->objects() ;
	totalObjects = objects.size() ;

	for (int i = 0 ; i < totalObjects ; ++i) {
		const Object& obj = objects[i] ;
		totalVertices += obj.vertices().size() ;
		const vector<Face>& faces = obj.faces() ;
		int numFaces = faces.size() ;
		totalPolygons += numFaces ;

		for (int j = 0 ; j < numFaces ; ++j) {
			if (faces[j].numVertices() == 3) ++totalTriangles ;
		}
	}
	if (totalPolygons) {
		percentage = (float)totalTriangles/totalPolygons*100 ;
	}
}

void ModelInfo2::onObjectAdd()
{
	
}

bool ModelInfo2::drawScene()
{
	return false; // return true only if implemented
}

bool ModelInfo2::drawObject(int)
{
	return false; // return true only if implemented
}

bool ModelInfo2::paintGL()
{
	return false; // return true only if implemented
}

void ModelInfo2::keyPressEvent(QKeyEvent *)
{
	
}

void ModelInfo2::mouseMoveEvent(QMouseEvent *)
{
	
}


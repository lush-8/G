#include "ModelInfo1.h" 
#include "glwidget.h"

void ModelInfo1::onPluginLoad()
{
	updateStats() ;
}

void ModelInfo1::preFrame()
{
	updateStats() ;
}

void ModelInfo1::updateStats() 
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

void ModelInfo1::postFrame()
{
	std::cout << "Total Objects: " << totalObjects << " | "
			  << "Total Polygons: " << totalPolygons << " | "
              << "Total Vertices: " << totalVertices << " | "
              << "Triangles: " << percentage << "%" << std::endl ;
}

void ModelInfo1::onObjectAdd()
{

}

bool ModelInfo1::drawScene()
{
	return false; // return true only if implemented
}

bool ModelInfo1::drawObject(int)
{
	return false; // return true only if implemented
}

bool ModelInfo1::paintGL()
{
	return false; // return true only if implemented
}

void ModelInfo1::keyPressEvent(QKeyEvent *)
{
	
}

void ModelInfo1::mouseMoveEvent(QMouseEvent *)
{
	
}


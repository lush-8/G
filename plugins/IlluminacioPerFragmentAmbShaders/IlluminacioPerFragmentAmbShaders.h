#ifndef _ILLUMINACIOPERFRAGMENTAMBSHADERS_H
#define _ILLUMINACIOPERFRAGMENTAMBSHADERS_H

#include "plugin.h" 

class IlluminacioPerFragmentAmbShaders: public QObject, public Plugin
{
	Q_OBJECT
	Q_PLUGIN_METADATA(IID "Plugin") 
	Q_INTERFACES(Plugin)

  public:
	 void onPluginLoad();
	 void preFrame();
	 void postFrame();

	 void onObjectAdd();
	 bool drawScene();
	 bool drawObject(int);

	 bool paintGL();

	 void keyPressEvent(QKeyEvent *);
	 void mouseMoveEvent(QMouseEvent *);
  private:
	// add private methods and attributes here
	QOpenGLShaderProgram* program ;
	QOpenGLShader* fs ;
	QOpenGLShader* vs ;
};

#endif

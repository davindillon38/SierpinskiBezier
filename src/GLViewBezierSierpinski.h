#pragma once

#include "GLView.h"
#include "AftrImGui_MenuBar.h"
#include "AftrImGui_WO_Editor.h"
#include "AftrImGui_BezierSierpinski.h"
#include "SierpinskiBezier.h"

namespace Aftr
{
   class Camera;
   class WOImGui;

class GLViewBezierSierpinski : public GLView
{
public:
   static GLViewBezierSierpinski* New( const std::vector< std::string >& outArgs );
   virtual ~GLViewBezierSierpinski();
   virtual void updateWorld() override;
   virtual void loadMap() override;
   virtual void createBezierSierpinskiWayPoints();
   virtual void onResizeWindow( GLsizei width, GLsizei height ) override;
   virtual void onMouseDown( const SDL_MouseButtonEvent& e ) override;
   virtual void onMouseUp( const SDL_MouseButtonEvent& e ) override;
   virtual void onMouseMove( const SDL_MouseMotionEvent& e ) override;
   virtual void onKeyDown( const SDL_KeyboardEvent& key ) override;
   virtual void onKeyUp( const SDL_KeyboardEvent& key ) override;

protected:
   GLViewBezierSierpinski( const std::vector< std::string >& args );
   virtual void onCreate();

   void rebuildGeometry();
   void uploadGeometry();

   WOImGui* gui = nullptr;
   AftrImGui_MenuBar menu;
   AftrImGui_WO_Editor wo_editor;
   AftrImGui_BezierSierpinski sierp_gui;

   SierpinskiBezier generator;
   GLuint vboVerts = 0;
   GLuint vboColors = 0;
   GLuint vboTriVerts = 0;
   GLuint vboTriColors = 0;
   GLuint lineVAO = 0;
   GLuint triVAO = 0;
   GLuint simpleShader = 0;
   int numLineVerts = 0;
   int numTriVerts = 0;
   bool geometryDirty = true;

   void buildSimpleShader();
};

} //namespace Aftr

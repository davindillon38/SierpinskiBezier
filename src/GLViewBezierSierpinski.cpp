#include "GLViewBezierSierpinski.h"

#include "WorldList.h"
#include "ManagerOpenGLState.h"
#include "Axes.h"
#include "PhysicsEngineODE.h"

#include "WO.h"
#include "WOStatic.h"
#include "WOStaticPlane.h"
#include "WOStaticTrimesh.h"
#include "WOTrimesh.h"
#include "WOHumanCyborg.h"
#include "WOHumanCal3DPaladin.h"
#include "WOWayPointSpherical.h"
#include "WOLight.h"
#include "WOSkyBox.h"
#include "WOCar1970sBeater.h"
#include "Camera.h"
#include "CameraStandard.h"
#include "CameraChaseActorSmooth.h"
#include "CameraChaseActorAbsNormal.h"
#include "CameraChaseActorRelNormal.h"
#include "Model.h"
#include "ModelDataShared.h"
#include "ModelMesh.h"
#include "ModelMeshDataShared.h"
#include "ModelMeshSkin.h"
#include "WONVStaticPlane.h"
#include "WONVPhysX.h"
#include "WONVDynSphere.h"
#include "WOImGui.h"
#include "AftrImGuiIncludes.h"
#include "AftrGLRendererBase.h"
#include "MGLIndexedGeometry.h"
#include "IndexedGeometrySphereTriStrip.h"
#include "WOAxesTubes.h"
#include "AftrTimer.h"
#include <chrono>

using namespace Aftr;

GLViewBezierSierpinski* GLViewBezierSierpinski::New( const std::vector< std::string >& args )
{
   GLViewBezierSierpinski* glv = new GLViewBezierSierpinski( args );
   glv->init( Aftr::GRAVITY, Vector( 0, 0, -1.0f ), "aftr.conf", PHYSICS_ENGINE_TYPE::petODE );
   glv->onCreate();
   return glv;
}

GLViewBezierSierpinski::GLViewBezierSierpinski( const std::vector< std::string >& args ) : GLView( args )
{
}

void GLViewBezierSierpinski::onCreate()
{
   if( this->pe != NULL )
   {
      this->pe->setGravityNormalizedVector( Vector( 0, 0, -1.0f ) );
      this->pe->setGravityScalar( Aftr::GRAVITY );
   }
   this->setActorChaseType( STANDARDEZNAV );
}

GLViewBezierSierpinski::~GLViewBezierSierpinski()
{
   if( lineVAO ) glDeleteVertexArrays( 1, &lineVAO );
   if( triVAO ) glDeleteVertexArrays( 1, &triVAO );
   if( vboVerts ) glDeleteBuffers( 1, &vboVerts );
   if( vboColors ) glDeleteBuffers( 1, &vboColors );
   if( vboTriVerts ) glDeleteBuffers( 1, &vboTriVerts );
   if( vboTriColors ) glDeleteBuffers( 1, &vboTriColors );
   if( simpleShader ) glDeleteProgram( simpleShader );
}

void GLViewBezierSierpinski::buildSimpleShader()
{
   const char* vsrc =
      "#version 330 core\n"
      "layout(location=0) in vec3 aPos;\n"
      "layout(location=1) in vec4 aColor;\n"
      "uniform mat4 uMVP;\n"
      "out vec4 vColor;\n"
      "void main() {\n"
      "   gl_Position = uMVP * vec4(aPos, 1.0);\n"
      "   vColor = aColor;\n"
      "}\n";

   const char* fsrc =
      "#version 330 core\n"
      "in vec4 vColor;\n"
      "out vec4 FragColor;\n"
      "void main() {\n"
      "   FragColor = vColor;\n"
      "}\n";

   GLuint vs = glCreateShader( GL_VERTEX_SHADER );
   glShaderSource( vs, 1, &vsrc, nullptr );
   glCompileShader( vs );

   GLuint fs = glCreateShader( GL_FRAGMENT_SHADER );
   glShaderSource( fs, 1, &fsrc, nullptr );
   glCompileShader( fs );

   simpleShader = glCreateProgram();
   glAttachShader( simpleShader, vs );
   glAttachShader( simpleShader, fs );
   glLinkProgram( simpleShader );

   glDeleteShader( vs );
   glDeleteShader( fs );
}

void GLViewBezierSierpinski::updateWorld()
{
   GLView::updateWorld();

   if( this->sierp_gui.dirty )
   {
      this->sierp_gui.dirty = false;
      this->geometryDirty = true;
   }

   if( this->geometryDirty )
   {
      rebuildGeometry();
      uploadGeometry();
      this->geometryDirty = false;
   }
}

void GLViewBezierSierpinski::rebuildGeometry()
{
   // Copy depth colors from GUI
   for( int i = 0; i < 7; i++ )
      for( int j = 0; j < 4; j++ )
         generator.depthColors[i][j] = sierp_gui.depthColors[i][j];

   generator.faceAlpha = sierp_gui.faceAlpha;
   generator.generate( sierp_gui.recursionDepth, sierp_gui.curveOrder,
                        sierp_gui.segments, sierp_gui.bulge, sierp_gui.scale );
   numLineVerts = static_cast<int>( generator.verts.size() );
   numTriVerts = static_cast<int>( generator.triVerts.size() );
}

void GLViewBezierSierpinski::uploadGeometry()
{
   // Line VAO/VBOs
   if( lineVAO == 0 )
   {
      glGenVertexArrays( 1, &lineVAO );
      glGenBuffers( 1, &vboVerts );
      glGenBuffers( 1, &vboColors );
   }

   glBindVertexArray( lineVAO );

   glBindBuffer( GL_ARRAY_BUFFER, vboVerts );
   glBufferData( GL_ARRAY_BUFFER, numLineVerts * sizeof(Vector),
                 numLineVerts > 0 ? generator.verts.data() : nullptr, GL_DYNAMIC_DRAW );
   glVertexAttribPointer( 0, 3, GL_FLOAT, GL_FALSE, sizeof(Vector), (void*)0 );
   glEnableVertexAttribArray( 0 );

   glBindBuffer( GL_ARRAY_BUFFER, vboColors );
   glBufferData( GL_ARRAY_BUFFER, numLineVerts * 4 * sizeof(float),
                 numLineVerts > 0 ? generator.colorData.data() : nullptr, GL_DYNAMIC_DRAW );
   glVertexAttribPointer( 1, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0 );
   glEnableVertexAttribArray( 1 );

   glBindVertexArray( 0 );

   // Triangle VAO/VBOs
   if( triVAO == 0 )
   {
      glGenVertexArrays( 1, &triVAO );
      glGenBuffers( 1, &vboTriVerts );
      glGenBuffers( 1, &vboTriColors );
   }

   glBindVertexArray( triVAO );

   glBindBuffer( GL_ARRAY_BUFFER, vboTriVerts );
   glBufferData( GL_ARRAY_BUFFER, numTriVerts * sizeof(Vector),
                 numTriVerts > 0 ? generator.triVerts.data() : nullptr, GL_DYNAMIC_DRAW );
   glVertexAttribPointer( 0, 3, GL_FLOAT, GL_FALSE, sizeof(Vector), (void*)0 );
   glEnableVertexAttribArray( 0 );

   glBindBuffer( GL_ARRAY_BUFFER, vboTriColors );
   glBufferData( GL_ARRAY_BUFFER, numTriVerts * 4 * sizeof(float),
                 numTriVerts > 0 ? generator.triColorData.data() : nullptr, GL_DYNAMIC_DRAW );
   glVertexAttribPointer( 1, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0 );
   glEnableVertexAttribArray( 1 );

   glBindVertexArray( 0 );
}

void GLViewBezierSierpinski::onResizeWindow( GLsizei width, GLsizei height )
{
   GLView::onResizeWindow( width, height );
}

void GLViewBezierSierpinski::onMouseDown( const SDL_MouseButtonEvent& e )
{
   GLView::onMouseDown( e );
}

void GLViewBezierSierpinski::onMouseUp( const SDL_MouseButtonEvent& e )
{
   GLView::onMouseUp( e );
}

void GLViewBezierSierpinski::onMouseMove( const SDL_MouseMotionEvent& e )
{
   GLView::onMouseMove( e );
}

void GLViewBezierSierpinski::onKeyDown( const SDL_KeyboardEvent& key )
{
   GLView::onKeyDown( key );
   if( key.keysym.sym == SDLK_0 )
      this->setNumPhysicsStepsPerRender( 1 );
}

void GLViewBezierSierpinski::onKeyUp( const SDL_KeyboardEvent& key )
{
   GLView::onKeyUp( key );
}

void Aftr::GLViewBezierSierpinski::loadMap()
{
   this->worldLst = new WorldList();
   this->actorLst = new WorldList();
   this->netLst = new WorldList();

   ManagerOpenGLState::GL_CLIPPING_PLANE( 1000.0 );
   ManagerOpenGLState::GL_NEAR_PLANE( 0.1f );
   ManagerOpenGLState::enableFrustumCulling( false );
   Axes::isVisible = false;
   this->glRenderer->isUsingShadowMapping( false );

   this->cam->setPosition( 15, 15, 10 );

   {
      float ga = 0.2f;
      ManagerLight::setGlobalAmbientLight( aftrColor4f( ga, ga, ga, 1.0f ) );
      WOLight* light = WOLight::New();
      light->isDirectionalLight( true );
      light->setPosition( Vector( 0, 0, 100 ) );
      light->getModel()->setDisplayMatrix( Mat4::rotateIdentityMat( { 0, 1, 0 }, 90.0f * Aftr::DEGtoRAD ) );
      light->setLabel( "Light" );
      worldLst->push_back( light );
   }

   // Solid dark background
   glClearColor( 0.05f, 0.05f, 0.1f, 1.0f );

   // GUI
   {
      this->gui = WOImGui::New( nullptr );
      gui->setLabel( "My Gui" );

      auto woEditFunc = [this]() { this->wo_editor.draw( this->getLastSelectionQuery(), *this->getWorldContainer(), this->getCamera_functor() ); };
      auto showDemoWindow_ImGui = [this]() { ImGui::ShowDemoWindow(); };
      auto showDemoWindow_AftrDemo = [this]() { WOImGui::draw_AftrImGui_Demo( this->gui ); };
      auto showDemoWindow_ImGuiPlot = [this]() { ImPlot::ShowDemoWindow(); };
      auto show_sierp_controls = [this]() { this->sierp_gui.draw(); };

      this->gui->subscribe_drawImGuiWidget(
         [=, this]()
         {
            menu.attach( "Edit", "Show WO Editor", woEditFunc );
            menu.attach( "Demos", "Show Default ImGui Demo", showDemoWindow_ImGui );
            menu.attach( "Demos", "Show Default ImPlot Demo", showDemoWindow_ImGuiPlot );
            menu.attach( "Demos", "Show Aftr ImGui w/ Markdown & File Dialogs", showDemoWindow_AftrDemo );
            menu.attach( "Bezier Sierpinski", "Show Controls", show_sierp_controls, true );
            menu.draw();

            // Draw custom geometry using our own shader (immune to engine state)
            if( this->numLineVerts > 0 || this->numTriVerts > 0 )
            {
               GLint prevProgram = 0;
               glGetIntegerv( GL_CURRENT_PROGRAM, &prevProgram );

               // Compute MVP = projection * view
               Mat4 mvp = this->cam->getCameraProjectionMatrix() * this->cam->getCameraViewMatrix();

               glUseProgram( this->simpleShader );
               GLint mvpLoc = glGetUniformLocation( this->simpleShader, "uMVP" );
               glUniformMatrix4fv( mvpLoc, 1, GL_FALSE, mvp.getPtr() );

               glEnable( GL_DEPTH_TEST );

               // Draw wireframe edges first (opaque, writes to depth buffer)
               if( this->numLineVerts > 0 )
               {
                  glDisable( GL_BLEND );
                  glDepthMask( GL_TRUE );
                  glLineWidth( this->sierp_gui.lineWidth );
                  glBindVertexArray( this->lineVAO );
                  glDrawArrays( GL_LINES, 0, this->numLineVerts );
               }

               // Draw filled faces (transparent, no depth write to prevent order-dependent color shifts)
               if( this->numTriVerts > 0 )
               {
                  glEnable( GL_BLEND );
                  glBlendFunc( GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA );
                  glDepthMask( GL_FALSE );
                  glBindVertexArray( this->triVAO );
                  glDrawArrays( GL_TRIANGLES, 0, this->numTriVerts );
                  glDepthMask( GL_TRUE );
               }

               glBindVertexArray( 0 );
               glUseProgram( prevProgram );
            }
         } );
      this->worldLst->push_back( this->gui );
   }

   // Build our simple pass-through shader
   buildSimpleShader();

   // Build initial geometry
   rebuildGeometry();
   uploadGeometry();
   this->geometryDirty = false;

   createBezierSierpinskiWayPoints();
}

void GLViewBezierSierpinski::createBezierSierpinskiWayPoints()
{
   WayPointParametersBase params( this );
   params.frequency = 5000;
   params.useCamera = true;
   params.visible = false;
   WOWayPointSpherical* wayPt = WOWayPointSpherical::New( params, 3 );
   wayPt->setPosition( Vector( 50, 0, 3 ) );
   worldLst->push_back( wayPt );
}

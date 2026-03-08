#include "AftrImGui_BezierSierpinski.h"
#include "AftrImGuiIncludes.h"

void Aftr::AftrImGui_BezierSierpinski::draw()
{
   if( ImGui::Begin( "Bezier Sierpinski Web" ) )
   {
      ImGui::TextWrapped(
         "Sierpinski tetrahedron fractal where every edge is a Bezier curve. "
         "Curves are computed using De Casteljau's recursive algorithm." );

      ImGui::Separator();
      ImGui::Text( "Fractal" );

      if( ImGui::SliderInt( "Recursion Depth", &this->recursionDepth, 0, 5 ) )
         this->dirty = true;

      if( ImGui::SliderFloat( "Scale", &this->scale, 1.0f, 20.0f ) )
         this->dirty = true;

      ImGui::Separator();
      ImGui::Text( "Bezier Curves" );

      if( ImGui::SliderInt( "Curve Order", &this->curveOrder, 2, 8 ) )
         this->dirty = true;

      if( ImGui::IsItemHovered() )
         ImGui::SetTooltip( "2=Quadratic(B2), 3=Cubic(B3), 4=Quartic(B4), etc.\nValue = number of interior control points" );

      if( ImGui::SliderFloat( "Bulge", &this->bulge, 0.0f, 3.0f ) )
         this->dirty = true;

      if( ImGui::SliderInt( "Segments", &this->segments, 2, 50 ) )
         this->dirty = true;

      if( ImGui::SliderFloat( "Line Width", &this->lineWidth, 1.0f, 5.0f ) )
         {} // no rebuild needed, just rendering change

      if( ImGui::SliderFloat( "Face Opacity", &this->faceAlpha, 0.0f, 1.0f ) )
         this->dirty = true;

      ImGui::Separator();
      ImGui::Text( "Colors by Depth" );

      int numColors = this->recursionDepth + 1;
      if( numColors > 7 ) numColors = 7;

      for( int i = 0; i < numColors; i++ )
      {
         char label[32];
         snprintf( label, sizeof(label), "Depth %d", i );
         if( ImGui::ColorEdit4( label, this->depthColors[i], ImGuiColorEditFlags_NoAlpha ) )
            this->dirty = true;
      }

      ImGui::Separator();
      ImGui::Text( "Info" );
      // Curve count: each tetrahedron has 6 edges
      // At depth d with drawing all levels: 6 * (1 + 4 + 16 + ... + 4^d)
      int totalCurves = 0;
      int c = 6;
      for( int d = 0; d <= this->recursionDepth; d++ )
      {
         totalCurves += c;
         c *= 4;
      }
      ImGui::Text( "Total curves: %d", totalCurves );
      ImGui::Text( "Total line segments: %d", totalCurves * this->segments );

      ImGui::End();
   }
}

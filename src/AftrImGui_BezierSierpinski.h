#pragma once
#include "AftrConfig.h"
#ifdef AFTR_CONFIG_USE_IMGUI
#include "AftrOpenGLIncludes.h"

namespace Aftr
{

class AftrImGui_BezierSierpinski
{
public:
   void draw();

   // Fractal parameters
   int recursionDepth = 2;
   int curveOrder = 3;    // 2=quadratic B2, 3=cubic B3, etc.
   int segments = 20;     // tessellation segments per curve
   float bulge = 1.0f;    // how far control points push outward
   float scale = 5.0f;    // tetrahedron size
   float lineWidth = 2.0f;
   float faceAlpha = 0.35f; // opacity of filled faces

   // Per-depth colors (float[4] arrays to avoid aftrColor4f explicit ctor issues)
   float depthColors[7][4] = {
      { 0.2f, 0.6f, 1.0f, 1.0f },
      { 0.0f, 1.0f, 0.4f, 1.0f },
      { 1.0f, 0.8f, 0.0f, 1.0f },
      { 1.0f, 0.2f, 0.0f, 1.0f },
      { 0.8f, 0.0f, 1.0f, 1.0f },
      { 0.0f, 1.0f, 1.0f, 1.0f },
      { 1.0f, 0.5f, 0.7f, 1.0f },
   };

   bool dirty = true; // set true when any parameter changes
};

}

#endif

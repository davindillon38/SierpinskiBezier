#pragma once
#include "Vector.h"
#include "AftrOpenGLIncludes.h"
#include <vector>

namespace Aftr
{

class SierpinskiBezier
{
public:
   void generate( int depth, int curveOrder, int segments, float bulge, float scale );

   // Output data for GL_LINES rendering
   std::vector<Vector> verts;
   std::vector<float> colorData; // RGBA floats, 4 per vertex

   // Output data for GL_TRIANGLES rendering (filled faces)
   std::vector<Vector> triVerts;
   std::vector<float> triColorData; // RGBA floats, 4 per vertex

   // Depth colors (up to 7 levels, stored as float[4])
   float depthColors[7][4];
   float faceAlpha = 0.35f; // transparency of filled faces

   SierpinskiBezier();

   // Control point positions (for optional visualization)
   std::vector<Vector> controlPointPositions;

private:
   void recurse( const Vector& v0, const Vector& v1, const Vector& v2, const Vector& v3,
                 int depth, int maxDepth, int curveOrder, int segments, float bulge );

   void addEdge( const Vector& a, const Vector& b, const Vector& center,
                 int curveOrder, int segments, float bulge, int depth );

   void addFace( const Vector& a, const Vector& b, const Vector& c,
                 const Vector& center, int curveOrder, int segments, float bulge, int depth );
};

} // namespace Aftr

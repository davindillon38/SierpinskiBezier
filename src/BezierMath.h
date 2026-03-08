#pragma once
#include "Vector.h"
#include <vector>

namespace Aftr
{

// De Casteljau's algorithm: evaluates a Bezier curve of arbitrary order
// at parameter t in [0,1]. Control points define the curve order:
// 2 points = linear, 3 = quadratic (B2), 4 = cubic (B3), etc.
inline Vector deCasteljau( const std::vector<Vector>& pts, float t )
{
   if( pts.size() == 1 )
      return pts[0];

   std::vector<Vector> next( pts.size() - 1 );
   for( size_t i = 0; i < next.size(); i++ )
      next[i] = pts[i] * (1.0f - t) + pts[i + 1] * t;

   return deCasteljau( next, t );
}

// Tessellate a Bezier curve into line segment endpoints.
// Returns pairs of points: [p0,p1, p1,p2, p2,p3, ...] for GL_LINES.
inline std::vector<Vector> tessellateBezier( const std::vector<Vector>& controlPts, int segments )
{
   std::vector<Vector> lines;
   Vector prev = deCasteljau( controlPts, 0.0f );
   for( int i = 1; i <= segments; i++ )
   {
      float t = static_cast<float>(i) / static_cast<float>(segments);
      Vector cur = deCasteljau( controlPts, t );
      lines.push_back( prev );
      lines.push_back( cur );
      prev = cur;
   }
   return lines;
}

// Build control points for a Bezier curve between two endpoints with
// a given number of interior control points offset outward by 'bulge'.
// The outward direction is away from 'center' (the tetrahedron centroid).
inline std::vector<Vector> buildControlPoints( const Vector& a, const Vector& b,
                                                const Vector& center, int order, float bulge )
{
   std::vector<Vector> pts;
   pts.push_back( a );

   Vector mid = (a + b) * 0.5f;
   Vector outward = mid - center;
   float outLen = outward.magnitude();
   if( outLen > 0.001f )
      outward = outward / outLen;
   else
      outward = Vector( 0, 0, 1 );

   // Place interior control points evenly along the edge, offset outward
   int interior = order - 1; // order 2 = 1 interior, order 3 = 2 interior, etc.
   for( int i = 1; i <= interior; i++ )
   {
      float frac = static_cast<float>(i) / static_cast<float>(interior + 1);
      Vector onEdge = a * (1.0f - frac) + b * frac;
      // Bulge is strongest at the midpoint, falls off toward endpoints
      float bulgeStrength = 4.0f * frac * (1.0f - frac); // parabolic: peaks at 0.5
      pts.push_back( onEdge + outward * bulge * bulgeStrength );
   }

   pts.push_back( b );
   return pts;
}

} // namespace Aftr

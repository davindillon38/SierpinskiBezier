#include "SierpinskiBezier.h"
#include "BezierMath.h"
#include <cmath>

using namespace Aftr;

SierpinskiBezier::SierpinskiBezier()
{
   float defaults[7][4] = {
      { 0.2f, 0.6f, 1.0f, 1.0f },
      { 0.0f, 1.0f, 0.4f, 1.0f },
      { 1.0f, 0.8f, 0.0f, 1.0f },
      { 1.0f, 0.2f, 0.0f, 1.0f },
      { 0.8f, 0.0f, 1.0f, 1.0f },
      { 0.0f, 1.0f, 1.0f, 1.0f },
      { 1.0f, 0.5f, 0.7f, 1.0f },
   };
   for( int i = 0; i < 7; i++ )
      for( int j = 0; j < 4; j++ )
         depthColors[i][j] = defaults[i][j];
}

void SierpinskiBezier::generate( int depth, int curveOrder, int segments, float bulge, float scale )
{
   verts.clear();
   colorData.clear();
   triVerts.clear();
   triColorData.clear();
   controlPointPositions.clear();

   float s = scale;
   float h = s * std::sqrt( 2.0f / 3.0f );

   Vector v0( 0.0f,  0.0f,  h * 0.75f );
   Vector v1( 0.0f,  s * 2.0f / std::sqrt(3.0f), -h * 0.25f );
   Vector v2( -s,   -s / std::sqrt(3.0f), -h * 0.25f );
   Vector v3(  s,   -s / std::sqrt(3.0f), -h * 0.25f );

   recurse( v0, v1, v2, v3, depth, depth, curveOrder, segments, bulge );
}

void SierpinskiBezier::recurse( const Vector& v0, const Vector& v1, const Vector& v2, const Vector& v3,
                                 int depth, int maxDepth, int curveOrder, int segments, float bulge )
{
   if( depth == 0 )
   {
      Vector center = (v0 + v1 + v2 + v3) * 0.25f;
      addEdge( v0, v1, center, curveOrder, segments, bulge, maxDepth );
      addEdge( v0, v2, center, curveOrder, segments, bulge, maxDepth );
      addEdge( v0, v3, center, curveOrder, segments, bulge, maxDepth );
      addEdge( v1, v2, center, curveOrder, segments, bulge, maxDepth );
      addEdge( v1, v3, center, curveOrder, segments, bulge, maxDepth );
      addEdge( v2, v3, center, curveOrder, segments, bulge, maxDepth );
      // 4 triangular faces of this tetrahedron (tessellated along curved edges)
      addFace( v0, v1, v2, center, curveOrder, segments, bulge, maxDepth );
      addFace( v0, v1, v3, center, curveOrder, segments, bulge, maxDepth );
      addFace( v0, v2, v3, center, curveOrder, segments, bulge, maxDepth );
      addFace( v1, v2, v3, center, curveOrder, segments, bulge, maxDepth );
      return;
   }

   Vector center = (v0 + v1 + v2 + v3) * 0.25f;
   int level = maxDepth - depth;
   addEdge( v0, v1, center, curveOrder, segments, bulge, level );
   addEdge( v0, v2, center, curveOrder, segments, bulge, level );
   addEdge( v0, v3, center, curveOrder, segments, bulge, level );
   addEdge( v1, v2, center, curveOrder, segments, bulge, level );
   addEdge( v1, v3, center, curveOrder, segments, bulge, level );
   addEdge( v2, v3, center, curveOrder, segments, bulge, level );
   // 4 faces at this recursion level (tessellated along curved edges)
   addFace( v0, v1, v2, center, curveOrder, segments, bulge, level );
   addFace( v0, v1, v3, center, curveOrder, segments, bulge, level );
   addFace( v0, v2, v3, center, curveOrder, segments, bulge, level );
   addFace( v1, v2, v3, center, curveOrder, segments, bulge, level );

   Vector m01 = (v0 + v1) * 0.5f;
   Vector m02 = (v0 + v2) * 0.5f;
   Vector m03 = (v0 + v3) * 0.5f;
   Vector m12 = (v1 + v2) * 0.5f;
   Vector m13 = (v1 + v3) * 0.5f;
   Vector m23 = (v2 + v3) * 0.5f;

   recurse( v0,  m01, m02, m03, depth - 1, maxDepth, curveOrder, segments, bulge );
   recurse( m01, v1,  m12, m13, depth - 1, maxDepth, curveOrder, segments, bulge );
   recurse( m02, m12, v2,  m23, depth - 1, maxDepth, curveOrder, segments, bulge );
   recurse( m03, m13, m23, v3,  depth - 1, maxDepth, curveOrder, segments, bulge );
}

void SierpinskiBezier::addEdge( const Vector& a, const Vector& b, const Vector& center,
                                 int curveOrder, int segments, float bulge, int depth )
{
   auto ctrlPts = buildControlPoints( a, b, center, curveOrder, bulge );
   auto lineVerts = tessellateBezier( ctrlPts, segments );

   int colorIdx = depth % 7;

   for( auto& v : lineVerts )
   {
      verts.push_back( v );
      colorData.push_back( depthColors[colorIdx][0] );
      colorData.push_back( depthColors[colorIdx][1] );
      colorData.push_back( depthColors[colorIdx][2] );
      colorData.push_back( depthColors[colorIdx][3] );
   }

   for( auto& cp : ctrlPts )
      controlPointPositions.push_back( cp );
}

void SierpinskiBezier::addFace( const Vector& a, const Vector& b, const Vector& c,
                                 const Vector& center, int curveOrder, int segments, float bulge, int depth )
{
   int colorIdx = depth % 7;
   float r = depthColors[colorIdx][0];
   float g = depthColors[colorIdx][1];
   float bl = depthColors[colorIdx][2];

   // Build Bezier curve points along each edge of the triangle
   auto cpAB = buildControlPoints( a, b, center, curveOrder, bulge );
   auto cpBC = buildControlPoints( b, c, center, curveOrder, bulge );
   auto cpCA = buildControlPoints( c, a, center, curveOrder, bulge );

   // Evaluate curve points along the boundary
   std::vector<Vector> boundary;
   for( int i = 0; i < segments; i++ )
   {
      float t = static_cast<float>(i) / static_cast<float>(segments);
      boundary.push_back( deCasteljau( cpAB, t ) );
   }
   for( int i = 0; i < segments; i++ )
   {
      float t = static_cast<float>(i) / static_cast<float>(segments);
      boundary.push_back( deCasteljau( cpBC, t ) );
   }
   for( int i = 0; i < segments; i++ )
   {
      float t = static_cast<float>(i) / static_cast<float>(segments);
      boundary.push_back( deCasteljau( cpCA, t ) );
   }

   // Compute centroid of boundary points
   Vector centroid( 0, 0, 0 );
   for( auto& v : boundary )
      centroid = centroid + v;
   centroid = centroid * (1.0f / static_cast<float>(boundary.size()));

   // Triangle fan from centroid through boundary
   for( size_t i = 0; i < boundary.size(); i++ )
   {
      size_t next = (i + 1) % boundary.size();
      triVerts.push_back( centroid );
      triVerts.push_back( boundary[i] );
      triVerts.push_back( boundary[next] );

      for( int k = 0; k < 3; k++ )
      {
         triColorData.push_back( r );
         triColorData.push_back( g );
         triColorData.push_back( bl );
         triColorData.push_back( faceAlpha );
      }
   }
}

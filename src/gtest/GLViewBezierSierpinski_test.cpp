#include "gtest/gtest.h"
#include "Vector.h"
#include "BezierMath.h"
#include <vector>

using namespace Aftr;

namespace
{
   TEST( BezierSierpinski, deCasteljau_linear )
   {
      std::vector<Vector> pts = { Vector(0,0,0), Vector(10,0,0) };
      Vector mid = deCasteljau( pts, 0.5f );
      EXPECT_NEAR( mid.x, 5.0f, 0.001f );
      EXPECT_NEAR( mid.y, 0.0f, 0.001f );
      EXPECT_NEAR( mid.z, 0.0f, 0.001f );
   }

   TEST( BezierSierpinski, deCasteljau_endpoints )
   {
      std::vector<Vector> pts = { Vector(1,2,3), Vector(4,5,6), Vector(7,8,9) };
      Vector start = deCasteljau( pts, 0.0f );
      Vector end = deCasteljau( pts, 1.0f );
      EXPECT_NEAR( start.x, 1.0f, 0.001f );
      EXPECT_NEAR( end.x, 7.0f, 0.001f );
   }

   TEST( BezierSierpinski, tessellate_segment_count )
   {
      std::vector<Vector> pts = { Vector(0,0,0), Vector(5,5,0), Vector(10,0,0) };
      auto lines = tessellateBezier( pts, 10 );
      // 10 segments = 10 pairs = 20 vertices
      EXPECT_EQ( lines.size(), 20 );
   }
}

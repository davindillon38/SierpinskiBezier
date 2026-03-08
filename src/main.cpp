#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include "GLViewBezierSierpinski.h"

int main( int argc, char* argv[] )
{
   std::vector< std::string > args{ argv, argv + argc };
   int simStatus = 0;

   do
   {
      std::unique_ptr< Aftr::GLViewBezierSierpinski > glView( Aftr::GLViewBezierSierpinski::New( args ) );
      simStatus = glView->startWorldSimulationLoop();
   }
   while( simStatus != 0 );

   std::cout << "Exited AftrBurner Engine Normally..." << std::endl;
   return 0;
}
